//! 分岐の実行経路を分け、列挙子・範囲・成功と失敗の網羅性を調べる。
use super::*;
use std::collections::BTreeSet;

fn join(a: &Ty, b: &Ty, p: usize) -> Result<Ty> {
    if a.readonly() == *b {
        return Ok(b.clone());
    }
    if b.readonly() == *a {
        return Ok(a.clone());
    }
    if a == b {
        return Ok(a.clone());
    }
    if let (Ty::Int(sa, wa), Ty::Int(sb, wb)) = (a, b) {
        let signed = *sa || *sb;
        let need = (*wa + u8::from(signed && !*sa)).max(*wb + u8::from(signed && !*sb));
        if let Some(width) = [8, 16, 32, 64].into_iter().find(|w| *w >= need) {
            return Ok(Ty::Int(signed, width));
        }
    }
    Err(Diagnostic::new(
        p,
        "conv.join",
        "incompatible branch values",
    ))
}

#[derive(Default)]
struct Coverage {
    ranges: Vec<(i128, i128)>,
    texts: BTreeSet<String>,
    wildcard: Option<usize>,
}

impl Coverage {
    fn add(&mut self, p: usize, range: (i128, i128)) -> Result<()> {
        if range.0 > range.1
            || self
                .ranges
                .iter()
                .any(|&(lo, hi)| lo <= range.1 && range.0 <= hi)
        {
            return Err(Diagnostic::new(
                p,
                "match.pattern",
                "empty or overlapping match pattern",
            ));
        }
        self.ranges.push(range);
        Ok(())
    }

    fn finish(mut self, p: usize, bounds: Option<(i128, i128)>, allow_default: bool) -> Result<()> {
        let mut covered = false;
        if let Some((lo, hi)) = bounds {
            self.ranges.sort();
            let mut next = lo;
            for (start, end) in self.ranges {
                if start != next {
                    break;
                }
                next = end + 1;
            }
            covered = next > hi;
        }
        if let Some(pos) = self.wildcard {
            if !allow_default || covered {
                return Err(Diagnostic::new(
                    pos,
                    "match.exhaustive",
                    "unexpected wildcard",
                ));
            }
        } else if !covered {
            return Err(Diagnostic::new(p, "match.exhaustive", "missing match arm"));
        }
        Ok(())
    }
}

fn integer(e: &Expr) -> Result<i128> {
    match &e.kind {
        Expression::Number(n) => {
            let (digits, base) = crate::lexer::digits(n);
            if let Ok(i) = i128::from_str_radix(&digits.replace('_', ""), base) {
                return Ok(i);
            }
        }
        Expression::Unary(op, a) if op == "-" => return Ok(-integer(a)?),
        _ => {}
    }
    Err(Diagnostic::new(
        e.pos,
        "match.pattern",
        "expected a constant integer",
    ))
}

