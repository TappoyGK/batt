//! 関数ごとの型・制御・評価順を検査し、宣言順に依存しない C の本体を作る。
use crate::Diagnostic;
use crate::ast::*;
use crate::lexer::is_comparison;
use std::collections::BTreeMap;
use std::fmt::Write;

#[derive(Clone)]
struct Local {
    ty: Ty,
    mutable: bool,
    pos: usize,
    depth: usize,
    c: String,
}

#[derive(Clone)]
struct Value {
    ty: Ty,
    c: String,
}

fn symbol(f: &Func) -> String {
    if f.name.id == "main" {
        "batt_main".into()
    } else {
        format!("b_{}", mangle(&f.name.id))
    }
}

pub fn prototype(f: &Func) -> String {
    let mut s = format!("{} {}(BattCtx *ctx", f.ret.c(), symbol(f));
    for (i, (_, ty)) in f.params.iter().enumerate() {
        write!(s, ", {} p{i}", ty.c()).unwrap();
    }
    s.push(')');
    s
}

// 宣言の違反は本体の式の検査よりも先に選ぶ。
pub fn check_names(f: &Func, symbols: &BTreeMap<String, &Func>) -> Result<()> {
    let module = f.name.id.rsplit_once("::").map_or("", |p| p.0);
    let mut scopes = Scopes {
        module,
        symbols,
        names: vec![Default::default()],
    };
    for (name, _) in &f.params {
        scopes.bind(name)?;
    }
    scopes.block(&f.body)
}

struct Scopes<'a> {
    module: &'a str,
    symbols: &'a BTreeMap<String, &'a Func>,
    names: Vec<std::collections::BTreeSet<&'a str>>,
}

impl<'a> Scopes<'a> {
    fn bind(&mut self, name: &'a Name) -> Result<()> {
        if name.id == "_" {
            return Ok(());
        }
        let (current, outer) = self.names.split_last_mut().unwrap();
        if !current.insert(&name.id) {
            return Err(Diagnostic::declaration(
                name.pos,
                "decl.duplicate",
                "duplicate declaration",
            ));
        }
        if outer.iter().any(|scope| scope.contains(name.id.as_str()))
            || self.symbols.contains_key(&qualify(self.module, &name.id))
        {
            return Err(Diagnostic::declaration(
                name.pos,
                "decl.shadowing",
                "cannot shadow an outer declaration",
            ));
        }
        Ok(())
    }

    fn block(&mut self, block: &'a Block) -> Result<()> {
        self.names.push(Default::default());
        for stmt in block {
            match &stmt.kind {
                Statement::Bind(_, name, ..) => self.bind(name)?,
                Statement::For(name, _, _, _, _, body) => {
                    self.names.push(Default::default());
                    self.bind(name)?;
                    self.block(body)?;
                    self.names.pop();
                }
                Statement::If(_, yes, no) => {
                    self.block(yes)?;
                    self.block(no)?;
                }
                Statement::Scope(body) | Statement::While(_, body) => self.block(body)?,
                _ => {}
            }
        }
        self.names.pop();
        Ok(())
    }
}

pub fn compile(f: &Func, symbols: &BTreeMap<String, &Func>) -> Result<String> {
    check_names(f, symbols)?;
    let mut lower = Lower {
        symbols,
        locals: BTreeMap::new(),
        ret: &f.ret,
        serial: 0,
        loops: vec![],
        returned: false,
        bounds: false,
        depth: 0,
        written: Default::default(),
        module: f.name.id.rsplit_once("::").map_or("", |p| p.0),
        body: String::new(),
    };
    lower.line("(void)ctx;");
    for (i, (name, ty)) in f.params.iter().enumerate() {
        lower.bind(name, ty.clone(), false, format!("p{i}"))?;
    }
    let exits = lower.block(&f.body)?;
    if f.ret != Ty::Void {
        if !lower.returned {
            return Err(Diagnostic::new(
                f.end,
                "fn.value-return-required",
                "expected a return value, fail or panic",
            ));
        }
        if !exits {
            return Err(Diagnostic::new(
                f.end,
                "fn.fallthrough",
                "missing return on some paths",
            ));
        }
    }
    Ok(format!("\n{} {{\n{}}}\n", prototype(f), lower.body))
}

