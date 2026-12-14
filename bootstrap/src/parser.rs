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
    uses: std::collections::BTreeMap<String, Import>,
}

// 途中で構文違反があっても、読めた use から独立した診断を集める。
pub fn parse(source: &str, role: Role, module: &str) -> (Parsed, Vec<Diagnostic>) {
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
            if !matches!(self.token.text, "fn" | "impl") {
                return Err(self.error("decl.top-level", "expected a top-level declaration"));
            }
            ast.funcs.push(self.function()?);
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
                return Err(Diagnostic::declaration(
                    pos,
                    "module.namespaces",
                    "unknown standard module",
                ));
            }
            if !self.eat("/")? {
                break;
            }
            path.push('/');
        }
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
                id: path,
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

    fn name(&mut self, code: &'static str) -> Result<Name> {
        let t = self.token;
        if t.kind != Kind::Word {
            return Err(self.error(code, "expected an identifier"));
        }
        if reserved(t.text) {
            let rule = if Ty::primitive(t.text).is_some()
                || matches!(t.text, "text" | "idx" | "TextBuf" | "Cli" | "CliError")
            {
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

    fn ty(&mut self) -> Result<Ty> {
        let ty = Ty::primitive(self.token.text).ok_or_else(|| {
            Diagnostic::declaration(self.token.start, "type.name", "expected a type name")
        })?;
        self.advance()?;
        Ok(ty)
    }

    fn function(&mut self) -> Result<Func> {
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
        let mut name = self.name("fn.return-type")?;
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
                (Ty::Cli, &["mut", "Cli"][..]),
                (Ty::Args, &["ref", "[", "text", "]"][..]),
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
            self.need("nothing", "arena.stores")?;
            self.eat("\n")?;
            self.need("returns", "arena.return-origin")?;
            if !self.eat("nothing")? {
                loop {
                    let origin = self.word("arena.return-origin")?;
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
            end: self.prev,
            implementation,
            name,
            params,
            ret,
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
        let cond = self.expr()?;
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
                Statement::Bind(mutable, name, ty, self.expr()?)
            }
            "return" => {
                self.advance()?;
                Statement::Return(if matches!(self.token.text, "}" | "\n" | "") {
                    None
                } else {
                    Some(self.expr()?)
                })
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
                    self.expr()?
                };
                Statement::While(test, self.block()?)
            }
            "for" | "rev" => {
                let rev = self.advance()?.text == "rev";
                let name = if self.token.text == "_" {
                    self.word("for.variable")?
                } else {
                    self.binding("for.variable")?
                };
                self.need("in", "for.range")?;
                let lo = self.expr()?;
                let inclusive = self.eat("..=")?;
                if !inclusive {
                    self.need("..<", "for.range")?;
                }
                Statement::For(name, lo, self.expr()?, inclusive, rev, self.block()?)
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
                    Statement::Assign(lhs, op, self.prev, self.expr()?)
                } else {
                    Statement::Eval(lhs)
                }
            }
        };
        Ok(Stmt { pos, kind })
    }

    fn expr(&mut self) -> Result<Expr> {
        self.prec(0)
    }

    fn prec(&mut self, min: u8) -> Result<Expr> {
        let outer_peak = std::mem::take(&mut self.peak);
        self.enter()?;
        let t = self.token;
        let kind = match t.text {
            "(" => {
                self.advance()?;
                let e = self.expr()?;
                self.need(")", "syntax.grammar")?;
                e.kind
            }
            "not" | "~" | "-" => {
                self.advance()?;
                Expression::Unary(t.text.into(), Box::new(self.prec(12)?))
            }
            "true" | "false" => {
                self.advance()?;
                Expression::Bool(t.text == "true")
            }
            _ if t.kind == Kind::Integer => {
                self.advance()?;
                Expression::Number(t.text.into())
            }
            _ => {
                let name = self.name("syntax.grammar")?;
                let callee = if self.eat(".")? {
                    let module = self
                        .uses
                        .get(&name.id)
                        .ok_or_else(|| {
                            Diagnostic::new(t.start, "module.qualified", "unknown module alias")
                        })?
                        .id
                        .clone();
                    let member = self.name("module.qualified")?;
                    if self.token.text != "(" {
                        return Err(self.error("fn.call", "expected argument list"));
                    }
                    Name {
                        pos: member.pos,
                        id: qualify(&module, &member.id),
                    }
                } else {
                    Name {
                        pos: name.pos,
                        id: qualify(self.module, &name.id),
                    }
                };
                if self.eat("(")? {
                    let open = self.prev;
                    let mut args = vec![];
                    if !self.eat(")")? {
                        loop {
                            args.push(self.expr()?);
                            if !self.more(open, ")")? {
                                self.need(")", "fn.call")?;
                                break;
                            }
                        }
                    }
                    Expression::Call(callee, args)
                } else {
                    Expression::Var(name.id)
                }
            }
        };
        let mut expr = Expr { pos: t.start, kind };
        loop {
            let op = self.token;
            let level = match op.text {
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
            if level < min {
                break;
            }
            // 既に読んだ左辺全体が新しい演算子の子になる。
            self.peak += 1;
            if self.peak > 256 {
                return Err(self.error("src.nesting-limit", "nesting exceeds 256 levels"));
            }
            self.advance()?;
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
                | "text"
                | "Cli"
                | "CliError"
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
