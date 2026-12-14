//! 入口から契約を解決し、各単位を検査して単一 C にまとめる。
use crate::ast::{Func, Parsed, Role};
use crate::{Diagnostic, lower, parser};
use std::collections::{BTreeMap, BTreeSet};
use std::fs;
use std::path::{Path, PathBuf};

type Result<T> = std::result::Result<T, String>;

struct File {
    path: PathBuf,
    source: String,
    ast: Parsed,
}

impl File {
    fn read(path: &Path, role: Role, module: &str) -> Result<Self> {
        let bytes = fs::read(path).map_err(|e| format!("{}: {e}", path.display()))?;
        let source = String::from_utf8(bytes).map_err(|e| {
            Diagnostic::new(
                e.utf8_error().valid_up_to(),
                "src.encoding",
                "invalid UTF-8 source",
            )
            .render(path, e.as_bytes())
        })?;
        let ast =
            parser::parse(&source, role, module).map_err(|e| e.render(path, source.as_bytes()))?;
        Ok(Self {
            path: path.into(),
            source,
            ast,
        })
    }

    fn error(&self, err: Diagnostic) -> String {
        err.render(&self.path, self.source.as_bytes())
    }
}

#[derive(Default)]
struct Unit {
    prototypes: BTreeMap<String, String>,
    bodies: BTreeMap<String, String>,
}

struct Project {
    root: PathBuf,
    contracts: BTreeMap<String, File>,
}

impl Project {
    fn new(root: &Path) -> Self {
        Self {
            root: root.into(),
            contracts: BTreeMap::new(),
        }
    }

    fn path(&self, id: &str, ext: &str) -> Result<PathBuf> {
        let mut path = self.root.clone();
        let mut parts = id.split('/').peekable();
        while let Some(part) = parts.next() {
            if parts.peek().is_none() {
                path.push(format!("{part}.{ext}"));
                break;
            }
            path.push(part);
            if !fs::symlink_metadata(&path).is_ok_and(|m| m.is_dir()) {
                return Err(format!(
                    "{}: expected a directory, symlinks are not allowed",
                    path.display()
                ));
            }
        }
        Ok(path)
    }

    fn require(&mut self, from: &File, stack: &mut BTreeSet<String>) -> Result<()> {
        for dep in from.ast.uses.values() {
            let id = &dep.id;
            if self.contracts.contains_key(id) {
                continue;
            }
            if !stack.insert(id.clone()) || stack.len() > 128 {
                return Err(from.error(Diagnostic::new(
                    dep.pos,
                    "module.cycle",
                    "cyclic or excessively deep contract dependency",
                )));
            }
            let path = self.path(id, "bh")?;
            if !fs::symlink_metadata(&path).is_ok_and(|m| m.is_file()) {
                return Err(from.error(Diagnostic::new(
                    dep.pos,
                    "module.contract",
                    format!("missing contract {}", path.display()),
                )));
            }
            let file = File::read(&path, Role::Contract, id)?;
            self.require(&file, stack)?;
            stack.remove(id);
            self.contracts.insert(id.clone(), file);
        }
        Ok(())
    }

    fn implementations(&self, id: &str) -> Result<Vec<File>> {
        let path = self.path(id, "bt")?;
        let error = |reason: &str| format!("{}: {reason}", path.display());
        let meta = match fs::symlink_metadata(&path) {
            Ok(m) => m,
            Err(e) if e.kind() == std::io::ErrorKind::NotFound => return Ok(Vec::new()),
            Err(e) => return Err(error(&e.to_string())),
        };
        let mut paths = vec![];
        if meta.is_file() {
            paths.push(path.clone());
        } else if meta.is_dir() {
            let list = fs::read_dir(&path)
                .map_err(|e| error(&format!("directory enumeration failed: {e}")))?;
            for entry in list {
                let entry =
                    entry.map_err(|e| error(&format!("directory enumeration failed: {e}")))?;
                let file = entry.path();
                if entry.file_name().as_encoded_bytes().starts_with(b".")
                    || file.extension().is_none_or(|e| e != "bt")
                {
                    continue;
                }
                let ty = entry
                    .file_type()
                    .map_err(|e| error(&format!("directory enumeration failed: {e}")))?;
                if ty.is_dir() {
                    continue;
                }
                if !ty.is_file() {
                    return Err(format!("{}: expected a regular file", file.display()));
                }
                paths.push(file);
            }
            if paths.is_empty() {
                return Err(error("empty implementation directory"));
            }
            paths.sort();
        } else {
            return Err(error("unexpected symlink or special file"));
        }
        paths
            .iter()
            .map(|p| File::read(p, Role::Implementation, id))
            .collect()
    }