struct Lower<'a> {
    symbols: &'a BTreeMap<String, &'a Func>,
    locals: BTreeMap<String, Local>,
    ret: &'a Ty,
    serial: usize,
    loops: Vec<bool>,
    module: &'a str,
    depth: usize,
    bounds: bool,
    returned: bool,
    written: std::collections::BTreeSet<String>,
    body: String,
}

impl Lower<'_> {
    fn fresh(&mut self) -> String {
        self.serial += 1;
        format!("v{}", self.serial)
    }

    fn line(&mut self, s: impl AsRef<str>) {
        writeln!(self.body, "    {}", s.as_ref()).unwrap();
    }

    fn temp(&mut self, ty: Ty, rhs: String) -> Value {
        let c = self.fresh();
        self.line(format!("{} {c} = {rhs};", ty.c()));
        Value { ty, c }
    }

    fn bind(&mut self, name: &Name, ty: Ty, mutable: bool, c: String) -> Result<()> {
        if name.id == "_" {
            return Ok(());
        }
        if ty == Ty::Void {
            return Err(Diagnostic::new(name.pos, "type.void", "cannot store void"));
        }
        self.line(format!("(void){c};"));
        self.locals.insert(
            name.id.clone(),
            Local {
                ty,
                mutable,
                c,
                pos: name.pos,
                depth: self.depth,
            },
        );
        Ok(())
    }

    fn block(&mut self, stmts: &Block) -> Result<bool> {
        let outer = self.locals.clone();
        self.depth += 1;
        let mut exits = false;
        for stmt in stmts {
            exits |= self.statement(stmt)?;
        }
        if let Some(v) = self
            .locals
            .values()
            .filter(|v| v.depth == self.depth && v.mutable && !self.written.contains(&v.c))
            .min_by_key(|v| v.pos)
        {
            return Err(Diagnostic::new(
                v.pos,
                "var.never-reassigned",
                "variable is never reassigned, declare it with fix",
            ));
        }
        self.depth -= 1;
        self.locals = outer;
        Ok(exits)
    }

    fn statement(&mut self, stmt: &Stmt) -> Result<bool> {
        let pos = stmt.pos;
        match &stmt.kind {
            Statement::Bind(mutable, name, expected, init) => {
                let v = self.expr(init, expected.as_ref())?;
                if v.ty == Ty::Void || v.ty == Ty::Cli {
                    return Err(Diagnostic::new(
                        pos,
                        if v.ty == Ty::Cli {
                            "cli.capability"
                        } else {
                            "type.void"
                        },
                        "this value cannot be stored",
                    ));
                }
                let value = self.temp(v.ty, v.c);
                self.bind(name, value.ty, *mutable, value.c)?;
            }
            Statement::Scope(block) => {
                self.line("{");
                let exits = self.block(block)?;
                self.line("}");
                return Ok(exits);
            }
            Statement::Assign(dest, op, op_pos, rhs) => {
                let Expression::Var(id) = &dest.kind else {
                    return Err(Diagnostic::new(
                        pos,
                        "assign.target",
                        "expected an assignment target",
                    ));
                };
                let local = self.local(id, dest.pos)?.clone();
                if !local.mutable {
                    return Err(Diagnostic::new(
                        pos,
                        "var.fix-assign",
                        "cannot assign to an immutable binding",
                    ));
                }
                self.written.insert(local.c.clone());
                let value = if op.is_empty() {
                    self.expr(rhs, Some(&local.ty))?
                } else {
                    self.binary(*op_pos, op, dest, rhs, Some(&local.ty))?
                };
                self.line(format!("{} = {};", local.c, value.c));
            }
            Statement::Return(expr) => {
                self.returned = true;
                match expr {
                    Some(expr) if *self.ret != Ty::Void => {
                        let v = self.expr(expr, Some(self.ret))?;
                        self.line(format!("return {};", v.c));
                    }
                    None if *self.ret == Ty::Void => self.line("return;"),
                    _ => {
                        return Err(Diagnostic::new(
                            pos,
                            "fn.return",
                            "return does not match the function signature",
                        ));
                    }
                }
                return Ok(true);
            }
            Statement::If(cond, yes, no) => {
                let test = self.expr(cond, Some(&Ty::Bool))?;
                self.line(format!("if ({}) {{", test.c));
                let a = self.block(yes)?;
                self.line("} else {");
                let b = self.block(no)?;
                self.line("}");
                return Ok(a && b);
            }
            Statement::While(cond, body) => {
                self.line("for (;;) {");
                let test = self.expr(cond, Some(&Ty::Bool))?;
                self.line(format!("if (!{}) break;", test.c));
                self.loops.push(false);
                self.block(body)?;
                let breaks = self.loops.pop() == Some(true);
                self.line("}");
                return Ok(!breaks && matches!(cond.kind, Expression::Bool(true)));
            }
            Statement::For(name, lo, hi, inclusive, rev, body) => {
                let ty = self
                    .hint(lo)
                    .or_else(|| self.hint(hi))
                    .unwrap_or(Ty::DEFAULT_INT);
                if !matches!(ty, Ty::Int(..)) || self.hint(hi).is_some_and(|other| other != ty) {
                    return Err(Diagnostic::new(
                        pos,
                        "for.bounds",
                        "expected bounds of the same integer type",
                    ));
                }
                self.bounds = true;
                let start = self.expr(lo, Some(&ty))?;
                let end = self.expr(hi, Some(&ty))?;
                self.bounds = false;
                let i = self.fresh();
                // 末端に達したかを次の反復の冒頭で調べる。continue も同じ経路を通す。
                let first = self.fresh();
                let (initial, limit, step) = if *rev {
                    (&end.c, &start.c, "--")
                } else {
                    (&start.c, &end.c, "++")
                };
                let cmp = if *inclusive { "<=" } else { "<" };
                self.line(format!(
                    "if ((__int128){} {cmp} (__int128){}) {{",
                    start.c, end.c
                ));
                self.line(format!(
                    "{} {i} = {initial}; bool {first}=true; for (;;) {{",
                    ty.c()
                ));
                let init = if *rev && !*inclusive {
                    format!("--{i};")
                } else {
                    String::new()
                };
                self.line(format!("if ({first}) {{ {first}=false; {init} }} else {{ if ({i} == {limit}) break; {step}{i}; }}"));
                if !*rev && !*inclusive {
                    self.line(format!("if ({i} == {limit}) break;"))
                }
                self.bind(name, ty, false, i)?;
                self.loops.push(false);
                self.block(body)?;
                self.loops.pop();
                self.locals.remove(&name.id);
                self.line("} }");
            }
            Statement::Break | Statement::Continue => {
                if self.loops.is_empty() {
                    return Err(Diagnostic::new(
                        pos,
                        "loop.jump-context",
                        "jump outside of a loop",
                    ));
                }
                let jump = if matches!(stmt.kind, Statement::Break) {
                    *self.loops.last_mut().expect("checked loop") = true;
                    "break;"
                } else {
                    "continue;"
                };
                self.line(jump);
                return Ok(true);
            }
            Statement::Eval(e) => {
                let value = self.expr(e, None)?;
                if value.ty != Ty::Void {
                    self.line(format!("(void)({});", value.c));
                }
            }
        }
        Ok(false)
    }

    fn local(&self, id: &str, pos: usize) -> Result<&Local> {
        self.locals.get(id).ok_or_else(|| {
            Diagnostic::new(pos, "decl.local-scope", format!("unknown variable '{id}'"))
        })
    }

    fn hint(&self, expr: &Expr) -> Option<Ty> {
        use Expression::*;
        match &expr.kind {
            Number(_) => None,
            Bool(_) => Some(Ty::Bool),
            Var(id) => self.locals.get(id).map(|v| v.ty.clone()),
            Call(name, _) => self.symbols.get(&name.id).map(|f| f.ret.clone()),
            Binary(op, _, _) if is_comparison(op) || op == "&&" || op == "||" => Some(Ty::Bool),
            Binary(_, a, b) => self.hint(a).or_else(|| self.hint(b)),
            Unary(_, e) => self.hint(e),
        }
    }

    fn expr(&mut self, expr: &Expr, expected: Option<&Ty>) -> Result<Value> {
        use Expression::*;
        let p = expr.pos;
        let v = match &expr.kind {
            Number(n) => literal(n, p, expected, false)?,
            Bool(value) => Value {
                ty: Ty::Bool,
                c: value.to_string(),
            },
            Var(id) => {
                let v = self.local(id, p)?;
                if self.bounds && v.mutable {
                    return Err(Diagnostic::new(
                        p,
                        "for.bound-reference",
                        "copy a var to a fix before using it in a range",
                    ));
                }
                Value {
                    ty: v.ty.clone(),
                    c: v.c.clone(),
                }
            }
            Call(name, args) => {
                let id = &name.id;
                let f = *self.symbols.get(id).ok_or_else(|| {
                    let code = if name.pos != p
                        && id
                            .rsplit_once("::")
                            .is_some_and(|(module, _)| module != self.module)
                    {
                        "module.qualified"
                    } else {
                        "fn.call"
                    };
                    Diagnostic::new(name.pos, code, format!("unknown function '{id}'"))
                })?;
                if id == "main" || args.len() != f.params.len() {
                    return Err(Diagnostic::new(
                        p,
                        "fn.call",
                        "invalid callee or argument count",
                    ));
                }
                let mut call = format!("{}(ctx", symbol(f));
                for (arg, (_, ty)) in args.iter().zip(&f.params) {
                    let a = self.expr(arg, Some(ty))?;
                    write!(call, ", {}", a.c).unwrap();
                }
                call.push(')');
                if f.ret == Ty::Void {
                    self.line(format!("{call};"));
                    Value {
                        ty: Ty::Void,
                        c: String::new(),
                    }
                } else {
                    self.temp(f.ret.clone(), call)
                }
            }
            Unary(op, inner) => {
                if op == "-"
                    && let Number(n) = &inner.kind
                {
                    return literal(n, p, expected, true);
                }
                // 格納先への拡大は、オペランドの型幅で演算した後に行う。
                let operand = self.hint(inner);
                let v = self.expr(inner, operand.as_ref().or(expected))?;
                let rhs = match (&v.ty, op.as_str()) {
                    (Ty::Bool, "not") => format!("!{}", v.c),
                    (Ty::Int(_, width), "-" | "~") => {
                        let unsigned = unsigned_width(*width);
                        wrap(&v.ty, format!("{op}(({unsigned}){})", v.c))
                    }
                    _ => return Err(Diagnostic::new(p, "type.expected", "invalid unary operand")),
                };
                self.temp(v.ty, rhs)
            }
            Binary(op, left, right) => self.binary(p, op, left, right, expected)?,
        };
        if let Some(target) = expected
            && *target != v.ty
        {
            if let (Ty::Int(sa, a), Ty::Int(sb, b)) = (&v.ty, target)
                && b > a
                && (*sb || !sa)
            {
                return Ok(self.temp(target.clone(), v.c));
            }
            return Err(Diagnostic::new(
                p,
                "type.expected",
                format!("expected {}", target.c()),
            ));
        }
        Ok(v)
    }

    // 比較に直接書いた数は相手の幅へ切り詰めない。i64 に収まらない
    // 正のリテラルにも、相手が u64 ならその全範囲を使える。
    fn comparison_operand(&mut self, expr: &Expr, other: &Expr) -> Result<Value> {
        if let Expression::Number(n) = &expr.kind
            && let Some(ty @ Ty::Int(false, 64)) = self.hint(other)
        {
            return literal(n, expr.pos, Some(&ty), false);
        }
        self.expr(expr, None)
    }

    fn binary(
        &mut self,
        p: usize,
        op: &str,
        left: &Expr,
        right: &Expr,
        expected: Option<&Ty>,
    ) -> Result<Value> {
        if matches!(op, "&&" | "||") {
            let a = self.expr(left, Some(&Ty::Bool))?;
            let v = self.temp(a.ty, a.c);
            let neg = if op == "&&" { "" } else { "!" };
            self.line(format!("if ({neg}{}) {{", v.c));
            let b = self.expr(right, Some(&Ty::Bool))?;
            self.line(format!("{} = {}; }}", v.c, b.c));
            return Ok(v);
        }
        if is_comparison(op) {
            let a = self.comparison_operand(left, right)?;
            let b = self.comparison_operand(right, left)?;
            let test = match (&a.ty, &b.ty) {
                (Ty::Int(..), Ty::Int(..)) => {
                    format!("(__int128){} {op} (__int128){}", a.c, b.c)
                }
                (Ty::Bool, Ty::Bool) if matches!(op, "==" | "!=") => {
                    format!("{} {op} {}", a.c, b.c)
                }
                _ => {
                    return Err(Diagnostic::new(
                        p,
                        "expr.equality",
                        "incompatible types for comparison",
                    ));
                }
            };
            return Ok(self.temp(Ty::Bool, test));
        }
        let lhs = self.hint(left);
        let rhs = self.hint(right);
        if matches!(op, "+" | "-" | "*" | "/" | "%" | "%%" | "&" | "|" | "^")
            && matches!((&lhs, &rhs), (Some(Ty::Int(..)), Some(Ty::Int(..))))
            && lhs != rhs
        {
            return Err(Diagnostic::new(
                p,
                "width.same-type",
                "integer operands must have the same type",
            ));
        }
        let ty = lhs.as_ref().or(rhs.as_ref()).or(expected);
        let a = self.expr(left, ty)?;
        let b = self.expr(right, Some(&a.ty))?;
        if let Ty::Int(_, bits) = a.ty
            && matches!(op, "+" | "-" | "*" | "&" | "|" | "^")
        {
            let u = unsigned_width(bits);
            let rhs = wrap(&a.ty, format!("({u}){} {op} ({u}){}", a.c, b.c));
            return Ok(self.temp(a.ty, rhs));
        }
        Err(Diagnostic::new(
            p,
            "type.expected",
            "invalid operands or unsupported operator",
        ))
    }
}

