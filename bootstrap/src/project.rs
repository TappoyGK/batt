//! 入口から契約を解決し、各単位を検査して単一 C にまとめる。
use crate::ast::{Func, Parsed, Role, Ty, qualify};
use crate::types::Types;
use crate::{Diagnostic, Stage, lower, parser};
use std::collections::{BTreeMap, BTreeSet, HashMap, HashSet, VecDeque};
use std::ffi::OsString;
use std::fs;
use std::path::{Path, PathBuf};

type Result<T> = std::result::Result<T, String>;

struct File {
    path: PathBuf,
    source: String,
    ast: Parsed,
    role: Role,
    module: String,
    incomplete: bool,
}

// [diagnostic.stage]、[module.diagnostics]。入口は各段階で最後に置く。
#[derive(Default)]
struct Diagnostics {
    first: Option<Problem>,
}

#[derive(PartialEq, Eq, PartialOrd, Ord)]
struct Order {
    stage: Stage,
    entry: bool,
    module: String,
    implementation: bool,
    path: PathBuf,
    offset: usize,
}

struct Problem {
    order: Order,
    rendered: String,
}

impl Diagnostics {
    fn record(&mut self, file: &File, error: Diagnostic) {
        let order = Order {
            stage: error.stage,
            entry: file.role == Role::Main,
            module: file.module.clone(),
            implementation: file.role == Role::Implementation,
            path: file.path.clone(),
            offset: error.offset,
        };
        if self.first.as_ref().is_none_or(|p| order < p.order) {
            self.first = Some(Problem {
                order,
                rendered: error.render(&file.path, file.source.as_bytes()),
            });
        }
    }
}

impl File {
    fn read(
        root: &Path,
        path: &Path,
        role: Role,
        module: &str,
        errors: &mut Diagnostics,
        item: Option<Ty>,
    ) -> Result<Self> {
        let bytes = fs::read(path).map_err(|e| format!("{}: {e}", path.display()))?;
        let display = if role == Role::Main {
            path
        } else {
            path.strip_prefix(root).unwrap_or(path)
        };
        let (source, encoding) = match String::from_utf8(bytes) {
            Ok(s) => (s, None),
            Err(e) => {
                let pos = e.utf8_error().valid_up_to();
                (
                    String::from_utf8_lossy(e.as_bytes()).into_owned(),
                    Some(Diagnostic::lexical(
                        pos,
                        "src.encoding",
                        "invalid UTF-8 source",
                    )),
                )
            }
        };
        let (ast, mut diagnostics) = if item.is_none() {
            parser::parse(&source, role, module)
        } else {
            parser::parse_instance(&source, role, module, item)
        };
        if let Some(e) = encoding {
            diagnostics.insert(0, e);
        }
        let file = Self {
            path: display.to_owned(),
            source,
            ast,
            role,
            module: module.into(),
            incomplete: !diagnostics.is_empty(),
        };
        for e in diagnostics {
            errors.record(&file, e);
        }
        Ok(file)
    }
}

#[derive(Default)]
struct Unit {
    prototypes: BTreeMap<String, String>,
    bodies: BTreeMap<String, String>,
}

// ファイルシステムが大文字小文字を区別しない場合も、各成分の綴りを照合する。
// 同じ親を持つ多数の契約に対し、列挙は一度だけでよい。
#[derive(Default)]
struct DirectoryCache(HashMap<PathBuf, HashSet<OsString>>);

impl DirectoryCache {
    fn contains(&mut self, path: &Path) -> Result<bool> {
        let dir = path.parent().unwrap_or(Path::new(""));
        if !self.0.contains_key(dir) {
            let base = if dir.as_os_str().is_empty() {
                Path::new(".")
            } else {
                dir
            };
            let list = fs::read_dir(base)
                .and_then(|entries| entries.map(|entry| entry.map(|e| e.file_name())).collect())
                .map_err(|e| format!("{}: directory enumeration failed: {e}", base.display()))?;
            self.0.insert(dir.to_owned(), list);
        }
        Ok(path
            .file_name()
            .is_some_and(|name| self.0[dir].contains(name)))
    }

