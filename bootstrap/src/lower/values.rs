//! 構造体・列挙値の構築、場所の解決と、成功・失敗の受け渡し。
use super::*;

impl Lower<'_> {
    pub(super) fn place(&mut self, e: &Expr) -> Result<Value> {
        match &e.kind {
            Expression::Unary(op, x) if op == ".*" => self.deref(e.pos, x, Access::Write),
            Expression::Index(..) => self.access(e, Access::Write, None),
            Expression::Var(id) => {
                let v = self.local(id, e.pos)?.clone();
                if self.bounds && v.mutable {
                    return Err(Diagnostic::new(
                        e.pos,
                        "for.bound-reference",
                        "cannot use a mutable binding in a loop bound",
                    ));
                }
                if !v.mutable {
                    return Err(Diagnostic::new(
                        e.pos,
                        "var.fix-assign",
                        "cannot assign to an immutable binding",
                    ));
                }
                self.written.insert(v.c.clone());
                Ok(Value { ty: v.ty, c: v.c })
            }
            Expression::Field(base, n) => {
                let v = self.place(base)?;
                self.field(v, n)
            }
            _ => Err(Diagnostic::new(
                e.pos,
                "assign.target",
                "expected a writable place",
            )),
        }
    }

    pub(super) fn field(&mut self, v: Value, n: &Name) -> Result<Value> {
        let d = self.types.get(&v.ty, self.module, n.pos)?;
        if d.base.is_some() {
            return Err(Diagnostic::new(
                n.pos,
                "match.payload",
                "use match to extract a payload",
            ));
        }
        let (i, ty) = d.member(n)?;
        let field = Value {
            ty: self.external(&ty),
            c: format!("({}).f{i}", v.c),
        };
        if let Some(base) = self.arena.containers.get(&v.c).cloned() {
            self.arena.containers.insert(field.c.clone(), base);
        }
        if let Some(t) = self.arena.targets.get(&v.c).cloned() {
            self.arena.targets.insert(field.c.clone(), t);
        }
        Ok(self.read_path(&v, field, false))
    }

    pub(super) fn construct(
        &mut self,
        p: usize,
        ty: &Ty,
        fields: &[(Name, Expr)],
    ) -> Result<Value> {
        let d = self.types.get(ty, self.module, p)?;
        if d.base.is_some() {
            return Err(Diagnostic::new(
                p,
                "struct.literal",
                "expected a struct type",
            ));
        }
        let mut seen = std::collections::BTreeSet::new();
        let v = self.temp(ty.clone(), "{0}".into());
        for (name, e) in fields {
            let (i, t) = d.member(name)?;
            if !seen.insert(i) {
                return Err(Diagnostic::new(
                    name.pos,
                    "struct.literal",
                    "duplicate field initializer",
                ));
            }
            let field = self.expr(e, Some(&self.external(&t)))?;
            self.inherit(&v.c, &field.c);
            self.line(format!("{}.f{i} = {};", v.c, field.c));
        }
        if seen.len() != d.fields.len() {
            return Err(Diagnostic::new(
                p,
                "struct.literal",
                "missing field initializer",
            ));
        }
        Ok(v)
    }

    pub(super) fn variant(
        &mut self,
        p: usize,
        ty: &Ty,
        n: &Name,
        arg: Option<&Expr>,
    ) -> Result<Value> {
        let d = self.types.get(ty, self.module, p)?;
        if d.base.is_none() {
            return Err(Diagnostic::new(p, "enum.variant", "expected an enum type"));
        }
        let (i, t) = d.member(n)?;
        if arg.is_some() == (t == Ty::Void) {
            return Err(Diagnostic::new(
                n.pos,
                "enum.payload",
                "incorrect payload for variant",
            ));
        }
        let v = self.temp(ty.clone(), format!("{{.tag={i}}}"));
        if let Some(e) = arg {
            let payload = self.expr(e, Some(&self.external(&t)))?;
            self.inherit(&v.c, &payload.c);
            self.line(format!("{}.f{i} = {};", v.c, payload.c));
        }
        Ok(v)
    }

    pub(super) fn text(&mut self, s: &str, p: usize) -> Result<Value> {
        let decoded = Self::decode(s, p)?;
        Ok(self.text_value(&decoded))
    }
    pub(super) fn decode(s: &str, p: usize) -> Result<String> {
        let mut chars = s.chars();
        let mut decoded = String::new();
        let invalid = || Diagnostic::new(p, "text.escape", "invalid string escape");
        while let Some(ch) = chars.next() {
            if ch != '\\' {
                decoded.push(ch);
                continue;
            }
            let esc = match chars.next().ok_or_else(invalid)? {
                '0' => '\0',
                'n' => '\n',
                't' => '\t',
                'r' => '\r',
                c @ ('\\' | '"' | '$') => c,
                'u' if chars.next() == Some('{') => {
                    let mut num = String::new();
                    loop {
                        let c = chars.next().ok_or_else(invalid)?;
                        if c == '}' {
                            break;
                        }
                        if !c.is_ascii_hexdigit() || num.len() >= 6 {
                            return Err(invalid());
                        }
                        num.push(c);
                    }
                    u32::from_str_radix(&num, 16)
                        .ok()
                        .and_then(char::from_u32)
                        .ok_or_else(invalid)?
                }
                _ => return Err(invalid()),
            };
            decoded.push(esc);
        }
        Ok(decoded)
    }
    pub(super) fn text_value(&mut self, decoded: &str) -> Value {
        let bytes = decoded
            .bytes()
            .map(|b| format!("\\{b:03o}"))
            .collect::<String>();
        let value = Value {
            ty: Ty::Text,
            c: format!(
                "((BattText){{(const uint8_t*)\"{bytes}\", {}}})",
                decoded.len()
            ),
        };
        self.facts
            .range(&len(&value), decoded.len() as i128, decoded.len() as i128);
        value
    }

    pub(super) fn invoke(
        &mut self,
        name: &Name,
        args: &[Expr],
        p: usize,
        handled: bool,
    ) -> Result<Attempt> {
        if name.id == "text.from_utf8" {
            return self.decode_utf8(args, p, handled);
        }
        if let Some(prefix) = name.id.strip_suffix("::empty") {
            let key = qualify(prefix, "List");
            if self.types.lists.contains_key(&key) && args.is_empty() {
                return Ok(Attempt::ok(self.temp(Ty::Data(key), "{0}".into())));
            }
        }
        self.function_call(name, args, p, handled, None)
    }
    pub(super) fn function_call(
        &mut self,
        name: &Name,
        args: &[Expr],
        p: usize,
        handled: bool,
        receiver: Option<(bool, Value)>,
    ) -> Result<Attempt> {
        let id = &name.id;
        let f = *self.symbols.get(id).ok_or_else(|| {
            let code = if id.rsplit_once("::").is_some_and(|(m, _)| m != self.module) {
                "module.qualified"
            } else {
                "fn.call"
            };
            Diagnostic::new(name.pos, code, format!("unknown function '{id}'"))
        })?;
        if receiver.as_ref().map(|r| r.0) != f.method {
            return Err(Diagnostic::new(
                p,
                "method.call",
                "method marker does not match the declaration",
            ));
        }
        let skip = usize::from(receiver.is_some());
        if id == "main" || args.len() + skip != f.params.len() {
            return Err(Diagnostic::new(
                p,
                "fn.call",
                "invalid callee or argument count",
            ));
        }
        if f.err.is_some() && !handled {
            return Err(Diagnostic::new(
                p,
                "err.must-handle",
                "handle the error with or or match",
            ));
        }
        let mut call = format!("{}(ctx", symbol(f));
        let mut actual = vec![];
        if let Some((w, recv)) = receiver {
            let a = if w {
                let x = self.temp(f.params[0].1.clone(), format!("&({})", recv.c));
                let targets = self.arena.targets.get(&recv.c).cloned().unwrap_or_default();
                self.arena.origins.insert(x.c.clone(), targets);
                let base = self.arena.containers.get(&recv.c).unwrap_or(&recv.c);
                self.arena
                    .objects
                    .insert(x.c.clone(), self.backing(base).objects);
                self.forget(&recv);
                x
            } else {
                recv
            };
            if w {
                write!(call, ", {}", a.c).unwrap();
            } else {
                write!(call, ", &({})", a.c).unwrap();
            }
            actual.push(a)
        }
        for (arg, (_, ty)) in args.iter().zip(&f.params[skip..]) {
            let marked = if let Expression::Unary(op, x) = &arg.kind
                && op == "#"
            {
                Some(x.as_ref())
            } else {
                None
            };
            if marked.is_some() != ty.write() {
                return Err(Diagnostic::new(
                    arg.pos,
                    "fn.mut-argument",
                    "use # exactly for a declared mut parameter",
                ));
            }
            let expected = self.external(ty);
            let a = self.expr(marked.unwrap_or(arg), Some(&expected))?;
            write!(call, ", {}", a.c).unwrap();
            actual.push(a);
        }
        self.contracts(f, &actual, None, p)?;
        let failure = if let Some(ty) = &f.err {
            let failed = self.temp(Ty::Bool, "false".into());
            let error = self.temp(ty.clone(), "{0}".into());
            write!(call, ", &{}, &{}", failed.c, error.c).unwrap();
            Some((failed.c, error))
        } else {
            None
        };
        call.push(')');
        let value = if f.ret == Ty::Void {
            self.line(format!("{call};"));
            Value::void()
        } else {
            self.temp(self.external(&f.ret), call)
        };
        self.call_origins(p, f, &actual, &value, failure.as_ref().map(|t| &t.1))?;
        self.contracts(f, &actual, Some(&value), p)?;
        Ok(Attempt { value, failure })
    }

    pub(super) fn fail(&mut self, err: &Value) {
        self.line(format!("*failed = true; *error = {};", err.c));
        self.cleanup(0);
        if *self.ret == Ty::Void {
            self.line("return;")
        } else {
            self.line(format!("return ({}){{0}};", self.ret.c()))
        }
        self.returned = true;
    }

    pub(super) fn handle(
        &mut self,
        p: usize,
        src: &Expr,
        handler: &Stmt,
        _expected: Option<&Ty>,
        whole: bool,
    ) -> Result<Value> {
        let entry = self.facts.clone();
        let Attempt { value, failure } = match &src.kind {
            Expression::Call(n, args) => self.invoke(n, args, src.pos, true)?,
            Expression::Method(x, n, w, args) => self.method(x, n, *w, args, true)?,
            _ => return self.guarded(p, src, handler, _expected, whole),
        };
        let success = self.facts.clone();
        self.facts = entry;
        let (failed, err) = failure
            .ok_or_else(|| Diagnostic::new(p, "err.or-fallback", "this function cannot fail"))?;
        self.line(format!("(void){}; if ({failed}) {{", err.c));
        match &handler.kind {
            Statement::Eval(e) => {
                if value.ty == Ty::Void {
                    return Err(Diagnostic::new(
                        p,
                        "err.or-fallback",
                        "a void call needs a jump handler",
                    ));
                }
                let fallback = self.expr(e, Some(&value.ty))?;
                self.copy(&value, &fallback);
                self.line(format!("{} = {};", value.c, fallback.c));
            }
            _ if !whole => {
                return Err(Diagnostic::new(
                    p,
                    "expr.or-return-position",
                    "a jump handler must apply to the entire value",
                ));
            }
            Statement::Fail(None) => {
                if self.err != Some(&err.ty) {
                    return Err(Diagnostic::new(
                        p,
                        "err.or-fail",
                        "or fail requires the same error type",
                    ));
                }
                self.returning(p, &err)?;
                self.fail(&err);
            }
            _ => {
                self.statement(handler)?;
            }
        }
        self.line("}");
        self.facts = if matches!(handler.kind, Statement::Eval(_)) {
            success.merge(&self.facts)
        } else {
            success
        };
        Ok(value)
    }
}

impl Value {
    pub(super) fn void() -> Self {
        Self {
            ty: Ty::Void,
            c: String::new(),
        }
    }
}

impl Attempt {
    pub(super) fn ok(value: Value) -> Self {
        Self {
            value,
            failure: None,
        }
    }
}