fn literal(text: &str, pos: usize, expected: Option<&Ty>, neg: bool) -> Result<Value> {
    let ty = expected.cloned().unwrap_or(Ty::DEFAULT_INT);
    let Ty::Int(signed, bits) = ty else {
        return Err(Diagnostic::new(
            pos,
            "type.expected",
            "expected a non-integer value",
        ));
    };
    let limit = (1u128 << (bits - u8::from(signed))) - 1 + u128::from(signed && neg);
    let (digits, base) = crate::lexer::digits(text);
    let magnitude = u128::from_str_radix(&digits.replace('_', ""), base)
        .ok()
        .filter(|x| *x <= limit && (!neg || signed || *x == 0))
        .ok_or_else(|| {
            Diagnostic::new(
                pos,
                "lit.range",
                format!(
                    "integer literal is out of range for {}{bits}",
                    if signed { "i" } else { "u" }
                ),
            )
        })?;
    // INT64_MIN の絶対値は符号付きの C 整数リテラルでは表現できない。
    let c = if !signed {
        format!("UINT64_C({magnitude})")
    } else if neg && magnitude == 1 << 63 {
        "INT64_MIN".into()
    } else if neg {
        format!("(-INT64_C({magnitude}))")
    } else {
        format!("INT64_C({magnitude})")
    };
    Ok(Value { c, ty })
}

fn unsigned_width(bits: u8) -> &'static str {
    if bits > 32 { "uint64_t" } else { "uint32_t" }
}

fn wrap(ty: &Ty, expr: String) -> String {
    match ty {
        Ty::Int(true, bits) => format!("((int{bits}_t)(uint{bits}_t)({expr}))"),
        _ => format!("(({})({expr}))", ty.c()),
    }
}