    fn contract(&mut self, root: &Path, id: &str) -> Result<Option<PathBuf>> {
        let mut path = root.to_owned();
        let mut parts = id.split('/').peekable();
        while let Some(part) = parts.next() {
            path.push(part);
            let last = parts.peek().is_none();
            if last {
                path.set_extension("bh");
            }
            if !self.contains(&path)? {
                return Ok(None);
            }
            let meta =
                fs::symlink_metadata(&path).map_err(|e| format!("{}: {e}", path.display()))?;
            if !(if last { meta.is_file() } else { meta.is_dir() }) {
                return Ok(None);
            }
        }
        Ok(Some(path))
    }
}

#[derive(Default)]
struct Project {
    types: Types,
    contracts: BTreeMap<String, File>,
    implementations: BTreeMap<String, Vec<File>>,
}

impl Project {
    // 公開名の重複は契約の読込時にだけ調べる。
    fn register(&mut self, header: File, errors: &mut Diagnostics) {
        let mut seen = BTreeSet::new();
        for f in &header.ast.funcs {
            if !seen.insert(&f.name.id) {
                errors.record(
                    &header,
                    Diagnostic::declaration(
                        f.name.pos,
                        "decl.duplicate",
                        "duplicate exported name",
                    ),
                );
            }
        }
        self.contracts.insert(header.module.clone(), header);
    }

