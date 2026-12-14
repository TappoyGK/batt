//! 参照、配列、切り出し、列の反復。変更先は右辺の前に一度だけ求める。
use super::*;

pub(super) fn writes(body: &Block, id: &str) -> bool {
    fn root(e: &Expr) -> Option<&str> {
        match &e.kind {
            Expression::Var(s) => Some(s),
            Expression::Field(x, _) => root(x),
            _ => None,
        }
    }
    fn update(x: &Expr, id: &str) -> bool {
        use Expression::*;
        match &x.kind {
            Method(a, _, w, args) => {
                *w && root(a) == Some(id) || update(a, id) || args.iter().any(|e| update(e, id))
            }
            Call(_, args) | Template(args) | Array(_, args, _) => {
                args.iter().any(|e| update(e, id))
            }
            Unary(_, a) | Cast(a, _) | Field(a, _) | Or(a, _) => update(a, id),
            Binary(_, a, b) | Index(a, b) => update(a, id) || update(b, id),
            Choice(a, b, c) => update(a, id) || update(b, id) || update(c, id),
            _ => false,
        }
    }
    body.iter().any(|s| match &s.kind {
        Statement::Assign(e, _, _, v) => root(e) == Some(id) || update(v, id),
        Statement::Eval(x) | Statement::Bind(_, _, _, x) => update(x, id),
        Statement::If(x, a, b) => update(x, id) || writes(a, id) || writes(b, id),
        Statement::Match(_, arms) => arms.iter().any(|a| writes(&a.body, id)),
        Statement::For(_, _, _, _, _, b)
        | Statement::While(_, _, b)
        | Statement::Each(_, _, _, _, b)
        | Statement::Scope(b)
        | Statement::Region(_, b) => writes(b, id),
        _ => false,
    })
}
impl Lower<'_> {
    pub(super) fn external(&self, t: &Ty) -> Ty {
        match t {
            Ty::Item(id, x) if id != self.module => self.external(x),
            Ty::Ptr(w, x) => Ty::Ptr(*w, Box::new(self.external(x))),
            Ty::Slice(w, x) => Ty::Slice(*w, Box::new(self.external(x))),
            _ => t.clone(),
        }
    }
    pub(super) fn constant(&mut self, id: &str, p: usize) -> Result<Value> {
        let owner = id.rsplit_once("::").map_or("", |p| p.0);
        if owner != self.module && !self.types.public_constants.contains(id) {
            return Err(Diagnostic::new(
                p,
                "module.qualified",
                "constant is private",
            ));
        }
        if self.const_stack.iter().any(|s| s == id) {
            return Err(Diagnostic::new(
                p,
                "const.decl",
                "cyclic constant initializer",
            ));
        }
        let (ty, x) = &self.types.constants[id];
        if !x.constant() {
            return Err(Diagnostic::new(
                x.pos,
                "const.expression",
                "expected a constant initializer",
            ));
        }
        let checkpoint = self.body.len();
        self.const_stack.push(id.into());
        let v = self.expr(x, ty.as_ref())?;
        self.const_stack.pop();
        let d = self
            .fold(x, Some(&v.ty))
            .and_then(|d| d.convert(&v.ty))
            .ok_or_else(|| {
                Diagnostic::new(
                    x.pos,
                    "const.evaluation",
                    "constant expression cannot be evaluated",
                )
            })?;
        self.body.truncate(checkpoint);
        self.materialize(d, p)
    }
    pub(super) fn new_value(&mut self, p: usize, x: &Expr, expected: Option<&Ty>) -> Result<Value> {
        if self.pure || !self.const_stack.is_empty() {
            return Err(Diagnostic::new(
                p,
                "const.expression",
                "allocation is not a constant",
            ));
        }
        let init = self.expr(x, expected.and_then(Ty::inner))?;
        if init.ty.forbidden() {
            return Err(Diagnostic::new(
                p,
                "cli.capability",
                "cannot allocate this value",
            ));
        }
        let mut t = &init.ty;
        let mut levels = 1;
        while let Some(inner) = t.inner() {
            levels += 1;
            t = inner
        }
        if levels > 256 {
            return Err(Diagnostic::new(
                p,
                "arena.ptr-type",
                "reference nesting exceeds 256 levels",
            ));
        }
        let v = self.temp(
            Ty::Ptr(true, Box::new(init.ty.clone())),
            format!("batt_alloc(ctx,1,sizeof({}))", init.ty.c()),
        );
        self.allocated(&v.c, p);
        self.outlives(p, &self.origins(&init.c), &self.origins(&v.c))?;
        self.inherit(&v.c, &init.c);
        self.line(format!("*{} = {};", v.c, init.c));
        Ok(v)
    }
    pub(super) fn read_path(&mut self, base: &Value, mut v: Value, readonly: bool) -> Value {
        if self.types.carries(&v.ty) {
            self.inherit(&v.c, &base.c);
            if readonly || self.arena.readonly.contains(&base.c) {
                v.ty = v.ty.readonly();
                self.arena.readonly.insert(v.c.clone());
            }
        }
        v
    }
    // 最後のフィールドを読むか、読み取りメソッドを呼ぶまでは場所のまま使う。
    // 更新用の place と違い、ref も通せて、var への書き込みには数えない。
    pub(super) fn read_location(&mut self, x: &Expr) -> Result<Value> {
        use Expression::*;
        match &x.kind {
            Var(id) if self.const_stack.is_empty() && self.locals.contains_key(id) => {
                let v = self.local(id, x.pos)?;
                if self.bounds && v.mutable {
                    return Err(Diagnostic::new(
                        x.pos,
                        "for.bound-reference",
                        "copy a var to a fix before using it in a range",
                    ));
                }
                Ok(Value {
                    ty: v.ty.clone(),
                    c: v.c.clone(),
                })
            }
            Unary(op, base) if op == ".*" => self.deref(x.pos, base, Access::Borrow),
            Field(base, n) => {
                let location = self.read_location(base)?;
                self.field(location, n)
            }
            Index(..) => self.access(x, Access::Borrow, None),
            _ => self.expr(x, None),
        }
    }
    pub(super) fn deref(&mut self, p: usize, x: &Expr, access: Access) -> Result<Value> {
        let place = access == Access::Write;
        let base = self.expr(x, None)?;
        let Ty::Ptr(w, t) = &base.ty else {
            return Err(Diagnostic::new(
                p,
                "arena.ptr-operations",
                "expected a single reference",
            ));
        };
        if place && !*w {
            return Err(Diagnostic::new(
                p,
                "value.readonly",
                "cannot write through ref",
            ));
        }
        if !place && **t == Ty::Cli {
            return Err(Diagnostic::new(p, "cli.capability", "Cli cannot be copied"));
        }
        let v = Value {
            ty: t.as_ref().clone(),
            c: format!("(*{})", base.c),
        };
        self.target(&v.c, &base.c);
        if place {
            return Ok(v);
        }
        let r = if access == Access::Borrow {
            v
        } else {
            self.temp(v.ty, v.c)
        };
        let r = self.read_path(&base, r, !*w);
        if self.types.carries(&r.ty) {
            self.arena.indirect.insert(r.c.clone());
        }
        Ok(r)
    }
    pub(super) fn array(
        &mut self,
        p: usize,
        new: bool,
        values: &[Expr],
        size: Option<&Expr>,
        expected: Option<&Ty>,
    ) -> Result<Value> {
        let needed = match expected {
            Some(Ty::Slice(_, t)) => Some(t.as_ref()),
            _ => None,
        };
        let mut items = vec![];
        let mut elem = needed.cloned();
        for x in values {
            if !new && !x.constant() {
                return Err(Diagnostic::new(
                    x.pos,
                    "array.constant",
                    "use new for runtime elements",
                ));
            }
            let v = self.expr(x, needed)?;
            if v.ty.forbidden() {
                return Err(Diagnostic::new(
                    p,
                    "cli.capability",
                    "invalid array element",
                ));
            }
            if elem.as_ref().is_some_and(|t| *t != v.ty) {
                return Err(Diagnostic::new(
                    x.pos,
                    "array.initializer-type",
                    "expected identical element types",
                ));
            }
            elem = Some(v.ty.clone());
            items.push(v)
        }
        let t = elem.ok_or_else(|| {
            Diagnostic::new(
                p,
                "array.initializer-type",
                "empty array needs an element type",
            )
        })?;
        let n = if let Some(x) = size {
            if !new && !x.constant() {
                return Err(Diagnostic::new(
                    x.pos,
                    "array.constant",
                    "expected a constant length",
                ));
            }
            self.expr(x, Some(&Ty::Idx))?.c
        } else {
            values.len().to_string()
        };
        let alloc = if new { "batt_alloc" } else { "batt_static" };
        let ty = t.c();
        let v = self.temp(
            Ty::Slice(new, Box::new(t)),
            format!("{{{alloc}(ctx,{n},sizeof({ty})),{n}}}"),
        );
        self.facts.same(&len(&v), &n, 0);
        if new {
            self.allocated(&v.c, p)
        }
        let storage = self.origins(&v.c);
        for (i, item) in items.iter().enumerate() {
            self.outlives(p, &self.origins(&item.c), &storage)?;
            self.inherit(&v.c, &item.c);
            let lhs = format!("(({ty}*){}.data)", v.c);
            if size.is_some() {
                let j = self.fresh();
                self.line(format!(
                    "for(size_t {j}=0;{j}<{}.len;++{j}) {lhs}[{j}]={};",
                    v.c, item.c
                ))
            } else {
                self.line(format!("{lhs}[{i}]={};", item.c))
            }
        }
        Ok(v)
    }
    pub(super) fn access(
        &mut self,
        e: &Expr,
        access: Access,
        expected: Option<&Ty>,
    ) -> Result<Value> {
        let place = access == Access::Write;
        let p = e.pos;
        let (x, a, b, index) = match &e.kind {
            Expression::Index(x, i) => (x, Some(i.as_ref()), None, true),
            Expression::Slice(x, a, b) => (x, a.as_deref(), b.as_deref(), false),
            _ => unreachable!(),
        };
        // 新たに作る配列に限り、後置の添字・切り出しから要素の要求型を伝える。
        // 既存の配列の要素型や権限は変えない。
        let array_type = expected.and_then(|t| {
            let mut source = x.as_ref();
            while let Expression::Slice(base, ..) = &source.kind {
                source = base;
            }
            let Expression::Array(w, ..) = &source.kind else {
                return None;
            };
            let elem = if index { t } else { t.inner()? };
            Some(Ty::Slice(*w, Box::new(elem.clone())))
        });
        let base = self.expr(x, array_type.as_ref())?;
        let size = len(&base);
        let (write, t) = match &base.ty {
            Ty::Slice(w, t) => (*w, t.as_ref().clone()),
            Ty::Text if !index => (false, Ty::U8),
            _ => {
                return Err(Diagnostic::new(
                    p,
                    "array.index",
                    "expected an array, use s.bytes() to index text",
                ));
            }
        };
        if place && !write {
            return Err(Diagnostic::new(
                p,
                "value.readonly",
                "expected a mutable array",
            ));
        }
        let start = if let Some(x) = a {
            self.expr(x, Some(&Ty::Idx))?.c
        } else {
            "0".into()
        };
        let data = format!("(({}*)({}).data)", t.c(), base.c);
        if index {
            let safe = self.facts.le(&start, &size, -1);
            self.check(
                p,
                if place {
                    "array.write"
                } else {
                    "array.access-handler"
                },
                format!("{start} >= {size}"),
                safe,
            )?;
            self.facts.add(&start, &size, -1);
            let v = Value {
                ty: t,
                c: format!("{data}[{start}]"),
            };
            self.target(&v.c, &base.c);
            if place {
                return Ok(v);
            }
            let value = if access == Access::Borrow {
                v
            } else {
                self.temp(v.ty, v.c)
            };
            let value = self.read_path(&base, value, !write);
            if self.types.carries(&value.ty) {
                self.arena.indirect.insert(value.c.clone());
            }
            return Ok(value);
        }
        let end = if let Some(x) = b {
            self.expr(x, Some(&Ty::Idx))?.c
        } else {
            size.clone()
        };
        let text = base.ty == Ty::Text;
        let mut bad = format!("{start} > {end} || {end} > {size}");
        let mut safe = self.facts.le(&start, &end, 0) && self.facts.le(&end, &size, 0);
        if text && (a.is_some() || b.is_some()) {
            safe = false;
            write!(
                bad,
                " || !batt_boundary({},{start}) || !batt_boundary({},{end})",
                base.c, base.c
            )
            .unwrap()
        }
        self.check(
            p,
            if text {
                "text.slice-handler"
            } else {
                "array.access-handler"
            },
            bad,
            safe,
        )?;
        self.facts.add(&start, &end, 0);
        self.facts.add(&end, &size, 0);
        let v = self.temp(
            base.ty.clone(),
            format!("{{({start}) ? {data}+{start} : {data}, {end}-{start}}}"),
        );
        if let Some(n) = self.facts.bound(&start, "")
            && self.facts.le("", &start, -n)
        {
            self.facts.same(&len(&v), &end, -n)
        }
        self.alias(&v.c, &base.c);
        Ok(v)
    }
    pub(super) fn each(
        &mut self,
        p: usize,
        index: Option<&Name>,
        name: &Name,
        e: &Expr,
        rev: bool,
        body: &Block,
    ) -> Result<()> {
        self.bounds = true;
        let sequence = if let Expression::Var(id) = &e.kind
            && self.types.items.contains_key(id)
        {
            let t = Ty::Data(id.clone());
            let d = self.types.get(&t, self.module, p)?;
            if !d.plain() || index.is_some() {
                return Err(Diagnostic::new(
                    p,
                    "for.type-name",
                    "expected a payload-free enum",
                ));
            }
            Value {
                ty: t,
                c: d.fields.len().to_string(),
            }
        } else {
            self.expr(e, None)?
        };
        self.bounds = false;
        let i = self.fresh();
        let (n, item, w) = match &sequence.ty {
            Ty::Slice(w, t) => (
                len(&sequence),
                Value {
                    ty: t.as_ref().clone(),
                    c: format!("(({}*)({}).data)[{i}]", t.c(), sequence.c),
                },
                *w,
            ),
            Ty::Data(id)
                if self.types.get(&sequence.ty, self.module, p)?.plain()
                    && sequence.c.parse::<usize>().is_ok() =>
            {
                (
                    sequence.c.clone(),
                    Value {
                        ty: Ty::Data(id.clone()),
                        c: format!("{{.tag={i}}}"),
                    },
                    true,
                )
            }
            _ => {
                return Err(Diagnostic::new(
                    e.pos,
                    "array.iteration",
                    "expected an array reference or enum name",
                ));
            }
        };
        if rev {
            self.line(format!("for(size_t {i}={n};{i}!=0;){{ --{i};"))
        } else {
            self.line(format!("for(size_t {i}=0;{i}<{n};++{i}){{"))
        }
        let outer = self.locals.clone();
        self.loop_head(body);
        let exit = self.facts.clone();
        if let Some(nm) = index {
            self.bind(nm, Ty::Idx, false, i.clone())?;
            self.facts.add(&i, &n, -1)
        }
        let v = self.temp(item.ty, item.c);
        let v = self.read_path(&sequence, v, !w);
        self.line(format!("(void){};", v.c));
        self.bind(name, v.ty, false, v.c)?;
        self.start_loop(&[]);
        self.block(body)?;
        self.end_loop(exit);
        self.locals = outer;
        self.line("}");
        Ok(())
    }
}
