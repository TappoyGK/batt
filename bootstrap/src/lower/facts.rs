//! 取得した値を節点とする差制約。辺の追加時に前後の全経路を合成する。
use super::*;
pub(super) const MAX: i128 = u64::MAX as i128;
#[derive(Default, Clone)]
pub(super) struct Facts {
    pub(super) upper: BTreeMap<String, BTreeMap<String, i128>>,
    pub dead: bool,
}
fn constant(c: &str) -> Option<i128> {
    if c == "INT64_MIN" {
        return Some(i64::MIN as i128);
    }
    if let Some(s) = c.strip_prefix("(-INT64_C(") {
        return s.trim_end_matches(')').parse::<i128>().ok()?.checked_neg();
    }
    c.strip_prefix("UINT64_C(")
        .or_else(|| c.strip_prefix("INT64_C("))
        .unwrap_or(c)
        .trim_end_matches(')')
        .parse()
        .ok()
}
impl Facts {
    pub fn bound(&self, a: &str, b: &str) -> Option<i128> {
        if a == b {
            return Some(0);
        }
        if let Some(n) = constant(a) {
            return self.bound("", b)?.checked_add(n);
        }
        if let Some(n) = constant(b) {
            return self.bound(a, "")?.checked_sub(n);
        }
        self.upper.get(a)?.get(b).copied()
    }
    pub fn le(&self, a: &str, b: &str, d: i128) -> bool {
        self.dead || self.bound(a, b).is_some_and(|v| v <= d)
    }
    pub fn add(&mut self, a: &str, b: &str, d: i128) {
        if self.le(a, b, d) {
            return;
        }
        if let Some(n) = constant(a) {
            if let Some(k) = d.checked_sub(n) {
                self.add("", b, k)
            }
            return;
        }
        if let Some(n) = constant(b) {
            if let Some(k) = d.checked_add(n) {
                self.add(a, "", k)
            }
            return;
        }
        if self.bound(b, a).is_some_and(|n| n.saturating_add(d) < 0) {
            self.dead = true;
            return;
        }
        let mut from = vec![(a.to_owned(), 0)];
        for (x, row) in &self.upper {
            if let Some(v) = row.get(a) {
                from.push((x.clone(), *v))
            }
        }
        let mut to = self.upper.get(b).cloned().unwrap_or_default();
        to.insert(b.to_string(), 0);
        for (x, p) in from {
            let row = self.upper.entry(x.clone()).or_default();
            for (y, q) in &to {
                if x != *y
                    && let Some(n) = p.checked_add(d).and_then(|t| t.checked_add(*q))
                {
                    let v = row.entry(y.clone()).or_insert(n);
                    *v = (*v).min(n)
                }
            }
        }
    }
    pub fn same(&mut self, a: &str, b: &str, d: i128) {
        self.add(a, b, d);
        self.add(b, a, -d)
    }
    pub fn range(&mut self, a: &str, lo: i128, hi: i128) {
        self.add(a, "", hi);
        self.add("", a, -lo)
    }
    pub fn limits(&self, v: &Value) -> (i128, i128) {
        let (lo, hi) = v.ty.limits().unwrap_or((0, MAX));
        (
            self.bound("", &v.c).map_or(lo, |x| -x),
            self.bound(&v.c, "").unwrap_or(hi),
        )
    }
    pub fn reset(&mut self, c: &str) {
        self.upper.remove(c);
        for row in self.upper.values_mut() {
            row.remove(c);
        }
    }
    pub fn merge(mut self, b: &Self) -> Self {
        if self.dead {
            return b.clone();
        }
        if b.dead {
            return self;
        }
        self.upper.retain(|x, row| {
            row.retain(|y, d| {
                if let Some(n) = b.bound(x, y) {
                    *d = (*d).max(n);
                    true
                } else {
                    false
                }
            });
            !row.is_empty()
        });
        self
    }
    pub fn assume(&mut self, a: &str, op: &str, b: &str, yes: bool) {
        let op = if yes {
            op
        } else {
            match op {
                "<" => ">=",
                ">" => "<=",
                "<=" => ">",
                ">=" => "<",
                "==" => "!=",
                _ => "==",
            }
        };
        match op {
            "<" => self.add(a, b, -1),
            ">" => self.add(b, a, -1),
            "<=" => self.add(a, b, 0),
            ">=" => self.add(b, a, 0),
            "==" => self.same(a, b, 0),
            "!=" => {
                if self.le(a, b, 0) {
                    self.add(a, b, -1)
                } else if self.le(b, a, 0) {
                    self.add(b, a, -1)
                }
            }
            _ => (),
        }
    }
}
#[derive(Clone)]
pub(super) enum Predicate {
    Cmp(String, String, String),
    Not(String),
    Paths(Box<[Facts; 2]>),
}
impl Lower<'_> {
    pub(super) fn split(&self, c: &str, truth: bool) -> Facts {
        let mut f = self.facts.clone();
        self.refine(&mut f, c, truth);
        f
    }
    fn refine(&self, f: &mut Facts, c: &str, truth: bool) {
        if c == "true" || c == "false" {
            f.dead |= (c == "true") != truth;
            return;
        }
        match self.tests.get(c) {
            Some(Predicate::Cmp(a, o, b)) => f.assume(a, o, b, truth),
            Some(Predicate::Not(x)) => self.refine(f, x, !truth),
            Some(Predicate::Paths(paths)) => {
                let other = &paths[usize::from(truth)];
                f.dead |= other.dead;
                for (x, row) in &other.upper {
                    for (y, n) in row {
                        f.add(x, y, *n)
                    }
                }
            }
            None => (),
        }
    }
    pub(super) fn captured(&mut self, v: &Value) -> Value {
        let x = self.temp(v.ty.clone(), v.c.clone());
        self.copy(&x, v);
        x
    }
    pub(super) fn copy(&mut self, v: &Value, x: &Value) {
        if v.c == x.c {
            return;
        }
        if v.ty.limits().is_some() {
            self.facts.same(&v.c, &x.c, 0)
        }
        if matches!(v.ty, Ty::Slice(..) | Ty::Text) {
            self.facts.same(&len(v), &len(x), 0)
        }
        if matches!(v.ty, Ty::Ptr(..) | Ty::Slice(..)) {
            self.alias(&v.c, &x.c);
        } else {
            self.inherit(&v.c, &x.c);
        }
    }
    pub(super) fn numeric(&mut self, v: &Value) {
        if let Some((lo, hi)) = v.ty.limits() {
            self.facts.range(&v.c, lo, hi)
        }
        if matches!(v.ty, Ty::Slice(..) | Ty::Text) {
            self.facts.range(&len(v), 0, MAX)
        }
    }
    pub(super) fn forget(&mut self, v: &Value) {
        self.facts.reset(&v.c);
        self.facts.reset(&len(v));
        self.numeric(v);
    }
    pub(super) fn obligations(&mut self, conditions: &[Expr], prove: bool, p: usize) -> Result<()> {
        for e in conditions {
            let start = self.body.len();
            self.pure = true;
            let v = self.expr(e, Some(&Ty::Bool))?;
            self.pure = false;
            self.body.truncate(start);
            if prove && !self.split(&v.c, false).dead {
                let clause = self.clauses.get(&e.pos).cloned().unwrap_or_else(|| {
                    let line = self.source.as_bytes()[..e.pos.min(self.source.len())]
                        .iter()
                        .filter(|&&b| b == b'\n')
                        .count()
                        + 1;
                    format!(
                        "{}:{line} {}",
                        self.file,
                        self.source.lines().nth(line - 1).unwrap_or("").trim()
                    )
                });
                let mut ranges = vec![];
                for (id, l) in &self.locals {
                    let x = Value {
                        ty: l.ty.clone(),
                        c: l.c.clone(),
                    };
                    let (name, c) = if x.ty.limits().is_some() {
                        (id.clone(), x.c)
                    } else if matches!(x.ty, Ty::Text | Ty::Slice(..)) {
                        (format!("len {id}"), len(&x))
                    } else {
                        continue;
                    };
                    if let (Some(a), Some(b)) = (self.facts.bound("", &c), self.facts.bound(&c, ""))
                    {
                        ranges.push(format!("{name} in {}..={b}", -a))
                    }
                }
                return Err(Diagnostic::new(
                    p,
                    "contract.proof",
                    format!("cannot prove {clause} with {}", ranges.join(", ")),
                ));
            }
            self.facts = self.split(&v.c, true);
        }
        Ok(())
    }
    pub(super) fn contracts(
        &mut self,
        f: &Func,
        actual: &[Value],
        ret: Option<&Value>,
        p: usize,
    ) -> Result<()> {
        let saved = std::mem::take(&mut self.locals);
        for ((n, _), v) in f.params.iter().zip(actual) {
            self.locals.insert(
                n.id.clone(),
                Local {
                    ty: v.ty.clone(),
                    mutable: false,
                    c: v.c.clone(),
                    depth: 0,
                    pos: n.pos,
                },
            );
        }
        if let Some(r) = ret
            && r.ty != Ty::Void
        {
            self.locals.insert(
                "return".into(),
                Local {
                    ty: r.ty.clone(),
                    mutable: false,
                    c: r.c.clone(),
                    depth: 0,
                    pos: p,
                },
            );
        }
        let clauses = std::mem::replace(&mut self.clauses, f.contract.clauses.clone());
        self.obligations(
            if ret.is_some() {
                &f.contract.ensures
            } else {
                &f.contract.expects
            },
            ret.is_none(),
            p,
        )?;
        self.clauses = clauses;
        self.locals = saved;
        Ok(())
    }
    pub(super) fn ensures(&mut self, v: Option<&Value>, p: usize) -> Result<()> {
        let c = self.contract.ensures.clone();
        if c.is_empty() {
            return Ok(());
        }
        let save = self.locals.clone();
        self.locals.retain(|_, v| v.depth == 0);
        if let Some(v) = v {
            self.locals.insert(
                "return".into(),
                Local {
                    ty: v.ty.clone(),
                    mutable: false,
                    c: v.c.clone(),
                    depth: 0,
                    pos: p,
                },
            );
        }
        self.obligations(&c, true, p)?;
        self.locals = save;
        Ok(())
    }
}
pub(super) fn len(v: &Value) -> String {
    format!("({}).len", v.c)
}