    fn load(entry: &Path, errors: &mut Diagnostics) -> Result<Self> {
        let root = entry.parent().unwrap_or(Path::new(""));
        let mut dirs = DirectoryCache::default();
        let mut project = Self::default();
        let main = File::read(root, entry, Role::Main, "", errors, None)?;
        if dirs.contains(&entry.with_extension("bh"))? {
            errors.record(
                &main,
                Diagnostic::declaration(0, "module.entry", "the entry file cannot have a contract"),
            );
        }
        let entry_id = entry.file_stem().and_then(|name| name.to_str());
        // 利用側を先に読み、実装からの相互参照でも各論理パスを一度だけ処理する。
        let mut queue = VecDeque::from([main]);
        let mut types = Types::standard();
        let mut visited = HashSet::new();
        let mut parents = BTreeMap::<String, String>::new();
        while let Some(file) = queue.pop_front() {
            for dep in file.ast.uses.values() {
                let id = &dep.id;
                if Some(id.as_str()) == entry_id {
                    let rule = if file.role == Role::Main {
                        "module.use-unique"
                    } else {
                        "module.entry"
                    };
                    errors.record(
                        &file,
                        Diagnostic::declaration(dep.pos, rule, "cannot import the entry module"),
                    );
                    continue;
                }
                if visited.contains(id) {
                    continue;
                }
                if dep.path.starts_with("std:") {
                    if let Some(t) = &dep.item {
                        if dep.path == "std:list" {
                            types.lists.insert(qualify(id, "List"), t.clone());
                        } else {
                            types.synthetic(
                                &qualify(id, "Option"),
                                vec![("None", Ty::Void), ("Some", t.clone())],
                                true,
                            )
                        }
                        visited.insert(id.clone());
                    } else {
                        errors.record(
                            &file,
                            Diagnostic::declaration(dep.pos, "module.argument", "expected Item"),
                        )
                    }
                    continue;
                }
                if dep.item.is_some() {
                    let mut cursor = file.module.as_str();
                    let mut cycle = false;
                    while !cursor.is_empty() && cursor.contains('<') {
                        if cursor.split('<').next() == Some(dep.path.as_str()) {
                            errors.record(
                                &file,
                                Diagnostic::declaration(
                                    dep.pos,
                                    "module.use-cycle",
                                    "recursive module instantiation",
                                ),
                            );
                            cycle = true;
                            break;
                        }
                        cursor = parents.get(cursor).map_or("", String::as_str)
                    }
                    if cycle {
                        continue;
                    }
                    parents.insert(id.clone(), file.module.clone());
                }
                let Some(path) = dirs.contract(root, &dep.path)? else {
                    errors.record(
                        &file,
                        Diagnostic::declaration(
                            dep.pos,
                            "module.files",
                            format!("missing contract {id}.bh"),
                        ),
                    );
                    continue;
                };
                visited.insert(id.clone());
                let header = File::read(root, &path, Role::Contract, id, errors, dep.item.clone())?;
                if header.ast.param != dep.item.is_some() {
                    errors.record(
                        &file,
                        Diagnostic::declaration(
                            dep.pos,
                            "module.argument",
                            "type argument does not match module declaration",
                        ),
                    )
                }
                queue.push_back(header);
                let path = path.with_extension("bt");
                project.implementations.entry(id.clone()).or_default();
                if dirs.contains(&path)? {
                    for p in implementation_paths(&path)? {
                        queue.push_back(File::read(
                            root,
                            &p,
                            Role::Implementation,
                            id,
                            errors,
                            dep.item.clone(),
                        )?);
                    }
                }
            }
            if file.role == Role::Contract {
                project.register(file, errors);
            } else {
                project
                    .implementations
                    .entry(file.module.clone())
                    .or_default()
                    .push(file);
            }
        }
        project.check_cycles(errors);

        let files = || {
            project
                .contracts
                .values()
                .chain(project.implementations.values().flatten())
        };
        for file in files() {
            for (n, ty, x) in &file.ast.constants {
                if file.role == Role::Contract {
                    types.public_constants.insert(n.id.clone());
                }
                if types
                    .constants
                    .insert(n.id.clone(), (ty.clone(), x.clone()))
                    .is_some()
                {
                    errors.record(
                        file,
                        Diagnostic::declaration(n.pos, "decl.duplicate", "duplicate constant"),
                    )
                }
            }
            for d in &file.ast.types {
                if let Err(err) = types.insert(d, file.role == Role::Contract) {
                    errors.record(file, err);
                }
            }
        }
        for file in files() {
            let public = file.role == Role::Contract;
            let check_type = |t: &Ty, p| -> crate::ast::Result<()> {
                types.check(t, &file.module, p)?;
                if !types.visible(t, public) {
                    return Err(Diagnostic::declaration(
                        p,
                        "module.bh-items",
                        "contract references a private type",
                    ));
                }
                Ok(())
            };
            for (n, ty, _) in &file.ast.constants {
                if let Some(t) = ty
                    && let Err(err) = check_type(t, n.pos)
                {
                    errors.record(file, err)
                }
            }
            for import in file.ast.uses.values() {
                if let Some(t) = &import.item
                    && check_type(t, import.pos).is_err()
                {
                    errors.record(
                        file,
                        Diagnostic::declaration(
                            import.pos,
                            "module.argument",
                            "unknown type argument",
                        ),
                    )
                }
            }
            for d in &file.ast.types {
                for (n, t) in &d.fields {
                    if t.forbidden() && *t != Ty::Void {
                        errors.record(
                            file,
                            Diagnostic::declaration(
                                n.pos,
                                "cli.capability",
                                "Cli cannot be stored",
                            ),
                        )
                    }
                    if let Err(err) = check_type(t, n.pos) {
                        errors.record(file, err);
                    }
                }
            }
            for f in &file.ast.funcs {
                if f.method.is_some() {
                    let (id, name) = f.name.id.rsplit_once('.').unwrap();
                    match types.items.get(id) {
                        Some(d)
                            if !matches!(
                                id,
                                "CliError" | "Utf8Error" | "DirKind" | "DirEntry" | "Exit"
                            ) =>
                        {
                            if d.fields.iter().any(|(n, _)| n.id == name) {
                                errors.record(
                                    file,
                                    Diagnostic::declaration(
                                        f.name.pos,
                                        "method.name",
                                        "method conflicts with a field",
                                    ),
                                )
                            }
                        }
                        _ => errors.record(
                            file,
                            Diagnostic::declaration(
                                f.name.pos,
                                "method.target-type",
                                "expected a local struct or enum",
                            ),
                        ),
                    }
                }
                if f.ret != Ty::Void && f.ret.forbidden() {
                    errors.record(
                        file,
                        Diagnostic::declaration(f.name.pos, "cli.capability", "cannot return Cli"),
                    )
                }
                for (n, t) in &f.params {
                    if t.forbidden() && *t != Ty::Ptr(true, Box::new(Ty::Cli)) {
                        errors.record(
                            file,
                            Diagnostic::declaration(
                                n.pos,
                                if *t == Ty::Void {
                                    "type.void"
                                } else {
                                    "cli.capability"
                                },
                                "invalid parameter type",
                            ),
                        )
                    }
                    if let Err(err) = check_type(t, n.pos) {
                        errors.record(file, err);
                    }
                }
                if let Err(err) = check_type(&f.ret, f.name.pos) {
                    errors.record(file, err);
                }
                if let Some(t) = &f.err
                    && !types
                        .get(t, &file.module, f.name.pos)
                        .is_ok_and(|d| d.base.is_some())
                {
                    errors.record(
                        file,
                        Diagnostic::declaration(
                            f.name.pos,
                            "err.fn-return",
                            "the error type must be an enum",
                        ),
                    );
                }
            }
        }
        project.types = types;
        Ok(project)
    }