impl Lower<'_> {
    pub(super) fn choice(
        &mut self,
        p: usize,
        cond: &Expr,
        a: &Expr,
        b: &Expr,
        expected: Option<&Ty>,
    ) -> Result<Value> {
        let test = self.expr(cond, Some(&Ty::Bool))?;
        let ty = match (expected, self.hint(a), self.hint(b)) {
            (Some(t), _, _) => t.clone(),
            (_, Some(x), Some(y)) => join(&x, &y, p)?,
            (_, x, y) => x.or(y).unwrap_or(Ty::DEFAULT_INT),
        };
        if ty == Ty::Void {
            return Err(Diagnostic::new(
                p,
                "type.branch-inference",
                "a branch must yield a value",
            ));
        }
        let v = self.temp(ty.clone(), "{0}".into());
        self.line(format!("if ({}) {{", test.c));
        let other = self.split(&test.c, false);
        self.facts = self.split(&test.c, true);
        let yes = self.expr(a, Some(&ty))?;
        self.copy(&v, &yes);
        let first = self.facts.clone();
        self.facts = other;
        self.line(format!("{} = {}; }} else {{", v.c, yes.c));
        let no = self.expr(b, Some(&ty))?;
        self.copy(&v, &no);
        self.facts = first.merge(&self.facts);
        self.line(format!("{} = {}; }}", v.c, no.c));
        Ok(v)
    }

    fn pattern(
        &mut self,
        arm: &Arm,
        s: &Attempt,
        coverage: &mut Coverage,
    ) -> Result<(String, Option<(Name, Value)>)> {
        let p = arm.pat.pos;
        let v = &s.value;
        let bad = || Diagnostic::new(p, "match.pattern", "invalid pattern for this value");
        if coverage.wildcard.is_some() {
            return Err(bad());
        }
        if matches!(&arm.pat.kind,Expression::Var(id) if id=="_") {
            if arm.end.is_some() {
                return Err(bad());
            }
            coverage.wildcard = Some(p);
            return Ok(("true".into(), None));
        }
        if let Some((failed, err)) = &s.failure {
            let Expression::Call(n, args) = &arm.pat.kind else {
                return Err(bad());
            };
            let (test, item, i) = match n.id.rsplit("::").next().unwrap() {
                "ok" => (format!("!{failed}"), v, 0),
                "fail" => (failed.clone(), err, 1),
                _ => return Err(bad()),
            };
            if args.len() != usize::from(item.ty != Ty::Void) || arm.end.is_some() {
                return Err(Diagnostic::new(p, "err.match", "invalid result pattern"));
            }
            coverage.add(p, (i, i))?;
            return Ok((
                test,
                args.first()
                    .map(Expr::binding)
                    .transpose()?
                    .map(|n| (n, item.clone())),
            ));
        }
        if let Some((min, max)) = v.ty.limits() {
            let pattern_int = |x: &Expr| {
                if x.constant() && !matches!(x.kind, Expression::Number(_)) {
                    self.fold(x, Some(&v.ty))
                        .and_then(|d| d.number())
                        .ok_or_else(bad)
                } else {
                    integer(x)
                }
            };
            let lo = pattern_int(&arm.pat)?;
            let hi = if let Some((last, inclusive)) = &arm.end {
                pattern_int(last)? - i128::from(!inclusive)
            } else {
                lo
            };
            if lo < min || hi > max {
                return Err(bad());
            }
            coverage.add(p, (lo, hi))?;
            let c = |i: i128| {
                if i < 0 {
                    format!("(-(__int128)UINT64_C({}))", -i)
                } else {
                    format!("(__int128)UINT64_C({i})")
                }
            };
            return Ok((
                format!(
                    "((__int128){0} >= {1} && (__int128){0} <= {2})",
                    v.c,
                    c(lo),
                    c(hi)
                ),
                None,
            ));
        }
        if arm.end.is_some() {
            return Err(bad());
        }
        match (&v.ty, &arm.pat.kind) {
            (Ty::Bool, Expression::Bool(b)) => {
                let i = i128::from(*b);
                coverage.add(p, (i, i))?;
                Ok((format!("{} == {b}", v.c), None))
            }
            (Ty::Text, Expression::Text(s)) => {
                let t = self.text(s, p)?;
                if !coverage.texts.insert(t.c.clone()) {
                    return Err(bad());
                }
                Ok((format!("batt_compare({}, {}) == 0", v.c, t.c), None))
            }
            (Ty::Data(_), Expression::Variant(ty, n, arg)) if *ty == v.ty => {
                let d = self.types.get(ty, self.module, p)?;
                let (i, payload) = d.member(n)?;
                if arg.is_some() == (payload == Ty::Void) {
                    return Err(Diagnostic::new(
                        p,
                        "match.payload",
                        "wrong number of bindings",
                    ));
                }
                coverage.add(p, (i as i128, i as i128))?;
                let binding = if let Some(e) = arg {
                    Some((
                        e.binding()?,
                        Value {
                            ty: self.external(&payload),
                            c: format!("{}.f{i}", v.c),
                        },
                    ))
                } else {
                    None
                };
                Ok((format!("{}.tag == {i}", v.c), binding))
            }
            _ => Err(bad()),
        }
    }

    pub(super) fn match_arms(
        &mut self,
        p: usize,
        target: &Expr,
        arms: &[Arm],
        expected: Option<Option<&Ty>>,
    ) -> Result<(Value, bool)> {
        let before = self.facts.clone();
        let mut s = if let Expression::Method(a, n, w, args) = &target.kind {
            self.method(a, n, *w, args, true)?
        } else if let Expression::Call(n, args) = &target.kind {
            self.invoke(n, args, target.pos, true)?
        } else {
            Attempt {
                value: self.expr(target, None)?,
                failure: None,
            }
        };
        let (bounds, wild) = if s.failure.is_some() {
            (Some((0, 1)), false)
        } else {
            let v = &s.value;
            let b = match &v.ty {
                Ty::Bool => (Some((0, 1)), false),
                Ty::Text => (None, true),
                Ty::Data(_) => {
                    let d = self.types.get(&v.ty, self.module, p)?;
                    if d.base.is_none() {
                        return Err(Diagnostic::new(
                            p,
                            "match.target",
                            "a struct cannot be matched",
                        ));
                    }
                    (Some((0, d.fields.len() as i128 - 1)), false)
                }
                ty if ty.limits().is_some() => (ty.limits(), true),
                _ => return Err(Diagnostic::new(p, "match.target", "invalid match target")),
            };
            s.value = self.captured(v);
            b
        };
        // すべての腕が値を捨てる場合も対象の式は評価済み。
        if s.value.ty != Ty::Void {
            self.line(format!("(void){};", s.value.c))
        }
        if let Some((_, err)) = &s.failure {
            self.line(format!("(void){};", err.c))
        }
        let mut coverage = Coverage::default();
        let mut patterns = vec![];
        let mut result_ty = expected.flatten().cloned();
        for arm in arms {
            let pattern = self.pattern(arm, &s, &mut coverage)?;
            if expected == Some(None)
                && let Some(Stmt {
                    kind: Statement::Eval(e),
                    ..
                }) = arm.body.first()
            {
                let hint = if let Some((n, v)) = &pattern.1
                    && matches!(&e.kind,Expression::Var(id) if id==&n.id)
                {
                    Some(v.ty.clone())
                } else {
                    self.hint(e)
                };
                if let Some(t) = hint {
                    result_ty = Some(if let Some(old) = result_ty {
                        join(&old, &t, p)?
                    } else {
                        t
                    })
                }
            }
            patterns.push(pattern);
        }
        coverage.finish(p, bounds, wild)?;
        let result = if expected.is_some() {
            let ty = result_ty.unwrap_or(Ty::DEFAULT_INT);
            if ty == Ty::Void {
                return Err(Diagnostic::new(
                    p,
                    "type.branch-inference",
                    "expected a value",
                ));
            }
            self.temp(ty, "{0}".into())
        } else {
            Value::void()
        };
        let mut exits = true;
        let success = self.facts.clone();
        let mut joined = Facts {
            dead: true,
            ..Default::default()
        };
        for (i, (arm, (test, binding))) in arms.iter().zip(patterns).enumerate() {
            self.line(format!(
                "{}if ({test}) {{",
                if i == 0 { "" } else { "else " }
            ));
            self.facts = if s.failure.is_some() && !test.starts_with('!') {
                before.clone()
            } else {
                success.clone()
            };
            let outer = self.locals.clone();
            self.depth += 1;
            if let Some((n, v)) = binding
                && n.id != "_"
            {
                if self.locals.contains_key(&n.id) {
                    return Err(Diagnostic::declaration(
                        n.pos,
                        "decl.shadowing",
                        "pattern shadows an outer declaration",
                    ));
                }
                let captured = self.captured(&v);
                let captured = self.read_path(&s.value, captured, false);
                self.bind(&n, captured.ty, false, captured.c)?;
            }
            if expected.is_some() {
                let Statement::Eval(e) = &arm.body[0].kind else {
                    return Err(Diagnostic::new(p, "branch.expression", "expected a value"));
                };
                let value = self.expr(e, Some(&result.ty))?;
                self.copy(&result, &value);
                self.line(format!("{} = {};", result.c, value.c));
            } else {
                let exit = self.block(&arm.body)?;
                exits &= exit;
                self.facts.dead |= exit;
            }
            joined = joined.merge(&self.facts);
            self.depth -= 1;
            self.locals = outer;
            self.facts = joined.clone();
            self.line("}");
        }
        self.line("else { __builtin_unreachable(); }");
        Ok((result, exits))
    }
}
