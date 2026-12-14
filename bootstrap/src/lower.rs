//! 関数ごとの型・制御・評価順を検査し、宣言順に依存しない C の本体を作る。
use crate::Diagnostic;
use crate::types::Types;
mod arena;
mod branches;
mod constants;
mod facts;
mod math;
mod memory;
mod methods;
mod values;
pub use arena::Summary;
use facts::{Facts, MAX, Predicate, len};
pub struct Context<'a> {
    pub types: &'a Types,
    pub summaries: &'a BTreeMap<String, Summary>,
    pub file: &'a str,
    pub source: &'a str,
}
pub struct Output {
    pub body: String,
    pub summary: Summary,
    pub warnings: Vec<Diagnostic>,
}
struct Attempt {
    value: Value,
    failure: Option<(String, Value)>,
}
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

#[derive(Clone, Copy, PartialEq, Eq)]
enum Access {
    Read,
    Borrow,
    Write,
}

#[derive(Clone)]
struct Value {
    ty: Ty,
    c: String,
}

fn symbol(f: &Func) -> String {
    if f.name.id == "main" {
        "batt_entry".into()
    } else {
        format!("b_{}", mangle(&f.name.id))
    }
}

pub fn prototype(f: &Func) -> String {
    let mut s = format!("{} {}(BattCtx *ctx", f.ret.c(), symbol(f));
    for (i, (_, ty)) in f.params.iter().enumerate() {
        if i == 0 && f.method == Some(false) {
            write!(s, ", const {} *p0", ty.c()).unwrap();
        } else {
            write!(s, ", {} p{i}", ty.c()).unwrap();
        }
    }
    if let Some(err) = &f.err {
        write!(s, ", bool *failed, {} *error", err.c()).unwrap();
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
                Statement::Each(index, name, _, _, body) => {
                    self.names.push(Default::default());
                    if let Some(i) = index {
                        self.bind(i)?
                    }
                    self.bind(name)?;
                    self.block(body)?;
                    self.names.pop();
                }
                Statement::Match(_, arms) => {
                    for arm in arms {
                        self.block(&arm.body)?;
                    }
                }
                Statement::If(_, yes, no) => {
                    self.block(yes)?;
                    self.block(no)?;
                }
                Statement::Scope(body)
                | Statement::Region(_, body)
                | Statement::While(_, _, body) => self.block(body)?,
                _ => {}
            }
        }
        self.names.pop();
        Ok(())
    }
}

