//! 通常整数の折り返しと、idx の格納までの拡張演算を分離する。
use super::*;

#[derive(Default)]
pub(super) struct Guard {
    pub label: String,
    pub used: bool,
    pub possible: bool,
    pub root: usize,
}
impl Lower<'_> {
    pub(super) fn check(
        &mut self,
        p: usize,
        code: &'static str,
        bad: String,
        proved: bool,
    ) -> Result<()> {
        let scope = self.guard.as_mut().filter(|g| {
            g.root == p || matches!(code, "arith.division" | "idx.store" | "expr.shift")
        });
        if let Some(g) = scope {
            g.possible = true;
            if !proved {
                g.used = true;
                let label = g.label.clone();
                self.line(format!("if ({bad}) goto {label};"))
            }
        } else if !proved {
            return Err(Diagnostic::new(
                p,
                code,
                "unproven safety condition, add an or handler",
            ));
        }
        Ok(())
    }
    pub(super) fn stored(&mut self, v: &Value, p: usize) -> Result<()> {
        if v.ty == Ty::Idx && self.wide.contains_key(&v.c) {
            self.check(
                p,
                "idx.store",
                format!("{} > SIZE_MAX", v.c),
                self.facts.le(&v.c, "", MAX),
            )?;
            self.facts.range(&v.c, 0, MAX);
        }
        Ok(())
    }
    pub(super) fn guarded(
        &mut self,
        p: usize,
        src: &Expr,
        h: &Stmt,
        want: Option<&Ty>,
        whole: bool,
    ) -> Result<Value> {
        if !whole && !matches!(&h.kind, Statement::Eval(_)) {
            return Err(Diagnostic::new(
                p,
                "expr.or-return-position",
                "a jump handler must apply to the entire value",
            ));
        }
        if matches!(h.kind, Statement::Fail(None)) {
            return Err(Diagnostic::new(
                p,
                "err.or-fail",
                "a built-in check has no implicit error value",
            ));
        }
        let old = self.guard.take();
        let label = self.fresh();
        let entry = self.facts.clone();
        self.guard = Some(math::Guard {
            label: label.clone(),
            root: src.pos,
            ..Default::default()
        });
        let v = self.evaluate(src, want, false)?;
        self.stored(&v, src.pos)?;
        let guard = self.guard.take().unwrap();
        if !guard.possible {
            return Err(Diagnostic::new(
                p,
                "arith.wrap",
                "this expression cannot fail",
            ));
        }
        if !guard.used && matches!(src.kind, Expression::Index(..) | Expression::Slice(..)) {
            self.warn(
                p,
                "array.redundant-handler",
                "array access is already proven safe",
            )
        }
        let result = self.captured(&v);
        let success = self.facts.clone();
        self.facts = entry;
        self.line(format!("goto {label}_end; {label}: {{"));
        if !guard.used {
            self.line(format!("if (false) goto {label};"))
        }
        if let Statement::Eval(x) = &h.kind {
            let fallback = self.expr(x, Some(&v.ty))?;
            self.line(format!("{} = {};", result.c, fallback.c));
            self.copy(&result, &fallback);
            self.facts = success.merge(&self.facts);
        } else {
            self.statement(h)?;
            self.facts = success
        }
        self.line(format!("}} {label}_end: ;"));
        self.guard = old;
        Ok(result)
    }
    pub(super) fn cast(&mut self, p: usize, e: &Expr, t: &Ty) -> Result<Value> {
        let x = self.expr(e, None)?;
        let enum_max = |t: &Ty| {
            self.types
                .get(t, self.module, p)
                .ok()
                .filter(|d| d.plain())
                .map(|d| d.fields.len() as i128 - 1)
        };
        let bad = || {
            Diagnostic::new(
                p,
                "expr.as",
                "expected an integer or payload-free enum conversion",
            )
        };
        let source = if x.ty.limits().is_some() {
            x.c.clone()
        } else if let Some(m) = enum_max(&x.ty) {
            if t.limits().is_none() {
                return Err(bad());
            }
            let c = format!("({}).tag", x.c);
            self.facts.range(&c, 0, m);
            c
        } else {
            return Err(bad());
        };
        let (lo, hi) = t
            .limits()
            .or_else(|| enum_max(t).map(|v| (0, v)))
            .ok_or_else(bad)?;
        let cond = format!(
            "(__int128){source} < {} || (__int128){source} > {}",
            integer(lo),
            integer(hi)
        );
        self.check(
            p,
            "expr.as",
            cond,
            self.facts.le("", &source, -lo) && self.facts.le(&source, "", hi),
        )?;
        self.facts.range(&source, lo, hi);
        let rhs = if matches!(t, Ty::Data(_)) {
            format!("{{.tag={source}}}")
        } else {
            format!("({}){source}", t.c())
        };
        let v = self.temp(t.clone(), rhs);
        if t.limits().is_some() {
            self.facts.same(&v.c, &source, 0)
        }
        Ok(v)
    }
    pub(super) fn calculate(&mut self, p: usize, op: &str, a: &Value, b: &Value) -> Result<Value> {
        let (x, y) = (&a.c, &b.c);
        let ty = &a.ty;
        let (l, h) = self.facts.limits(a);
        let (m, n) = self.facts.limits(b);
        let idx = *ty == Ty::Idx;
        let shift = matches!(op, "<<" | ">>" | ">>>");
        let invalid = || Diagnostic::new(p, "type.expected", "invalid arithmetic operands");
        let (min, max) = ty.limits().ok_or_else(invalid)?;
        if (!shift && a.ty != b.ty)
            || b.ty.limits().is_none()
            || idx && !matches!(op, "+" | "-" | "*" | "/" | "%" | "%%")
        {
            return Err(invalid());
        }
        let mut upper = None;
        let rhs = if idx {
            let ux = self.wide.get(x).copied().unwrap_or(h.max(0) as u128);
            let uy = self.wide.get(y).copied().unwrap_or(n.max(0) as u128);
            let ub = match op {
                "+" => ux.checked_add(uy),
                "*" => ux.checked_mul(uy),
                "-" => {
                    self.check(p, "idx.store", format!("{x} < {y}"), self.facts.le(y, x, 0))?;
                    self.facts.add(y, x, 0);
                    Some(ux.saturating_sub(m.max(0) as u128))
                }
                _ => {
                    self.check(p, "arith.division", format!("{y} == 0"), m > 0)?;
                    self.facts.add("", y, -1);
                    Some(if op == "/" {
                        ux / m.max(1) as u128
                    } else {
                        ux.min(uy.saturating_sub(1))
                    })
                }
            }
            .ok_or_else(|| {
                Diagnostic::new(
                    p,
                    "arith.width",
                    "idx intermediate exceeds unsigned 128 bits",
                )
            })?;
            upper = Some(ub);
            let op = if op == "%%" { "%" } else { op };
            format!("(unsigned __int128){x} {op} (unsigned __int128){y}")
        } else {
            let Ty::Int(signed, bits) = ty else {
                return Err(invalid());
            };
            let u = unsigned_width(*bits);
            match op {
                "/" | "%" | "%%" => {
                    let nonzero = m > 0 || n < 0;
                    let safe = !*signed || op != "/" || l > min || m > -1 || n < -1;
                    let mut test = format!("{y} == 0");
                    if !safe {
                        write!(
                            test,
                            " || ((__int128){x} == {} && (__int128){y} == -1)",
                            integer(min)
                        )
                        .unwrap()
                    }
                    self.check(p, "arith.division", test, nonzero && safe)?;
                    self.facts.assume(y, "!=", "0", true);
                    let den = format!("((__int128){y} ? (__int128){y} : 1)");
                    if op == "%%" {
                        let abs = format!("({den}<0?-{den}:{den})");
                        format!("(((__int128){x} % {den})+{abs})%{abs}")
                    } else {
                        format!("(__int128){x} {op} {den}")
                    }
                }
                "<<" | ">>" | ">>>" => {
                    self.check(
                        p,
                        "expr.shift",
                        format!("(unsigned __int128){y} >= {bits}"),
                        m >= 0 && n < i128::from(*bits),
                    )?;
                    self.facts.range(y, 0, i128::from(*bits) - 1);
                    let s = format!("((unsigned){y} & {})", bits - 1);
                    match op {
                        "<<" => wrap(ty, format!("({u}){x} << {s}")),
                        ">>>" => wrap(ty, format!("(uint{bits}_t){x} >> {s}")),
                        _ => format!("({}){x} >> {s}", ty.c()),
                    }
                }
                _ => wrap(ty, format!("({u}){x} {op} ({u}){y}")),
            }
        };
        let v = if let Some(ub) = upper {
            let c = self.fresh();
            self.line(format!("unsigned __int128 {c} = {rhs};"));
            self.wide.insert(c.clone(), ub);
            self.facts.add("", &c, 0);
            if let Ok(z) = i128::try_from(ub) {
                self.facts.add(&c, "", z)
            }
            Value { ty: Ty::Idx, c }
        } else if matches!(op, "+" | "-" | "*" | "&" | "|" | "^") {
            self.integer_expr(ty.clone(), rhs)
        } else {
            self.temp(ty.clone(), rhs)
        };
        let endpoints = |f: fn(i128, i128) -> i128| {
            let a = [f(l, m), f(l, n), f(h, m), f(h, n)];
            (*a.iter().min().unwrap(), *a.iter().max().unwrap())
        };
        let (lo, hi) = match op {
            "+" => (l.saturating_add(m), h.saturating_add(n)),
            "-" => (l.saturating_sub(n), h.saturating_sub(m)),
            "*" => endpoints(i128::saturating_mul),
            "/" => {
                let mut q = vec![];
                for x in [l, h] {
                    for y in [m, n, -1, 1] {
                        if y != 0 && m <= y && y <= n {
                            q.push(x / y)
                        }
                    }
                }
                (
                    *q.iter().min().unwrap_or(&min),
                    *q.iter().max().unwrap_or(&max),
                )
            }
            "%" | "%%" => {
                let k = m.abs().max(n.abs()).saturating_sub(1).max(0);
                if l >= 0 && m > 0 {
                    self.facts.add(&v.c, y, -1)
                }
                if op == "%%" {
                    (0, if l >= 0 { k.min(h) } else { k })
                } else {
                    (l.min(0).max(-k), h.max(0).min(k))
                }
            }
            "&" if l >= 0 || m >= 0 => (
                0,
                if l < 0 {
                    n
                } else if m < 0 {
                    h
                } else {
                    h.min(n)
                },
            ),
            ">>" | ">>>" if op == ">>" || l >= 0 => endpoints(|x, y| x >> y.clamp(0, 63)),
            ">>>" if m > 0 => (0, (max * 2 + 1) >> m.min(63)),
            _ => (min, max),
        };
        if idx || lo >= min && hi <= max {
            if !idx || upper.unwrap() <= i128::MAX as u128 {
                self.facts.range(&v.c, lo.max(min), hi)
            }
            if m == n && matches!(op, "+" | "-") {
                self.facts.same(&v.c, x, if op == "+" { m } else { -m })
            }
            if l == h && op == "+" {
                self.facts.same(&v.c, y, l)
            }
        }
        Ok(v)
    }
}
fn integer(i: i128) -> String {
    format!(
        "({}(__int128)UINT64_C({}))",
        if i < 0 { "-" } else { "" },
        i.abs()
    )
}