    // 依存先については公開契約だけでこの単位を検査する。
    fn unit(&mut self, id: &str, files: &[File]) -> Result<Unit> {
        for file in files {
            self.require(file, &mut BTreeSet::new())?;
        }
        let mut signatures = BTreeMap::new();
        for header in self.contracts.values() {
            for f in &header.ast.funcs {
                if signatures.insert(f.name.id.clone(), f).is_some() {
                    return Err(header.error(Diagnostic::new(
                        f.name.pos,
                        "name.duplicate",
                        "duplicate exported name",
                    )));
                }
            }
        }

        let mut defs = BTreeSet::new();
        for file in files {
            for f in &file.ast.funcs {
                let key = &f.name.id;
                if !defs.insert(key.clone()) {
                    return Err(file.error(Diagnostic::new(
                        f.name.pos,
                        "name.duplicate",
                        "duplicate function",
                    )));
                }
                match signatures.get(key) {
                    Some(sig) if f.implementation && matches_signature(sig, f) => {}
                    None if !f.implementation => {
                        signatures.insert(key.clone(), f);
                    }
                    _ => {
                        return Err(file.error(Diagnostic::new(
                            f.name.pos,
                            "module.impl",
                            "implementation does not match contract",
                        )));
                    }
                }
            }
        }
        if let Some(header) = self.contracts.get(id) {
            for decl in &header.ast.funcs {
                if !defs.contains(&decl.name.id) {
                    return Err(header.error(Diagnostic::new(
                        decl.name.pos,
                        "module.missing",
                        "missing function implementation",
                    )));
                }
            }
        }

        let mut unit = Unit::default();
        for file in files {
            for f in &file.ast.funcs {
                let body = lower::compile(f, &signatures).map_err(|e| file.error(e))?;
                unit.prototypes
                    .insert(f.name.id.clone(), lower::prototype(f));
                unit.bodies.insert(f.name.id.clone(), body);
            }
        }
        Ok(unit)
    }
}

fn matches_signature(a: &Func, b: &Func) -> bool {
    a.ret == b.ret
        && a.params
            .iter()
            .map(|p| &p.1)
            .eq(b.params.iter().map(|p| &p.1))
}

pub fn compile(path: &Path) -> Result<(String, Vec<PathBuf>)> {
    if !fs::symlink_metadata(path).is_ok_and(|m| m.is_file()) {
        return Err(format!("{}: expected a regular entry file", path.display()));
    }
    let mut project = Project::new(path.parent().unwrap_or(Path::new(".")));
    let entry = File::read(path, Role::Main, "")?;
    let mut inputs = vec![path.to_owned()];
    let mut units = BTreeMap::new();
    units.insert(String::new(), project.unit("", &[entry])?);
    while let Some(id) = project
        .contracts
        .keys()
        .find(|id| !units.contains_key(*id))
        .cloned()
    {
        let files = project.implementations(&id)?;
        inputs.extend(files.iter().map(|file| file.path.clone()));
        let unit = project.unit(&id, &files)?;
        units.insert(id, unit);
    }
    let mut output = String::from("#include <batt_cli.h>\n\n");
    for unit in units.values() {
        for proto in unit.prototypes.values() {
            output.push_str(proto);
            output.push_str(";\n");
        }
    }
    for unit in units.values() {
        for body in unit.bodies.values() {
            output.push_str(body);
        }
    }
    inputs.extend(project.contracts.values().map(|file| file.path.clone()));
    Ok((output, inputs))
}

#[cfg(test)]
mod tests {
    use super::*;
    #[test]
    fn independent_of_dependencies_implementations() {
        let cases = Path::new(env!("CARGO_MANIFEST_DIR")).join("../cases/modules");
        let mut bodies = vec![];
        for name in ["no-impl", "mismatch", "folder", "mutual"] {
            let dir = cases.join(name);
            let mut project = Project::new(&dir);
            let file = File::read(&dir.join("main.bt"), Role::Main, "").unwrap();
            let unit = project.unit("", &[file]).unwrap();
            bodies.push(unit.bodies["main"].clone());
        }
        assert!(bodies.windows(2).all(|p| p[0] == p[1]));
    }
}
