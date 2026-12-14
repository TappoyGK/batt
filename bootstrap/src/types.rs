//! 値として埋め込む型だけを依存順に配置する。ポインターの先は前方宣言で足りる。
use crate::Diagnostic;
use crate::ast::*;
use std::collections::{BTreeMap, BTreeSet};
use std::fmt::Write;

#[derive(Default)]
pub struct Types {
    pub items: BTreeMap<String, Data>,
    public: BTreeSet<String>,
    pub public_constants: BTreeSet<String>,
    pub lists: BTreeMap<String, Ty>,
    pub constants: BTreeMap<String, (Option<Ty>, Expr)>,
}
impl Types {
    pub fn standard() -> Self {
        let mut out = Self::default();
        let fields = [
            "InvalidPath",
            "InvalidUtf8",
            "Io",
            "Spawn",
            "Wait",
            "InvalidArgument",
        ]
        .into_iter()
        .map(|id| {
            (
                Name {
                    pos: 0,
                    id: id.into(),
                },
                Ty::Void,
            )
        })
        .collect();
        out.insert(
            &Data {
                name: Name {
                    id: "CliError".into(),
                    pos: 0,
                },
                base: Some(Ty::U8),
                fields,
            },
            true,
        )
        .unwrap();
        for (id, fields) in [
            ("Exit", vec![("Code", Ty::U8), ("Signal", Ty::U8)]),
            (
                "DirKind",
                vec![
                    ("File", Ty::Void),
                    ("Directory", Ty::Void),
                    ("Symlink", Ty::Void),
                    ("Other", Ty::Void),
                ],
            ),
            (
                "DirEntry",
                vec![("name", Ty::Text), ("kind", Ty::Data("DirKind".into()))],
            ),
            ("Utf8Error", vec![("Invalid", Ty::Idx)]),
        ] {
            out.synthetic(id, fields, id != "DirEntry")
        }
        out
    }
    pub fn synthetic(&mut self, id: &str, fields: Vec<(&str, Ty)>, enumeration: bool) {
        let fields = fields
            .into_iter()
            .map(|(s, t)| {
                (
                    Name {
                        id: s.into(),
                        pos: 0,
                    },
                    t,
                )
            })
            .collect();
        self.insert(
            &Data {
                name: Name {
                    id: id.to_string(),
                    pos: 0,
                },
                fields,
                base: enumeration.then_some(Ty::U8),
            },
            true,
        )
        .unwrap();
    }
    pub fn carries(&self, t: &Ty) -> bool {
        self.contains(t, false, &mut BTreeSet::new())
    }
    pub fn writable(&self, t: &Ty) -> bool {
        self.contains(t, true, &mut BTreeSet::new())
    }
    fn contains(&self, t: &Ty, write: bool, seen: &mut BTreeSet<String>) -> bool {
        match t {
            Ty::Ptr(w, _) | Ty::Slice(w, _) => !write || *w,
            Ty::Data(id) if seen.insert(id.clone()) => {
                self.lists.contains_key(id)
                    || self.items.get(id).is_some_and(|d| {
                        d.fields.iter().any(|(_, t)| self.contains(t, write, seen))
                    })
            }
            Ty::Text | Ty::Buffer | Ty::Item(..) => !write,
            _ => false,
        }
    }
    pub fn insert(&mut self, d: &Data, public: bool) -> Result<()> {
        if self.items.contains_key(&d.name.id) {
            return Err(Diagnostic::declaration(
                d.name.pos,
                "decl.duplicate",
                "duplicate type declaration",
            ));
        }
        if public {
            self.public.insert(d.name.id.clone());
        }
        self.items.insert(d.name.id.clone(), d.clone());
        Ok(())
    }
    pub fn get(&self, t: &Ty, module: &str, p: usize) -> Result<&Data> {
        if let Ty::Data(id) = t {
            let own = id.rsplit_once("::").map_or("", |x| x.0) == module;
            if let Some(d) = self.items.get(id)
                && (own || self.public.contains(id))
            {
                return Ok(d);
            }
            return Err(Diagnostic::new(
                p,
                if own { "type.name" } else { "module.qualified" },
                format!("unknown type '{id}'"),
            ));
        }
        Err(Diagnostic::new(
            p,
            "struct.access",
            "expected a struct or enum",
        ))
    }
    pub fn visible(&self, t: &Ty, public: bool) -> bool {
        if !public {
            return true;
        }
        match t {
            Ty::Data(id) => self.public.contains(id) || self.lists.contains_key(id),
            Ty::Ptr(_, x) | Ty::Slice(_, x) => self.visible(x, public),
            _ => true,
        }
    }
    pub fn check(&self, t: &Ty, module: &str, p: usize) -> Result<()> {
        if let Some(inner) = t.inner() {
            if inner == &Ty::Cli && matches!(t, Ty::Ptr(true, _)) {
                return Ok(());
            }
            if inner.forbidden() {
                return Err(Diagnostic::declaration(
                    p,
                    "cli.capability",
                    "invalid reference target",
                ));
            }
            return self.check(inner, module, p);
        }
        if matches!(t,Ty::Data(id) if self.lists.contains_key(id)) {
            return Ok(());
        }
        if matches!(t, Ty::Data(_)) {
            self.get(t, module, p)
                .map_err(|e| e.at(crate::Stage::Declaration))?;
        }
        Ok(())
    }
    pub fn layout(&self) -> std::result::Result<String, (String, Diagnostic)> {
        let mut out = String::new();
        for id in self.items.keys() {
            let c = Ty::Data(id.clone()).c();
            writeln!(out, "typedef struct {c} {c};").unwrap();
        }
        let mut done = BTreeSet::new();
        for id in self.items.keys() {
            self.emit(id, &mut done, &mut vec![], &mut out)?;
        }
        let mut built = BTreeSet::new();
        loop {
            let before = built.len();
            for (id, d) in &self.items {
                let possible = |(_, t): &(Name, Ty)| {
                    let mut ty = t;
                    while let Ty::Ptr(_, u) | Ty::Item(_, u) = ty {
                        ty = u
                    }
                    !matches!(ty,Ty::Data(k) if self.items.contains_key(k)&&!built.contains(k))
                };
                if if d.base.is_some() {
                    d.fields.iter().any(possible)
                } else {
                    d.fields.iter().all(possible)
                } {
                    built.insert(id.clone());
                }
            }
            if before == built.len() {
                break;
            }
        }
        if let Some((id, d)) = self.items.iter().find(|(id, _)| !built.contains(*id)) {
            return Err((
                id.clone(),
                Diagnostic::declaration(
                    d.name.pos,
                    "arena.recursive-struct",
                    "this type has no finite initializer",
                ),
            ));
        }
        Ok(out)
    }
    fn emit<'a>(
        &'a self,
        id: &'a str,
        done: &mut BTreeSet<&'a str>,
        stack: &mut Vec<&'a str>,
        out: &mut String,
    ) -> std::result::Result<(), (String, Diagnostic)> {
        if done.contains(id) {
            return Ok(());
        }
        if let Some(i) = stack.iter().position(|s| *s == id) {
            let first = *stack[i..]
                .iter()
                .min_by_key(|s| self.items[**s].name.pos)
                .unwrap();
            return Err((
                first.into(),
                Diagnostic::declaration(
                    self.items[first].name.pos,
                    "struct.recursion",
                    "recursive value needs a reference",
                ),
            ));
        }
        let d = &self.items[id];
        stack.push(id);
        for (_, ty) in &d.fields {
            let mut ty = ty;
            while let Ty::Item(_, inner) = ty {
                ty = inner
            }
            if let Ty::Data(next) = ty
                && self.items.contains_key(next)
            {
                self.emit(next, done, stack, out)?;
            }
        }
        stack.pop();
        let c = Ty::Data(id.to_owned()).c();
        writeln!(out, "struct {c} {{").unwrap();
        if let Some(base) = &d.base {
            writeln!(out, "    {} tag;", base.c()).unwrap();
            if !d.plain() {
                out.push_str("    union {\n");
            }
        }
        for (i, (_, t)) in d.fields.iter().enumerate() {
            if *t != Ty::Void {
                writeln!(out, "    {} f{i};", t.c()).unwrap();
            }
        }
        if d.base.is_some() && !d.plain() {
            out.push_str("    };\n");
        }
        out.push_str("};\n");
        done.insert(id);
        Ok(())
    }
}
