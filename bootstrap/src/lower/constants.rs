//! 定数の型検査は通常の式と共有し、選択された経路だけをコンパイル時に評価する。
use super::*;
#[derive(Clone, Debug)]
pub(super) enum Datum {
    Int(i128, Ty),
    Index(u128),
    Text(String),
    Bool(bool),
    Record(Ty, Vec<(usize, Datum)>, Option<usize>),
    Array(Ty, Vec<Datum>, usize),
}
impl Datum {
    fn ty(&self) -> Ty {
        match self {
            Self::Int(_, t) | Self::Record(t, ..) | Self::Array(t, ..) => t.clone(),
            Self::Index(_) => Ty::Idx,
            Self::Text(_) => Ty::Text,
            Self::Bool(_) => Ty::Bool,
        }
    }
    pub fn number(&self) -> Option<i128> {
        match self {
            Self::Int(i, _) => Some(*i),
            Self::Index(i) => i128::try_from(*i).ok(),
            Self::Record(_, _, Some(tag)) => Some(*tag as i128),
            _ => None,
        }
    }
    fn index(&self) -> Option<u128> {
        match self {
            Self::Index(i) => Some(*i),
            _ => u128::try_from(self.number()?).ok(),
        }
    }
    fn size(&self) -> Option<usize> {
        match self {
            Self::Text(t) => Some(t.len()),
            Self::Array(_, _, n) => Some(*n),
            _ => None,
        }
    }
    pub(super) fn convert(&self, t: &Ty) -> Option<Self> {
        if matches!(self,Self::Index(i) if *i>u64::MAX as u128) {
            return None;
        }
        if *t == self.ty() {
            return Some(self.clone());
        }
        if let Some((l, h)) = t.limits() {
            let n = self.number()?;
            if !(l..=h).contains(&n) {
                return None;
            }
            return Some(if *t == Ty::Idx {
                Self::Index(n as u128)
            } else {
                Self::Int(n, t.clone())
            });
        }
        None
    }
    fn wrap(n: i128, t: &Ty) -> Option<Self> {
        let (lo, hi) = t.limits()?;
        Some(Self::Int(
            n.wrapping_sub(lo).rem_euclid(hi - lo + 1) + lo,
            t.clone(),
        ))
    }
    fn compare(&self, rhs: &Self) -> Option<std::cmp::Ordering> {
        Some(match (self, rhs) {
            (Self::Bool(a), Self::Bool(b)) => a.cmp(b),
            (Self::Text(a), Self::Text(b)) => a.cmp(b),
            (Self::Index(a), Self::Index(b)) => a.cmp(b),
            _ => self.number()?.cmp(&rhs.number()?),
        })
    }
    fn apply(&self, op: &str, b: &Self) -> Option<Self> {
        let t = self.ty();
        if is_comparison(op) {
            let ord = self.compare(b)?;
            return Some(Self::Bool(match op {
                "<" => ord.is_lt(),
                "<=" => ord.is_le(),
                ">" => ord.is_gt(),
                ">=" => ord.is_ge(),
                "==" => ord.is_eq(),
                _ => ord.is_ne(),
            }));
        }
        if t == Ty::Idx {
            let x = self.index()?;
            let y = b.index()?;
            return Some(Self::Index(match op {
                "+" => x.checked_add(y)?,
                "-" => x.checked_sub(y)?,
                "*" => x.checked_mul(y)?,
                "/" => x.checked_div(y)?,
                "%" | "%%" => x.checked_rem(y)?,
                _ => return None,
            }));
        }
        let Ty::Int(_, width) = t else { return None };
        let (x, y) = (self.number()?, b.number()?);
        let (min, _) = t.limits()?;
        if matches!(op, "<<" | ">>" | ">>>") && !(0..i128::from(width)).contains(&y) {
            return None;
        }
        let value = match op {
            "+" => x + y,
            "-" => x - y,
            "*" => x.wrapping_mul(y),
            "/" if x == min && min < 0 && y == -1 => return None,
            "/" => x.checked_div(y)?,
            "%" => x.checked_rem(y)?,
            "%%" => x.checked_rem_euclid(y)?,
            "&" => x & y,
            "|" => x | y,
            "^" => x ^ y,
            "<<" => x << y,
            ">>" => x >> y,
            ">>>" => (x & ((1i128 << width) - 1)) >> y,
            _ => return None,
        };
        Self::wrap(value, &t)
    }
}
impl Lower<'_> {
    pub(super) fn fold(&self, e: &Expr, want: Option<&Ty>) -> Option<Datum> {
        use Expression::*;
        let t = self
            .hint(e)
            .or_else(|| want.cloned())
            .unwrap_or(Ty::DEFAULT_INT);
        match &e.kind {
            Number(n) => {
                let (digits, base) = crate::lexer::digits(n);
                let v = i128::from_str_radix(&digits.replace('_', ""), base).ok()?;
                Some(if t == Ty::Idx {
                    Datum::Index(v as u128)
                } else {
                    Datum::Int(v, t)
                })
            }
            Bool(b) => Some(Datum::Bool(*b)),
            Text(s) => Some(Datum::Text(Self::decode(s, e.pos).ok()?)),
            Template(parts) => {
                let mut s = String::new();
                for x in parts {
                    match self.fold(x, None)? {
                        Datum::Int(i, _) => s += &i.to_string(),
                        Datum::Index(i) => s += &i.to_string(),
                        Datum::Bool(b) => s += &b.to_string(),
                        Datum::Text(v) => s += &v,
                        _ => return None,
                    }
                }
                Some(Datum::Text(s))
            }
            Var(id) => {
                let (annotation, init) = self.types.constants.get(id)?;
                let d = self.fold(init, annotation.as_ref())?;
                if let Some(ty) = annotation {
                    d.convert(ty)
                } else {
                    Some(d)
                }
            }
            Unary(o, x) if o == "len" => Some(Datum::Index(self.fold(x, None)?.size()? as u128)),
            Unary(o, x) => {
                let a = self.fold(x, Some(&t))?;
                match (&**o, a) {
                    ("not", Datum::Bool(b)) => Some(Datum::Bool(!b)),
                    ("-", v) => Datum::wrap(-v.number()?, &t),
                    ("~", v) => Datum::wrap(!v.number()?, &t),
                    _ => None,
                }
            }
            Binary(o, x, y) => {
                if o == "&&" || o == "||" {
                    let Datum::Bool(b) = self.fold(x, None)? else {
                        return None;
                    };
                    if b == (o == "||") {
                        return Some(Datum::Bool(b));
                    }
                    return self.fold(y, None);
                }
                let operand = if is_comparison(o) { None } else { Some(&t) };
                let a = self.fold(x, operand)?;
                let b = self.fold(y, operand)?;
                a.apply(o, &b)
            }
            Cast(x, ty) => {
                let d = self.fold(x, None)?;
                if let Ty::Data(id) = ty {
                    let i = usize::try_from(d.number()?).ok()?;
                    if i >= self.types.items.get(id)?.fields.len() {
                        return None;
                    }
                    Some(Datum::Record(ty.clone(), vec![], Some(i)))
                } else {
                    d.convert(ty)
                }
            }
            Init(ty, fs) => {
                let data = self.types.get(ty, self.module, e.pos).ok()?;
                let mut fields = vec![];
                for (n, x) in fs {
                    let (i, t) = data.member(n).ok()?;
                    fields.push((i, self.fold(x, Some(&t))?.convert(&t)?))
                }
                Some(Datum::Record(ty.clone(), fields, None))
            }
            Field(x, n) => {
                let Datum::Record(ty, fields, _) = self.fold(x, None)? else {
                    return None;
                };
                let i = self
                    .types
                    .get(&ty, self.module, e.pos)
                    .ok()?
                    .member(n)
                    .ok()?
                    .0;
                fields.into_iter().find(|(k, _)| *k == i).map(|f| f.1)
            }
            Variant(ty, n, x) => {
                let (i, t) = self
                    .types
                    .get(ty, self.module, e.pos)
                    .ok()?
                    .member(n)
                    .ok()?;
                let mut fields = vec![];
                if let Some(x) = x {
                    fields.push((i, self.fold(x, Some(&t))?.convert(&t)?))
                }
                Some(Datum::Record(ty.clone(), fields, Some(i)))
            }
            Array(false, xs, count) => {
                let ty = want.cloned().unwrap_or(t);
                let element = ty.inner()?;
                let data = xs
                    .iter()
                    .map(|x| self.fold(x, Some(element))?.convert(element))
                    .collect::<Option<Vec<_>>>()?;
                let n = if let Some(x) = count {
                    usize::try_from(self.fold(x, Some(&Ty::Idx))?.index()?).ok()?
                } else {
                    xs.len()
                };
                Some(Datum::Array(ty, data, n))
            }
            Index(x, i) => {
                let Datum::Array(_, a, n) = self.fold(x, None)? else {
                    return None;
                };
                let j = usize::try_from(self.fold(i, Some(&Ty::Idx))?.index()?).ok()?;
                if j >= n {
                    return None;
                }
                a.get(if a.len() == 1 { 0 } else { j }).cloned()
            }
            Slice(x, lo, hi) => {
                let d = self.fold(x, None)?;
                let index = |e: &Option<Box<Expr>>, default| match e {
                    Some(a) => usize::try_from(self.fold(a, Some(&Ty::Idx))?.index()?).ok(),
                    None => Some(default),
                };
                let start = index(lo, 0)?;
                let end = index(hi, d.size()?)?;
                if start > end || end > d.size()? {
                    return None;
                }
                match d {
                    Datum::Text(s) => Some(Datum::Text(s.get(start..end)?.into())),
                    Datum::Array(t, a, _) => Some(Datum::Array(
                        t,
                        if a.len() == 1 {
                            a
                        } else {
                            a[start..end].to_vec()
                        },
                        end - start,
                    )),
                    _ => None,
                }
            }
            Or(x, h) => {
                let Statement::Eval(other) = &h.kind else {
                    return None;
                };
                self.fold(x, Some(&t))
                    .and_then(|v| v.convert(&t))
                    .or_else(|| self.fold(other, Some(&t)))
            }
            _ => None,
        }
    }
    pub(super) fn materialize(&mut self, d: Datum, p: usize) -> Result<Value> {
        let ty = d.ty();
        match d {
            Datum::Int(i, _) => literal(&i.unsigned_abs().to_string(), p, Some(&ty), i < 0),
            Datum::Index(i) => literal(&i.to_string(), p, Some(&ty), false),
            Datum::Bool(b) => Ok(Value {
                ty,
                c: b.to_string(),
            }),
            Datum::Text(s) => Ok(self.text_value(&s)),
            Datum::Record(_, fields, tag) => {
                let mut c = format!("(({}){{", ty.c());
                if let Some(i) = tag {
                    write!(c, ".tag={i},").unwrap()
                }
                for (i, x) in fields {
                    write!(c, ".f{i}={},", self.materialize(x, p)?.c).unwrap()
                }
                c.push_str("})");
                Ok(Value { ty, c })
            }
            Datum::Array(_, elements, n) => {
                let data = self.fresh();
                let elem = ty.inner().unwrap().c();
                if !elements.is_empty()
                    && elements.len() == n
                    && elements.iter().all(|e| {
                        matches!(
                            e,
                            Datum::Int(..) | Datum::Index(_) | Datum::Bool(_) | Datum::Text(_)
                        )
                    })
                {
                    let parts = elements
                        .into_iter()
                        .map(|d| self.materialize(d, p).map(|v| v.c))
                        .collect::<Result<Vec<_>>>()?;
                    self.line(format!(
                        "static const {elem} {data}[]={{ {} }};",
                        parts.join(",")
                    ));
                    let value = Value {
                        ty,
                        c: format!("((BattSlice){{(void*){data},UINT64_C({n})}})"),
                    };
                    self.facts.range(&len(&value), n as i128, n as i128);
                    return Ok(value);
                }
                self.line(format!("static {elem} *{data}; if (!{data}) {{ {data}=batt_static(ctx,UINT64_C({n}),sizeof({elem}));"));
                let repeated = elements.len() == 1 && n != 1;
                for (i, x) in elements.into_iter().enumerate() {
                    let v = self.materialize(x, p)?;
                    if repeated {
                        self.line(format!(
                            "for(size_t j=0;j<UINT64_C({n});j++){data}[j]={};",
                            v.c
                        ))
                    } else {
                        self.line(format!("{data}[{i}]={};", v.c))
                    }
                }
                self.line("}");
                let value = Value {
                    ty,
                    c: format!("((BattSlice){{{data},UINT64_C({n})}})"),
                };
                self.facts.range(&len(&value), n as i128, n as i128);
                Ok(value)
            }
        }
    }
}