    // 契約の強連結成分を反復 DFS で求める。閉路を発見した順に依存せず、
    // 同じ成分内のすべての辺から診断位置を選ぶ。
    fn check_cycles(&self, errors: &mut Diagnostics) {
        let mut graph = BTreeMap::<&str, Vec<&str>>::new();
        let mut reverse = BTreeMap::<&str, Vec<&str>>::new();
        for (id, file) in &self.contracts {
            for dep in file
                .ast
                .uses
                .values()
                .filter(|d| self.contracts.contains_key(&d.id))
            {
                graph.entry(id).or_default().push(&dep.id);
                reverse.entry(&dep.id).or_default().push(id);
            }
        }
        for (id, files) in &self.implementations {
            if !id.contains('<') {
                continue;
            }
            for file in files {
                for d in file
                    .ast
                    .uses
                    .values()
                    .filter(|d| d.item.is_some() && self.contracts.contains_key(&d.id))
                {
                    graph.entry(id).or_default().push(&d.id);
                    reverse.entry(&d.id).or_default().push(id);
                }
            }
        }
        let mut seen = HashSet::new();
        let mut order = vec![];
        for &root in graph.keys() {
            let mut todo = vec![(root, false)];
            while let Some((id, done)) = todo.pop() {
                if done {
                    order.push(id)
                } else if seen.insert(id) {
                    todo.push((id, true));
                    if let Some(next) = graph.get(id) {
                        todo.extend(next.iter().map(|&n| (n, false)));
                    }
                }
            }
        }
        let mut component = HashMap::new();
        for root in order.into_iter().rev() {
            let mut todo = vec![root];
            while let Some(id) = todo.pop() {
                if let std::collections::hash_map::Entry::Vacant(slot) = component.entry(id) {
                    slot.insert(root);
                    if let Some(next) = reverse.get(id) {
                        todo.extend(next)
                    }
                }
            }
        }
        for &id in graph.keys() {
            for part in self.implementations.get(id).into_iter().flatten() {
                if id.contains('<') {
                    for d in part.ast.uses.values().filter(|d| d.item.is_some()) {
                        if component.get(id) == component.get(d.id.as_str()) {
                            errors.record(
                                part,
                                Diagnostic::declaration(
                                    d.pos,
                                    "module.use-cycle",
                                    "cyclic generic module dependency",
                                ),
                            )
                        }
                    }
                }
            }
            let file = &self.contracts[id];
            for dep in file.ast.uses.values() {
                if component.get(id) == component.get(dep.id.as_str()) {
                    errors.record(
                        file,
                        Diagnostic::declaration(
                            dep.pos,
                            "module.use-cycle",
                            "cyclic contract dependency",
                        ),
                    );
                }
            }
        }
    }