#[cfg(test)]
mod tests {
    use super::*;
    #[test]
    fn closure_is_independent_of_edge_order() {
        let edges = [
            ("i", "middle", 0),
            ("middle", "j", -1),
            ("j", "n", 0),
            ("n", "", MAX),
        ];
        for start in 0..4 {
            let mut db = Facts::default();
            for i in 0..4 {
                let (a, b, c) = edges[(start + i) % 4];
                db.add(a, b, c)
            }
            assert_eq!(db.bound("i", ""), Some(MAX - 1));
            db.reset("middle");
            assert!(db.le("i", "n", -1));
            db.add("n", "i", 0);
            assert!(db.dead)
        }
    }
    #[test]
    fn join_projects_local_terms_and_skips_jumps() {
        let mut a = Facts::default();
        a.add("i", "a", 1);
        a.add("a", "j", -2);
        let mut b = Facts::default();
        b.add("i", "b", 0);
        b.add("b", "j", -4);
        let common = a.clone().merge(&b);
        assert_eq!(common.bound("i", "j"), Some(-1));
        assert_eq!(common.bound("a", "j"), None);
        a.dead = true;
        assert_eq!(a.merge(&b).bound("i", "j"), Some(-4))
    }
    #[test]
    fn excludes_endpoints_only() {
        for (lo, hi, want) in [(0, 8, 1), (-8, 8, -8)] {
            let mut facts = Facts::default();
            facts.range("d", lo, hi);
            facts.assume("d", "!=", "0", true);
            assert_eq!(facts.bound("", "d"), Some(-want))
        }
    }
}
