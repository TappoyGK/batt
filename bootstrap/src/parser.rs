//! 字句列を宣言・文・式に分ける。改行、リストの末尾、名前、演算子の優先順位を検査する。
use crate::ast::*;
use crate::lexer::{Kind, Lexer, Token, is_comparison};
use crate::{Diagnostic, Stage};

struct Parser<'a> {
    src: &'a str,
    prev: usize,
    prev_end: usize,
    lexer: Lexer<'a>,
    token: Token<'a>,
    depth: usize,
    peak: usize,
    diagnostics: Vec<Diagnostic>,
    module: &'a str,
    role: Role,
    item: Option<Ty>,
    allows: Vec<(usize, usize, Name)>,
    condition: bool,
    parens: usize,
    uses: std::collections::BTreeMap<String, Import>,
}

// 途中で構文違反があっても、読めた use から独立した診断を集める。
pub fn parse(source: &str, role: Role, module: &str) -> (Parsed, Vec<Diagnostic>) {
    parse_instance(source, role, module, None)
}
pub fn parse_instance(
    source: &str,
    role: Role,
    module: &str,
    item: Option<Ty>,
) -> (Parsed, Vec<Diagnostic>) {
    let mut lexer = Lexer::new(source);
    let token = match lexer.next() {
        Ok(token) => token,
        Err(e) => return (Parsed::default(), vec![e]),
    };
    let mut p = Parser {
        src: source,
        prev: 0,
        prev_end: 0,
        lexer,
        token,
        depth: 0,
        peak: 0,
        diagnostics: vec![],
        module,
        role,
        item,
        allows: vec![],
        condition: false,
        parens: 0,
        uses: Default::default(),
    };
    let mut ast = Parsed::default();
    if let Err(e) = p.file(&mut ast) {
        let scan = e.stage != Stage::Lexical;
        p.diagnostics.push(e);
        if scan {
            loop {
                match p.lexer.next() {
                    Ok(token) if token.kind != Kind::End => {}
                    Ok(_) => break,
                    Err(e) => {
                        p.diagnostics.push(e);
                        break;
                    }
                }
            }
        }
    }
    ast.uses = p.uses;
    ast.allows = p.allows;
    (ast, p.diagnostics)
}

impl<'a> Parser<'a> {
    fn file(&mut self, ast: &mut Parsed) -> Result<()> {
        if self.role == Role::Main {
            for part in ["platform", "std", ":", "cli"] {
                self.need(part, "prog.platform")?;
            }
            self.sep(false)?;
        }
        while self.eat("use")? {
            self.import()?;
            self.sep(false)?;
        }
        while self.token.kind != Kind::End {
            if self.eat("param")? {
                if self.role != Role::Contract || ast.param {
                    return Err(self.error("module.param", "expected one public type parameter"));
                }
                self.need("Item", "module.param")?;
                ast.param = true;
                self.sep(false)?;
                continue;
            }
            if self.eat("fix")? {
                let start = self.prev;
                let mut name = self.declaration_word("const.decl")?;
                if !snake(&name.id, true) {
                    return Err(self.error("name.top-level-binding", "expected a constant name"));
                }
                name.id = qualify(self.module, &name.id);
                let ty = if self.eat(":")? {
                    Some(self.ty()?)
                } else {
                    None
                };
                self.need("=", "const.decl")?;
                ast.constants.push((name, ty, self.expr()?));
                self.trailing_allow(start)?;
                self.sep(false)?;
                continue;
            }
            let mut contract = Contract::default();
            while self.eat("@")? {
                let clause = self.word("contract.decl")?;
                let condition = self.annotation()?;
                let line = self.src[..clause.pos].matches('\n').count() + 1;
                let origin = if self.role == Role::Contract {
                    format!("{}.bh", self.module.split('<').next().unwrap())
                } else {
                    self.module.to_string()
                };
                contract.clauses.insert(
                    condition.pos,
                    format!("{origin}:{line} @{}", &self.src[clause.pos..self.prev_end]),
                );
                match clause.id.as_str() {
                    "expects" => contract.expects.push(condition),
                    "ensures" => contract.ensures.push(condition),
                    _ => return Err(self.error("contract.decl", "unknown contract clause")),
                }
                let end = self.prev_end;
                self.need("\n", "contract.decl")?;
                if self.src[end..self.token.start].matches('\n').count() != 1
                    || !matches!(self.token.text, "fn" | "@")
                {
                    return Err(self.error(
                        "contract.decl",
                        "place contracts immediately before a function",
                    ));
                }
            }
            if matches!(self.token.text, "struct" | "enum") {
                ast.types.push(self.data()?);
                self.sep(false)?;
                continue;
            }
            if !matches!(self.token.text, "fn" | "impl") {
                return Err(self.error("decl.top-level", "expected a top-level declaration"));
            }
            ast.funcs.push(self.function(contract)?);
            self.sep(false)?;
        }
        if self.role == Role::Main && !ast.funcs.iter().any(|f| f.name.id == "main") {
            return Err(Diagnostic::declaration(
                self.token.start,
                "prog.main",
                "expected the main function",
            ));
        }
        Ok(())
    }

    fn error(&self, code: &'static str, message: impl Into<String>) -> Diagnostic {
        Diagnostic::new(self.token.start, code, message).at(Stage::Syntax)
    }