    // 依存先の実装を参照せず、自契約と直接 use した契約だけを登録する。
    fn signatures<'a>(&'a self, id: &str, files: &[File]) -> BTreeMap<String, &'a Func> {
        let mut signatures = BTreeMap::new();
        let mut seen = HashSet::new();
        let imports = files
            .iter()
            .flat_map(|file| file.ast.uses.values().map(|d| d.id.as_str()));
        for module in std::iter::once(id).chain(imports) {
            if seen.insert(module)
                && let Some(header) = self.contracts.get(module)
            {
                for f in &header.ast.funcs {
                    signatures.insert(f.name.id.clone(), f);
                }
            }
        }
        signatures
    }

    fn unit(&self, id: &str, files: &[File], errors: &mut Diagnostics) -> Unit {
        let mut signatures = self.signatures(id, files);
        let header = self.contracts.get(id);
        let mut defs = BTreeSet::new();
        for file in files {
            for f in &file.ast.funcs {
                let key = &f.name.id;
                if !defs.insert(key) {
                    let (pos, rule) = if let Some(pos) = f.implementation {
                        (pos, "module.impl-fn")
                    } else if key == "main" {
                        (f.name.pos, "prog.main")
                    } else {
                        (f.name.pos, "decl.duplicate")
                    };
                    errors.record(
                        file,
                        Diagnostic::declaration(pos, rule, "duplicate function"),
                    );
                    continue;
                }
                match (signatures.get(key), f.implementation) {
                    (Some(sig), Some(_)) if matches_signature(sig, f) => {}
                    (None, None) => {
                        signatures.insert(key.clone(), f);
                    }
                    (None, Some(pos)) => errors.record(
                        file,
                        Diagnostic::declaration(
                            pos,
                            "module.impl-fn",
                            "no matching public declaration",
                        ),
                    ),
                    _ => errors.record(
                        file,
                        Diagnostic::declaration(
                            f.name.pos,
                            "module.impl-fn",
                            "implementation does not match contract",
                        ),
                    ),
                }
            }
        }
        if let Some(header) = header
            && !files.iter().any(|file| file.incomplete)
        {
            for decl in &header.ast.funcs {
                if !defs.contains(&decl.name.id) {
                    errors.record(
                        header,
                        Diagnostic::declaration(
                            decl.name.pos,
                            "module.impl-fn",
                            "missing function implementation",
                        ),
                    );
                }
            }
        }
        for file in files.iter().chain(header) {
            for (alias, dep) in &file.ast.uses {
                if signatures.contains_key(&qualify(id, alias)) {
                    errors.record(
                        file,
                        Diagnostic::declaration(
                            dep.alias_pos,
                            "module.use-unique",
                            "module alias conflicts with a top-level declaration",
                        ),
                    );
                }
            }
        }
        if let Some(header) = header {
            for f in &header.ast.funcs {
                if let Err(e) = lower::check_names(f, &signatures) {
                    errors.record(header, e);
                }
            }
        }
        let mut unit = Unit::default();
        let mut summaries = BTreeMap::new();
        loop {
            let mut changed = false;
            for file in files {
                let name = if file.role == Role::Main {
                    file.path.file_name().unwrap().to_string_lossy()
                } else {
                    file.path.to_string_lossy()
                };
                for f in &file.ast.funcs {
                    if f.implementation.is_some() || f.name.id == "main" {
                        continue;
                    }
                    let ctx = lower::Context {
                        types: &self.types,
                        source: &file.source,
                        file: &name,
                        summaries: &summaries,
                    };
                    if let Ok(out) = lower::compile(f, &signatures, &ctx) {
                        let current = summaries
                            .entry(f.name.id.clone())
                            .or_insert_with(lower::Summary::default);
                        let count = current.stores.len() + current.returns.len();
                        current.stores.extend(out.summary.stores);
                        current.returns.extend(out.summary.returns);
                        changed |= count != current.stores.len() + current.returns.len()
                    }
                }
            }
            if !changed {
                break;
            }
        }
        for file in files.iter().chain(header) {
            let name = if file.role == Role::Main {
                file.path.file_name().unwrap().to_string_lossy()
            } else {
                file.path.to_string_lossy()
            };
            let ctx = lower::Context {
                types: &self.types,
                source: &file.source,
                file: &name,
                summaries: &summaries,
            };
            let mut warnings = vec![];
            for (n, _, _) in &file.ast.constants {
                if let Err(e) = lower::check_constant(n, &signatures, &ctx) {
                    errors.record(file, e)
                }
            }
            if file.role == Role::Contract {
                continue;
            }
            for (i, (a, b, n)) in file.ast.allows.iter().enumerate() {
                if file.ast.allows[..i]
                    .iter()
                    .any(|(c, d, m)| m.id == n.id && a < d && c < b)
                {
                    errors.record(
                        file,
                        Diagnostic::new(
                            n.pos,
                            "allow.rule-check",
                            "duplicate or nested suppression",
                        ),
                    )
                }
            }
            for f in &file.ast.funcs {
                match lower::compile(f, &signatures, &ctx) {
                    Ok(out) => {
                        unit.prototypes
                            .insert(f.name.id.clone(), lower::prototype(f));
                        unit.bodies.insert(f.name.id.clone(), out.body);
                        warnings.extend(out.warnings)
                    }
                    Err(e) => errors.record(file, e),
                }
            }
            for (a, b, rule) in &file.ast.allows {
                let count = warnings.len();
                warnings.retain(|w| w.offset < *a || w.offset >= *b || w.code != rule.id);
                if count == warnings.len() {
                    errors.record(
                        file,
                        Diagnostic::new(
                            rule.pos,
                            "allow.rule-check",
                            "unknown, repeated or unused warning suppression",
                        ),
                    )
                }
            }
            for w in warnings {
                eprintln!("{}", w.render(&file.path, file.source.as_bytes()))
            }
        }
        unit
    }
}