pub fn compile(
    f: &Func,
    symbols: &BTreeMap<String, &Func>,
    context: &Context<'_>,
) -> Result<Output> {
    let types = context.types;
    let contract = &symbols.get(&f.name.id).copied().unwrap_or(f).contract;
    check_names(f, symbols)?;
    let mut lower = Lower {
        types,
        contract,
        clauses: contract.clauses.clone(),
        summaries: context.summaries,
        source: context.source,
        file: context.file,
        facts: Default::default(),
        tests: Default::default(),
        wide: Default::default(),
        guard: None,
        pure: false,
        arena: Default::default(),
        loops_at: vec![],
        warnings: vec![],
        const_stack: vec![],
        invariant: vec![],
        breaks: vec![],
        err: f.err.as_ref(),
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
    lower.line("batt_check_stack(ctx);");
    if f.err.is_some() {
        lower.line("*failed = false; (void)error;");
    }
    for (i, (name, ty)) in f.params.iter().enumerate() {
        let update = i == 0 && f.method == Some(true);
        let c = if i == 0 && f.method.is_some() {
            "(*p0)".into()
        } else {
            format!("p{i}")
        };
        let t = if update {
            ty.inner().unwrap().clone()
        } else {
            ty.clone()
        };
        if types.carries(&t) {
            lower.mark(&c, &name.id)
        }
        if !ty.write() && types.writable(&t) {
            lower.arena.readonly.insert(c.clone());
        }
        lower.bind(name, t, update, c.clone())?;
        if update {
            lower
                .arena
                .targets
                .insert(c, arena::Origins::from(["self".into()]));
        }
    }
    lower.obligations(&contract.expects, false, f.name.pos)?;
    let exits = lower.block(&f.body)?;
    if !exits && f.ret == Ty::Void {
        lower.ensures(None, f.end)?
    }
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
    Ok(Output {
        body: format!("\n{} {{\n{}}}\n", prototype(f), lower.body),
        summary: lower.arena.summary,
        warnings: lower.warnings,
    })
}

struct Lower<'a> {
    clauses: BTreeMap<usize, String>,
    contract: &'a Contract,
    summaries: &'a BTreeMap<String, Summary>,
    file: &'a str,
    source: &'a str,
    facts: Facts,
    tests: BTreeMap<String, Predicate>,
    wide: BTreeMap<String, u128>,
    guard: Option<math::Guard>,
    pure: bool,
    arena: arena::Arena,
    loops_at: Vec<usize>,
    breaks: Vec<Vec<Facts>>,
    invariant: Vec<Vec<Expr>>,
    warnings: Vec<Diagnostic>,
    const_stack: Vec<String>,
    types: &'a Types,
    err: Option<&'a Ty>,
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
    fn warn(&mut self, p: usize, id: &'static str, message: &str) {
        if !self.pure && self.const_stack.is_empty() {
            self.warnings
                .push(Diagnostic::new(p, id, format!("warning: {message}")))
        }
    }
    fn start_loop(&mut self, inv: &[Expr]) {
        self.loops.push(false);
        self.loops_at.push(self.arena.scopes.len());
        self.arena.loop_depth.push(self.arena.depth);
        self.invariant.push(inv.to_vec());
        self.breaks.push(vec![]);
    }
    fn end_loop(&mut self, mut exit: Facts) -> bool {
        self.loops_at.pop();
        self.arena.loop_depth.pop();
        self.invariant.pop();
        for f in self.breaks.pop().unwrap() {
            exit = exit.merge(&f)
        }
        self.facts = exit;
        self.loops.pop().unwrap()
    }
    fn loop_head(&mut self, body: &Block) {
        for (id, v) in self.locals.clone() {
            if v.mutable && memory::writes(body, &id) {
                self.forget(&Value { ty: v.ty, c: v.c })
            }
        }
    }
    fn fresh(&mut self) -> String {
        self.serial += 1;
        format!("v{}", self.serial)
    }

    fn line(&mut self, s: impl AsRef<str>) {
        writeln!(self.body, "    {}", s.as_ref()).unwrap();
    }

    // 可変値の読み出しと呼び出しは、ここまでに左から順に取得済み。
    // 範囲の境界は一度だけ評価し、長い式を分けて、C の括弧の入れ子と証明に使う式の長さを抑える。
    fn integer_expr(&mut self, ty: Ty, rhs: String) -> Value {
        if self.bounds || rhs.len() > 512 {
            return self.temp(ty, rhs);
        }
        let value = Value { ty, c: rhs };
        self.numeric(&value);
        value
    }

    fn temp(&mut self, ty: Ty, rhs: String) -> Value {
        let c = self.fresh();
        self.line(format!("{} {c} = {rhs};", ty.c()));
        let v = Value { ty, c };
        self.numeric(&v);
        v
    }

    fn bind(&mut self, name: &Name, ty: Ty, mutable: bool, c: String) -> Result<()> {
        if name.id == "_" {
            return Ok(());
        }
        if ty == Ty::Void {
            return Err(Diagnostic::new(name.pos, "type.void", "cannot store void"));
        }
        self.numeric(&Value {
            ty: ty.clone(),
            c: c.clone(),
        });
        self.arena
            .targets
            .entry(c.clone())
            .or_insert_with(|| arena::Origins::from([format!("@{}", self.arena.depth)]));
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
                if let Some(t) = expected {
                    self.types.check(t, self.module, name.pos)?;
                }
                let v = self.value(init, expected.as_ref())?;
                if v.ty.forbidden() {
                    return Err(Diagnostic::new(
                        pos,
                        if v.ty != Ty::Void {
                            "cli.capability"
                        } else {
                            "type.void"
                        },
                        "this value cannot be stored",
                    ));
                }
                let value = self.captured(&v);
                self.bind(name, value.ty, *mutable, value.c)?;
            }
            Statement::Region(commit, body) => return self.region(pos, *commit, body),
            Statement::Each(index, name, e, rev, body) => {
                self.each(pos, index.as_ref(), name, e, *rev, body)?;
            }
            Statement::Scope(block) => {
                self.line("{");
                let exits = self.block(block)?;
                self.line("}");
                return Ok(exits);
            }
            Statement::Assign(dest, op, op_pos, rhs) => {
                let target = self.place(dest)?;
                self.arena.forbidden_write = Some(target.c.clone());
                self.arena.retained = self
                    .locals
                    .values()
                    .any(|v| v.depth < self.depth && target.c.contains(&v.c));
                let value = if op.is_empty() {
                    self.value(rhs, Some(&target.ty))?
                } else {
                    let old = self.captured(&target);
                    let key = format!("$old{}", self.serial);
                    self.locals.insert(
                        key.clone(),
                        Local {
                            ty: target.ty.clone(),
                            c: old.c,
                            mutable: false,
                            pos,
                            depth: self.depth,
                        },
                    );
                    let combine = |b: Expr| Expr {
                        pos: *op_pos,
                        kind: Expression::Binary(
                            op.clone(),
                            Box::new(Expr {
                                pos: dest.pos,
                                kind: Expression::Var(key.clone()),
                            }),
                            Box::new(b),
                        ),
                    };
                    let computation = if let Expression::Or(x, h) = &rhs.kind
                        && !matches!(
                            x.kind,
                            Expression::Call(..)
                                | Expression::Method(..)
                                | Expression::Cast(..)
                                | Expression::Index(..)
                                | Expression::Slice(..)
                        ) {
                        Expr {
                            pos: rhs.pos,
                            kind: Expression::Or(Box::new(combine(*x.clone())), h.clone()),
                        }
                    } else {
                        combine(rhs.clone())
                    };
                    let value = self.value(&computation, Some(&target.ty))?;
                    self.locals.remove(&key);
                    value
                };
                self.arena.forbidden_write = None;
                self.arena.retained = false;
                self.store_at(pos, &target, &value)?;
                self.line(format!("{} = {};", target.c, value.c));
                if target.c != value.c {
                    self.forget(&target);
                    self.copy(&target, &value)
                }
            }
            Statement::Fail(error) => {
                let expr = error
                    .as_ref()
                    .ok_or_else(|| Diagnostic::new(pos, "err.fail", "expected an error value"))?;
                let ty = self
                    .err
                    .ok_or_else(|| Diagnostic::new(pos, "err.fail", "this function cannot fail"))?;
                let err = self.expr(expr, Some(ty))?;
                self.returning(pos, &err)?;
                self.fail(&err);
                return Ok(true);
            }
            Statement::Panic(reason) => {
                let msg = self.expr(reason, Some(&Ty::Text))?;
                let prefix = &self.source[..pos.min(self.source.len())];
                let line = 1 + prefix.matches('\n').count();
                let col = 1 + prefix.rsplit('\n').next().unwrap().chars().count();
                let location = format!("{}:{line}:{col}", self.file)
                    .bytes()
                    .map(|b| format!("\\{b:03o}"))
                    .collect::<String>();
                self.line(format!("batt_panic(\"{location}\",{});", msg.c));
                self.returned = true;
                return Ok(true);
            }
            Statement::Match(scrutinee, arms) => {
                return Ok(self.match_arms(pos, scrutinee, arms, None)?.1);
            }
            Statement::Return(expr) => {
                self.returned = true;
                match expr {
                    Some(expr) if *self.ret != Ty::Void => {
                        let v = self.value(expr, Some(self.ret))?;
                        self.returning(pos, &v)?;
                        self.ensures(Some(&v), pos)?;
                        let value = if self.arena.scopes.is_empty() {
                            v
                        } else {
                            let saved = self.captured(&v);
                            self.cleanup(0);
                            saved
                        };
                        self.line(format!("return {};", value.c));
                    }
                    None if *self.ret == Ty::Void => {
                        self.ensures(None, pos)?;
                        self.cleanup(0);
                        self.line("return;")
                    }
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
                let other = self.split(&test.c, false);
                self.facts = self.split(&test.c, true);
                let a = self.block(yes)?;
                let mut first = self.facts.clone();
                first.dead |= a;
                self.facts = other;
                self.line("} else {");
                let b = self.block(no)?;
                self.facts.dead |= b;
                self.facts = first.merge(&self.facts);
                self.line("}");
                return Ok(a && b);
            }
            Statement::While(cond, inv, body) => {
                self.obligations(inv, true, pos)?;
                self.loop_head(body);
                self.obligations(inv, false, pos)?;
                self.line("for (;;) {");
                let test = self.expr(cond, Some(&Ty::Bool))?;
                self.line(format!("if (!{}) break;", test.c));
                let exit = self.split(&test.c, false);
                self.facts = self.split(&test.c, true);
                self.start_loop(inv);
                if !self.block(body)? {
                    self.obligations(inv, true, pos)?
                }
                let breaks = self.end_loop(exit);
                self.line("}");
                return Ok(!breaks && matches!(cond.kind, Expression::Bool(true)));
            }
            Statement::For(name, lo, hi, inclusive, rev, body) => {
                let ty = self
                    .hint(lo)
                    .or_else(|| self.hint(hi))
                    .unwrap_or(Ty::DEFAULT_INT);
                if ty.limits().is_none() || self.hint(hi).is_some_and(|other| other != ty) {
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
                let cmp = if *inclusive { "<=" } else { "<" };
                self.line(format!(
                    "if ((__int128){} {cmp} (__int128){}) {{",
                    start.c, end.c
                ));
                if !*rev && !*inclusive {
                    self.line(format!(
                        "for ({} {i} = {}; {i} != {}; ++{i}) {{",
                        ty.c(),
                        start.c,
                        end.c
                    ));
                } else {
                    // 閉区間と逆順では端点の外へ進めない。continue でも更新前に検査する。
                    let first = self.fresh();
                    let (initial, limit, step) = if *rev {
                        (&end.c, &start.c, "--")
                    } else {
                        (&start.c, &end.c, "++")
                    };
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
                }
                self.loop_head(body);
                let exit = self.facts.clone();
                self.bind(name, ty, false, i.clone())?;
                self.facts.add(&start.c, &i, 0);
                self.facts.add(&i, &end.c, if *inclusive { 0 } else { -1 });
                self.start_loop(&[]);
                self.block(body)?;
                self.end_loop(exit);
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
                if jump == "continue;" {
                    self.obligations(&self.invariant.last().unwrap().clone(), true, pos)?
                } else {
                    self.breaks.last_mut().unwrap().push(self.facts.clone())
                }
                self.cleanup(*self.loops_at.last().unwrap());
                self.line(jump);
                return Ok(true);
            }
            Statement::Eval(e) => {
                let value = self.value(e, None)?;
                if value.ty != Ty::Void
                    && matches!(&e.kind,Expression::Or(_,s) if !matches!(s.kind,Statement::Eval(_)))
                {
                    return Err(Diagnostic::new(
                        pos,
                        "expr.or-return-position",
                        "expected a void expression statement",
                    ));
                }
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
            Template(_) => Some(Ty::Text),
            Buffer(..) => Some(Ty::Buffer),
            Cast(_, t) => Some(t.clone()),
            Index(a, _) => match &a.kind {
                Array(_, elements, _) => elements.iter().find_map(|v| self.hint(v)),
                _ => self.hint(a)?.inner().cloned(),
            },
            Slice(a, ..) => self.hint(a),
            Array(w, v, _) => Some(Ty::Slice(
                *w,
                Box::new(
                    v.first()
                        .and_then(|e| self.hint(e))
                        .unwrap_or(Ty::DEFAULT_INT),
                ),
            )),
            Method(a, n, _, _) => match n.id.as_str() {
                "text" => Some(Ty::Text),
                "bytes" => Some(Ty::Slice(false, Box::new(Ty::U8))),
                "hash" => Some(Ty::Int(false, 64)),
                _ => self
                    .symbols
                    .get(&format!("{}.{}", self.hint(a)?.key(), n.id))
                    .map(|f| self.external(&f.ret)),
            },
            Unary(op, _) if op == "len" => Some(Ty::Idx),
            Unary(op, a) if op == ".*" => self.hint(a)?.inner().cloned(),
            Unary(op, a) if op == "new" => self.hint(a).map(|t| Ty::Ptr(true, Box::new(t))),
            Number(_) => None,
            Text(_) => Some(Ty::Text),
            Init(t, _) | Variant(t, _, _) => Some(t.clone()),
            Field(a, n) => self.hint(a).and_then(|ty| {
                self.types
                    .get(&ty, self.module, n.pos)
                    .ok()?
                    .member(n)
                    .ok()
                    .map(|f| self.external(&f.1))
            }),
            Choice(_, a, b) => self.hint(a).or_else(|| self.hint(b)),
            Match(..) => None,
            Or(a, _) => self.hint(a),
            Bool(_) => Some(Ty::Bool),
            Var(id) => self
                .locals
                .get(id)
                .map(|v| v.ty.clone())
                .or_else(|| self.types.constants.get(id)?.0.clone()),
            Call(name, _) => self.symbols.get(&name.id).map(|f| self.external(&f.ret)),
            Binary(op, _, _) if is_comparison(op) || op == "&&" || op == "||" => Some(Ty::Bool),
            Binary(op, a, _) if matches!(op.as_str(), "<<" | ">>" | ">>>") => self.hint(a),
            Binary(_, a, b) => self.hint(a).or_else(|| self.hint(b)),
            Unary(_, e) => self.hint(e),
        }
    }

    fn expr(&mut self, expr: &Expr, expected: Option<&Ty>) -> Result<Value> {
        let guard = self.guard.take();
        let v = self.evaluate(expr, expected, false)?;
        self.stored(&v, expr.pos)?;
        self.guard = guard;
        Ok(v)
    }

    fn value(&mut self, expr: &Expr, expected: Option<&Ty>) -> Result<Value> {
        let v = self.evaluate(expr, expected, true)?;
        self.stored(&v, expr.pos)?;
        Ok(v)
    }

    fn evaluate(&mut self, expr: &Expr, expected: Option<&Ty>, whole: bool) -> Result<Value> {
        use Expression::*;
        let p = expr.pos;
        if self.pure && matches!(&expr.kind,Unary(op,_) if matches!(op.as_str(),"new"|".*"|"#")) {
            return Err(Diagnostic::new(
                p,
                "contract.expr",
                "cannot read a reference or allocate in a contract",
            ));
        }
        if self.pure
            && matches!(
                &expr.kind,
                Call(..)
                    | Method(..)
                    | Field(..)
                    | Init(..)
                    | Variant(..)
                    | Index(..)
                    | Slice(..)
                    | Array(..)
                    | Or(..)
                    | Buffer(..)
                    | Template(..)
            )
        {
            return Err(Diagnostic::new(
                p,
                "contract.expr",
                "illegal operation in contract",
            ));
        }
        if !self.const_stack.is_empty()
            && matches!(
                expr.kind,
                Call(..) | Method(..) | Buffer(..) | Array(true, ..)
            )
        {
            return Err(Diagnostic::new(
                p,
                "const.expression",
                "not a constant expression",
            ));
        }
        let static_value = self.const_stack.is_empty()
            && matches!(expr.kind, Template(..) | Array(false, ..))
            && expr.constant();
        let checkpoint = self.body.len();
        let mut v = match &expr.kind {
            Template(parts) => self.template(parts, p, None)?,
            Buffer(cap, x) => self.buffer(p, cap.as_deref(), x)?,
            Method(base, n, w, args) => self.method(base, n, *w, args, false)?.value,
            Cast(x, t) => self.cast(p, x, t)?,
            Index(..) | Slice(..) => self.access(expr, Access::Read, expected)?,
            Array(w, values, n) => self.array(p, *w, values, n.as_deref(), expected)?,
            Unary(op, x) if op == "new" => self.new_value(p, x, expected)?,
            Unary(op, x) if op == ".*" => self.deref(p, x, Access::Read)?,
            Unary(op, x) if op == "len" => {
                let v = self.expr(x, None)?;
                if !matches!(v.ty, Ty::Slice(..) | Ty::Text) {
                    return Err(Diagnostic::new(
                        p,
                        "len.targets",
                        "expected a slice or text",
                    ));
                }
                let result = self.temp(Ty::Idx, len(&v));
                self.facts.same(&result.c, &len(&v), 0);
                result
            }
            Var(id) if self.types.constants.contains_key(id) => self.constant(id, p)?,
            Number(n) => literal(n, p, expected, false)?,
            Bool(value) => Value {
                ty: Ty::Bool,
                c: value.to_string(),
            },
            Var(id) => {
                if id == "return" && !self.locals.contains_key(id) {
                    return Err(Diagnostic::new(
                        p,
                        "contract.return",
                        "return is only available in a non-void postcondition",
                    ));
                }
                if !self.const_stack.is_empty() {
                    return Err(Diagnostic::new(
                        p,
                        "const.expression",
                        "only top-level constants are allowed",
                    ));
                }
                let v = self.local(id, p)?;
                if self.bounds && v.mutable {
                    return Err(Diagnostic::new(
                        p,
                        "for.bound-reference",
                        "copy a var to a fix before using it in a range",
                    ));
                }
                let value = Value {
                    ty: v.ty.clone(),
                    c: v.c.clone(),
                };
                if v.mutable {
                    self.captured(&value)
                } else {
                    value
                }
            }
            Call(name, args) => self.invoke(name, args, p, false)?.value,
            Init(ty, fields) => self.construct(p, ty, fields)?,
            Variant(ty, n, arg) => self.variant(p, ty, n, arg.as_deref())?,
            Field(base, n) => {
                let v = self.read_location(base)?;
                let field = self.field(v, n)?;
                let read = self.temp(field.ty.clone(), field.c.clone());
                self.inherit(&read.c, &field.c);
                read
            }
            Text(s) => self.text(s, p)?,
            Choice(cond, a, b) => self.choice(p, cond, a, b, expected)?,
            Match(target, arms) => self.match_arms(p, target, arms, Some(expected))?.0,
            Or(src, handler) => self.handle(p, src, handler, expected, whole)?,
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
                let x = if op == "not" {
                    self.temp(v.ty.clone(), rhs)
                } else {
                    self.integer_expr(v.ty.clone(), rhs)
                };
                if op == "not" {
                    self.tests.insert(x.c.clone(), Predicate::Not(v.c));
                } else if op == "-" {
                    let (l, h) = self.facts.limits(&v);
                    if let Some((a, b)) = x.ty.limits()
                        && -h >= a
                        && -l <= b
                    {
                        self.facts.range(&x.c, -h, -l)
                    }
                }
                x
            }
            Binary(op, left, right) => self.binary(p, op, left, right, expected)?,
        };
        if static_value && let Some(d) = self.fold(expr, Some(&v.ty)) {
            self.body.truncate(checkpoint);
            v = self.materialize(d, p)?;
        }
        if let Some(target) = expected {
            let from = self.external(&v.ty);
            let to = self.external(target);
            if from == to || from.readonly() == to {
                if self.types.writable(target)
                    && self.arena.readonly.contains(&v.c)
                    && !matches!(target, Ty::Slice(false, _) | Ty::Ptr(false, _))
                {
                    return Err(Diagnostic::new(
                        p,
                        "value.readonly",
                        "cannot restore write access through a read-only path",
                    ));
                }
                return Ok(Value {
                    ty: target.clone(),
                    c: v.c,
                });
            }
        }
        if let Some(target) = expected
            && *target != v.ty
        {
            if let (Ty::Int(sa, a), Ty::Int(sb, b)) = (&v.ty, target)
                && b > a
                && (*sb || !sa)
            {
                let x = self.temp(target.clone(), v.c.clone());
                self.copy(&x, &v);
                return Ok(x);
            }
            return Err(Diagnostic::new(
                p,
                "type.expected",
                format!("expected {target}"),
            ));
        }
        Ok(v)
    }

    // 比較に直接書いた数は相手の幅へ切り詰めない。i64 に収まらない
    // 正のリテラルは、相手が通常整数なら u64 の全範囲を使える。
    fn comparison_operand(&mut self, expr: &Expr, other: &Expr) -> Result<Value> {
        if let Expression::Number(n) = &expr.kind
            && matches!(self.hint(other), Some(Ty::Int(..)))
        {
            return literal(n, expr.pos, Some(&Ty::Int(false, 64)), false);
        }
        if self.hint(other) == Some(Ty::Idx) && self.hint(expr).is_none() {
            return self.evaluate(expr, Some(&Ty::Idx), false);
        }
        self.evaluate(expr, None, false)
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
            let v = self.temp(a.ty.clone(), a.c.clone());
            let and = op == "&&";
            let skip = self.split(&a.c, !and);
            self.facts = self.split(&a.c, and);
            let neg = if op == "&&" { "" } else { "!" };
            self.line(format!("if ({neg}{}) {{", v.c));
            let b = self.expr(right, Some(&Ty::Bool))?;
            self.line(format!("{} = {}; }}", v.c, b.c));
            let pass = self.split(&b.c, and);
            let fail = skip.merge(&self.split(&b.c, !and));
            self.facts = pass.clone().merge(&fail);
            let paths = if and { [fail, pass] } else { [pass, fail] };
            self.tests
                .insert(v.c.clone(), Predicate::Paths(Box::new(paths)));
            return Ok(v);
        }
        if is_comparison(op) {
            let a = self.comparison_operand(left, right)?;
            let b = self.comparison_operand(right, left)?;
            let test = match (&a.ty, &b.ty) {
                (Ty::Buffer, _) | (_, Ty::Buffer) => {
                    return Err(Diagnostic::new(
                        p,
                        "expr.equality",
                        "use buf.text() to compare contents",
                    ));
                }
                (Ty::Idx, Ty::Idx) => {
                    format!("(unsigned __int128){} {op} (unsigned __int128){}", a.c, b.c)
                }
                (Ty::Int(..), Ty::Int(..)) => {
                    format!("(__int128){} {op} (__int128){}", a.c, b.c)
                }
                (Ty::Text, Ty::Text) => format!("batt_compare({}, {}) {op} 0", a.c, b.c),
                (Ty::Data(_), Ty::Data(_))
                    if a.ty == b.ty
                        && matches!(op, "==" | "!=")
                        && self.types.get(&a.ty, self.module, p)?.plain() =>
                {
                    format!("{}.tag {op} {}.tag", a.c, b.c)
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
            let v = self.temp(Ty::Bool, test);
            if a.ty.limits().is_some() {
                self.tests
                    .insert(v.c.clone(), Predicate::Cmp(a.c, op.to_owned(), b.c));
                if !(left.constant() && right.constant())
                    && !self.facts.dead
                    && (self.split(&v.c, true).dead || self.split(&v.c, false).dead)
                {
                    self.warn(
                        p,
                        "diagnostic.constant-comparison",
                        "comparison has a constant result",
                    )
                }
            }
            return Ok(v);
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
        let shift = matches!(op, "<<" | ">>" | ">>>");
        let ty = lhs
            .as_ref()
            .or(if shift { None } else { rhs.as_ref() })
            .or(expected);
        let a = self.evaluate(left, ty, false)?;
        let b = self.evaluate(right, if shift { None } else { Some(&a.ty) }, false)?;
        self.calculate(p, op, &a, &b)
    }
}

fn literal(text: &str, pos: usize, expected: Option<&Ty>, neg: bool) -> Result<Value> {
    let ty = expected.cloned().unwrap_or(Ty::DEFAULT_INT);
    let Ty::Int(signed, bits) = (if ty == Ty::Idx {
        Ty::Int(false, 64)
    } else {
        ty.clone()
    }) else {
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

impl Expr {
    fn constant(&self) -> bool {
        use Expression::*;
        match &self.kind {
            Number(_) | Bool(_) | Text(_) => true,
            Var(id) => id
                .rsplit("::")
                .next()
                .is_some_and(|s| s.starts_with(|c: char| c.is_ascii_uppercase())),
            Unary(o, x) => o != "new" && x.constant(),
            Cast(x, _) | Field(x, _) => x.constant(),
            Binary(_, a, b) | Index(a, b) => a.constant() && b.constant(),
            Template(v) => v.iter().all(Self::constant),
            Array(false, v, n) => {
                v.iter().all(Self::constant) && n.as_ref().is_none_or(|x| x.constant())
            }
            Init(_, fs) => fs.iter().all(|(_, x)| x.constant()),
            Variant(_, _, x) => x.as_ref().is_none_or(|x| x.constant()),
            Or(a, h) => a.constant() && matches!(&h.kind,Statement::Eval(b) if b.constant()),
            Slice(a, b, c) => {
                a.constant()
                    && [b, c]
                        .iter()
                        .all(|x| x.as_ref().is_none_or(|v| v.constant()))
            }
            _ => false,
        }
    }
}

pub fn check_constant(
    n: &Name,
    symbols: &BTreeMap<String, &Func>,
    ctx: &Context<'_>,
) -> Result<()> {
    let expr = Expr {
        pos: n.pos,
        kind: Expression::Var(n.id.clone()),
    };
    let f = Func {
        name: n.clone(),
        implementation: None,
        method: None,
        contract: Default::default(),
        params: vec![],
        ret: Ty::Void,
        err: None,
        body: vec![Stmt {
            pos: n.pos,
            kind: Statement::Eval(expr),
        }],
        end: n.pos,
    };
    compile(&f, symbols, ctx).map(|_| ())
}
