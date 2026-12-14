use crate::Diagnostic;
use crate::ast::*;
use std::collections::BTreeMap;
use std::fmt::Write;

#[derive(Clone)]
struct Local {
    ty: Ty,
    mutable: bool,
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
        format!("b_{}", f.name.id)
    }
}

fn prototype(f: &Func) -> String {
    let mut s = format!("{} {}(BattCtx *ctx", f.ret.c(), symbol(f));
    for (i, (_, ty)) in f.params.iter().enumerate() {
        write!(s, ", {} p{i}", ty.c()).unwrap();
    }
    s.push(')');
    s
}

pub fn compile(funcs: &[Func]) -> Result<String> {
    let mut symbols = BTreeMap::new();
    for f in funcs {
        if symbols.insert(f.name.id.clone(), f).is_some() {
            return Err(Diagnostic::new(
                f.name.pos,
                "name.duplicate",
                "関数名が重複しています",
            ));
        }
    }
    let mut out = String::from("#include <batt_cli.h>\n\n");
    for f in symbols.values() {
        writeln!(out, "{};", prototype(f)).unwrap();
    }
    for f in symbols.values() {
        let mut lower = Lower {
            symbols: &symbols,
            locals: BTreeMap::new(),
            ret: &f.ret,
            serial: 0,
            loops: 0,
            body: String::new(),
        };
        lower.line("(void)ctx;");
        for (i, (name, ty)) in f.params.iter().enumerate() {
            lower.bind(name, ty.clone(), false, format!("p{i}"))?;
        }
        let exits = lower.block(&f.body)?;
        if !exits && f.ret != Ty::Void {
            return Err(Diagnostic::new(
                f.name.pos,
                "flow.return",
                "戻り値のない経路があります",
            ));
        }
        writeln!(out, "\n{} {{\n{}}}", prototype(f), lower.body).unwrap();
    }
    Ok(out)
}