fn implementation_paths(path: &Path) -> Result<Vec<PathBuf>> {
    let error = |reason: &str| format!("{}: {reason}", path.display());
    let meta = fs::symlink_metadata(path).map_err(|e| error(&e.to_string()))?;
    let mut paths = vec![];
    if meta.is_file() {
        paths.push(path.to_owned());
    } else if meta.is_dir() {
        let list =
            fs::read_dir(path).map_err(|e| error(&format!("directory enumeration failed: {e}")))?;
        for entry in list {
            let entry = entry.map_err(|e| error(&format!("directory enumeration failed: {e}")))?;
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

    Ok(paths)
}

fn matches_signature(a: &Func, b: &Func) -> bool {
    a.method == b.method
        && a.ret == b.ret
        && a.err == b.err
        && a.params
            .iter()
            .map(|(n, t)| (&n.id, t))
            .eq(b.params.iter().map(|(n, t)| (&n.id, t)))
}

pub fn compile(path: &Path) -> Result<(String, Vec<PathBuf>)> {
    if !fs::symlink_metadata(path).is_ok_and(|m| m.is_file()) {
        return Err(format!("{}: expected a regular entry file", path.display()));
    }
    let mut errors = Diagnostics::default();
    let project = Project::load(path, &mut errors)?;
    let root = path.parent().unwrap_or(Path::new(""));
    let mut inputs = vec![path.to_owned()];
    let mut units = BTreeMap::new();
    for (id, files) in &project.implementations {
        if !id.is_empty() {
            inputs.extend(files.iter().map(|file| root.join(&file.path)));
        }
        units.insert(id, project.unit(id, files, &mut errors));
    }
    let layout = project.types.layout().unwrap_or_else(|(id, e)| {
        if let Some(file) = project
            .contracts
            .values()
            .chain(project.implementations.values().flatten())
            .find(|f| f.ast.types.iter().any(|t| t.name.id == id))
        {
            errors.record(file, e)
        }
        String::new()
    });
    if let Some(first) = errors.first {
        return Err(first.rendered);
    }
    let mut output = String::from("#include <batt_cli.h>\n\n");
    output.push_str(&layout);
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
    output.push_str("\nuint8_t batt_main(BattCtx *ctx, BattCli *io, BattArgs args) {\n    bool failed = false; t_CliError err = {0};\n    uint8_t code = batt_entry(ctx, io, args, &failed, &err);\n    return failed ? 1 : code;\n}\n");
    inputs.extend(project.contracts.values().map(|file| root.join(&file.path)));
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
            let mut errors = Diagnostics::default();
            let project = Project::load(&dir.join("main.bt"), &mut errors).unwrap();
            let files = &project.implementations[""];
            let signatures = project.signatures("", files);
            assert_eq!(signatures.len(), 1);
            assert!(signatures.contains_key("math::inc"));
            let unit = project.unit("", files, &mut errors);
            assert!(errors.first.is_none());
            bodies.push(unit.bodies["main"].clone());
        }
        assert!(bodies.windows(2).all(|p| p[0] == p[1]));
    }
}