    fn advance(&mut self) -> Result<Token<'a>> {
        let current = self.token;
        self.prev = current.start;
        self.prev_end = current.start + current.text.len();
        self.token = self.lexer.next()?;
        Ok(current)
    }

    fn eat(&mut self, s: &str) -> Result<bool> {
        if self.token.text != s {
            return Ok(false);
        }
        self.advance()?;
        Ok(true)
    }

    fn need(&mut self, s: &str, code: &'static str) -> Result<()> {
        if self.eat(s)? {
            Ok(())
        } else {
            Err(self.error(code, format!("expected '{s}'")))
        }
    }

    fn sep(&mut self, block: bool) -> Result<()> {
        let after_block = self.src.as_bytes().get(self.prev) == Some(&b'}');
        if self.token.kind == Kind::End || block && self.token.text == "}" || self.eat("\n")? {
            if after_block && matches!(self.token.text, "elif" | "else") {
                return Err(self.error(
                    "expr.else-line",
                    "elif and else must follow '}' on the same line",
                ));
            }
            Ok(())
        } else {
            Err(self.error("src.statement-end", "expected a newline"))
        }
    }

    /// 要素の直後で区切りを読み、次の要素があるかを返す。閉じ括弧は呼び出し元で読む。
    fn more(&mut self, open: usize, close: &str) -> Result<bool> {
        let last = self.prev_end;
        let comma = self.eat(",")?;
        if close == "}" {
            self.eat("\n")?;
        }
        if self.token.text != close {
            if !comma {
                return Err(self.error("src.list-comma", "expected ',' or a closing delimiter"));
            }
            return Ok(true);
        }
        let multi = self.src[open..self.token.start].contains('\n');
        if comma && !multi
            || !comma && multi && (close != ")" || self.src[last..self.token.start].contains('\n'))
        {
            return Err(self.error(
                "src.trailing-comma",
                "invalid trailing comma for this list layout",
            ));
        }
        Ok(false)
    }

    fn import(&mut self) -> Result<()> {
        let pos = self.token.start;
        let mut path = String::new();
        let mut last;
        loop {
            last = self.word("module.files")?;
            if !snake(&last.id, false) {
                return Err(Diagnostic::declaration(
                    last.pos,
                    "module.name",
                    "invalid module path component",
                ));
            }
            path.push_str(&last.id);
            if path == "std" && self.eat(":")? {
                last = self.word("module.namespaces")?;
                if !matches!(last.id.as_str(), "option" | "list") {
                    return Err(Diagnostic::declaration(
                        pos,
                        "module.namespaces",
                        "unknown standard module",
                    ));
                }
                path.push(':');
                path.push_str(&last.id);
                break;
            }
            if !self.eat("/")? {
                break;
            }
            path.push('/');
        }
        let item = if self.eat("(")? {
            let open = self.prev;
            self.need("Item", "module.argument")?;
            self.need("=", "module.argument")?;
            let t = self.ty()?;
            if t.forbidden() || self.more(open, ")")? {
                return Err(self.error("module.argument", "expected one storable type"));
            }
            self.need(")", "module.argument")?;
            Some(t)
        } else {
            None
        };
        let alias = if self.eat("as")? {
            self.name("module.name")?
        } else {
            if reserved(&last.id) {
                return Err(Diagnostic::declaration(
                    last.pos,
                    "module.name",
                    "expected an explicit module alias",
                ));
            }
            last
        };
        if self.token.text == "." {
            return Err(self.error("module.files", "module paths do not include an extension"));
        }
        if path == self.module {
            self.diagnostics.push(Diagnostic::declaration(
                pos,
                "module.use-unique",
                "cannot import this module into itself",
            ));
        } else if let std::collections::btree_map::Entry::Vacant(slot) = self.uses.entry(alias.id) {
            slot.insert(Import {
                pos,
                id: item
                    .as_ref()
                    .map_or_else(|| path.clone(), |t| format!("{path}<{}>", mangle(&t.key()))),
                path,
                item,
                alias_pos: alias.pos,
            });
        } else {
            self.diagnostics.push(Diagnostic::declaration(
                alias.pos,
                "module.use-unique",
                "duplicate module alias",
            ));
        }
        Ok(())
    }

    fn binding(&mut self, code: &'static str) -> Result<Name> {
        let name = self.name(code)?;
        if let Some(dep) = self.uses.get(&name.id) {
            self.diagnostics.push(Diagnostic::declaration(
                dep.alias_pos,
                "module.use-unique",
                "module alias conflicts with a binding",
            ));
        }
        Ok(name)
    }

    fn word(&mut self, code: &'static str) -> Result<Name> {
        if self.token.kind != Kind::Word {
            return Err(self.error(code, "expected an identifier"));
        }
        let t = self.advance()?;
        Ok(Name {
            pos: t.start,
            id: t.text.into(),
        })
    }

    fn declaration_word(&mut self, code: &'static str) -> Result<Name> {
        let name = self.word(code)?;
        if Ty::primitive(&name.id).is_some() || Ty::platform_name(&name.id) {
            return Err(Diagnostic::declaration(
                name.pos,
                "src.type-names",
                "reserved type name",
            ));
        }
        Ok(name)
    }

    fn name(&mut self, code: &'static str) -> Result<Name> {
        let t = self.token;
        if t.kind != Kind::Word {
            return Err(self.error(code, "expected an identifier"));
        }
        if reserved(t.text) {
            let rule = if Ty::primitive(t.text).is_some() || Ty::platform_name(t.text) {
                "src.type-names"
            } else {
                "src.keywords"
            };
            return Err(Diagnostic::declaration(t.start, rule, "reserved name"));
        }
        if !snake(t.text, false) {
            self.diagnostics.push(Diagnostic::declaration(
                t.start,
                "name.value",
                "expected a lowercase name with single separating underscores",
            ));
        }
        self.word(code)
    }

    fn qualified(&mut self) -> Result<(String, Name)> {
        let n = self.word("syntax.grammar")?;
        if let Some(import) = self.uses.get(&n.id).cloned() {
            self.need(".", "module.qualified")?;
            Ok((import.id, self.word("module.qualified")?))
        } else {
            Ok((self.module.into(), n))
        }
    }

    fn ty(&mut self) -> Result<Ty> {
        if matches!(self.token.text, "mut" | "ref") {
            self.enter()?;
            let w = self.advance()?.text == "mut";
            let array = self.eat("[")?;
            let t = self.ty()?;
            self.depth -= 1;
            if array {
                self.need("]", "array.type")?;
                return Ok(Ty::Slice(w, Box::new(t)));
            }
            return Ok(Ty::Ptr(w, Box::new(t)));
        }
        if self.token.text == "Item"
            && let Some(t) = self.item.clone()
        {
            self.advance()?;
            return Ok(Ty::Item(self.module.into(), Box::new(t)));
        }
        if let Some(ty) = Ty::primitive(self.token.text) {
            self.advance()?;
            return Ok(ty);
        }
        let (path, n) = self.qualified()?;
        if !type_name(&n.id) {
            return Err(Diagnostic::declaration(
                n.pos,
                "type.name",
                "expected a type name",
            ));
        }
        Ok(Ty::named(&path, &n.id))
    }

    fn data(&mut self) -> Result<Data> {
        let enumeration = self.advance()?.text == "enum";
        let mut name = self.declaration_word("name.type")?;
        if !type_name(&name.id) {
            return Err(Diagnostic::new(
                name.pos,
                "name.type",
                "expected a type name such as Vec2",
            ));
        }
        name.id = qualify(self.module, &name.id);
        let base = if enumeration {
            let ty = if self.eat(":")? { self.ty()? } else { Ty::U8 };
            if !matches!(ty, Ty::Int(..)) {
                return Err(self.error("enum.base", "expected an integer base"));
            }
            Some(ty)
        } else {
            None
        };
        let open = self.token.start;
        self.need("{", "syntax.grammar")?;
        self.eat("\n")?;
        if self.token.text == "}" {
            return Err(self.error(
                if enumeration {
                    "enum.nonempty"
                } else {
                    "struct.nonempty"
                },
                "expected a member",
            ));
        }
        let mut fields = vec![];
        let mut names = std::collections::BTreeSet::new();
        loop {
            let field = if enumeration {
                self.declaration_word("name.variant")?
            } else {
                self.name("name.value")?
            };
            if enumeration
                && (!field.id.as_bytes()[0].is_ascii_uppercase() || field.id.contains('_'))
            {
                return Err(Diagnostic::new(
                    field.pos,
                    "name.variant",
                    "invalid variant name",
                ));
            }
            if !names.insert(field.id.clone()) {
                return Err(Diagnostic::new(
                    field.pos,
                    "decl.duplicate",
                    "duplicate member",
                ));
            }
            if let Some((_, max)) = base.as_ref().and_then(Ty::limits)
                && fields.len() as i128 > max
            {
                return Err(Diagnostic::new(
                    field.pos,
                    "enum.variant",
                    "variant exceeds the base type",
                ));
            }
            let payload = enumeration && self.eat("(")?;
            let ty = if enumeration && !payload {
                Ty::Void
            } else {
                if !enumeration {
                    self.need(":", "struct.field")?
                }
                let ty = self.ty()?;
                if matches!(ty, Ty::Void | Ty::Cli) {
                    return Err(self.error("type.void", "invalid member type"));
                }
                if payload {
                    self.need(")", "enum.variant")?
                }
                ty
            };
            fields.push((field, ty));
            if !self.more(open, "}")? {
                break;
            }
        }
        self.need("}", "syntax.grammar")?;
        Ok(Data { name, base, fields })
    }

    fn function(&mut self, mut contract: Contract) -> Result<Func> {
        let implementation = self.eat("impl")?.then_some(self.prev);
        if let Some(pos) = implementation
            && self.role != Role::Implementation
        {
            return Err(Diagnostic::declaration(
                pos,
                "module.impl-fn",
                "impl is only allowed in implementations",
            ));
        }
        self.need("fn", "fn.return-type")?;
        let mut receiver = None;
        let mut name = if type_name(self.token.text) {
            let t = self.word("method.target-type")?;
            if !matches!(self.token.text, "#" | ".") || self.token.start != self.prev_end {
                return Err(self.error("method.decl", "expected an adjacent method marker"));
            }
            let update = self.advance()?.text == "#";
            if self.token.start != self.prev_end {
                return Err(self.error("method.decl", "expected an adjacent method name"));
            }
            let mut n = self.name("method.name")?;
            n.id = format!("{}.{}", t.id, n.id);
            let ty = Ty::named(self.module, &t.id);
            receiver = Some((
                update,
                if update {
                    Ty::Ptr(true, Box::new(ty))
                } else {
                    ty
                },
            ));
            n
        } else {
            self.name("fn.return-type")?
        };
        if name.id == "main" && self.role != Role::Main {
            self.diagnostics.push(Diagnostic::declaration(
                name.pos,
                "prog.main",
                "main must be defined in the entry file",
            ));
        }
        name.id = qualify(self.module, &name.id);
        let main = name.id == "main";
        let code = if main { "prog.main" } else { "fn.parameter" };
        let signature = |mut e: Diagnostic| {
            if main && e.stage != Stage::Lexical && e.code == "prog.main" {
                e.offset = name.pos;
                e.stage = Stage::Declaration;
            }
            e
        };
        let open = self.token.start;
        self.need("(", code).map_err(signature)?;
        let mut params = vec![];
        if main {
            for (ty, spec) in [
                (Ty::Ptr(true, Box::new(Ty::Cli)), &["mut", "Cli"][..]),
                (
                    Ty::Slice(false, Box::new(Ty::Text)),
                    &["ref", "[", "text", "]"][..],
                ),
            ] {
                if !params.is_empty() {
                    self.need(",", code).map_err(signature)?;
                }
                if self.token.text == ")" {
                    return Err(Diagnostic::declaration(
                        name.pos,
                        "prog.main",
                        "expected both entry parameters",
                    ));
                }
                let param = self.binding("fn.parameter")?;
                self.need(":", code).map_err(signature)?;
                for part in spec {
                    self.need(part, code).map_err(signature)?;
                }
                params.push((param, ty));
            }
            self.more(open, ")")?;
        } else if self.token.text != ")" {
            loop {
                let param = self.binding("fn.parameter")?;
                self.need(":", code).map_err(signature)?;
                params.push((param, self.ty()?));
                if !self.more(open, ")")? {
                    break;
                }
            }
        }
        self.need(")", code).map_err(signature)?;
        self.need("->", code).map_err(signature)?;
        let ret = if main {
            for part in ["u8", "or", "CliError"] {
                self.need(part, code).map_err(signature)?;
            }
            Ty::U8
        } else {
            self.ty()?
        };
        let err = if main {
            Some(Ty::Data("CliError".into()))
        } else if self.eat("or")? {
            Some(self.ty()?)
        } else {
            None
        };
        if main && (!contract.expects.is_empty() || !contract.ensures.is_empty()) {
            return Err(self.error("contract.decl", "main cannot have contracts"));
        }
        let method = receiver.map(|(w, t)| {
            params.insert(
                0,
                (
                    Name {
                        id: "self".into(),
                        pos: name.pos,
                    },
                    t,
                ),
            );
            w
        });
        if self.role == Role::Contract || implementation.is_some() {
            for (param, _) in &params {
                if matches!(param.id.as_str(), "here" | "nothing") {
                    self.diagnostics.push(Diagnostic::declaration(
                        param.pos,
                        "arena.contract",
                        "parameter name conflicts with a lifetime contract",
                    ));
                }
            }
        }
        let body = if self.role == Role::Contract {
            self.eat("\n")?;
            self.need("stores", "arena.stores")?;
            contract.public = true;
            if !self.eat("nothing")? {
                loop {
                    let origin = self.word("arena.stores")?;
                    self.need("->", "arena.stores")?;
                    let target = self.word("arena.stores")?;
                    if (origin.id != "here" && !params.iter().any(|(n, _)| n.id == origin.id))
                        || !params.iter().any(|(n, t)| n.id == target.id && t.write())
                    {
                        return Err(Diagnostic::declaration(
                            target.pos,
                            "arena.stores",
                            "invalid storage relationship",
                        ));
                    }
                    contract.stores.push((origin.id, target.id));
                    if !self.eat(",")? {
                        break;
                    }
                }
            }

            self.eat("\n")?;
            self.need("returns", "arena.return-origin")?;
            if !self.eat("nothing")? {
                loop {
                    let origin = self.word("arena.return-origin")?;
                    contract.returns.push(origin.id.clone());
                    if origin.id != "here" && !params.iter().any(|(param, _)| param.id == origin.id)
                    {
                        self.diagnostics.push(Diagnostic::declaration(
                            origin.pos,
                            "arena.return-origin",
                            "unknown return origin",
                        ));
                    }
                    if !self.eat(",")? {
                        break;
                    }
                }
            }
            vec![]
        } else {
            self.block()?
        };
        Ok(Func {
            method,
            contract,
            end: self.prev,
            implementation,
            name,
            params,
            ret,
            err,
            body,
        })
    }

    fn enter(&mut self) -> Result<()> {
        self.depth += 1;
        self.peak = self.peak.max(self.depth);
        if self.depth > 256 {
            return Err(self.error("src.nesting-limit", "nesting exceeds 256 levels"));
        }
        Ok(())
    }

    fn block(&mut self) -> Result<Block> {
        self.enter()?;
        self.need("{", "syntax.grammar")?;
        self.eat("\n")?;
        let mut block = vec![];
        while !self.eat("}")? {
            if self.token.kind == Kind::End {
                return Err(self.error("syntax.grammar", "expected '}'"));
            }
            block.push(self.stmt()?);
            self.sep(true)?;
        }
        self.depth -= 1;
        Ok(block)
    }

    fn conditional(&mut self) -> Result<Statement> {
        let cond = self.condition()?;
        let yes = self.block()?;
        let no = if self.token.text == "elif" {
            self.enter()?;
            let pos = self.advance()?.start;
            let nested = Stmt {
                pos,
                kind: self.conditional()?,
            };
            self.depth -= 1;
            vec![nested]
        } else if self.eat("else")? {
            if self.token.text == "if" {
                return Err(self.error("if.elif", "use elif for another condition"));
            }
            self.block()?
        } else {
            vec![]
        };
        Ok(Statement::If(cond, yes, no))
    }

    fn stmt(&mut self) -> Result<Stmt> {
        let pos = self.token.start;
        let kind = match self.token.text {
            "fix" | "var" => {
                let mutable = self.advance()?.text == "var";
                let name = self.binding("var.decl")?;
                let ty = if self.eat(":")? {
                    Some(self.ty()?)
                } else {
                    None
                };
                self.need("=", "var.decl")?;
                Statement::Bind(mutable, name, ty, self.value()?)
            }
            "fail" => {
                self.advance()?;
                Statement::Fail(if matches!(self.token.text, "}" | "\n" | "") {
                    None
                } else {
                    Some(self.expr()?)
                })
            }
            "panic" => {
                self.advance()?;
                Statement::Panic(self.expr()?)
            }
            "match" => {
                self.advance()?;
                Statement::Match(self.condition()?, self.arms(false)?)
            }
            "return" => {
                self.advance()?;
                Statement::Return(if matches!(self.token.text, "}" | "\n" | "") {
                    None
                } else {
                    Some(self.value()?)
                })
            }
            "scratch" | "commit" => {
                Statement::Region(self.advance()?.text == "commit", self.block()?)
            }
            "allow" => {
                let rules = self.allow_items()?;
                let block = self.block()?;
                self.allows
                    .extend(rules.into_iter().map(|n| (pos, self.prev_end, n)));
                Statement::Scope(block)
            }
            "{" => Statement::Scope(self.block()?),
            "elif" => return Err(self.error("if.elif", "elif must follow an if branch")),
            "if" => {
                self.advance()?;
                self.conditional()?
            }
            "loop" | "while" => {
                let test = if self.advance()?.text == "loop" {
                    Expr {
                        pos,
                        kind: Expression::Bool(true),
                    }
                } else {
                    self.condition()?
                };
                let mut inv = vec![];
                while self.eat("@")? {
                    self.need("invariant", "contract.invariant")?;
                    inv.push(self.annotation()?)
                }
                Statement::While(test, inv, self.block()?)
            }
            "for" | "rev" => {
                let rev = self.advance()?.text == "rev";
                let name = if self.token.text == "_" {
                    self.word("for.variable")?
                } else {
                    self.binding("for.variable")?
                };
                let second = if self.eat(",")? {
                    Some(if self.token.text == "_" {
                        self.word("for.variable")?
                    } else {
                        self.binding("for.variable")?
                    })
                } else {
                    None
                };
                self.need("in", "for.range")?;
                let lo = self.condition()?;
                if self.token.text == "{" {
                    if let Some(x) = second {
                        if name.id == "_" && x.id == "_" {
                            return Err(self.error("array.iteration", "bind an index or element"));
                        }
                        Statement::Each(Some(name), x, lo, rev, self.block()?)
                    } else {
                        Statement::Each(None, name, lo, rev, self.block()?)
                    }
                } else {
                    if second.is_some() {
                        return Err(self.error("array.iteration", "two bindings require an array"));
                    }
                    let inclusive = self.eat("..=")?;
                    if !inclusive {
                        self.need("..<", "for.range")?
                    }
                    Statement::For(name, lo, self.condition()?, inclusive, rev, self.block()?)
                }
            }
            "break" => {
                self.advance()?;
                Statement::Break
            }
            "continue" => {
                self.advance()?;
                Statement::Continue
            }
            _ => {
                let lhs = self.expr()?;
                if self.token.text == "=" || crate::lexer::compound(self.token.text).is_some() {
                    let op = self.advance()?.text.trim_end_matches('=').to_owned();
                    Statement::Assign(lhs, op, self.prev, self.value()?)
                } else {
                    Statement::Eval(lhs)
                }
            }
        };
        if self.token.text == "allow"
            && matches!(
                kind,
                Statement::Scope(..)
                    | Statement::For(..)
                    | Statement::Each(..)
                    | Statement::While(..)
                    | Statement::Region(..)
                    | Statement::If(..)
                    | Statement::Match(..)
            )
        {
            return Err(self.error("allow.clause", "cannot attach allow after a block"));
        }
        self.trailing_allow(pos)?;
        Ok(Stmt { pos, kind })
    }

    fn value(&mut self) -> Result<Expr> {
        if !matches!(self.token.text, "if" | "match") {
            return self.expr();
        }
        self.branch()
    }
    fn branch(&mut self) -> Result<Expr> {
        self.enter()?;
        let t = self.advance()?;
        let test = Box::new(self.condition()?);
        let kind = if t.text == "match" {
            Expression::Match(test, self.arms(true)?)
        } else {
            let a = self.branch_value()?;
            let b = if self.token.text == "elif" {
                self.branch()?
            } else {
                self.need("else", "branch.expression")?;
                self.branch_value()?
            };
            Expression::Choice(test, Box::new(a), Box::new(b))
        };
        self.depth -= 1;
        Ok(Expr { pos: t.start, kind })
    }

    fn branch_value(&mut self) -> Result<Expr> {
        self.need("{", "branch.expression")?;
        self.eat("\n")?;
        let e = self.expr()?;
        self.eat("\n")?;
        self.need("}", "branch.expression")?;
        Ok(e)
    }

    fn arms(&mut self, value: bool) -> Result<Vec<Arm>> {
        self.enter()?;
        self.need("{", "match.target")?;
        self.eat("\n")?;
        let mut arms = vec![];
        while !self.eat("}")? {
            let pat = if self.token.text == "fail" {
                let pos = self.advance()?.start;
                Expr {
                    pos,
                    kind: Expression::Call(
                        Name {
                            pos,
                            id: "fail".into(),
                        },
                        self.arguments()?,
                    ),
                }
            } else {
                self.expr()?
            };
            let end = if matches!(self.token.text, "..=" | "..<") {
                let inclusive = self.advance()?.text == "..=";
                Some((self.expr()?, inclusive))
            } else {
                None
            };
            self.need("=>", "match.pattern")?;
            let pos = self.token.start;
            let body = if value {
                let expr = if self.token.text == "{" {
                    self.branch_value()?
                } else {
                    self.expr()?
                };
                vec![Stmt {
                    pos,
                    kind: Statement::Eval(expr),
                }]
            } else if self.token.text == "{" {
                self.block()?
            } else {
                vec![Stmt {
                    pos,
                    kind: Statement::Eval(self.expr()?),
                }]
            };
            arms.push(Arm { pat, end, body });
            if self.token.text != "}" && !self.eat("\n")? {
                return Err(self.error("match.separator", "expected a newline between match arms"));
            }
        }
        self.depth -= 1;
        Ok(arms)
    }

    fn arguments(&mut self) -> Result<Vec<Expr>> {
        let open = self.token.start;
        self.need("(", "fn.call")?;
        let mut args = vec![];
        if !self.eat(")")? {
            loop {
                self.parens += 1;
                let a = if self.eat("#")? {
                    Expr {
                        pos: self.prev,
                        kind: Expression::Unary("#".into(), Box::new(self.expr()?)),
                    }
                } else {
                    self.expr()?
                };
                self.parens -= 1;
                args.push(a);
                if !self.more(open, ")")? {
                    self.need(")", "fn.call")?;
                    break;
                }
            }
        }
        Ok(args)
    }

    fn primary(&mut self) -> Result<Expression> {
        let (path, n) = self.qualified()?;
        if n.id == "text" && self.eat(".")? {
            self.need("from_utf8", "text.from-utf8")?;
            return Ok(Expression::Call(
                Name {
                    id: "text.from_utf8".into(),
                    pos: n.pos,
                },
                self.arguments()?,
            ));
        }
        if type_name(&n.id) {
            let ty = Ty::named(&path, &n.id);
            if self.eat(".")? {
                let tag = self.word("name.variant")?;
                let arg = if self.eat("(")? {
                    let a = self.expr()?;
                    self.need(")", "enum.variant")?;
                    Some(Box::new(a))
                } else {
                    None
                };
                return Ok(Expression::Variant(ty, tag, arg));
            }
            let open = self.token.start;
            if self.condition && self.parens == 0 {
                if self.token.text == "{" {
                    let mut look = Lexer::at(self.src, self.token.start + 1);
                    if look.next()?.kind == Kind::Word && look.next()?.text == ":" {
                        return Err(Diagnostic::new(
                            n.pos,
                            "expr.struct-in-cond",
                            "enclose a struct literal in parentheses",
                        ));
                    }
                }
                return Ok(Expression::Var(qualify(&path, &n.id)));
            }
            self.need("{", "struct.literal")?;
            self.eat("\n")?;
            let mut fields = vec![];
            while self.token.text != "}" {
                let key = self.name("name.value")?;
                self.need(":", "struct.literal")?;
                let value = self.expr()?;
                fields.push((key, value));
                if !self.more(open, "}")? {
                    break;
                }
            }
            self.need("}", "struct.literal")?;
            return Ok(Expression::Init(ty, fields));
        }
        if self.token.text == "(" {
            Ok(Expression::Call(
                Name {
                    pos: n.pos,
                    id: qualify(&path, &n.id),
                },
                self.arguments()?,
            ))
        } else {
            if snake(&n.id, true) {
                return Ok(Expression::Var(qualify(&path, &n.id)));
            }
            if !snake(&n.id, false) && n.id != "_" {
                return Err(Diagnostic::new(n.pos, "name.value", "invalid name"));
            }
            Ok(Expression::Var(n.id))
        }
    }

    fn condition(&mut self) -> Result<Expr> {
        let old = self.condition;
        self.condition = true;
        let v = self.expr()?;
        self.condition = old;
        Ok(v)
    }
    fn annotation(&mut self) -> Result<Expr> {
        let start = self.token.start;
        self.need("(", "contract.expr")?;
        let e = self.expr()?;
        self.need(")", "contract.expr")?;
        if self.src[start..self.prev_end].contains('\n') {
            return Err(self.error("contract.decl", "expected a single line"));
        }
        Ok(e)
    }
    fn array(&mut self, new: bool) -> Result<Expression> {
        let open = self.advance()?.start;
        let mut values = vec![];
        let mut size = None;
        while self.token.text != "]" {
            values.push(self.expr()?);
            if values.len() == 1 && self.eat(";")? {
                size = Some(Box::new(self.expr()?));
                break;
            }
            if !self.more(open, "]")? {
                break;
            }
        }
        self.need("]", "array.initializer-type")?;
        Ok(Expression::Array(new, values, size))
    }
    fn template(&mut self, t: Token<'a>) -> Result<Expression> {
        let mut parts = vec![];
        let mut start = t.start + 1;
        let mut i = start;
        let end = t.start + t.text.len() - 1;
        let b = self.src.as_bytes();
        while i < end {
            if b[i] == b'\\' {
                i += 2;
                continue;
            }
            if b[i] == b'$' && b[i + 1] == b'{' {
                if start < i {
                    parts.push(Expr {
                        pos: start,
                        kind: Expression::Text(self.src[start..i].into()),
                    })
                }
                let old = std::mem::replace(&mut self.lexer, Lexer::at(self.src, i + 2));
                let tok = self.token;
                self.token = self.lexer.next()?;
                self.parens += 1;
                parts.push(self.expr()?);
                self.parens -= 1;
                if self.token.text != "}" {
                    return Err(self.error("text.interpolation", "expected '}'"));
                }
                i = self.token.start + 1;
                start = i;
                self.lexer = old;
                self.token = tok;
                self.prev = t.start;
                self.prev_end = end + 1;
            } else {
                i += 1
            }
        }
        if parts.is_empty() {
            return Ok(Expression::Text(self.src[start..end].into()));
        }
        if start < end {
            parts.push(Expr {
                pos: start,
                kind: Expression::Text(self.src[start..end].into()),
            })
        }
        Ok(Expression::Template(parts))
    }
    fn trailing_allow(&mut self, start: usize) -> Result<()> {
        if self.token.text == "allow" {
            let end = self.prev_end;
            let rules = self.allow_items()?;
            self.allows
                .extend(rules.into_iter().map(|n| (start, end, n)))
        }
        Ok(())
    }
    fn allow_items(&mut self) -> Result<Vec<Name>> {
        self.need("allow", "allow.clause")?;
        let mut out = vec![];
        loop {
            if self.token.text != "[" {
                return Err(self.error("allow.item", "expected '['"));
            }
            let pos = self.token.start + 1;
            let rest = &self.src[pos..];
            let end = rest
                .find(']')
                .ok_or_else(|| self.error("allow.item", "expected ']'"))?;
            let (id, reason) = rest[..end]
                .split_once(':')
                .ok_or_else(|| self.error("allow.item", "expected a rule and reason"))?;
            if id.split('.').any(|s| {
                s.is_empty()
                    || !s
                        .bytes()
                        .all(|c| c.is_ascii_lowercase() || c.is_ascii_digit() || c == b'-')
            }) {
                return Err(self.error("allow.item", "invalid rule id"));
            }
            if reason.trim().is_empty() || reason.chars().any(char::is_control) {
                return Err(self.error("src.reason", "expected a single line reason"));
            }
            out.push(Name {
                pos,
                id: id.to_owned(),
            });
            self.lexer.skip_to(pos + end);
            self.advance()?;
            self.need("]", "allow.item")?;
            if !self.eat(",")? {
                break;
            }
        }
        Ok(out)
    }

    fn expr(&mut self) -> Result<Expr> {
        self.prec(0)
    }

    fn prec(&mut self, min: u8) -> Result<Expr> {
        let outer_peak = std::mem::take(&mut self.peak);
        self.enter()?;
        let t = self.token;
        let mut start = t.start;
        let kind = match t.text {
            "(" => {
                self.advance()?;
                self.parens += 1;
                let e = self.expr()?;
                self.parens -= 1;
                self.need(")", "syntax.grammar")?;
                start = e.pos;
                e.kind
            }
            "[" => self.array(false)?,
            "textbuf" => {
                self.advance()?;
                let cap = if self.eat("[")? {
                    let a = self.expr()?;
                    self.need("]", "text.buffer-capacity")?;
                    Some(Box::new(a))
                } else {
                    None
                };
                Expression::Buffer(cap, Box::new(self.prec(12)?))
            }
            "not" | "~" | "-" | "len" | "new" => {
                self.advance()?;
                if t.text == "new" && self.token.text == "[" {
                    self.array(true)?
                } else {
                    Expression::Unary(t.text.into(), Box::new(self.prec(12)?))
                }
            }
            "true" | "false" => {
                self.advance()?;
                Expression::Bool(t.text == "true")
            }
            _ if t.kind == Kind::Integer => {
                self.advance()?;
                Expression::Number(t.text.into())
            }
            _ if t.kind == Kind::String => {
                self.advance()?;
                self.template(t)?
            }
            "if" | "match" | "elif" => {
                return Err(self.error("branch.expression", "a branch must be the entire value"));
            }
            _ => self.primary()?,
        };
        let mut expr = Expr { pos: start, kind };
        loop {
            let op = self.token;
            let level = match op.text {
                "or" => 0,
                "." | "#" | ".*" | "[" => 13,
                "as" => 11,
                "||" => 1,
                "&&" => 2,
                op if is_comparison(op) => 4,
                "|" => 5,
                "^" => 6,
                "&" => 7,
                "<<" | ">>" | ">>>" => 8,
                "+" | "-" => 9,
                "*" | "/" | "%" | "%%" => 10,
                _ => break,
            };
            if op.text == "." && self.src[op.start..].starts_with("..") {
                break;
            }
            if level < min
                && !(level == 0
                    && matches!(
                        expr.kind,
                        Expression::Index(..) | Expression::Slice(..) | Expression::Cast(..)
                    ))
            {
                break;
            }
            // 既に読んだ左辺全体が新しい演算子の子になる。
            self.peak += 1;
            if self.peak > 256 {
                return Err(self.error("src.nesting-limit", "nesting exceeds 256 levels"));
            }
            self.advance()?;
            if level == 11 || level == 13 {
                let left = Box::new(expr);
                let kind = match op.text {
                    "as" => Expression::Cast(left, self.ty()?),
                    ".*" => Expression::Unary(".*".into(), left),
                    "[" => {
                        let a = if self.token.text == ":" {
                            None
                        } else {
                            Some(Box::new(self.expr()?))
                        };
                        let k = if self.eat(":")? {
                            let b = if self.token.text == "]" {
                                None
                            } else {
                                Some(Box::new(self.expr()?))
                            };
                            Expression::Slice(left, a, b)
                        } else {
                            Expression::Index(left, a.unwrap())
                        };
                        self.need("]", "array.index")?;
                        k
                    }
                    _ => {
                        let name = self.word("struct.access")?;
                        if self.token.text == "(" || op.text == "#" {
                            Expression::Method(left, name, op.text == "#", self.arguments()?)
                        } else {
                            Expression::Field(left, name)
                        }
                    }
                };
                expr = Expr {
                    pos: op.start,
                    kind,
                };
                continue;
            }
            if level == 0 {
                let pos = self.token.start;
                let handler = if matches!(
                    self.token.text,
                    "break" | "continue" | "return" | "fail" | "panic"
                ) {
                    self.stmt()?
                } else {
                    Stmt {
                        pos,
                        kind: Statement::Eval(self.expr()?),
                    }
                };
                expr = Expr {
                    pos: op.start,
                    kind: Expression::Or(Box::new(expr), Box::new(handler)),
                };
                break;
            }
            let rhs = self.prec(level + 1)?;
            if is_comparison(op.text) && is_comparison(self.token.text) {
                return Err(self.error(
                    "expr.associativity",
                    "comparison operators cannot be chained",
                ));
            }
            expr = Expr {
                pos: op.start,
                kind: Expression::Binary(op.text.into(), Box::new(expr), Box::new(rhs)),
            };
        }
        self.peak = self.peak.max(outer_peak);
        self.depth -= 1;
        Ok(expr)
    }
}
fn type_name(id: &str) -> bool {
    id.as_bytes().first().is_some_and(u8::is_ascii_uppercase)
        && id.bytes().any(|b| b.is_ascii_lowercase())
        && !id.contains('_')
        && !id
            .as_bytes()
            .windows(2)
            .any(|s| s.iter().all(u8::is_ascii_uppercase))
}