struct Lower<'a> {
    symbols: &'a BTreeMap<String, &'a Func>,
    locals: BTreeMap<String, Local>,
    ret: &'a Ty,
    serial: usize,
    loops: usize,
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
        if self.locals.contains_key(&name.id) {
            return Err(Diagnostic::new(
                name.pos,
                "name.duplicate",
                "名前が重複しています",
            ));
        }
        if ty == Ty::Void {
            return Err(Diagnostic::new(
                name.pos,
                "type.void",
                "void は格納できません",
            ));
        }
        self.line(format!("(void){c};"));
        self.locals
            .insert(name.id.clone(), Local { ty, mutable, c });
        Ok(())
    }

    fn block(&mut self, stmts: &Block) -> Result<bool> {
        let outer = self.locals.clone();
        let mut exits = false;
        for stmt in stmts {
            exits |= self.statement(stmt)?;
        }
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
                        "type.store",
                        "この値は変数に保存できません",
                    ));
                }
                let value = self.temp(v.ty, v.c);
                self.bind(name, value.ty, *mutable, value.c)?;
            }
            Statement::Assign(dest, rhs) => {
                let Expression::Var(id) = &dest.kind else {
                    return Err(Diagnostic::new(pos, "assign.place", "代入先が必要です"));
                };
                let local = self.local(id, dest.pos)?.clone();
                if !local.mutable {
                    return Err(Diagnostic::new(
                        pos,
                        "assign.readonly",
                        "読み取り専用の変数です",
                    ));
                }
                let value = self.expr(rhs, Some(&local.ty))?;
                self.line(format!("{} = {};", local.c, value.c));
            }
            Statement::Return(expr) => {
                match expr {
                    Some(expr) if *self.ret != Ty::Void => {
                        let v = self.expr(expr, Some(self.ret))?;
                        self.line(format!("return {};", v.c));
                    }
                    None if *self.ret == Ty::Void => self.line("return;"),
                    _ => {
                        return Err(Diagnostic::new(
                            pos,
                            "type.return",
                            "関数の戻り値宣言と一致しません",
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
                self.loops += 1;
                self.block(body)?;
                self.loops -= 1;
                self.line("}");
            }
            Statement::For(name, lo, hi, body) => {
                let ty = self
                    .hint(lo)
                    .or_else(|| self.hint(hi))
                    .unwrap_or(Ty::DEFAULT_INT);
                if !matches!(ty, Ty::Int(..)) {
                    return Err(Diagnostic::new(pos, "loop.range", "範囲には整数が必要です"));
                }
                let start = self.expr(lo, Some(&ty))?;
                let end = self.expr(hi, Some(&ty))?;
                let end = self.temp(ty.clone(), end.c);
                let i = self.fresh();
                self.line(format!(
                    "for ({} {i} = {}; {i} < {}; ++{i}) {{",
                    ty.c(),
                    start.c,
                    end.c
                ));
                self.bind(name, ty, false, i)?;
                self.loops += 1;
                self.block(body)?;
                self.loops -= 1;
                self.locals.remove(&name.id);
                self.line("}");
            }
            Statement::Break | Statement::Continue => {
                if self.loops == 0 {
                    return Err(Diagnostic::new(
                        pos,
                        "flow.loop",
                        "ループの中だけで使えます",
                    ));
                }
                self.line(if matches!(stmt.kind, Statement::Break) {
                    "break;"
                } else {
                    "continue;"
                });
                return Ok(true);
            }
            Statement::Eval(e) => {
                self.expr(e, Some(&Ty::Void))?;
            }
        }
        Ok(false)
    }

    fn local(&self, id: &str, pos: usize) -> Result<&Local> {
        self.locals.get(id).ok_or_else(|| {
            Diagnostic::new(
                pos,
                "name.unknown",
                format!("変数 {id} は宣言されていません"),
            )
        })
    }

    fn hint(&self, expr: &Expr) -> Option<Ty> {
        use Expression::*;
        match &expr.kind {
            Number(_) => None,
            Bool(_) => Some(Ty::Bool),
            Var(id) => self.locals.get(id).map(|v| v.ty.clone()),
            Call(id, _) => self.symbols.get(id).map(|f| f.ret.clone()),
            Binary(op, _, _) if comparison(op) || op == "&&" || op == "||" => Some(Ty::Bool),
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
                Value {
                    ty: v.ty.clone(),
                    c: v.c.clone(),
                }
            }
            Call(id, args) => {
                let f = *self.symbols.get(id).ok_or_else(|| {
                    Diagnostic::new(
                        p,
                        "name.function",
                        format!("関数 {id} は宣言されていません"),
                    )
                })?;
                if id == "main" || args.len() != f.params.len() {
                    return Err(Diagnostic::new(
                        p,
                        "call.arguments",
                        "呼び出せない関数または引数の個数が不正です",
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
                let v = self.expr(inner, expected)?;
                let rhs = match (&v.ty, op.as_str()) {
                    (Ty::Bool, "!") => format!("!{}", v.c),
                    (Ty::Int(_, width), "-" | "~") => {
                        let unsigned = unsigned_width(*width);
                        wrap(&v.ty, format!("{op}(({unsigned}){})", v.c))
                    }
                    _ => return Err(Diagnostic::new(p, "type.unary", "単項演算の型が不正です")),
                };
                self.temp(v.ty, rhs)
            }
            Binary(op, left, right) => self.binary(p, op, left, right, expected)?,
        };
        if let Some(target) = expected
            && *target != v.ty
        {
            return Err(Diagnostic::new(
                p,
                "type.mismatch",
                format!("型が異なります（必要な型は {}）", target.c()),
            ));
        }
        Ok(v)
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
        let hint = self.hint(left).or_else(|| self.hint(right));
        let ty = if comparison(op) {
            hint.as_ref()
        } else {
            expected.or(hint.as_ref())
        };
        let a = self.expr(left, ty)?;
        let b = self.expr(right, Some(&a.ty))?;
        if comparison(op)
            && (matches!(a.ty, Ty::Int(..)) || a.ty == Ty::Bool && matches!(op, "==" | "!="))
        {
            return Ok(self.temp(Ty::Bool, format!("{} {op} {}", a.c, b.c)));
        }
        if let Ty::Int(_, bits) = a.ty
            && matches!(op, "+" | "-" | "*" | "&" | "|" | "^")
        {
            let u = unsigned_width(bits);
            let rhs = wrap(&a.ty, format!("({u}){} {op} ({u}){}", a.c, b.c));
            return Ok(self.temp(a.ty, rhs));
        }
        Err(Diagnostic::new(
            p,
            "type.binary",
            "この演算はまだ利用できないか、型が不正です",
        ))
    }
}

fn literal(text: &str, pos: usize, expected: Option<&Ty>, neg: bool) -> Result<Value> {
    let ty = expected.cloned().unwrap_or(Ty::DEFAULT_INT);
    let Ty::Int(signed, bits) = ty else {
        return Err(Diagnostic::new(
            pos,
            "type.mismatch",
            "整数をここに指定できません",
        ));
    };
    let limit = (1u128 << (bits - u8::from(signed))) - 1 + u128::from(signed && neg);
    let magnitude = text
        .parse::<u128>()
        .ok()
        .filter(|x| *x <= limit)
        .ok_or_else(|| {
            Diagnostic::new(
                pos,
                "int.range",
                format!(
                    "整数リテラルが {}{bits} の範囲を超えています",
                    if signed { "i" } else { "u" }
                ),
            )
        })?;
    let value = if neg {
        0u128.wrapping_sub(magnitude)
    } else {
        magnitude
    };
    Ok(Value {
        c: wrap(&ty, format!("UINT64_C({})", value & ((1u128 << bits) - 1))),
        ty,
    })
}

fn unsigned_width(bits: u8) -> &'static str {
    if bits > 32 { "uint64_t" } else { "uint32_t" }
}

fn wrap(ty: &Ty, expr: String) -> String {
    match ty {
        Ty::Int(true, bits) => format!("batt_i{bits}((uint{bits}_t)({expr}))"),
        _ => format!("(({})({expr}))", ty.c()),
    }
}

fn comparison(op: &str) -> bool {
    matches!(op, "==" | "!=" | "<" | "<=" | ">" | ">=")
}