fn snake(id: &str, upper: bool) -> bool {
    let letter = |c: char| {
        if upper {
            c.is_ascii_uppercase()
        } else {
            c.is_ascii_lowercase()
        }
    };
    id.starts_with(letter)
        && !id.ends_with('_')
        && !id.contains("__")
        && id
            .chars()
            .all(|c| letter(c) || c == '_' || c.is_ascii_digit())
}

fn reserved(word: &str) -> bool {
    Ty::primitive(word).is_some()
        || Ty::platform_name(word)
        || matches!(
            word,
            "platform"
                | "loop"
                | "rev"
                | "not"
                | "elif"
                | "self"
                | "textbuf"
                | "allow"
                | "fn"
                | "mut"
                | "ref"
                | "or"
                | "return"
                | "fix"
                | "var"
                | "for"
                | "in"
                | "if"
                | "else"
                | "while"
                | "break"
                | "continue"
                | "true"
                | "false"
                | "use"
                | "impl"
                | "struct"
                | "enum"
                | "match"
                | "len"
                | "as"
                | "fail"
                | "panic"
                | "new"
                | "idx"
                | "scratch"
                | "commit"
                | "stores"
                | "returns"
                | "param"
                | "TextBuf"
        )
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn contract_layout_and_contextual_names() {
        for first in [" ", "\n    "] {
            for second in [" ", "\n    "] {
                for origins in ["nothing", "a, b", "here"] {
                    let source = format!(
                        "fn f(a:u8,b:u8)->u8{first}stores nothing{second}returns {origins}"
                    );
                    let (_, errors) = parse(&source, Role::Contract, "m");
                    assert!(errors.is_empty(), "{source}: {errors:?}");
                }
            }
        }
        for name in ["here", "nothing"] {
            let decl = format!("fn f({name}:u8)->u8");
            let (_, errors) = parse(
                &format!("{decl} stores nothing returns nothing"),
                Role::Contract,
                "m",
            );
            assert_eq!(errors[0].code, "arena.contract");
            let (_, errors) = parse(
                &format!("{decl} {{return {name}}}"),
                Role::Implementation,
                "m",
            );
            assert!(errors.is_empty());
        }
        let (_, errors) = parse(
            "fn f(x:u8)->u8 stores nothing returns x, y",
            Role::Contract,
            "m",
        );
        assert_eq!(errors[0].code, "arena.return-origin");
    }

    #[test]
    fn aliases_conflict_at_the_use_site() {
        for stmt in [
            "fn f(m:u8)->u8{return m}",
            "fn f()->void{for m in 0..<1 {}}",
            "fn f()->void{fix m=1}",
        ] {
            let source = format!("use lib as m\n{stmt}");
            let (_, errors) = parse(&source, Role::Implementation, "other");
            assert_eq!(
                (errors[0].code, errors[0].offset),
                ("module.use-unique", 11)
            );
        }
    }

    #[test]
    fn retired_keywords_are_available_as_names() {
        for word in [
            "ifexpr",
            "matchexpr",
            "fnshape",
            "needs",
            "soa",
            "nil",
            "let",
            "defer",
            "errdefer",
            "log",
            "recover",
            "expr",
            "with",
            "error",
            "static",
        ] {
            let source = format!("fn f({word}: u8) -> u8 {{ return {word} }}");
            let (_, errors) = parse(&source, Role::Implementation, "m");
            assert!(errors.is_empty(), "{source}: {errors:?}");
        }
    }
}
