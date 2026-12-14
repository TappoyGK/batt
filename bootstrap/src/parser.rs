//! 字句列を宣言・文・式に分ける。改行、リストの末尾、名前、演算子の優先順位を検査する。
use crate::Diagnostic;
use crate::ast::*;
use crate::lexer::{Kind, Lexer, Token};

struct Parser<'a> {
    src: &'a str,
    prev: usize,
    prev_end: usize,
    lexer: Lexer<'a>,
    token: Token<'a>,
    depth: usize,
    module: &'a str,
    role: Role,
    uses: std::collections::BTreeMap<String, Name>,
}

pub fn parse(source: &str, role: Role, module: &str) -> Result<Parsed> {
    // 構文違反より字句違反を先に選ぶ。
    let mut scan = Lexer::new(source);
    while scan.next()?.kind != Kind::End {}
    let mut lexer = Lexer::new(source);
    let token = lexer.next()?;
    let mut p = Parser {
        src: source,
        prev: 0,
        prev_end: 0,
        lexer,
        token,
        depth: 0,
        module,
        role,
        uses: Default::default(),
    };
    if role == Role::Main {
        for part in ["platform", "std", ":", "cli"] {
            p.need(part, "entry.platform")?;
        }
        p.sep(false)?;
    }
    while p.eat("use")? {
        p.import()?;
        p.sep(false)?;
    }
    let mut funcs = vec![];
    while p.token.kind != Kind::End {
        if !matches!(p.token.text, "fn" | "impl") {
            return Err(p.error("parse.trailing", "expected a top-level declaration"));
        }
        funcs.push(p.function()?);
        p.sep(false)?;
    }
    if role == Role::Main && !funcs.iter().any(|f| f.name.id == "main") {
        return Err(p.error("entry.main", "expected the main function"));
    }
    Ok(Parsed {
        uses: p.uses,
        funcs,
    })
}

impl<'a> Parser<'a> {
    fn error(&self, code: &'static str, message: impl Into<String>) -> Diagnostic {
        Diagnostic::new(self.token.start, code, message)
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
        if self.token.kind == Kind::End || block && self.token.text == "}" || self.eat("\n")? {
            if matches!(self.token.text, "elif" | "else") {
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
        let path = if self.token.kind == Kind::String {
            let s = self.advance()?.text;
            s[1..s.len() - 1].to_owned()
        } else {
            let mut path = self.word("module.path")?.id;
            if self.eat(":")? {
                path.push(':');
                path.push_str(&self.word("module.path")?.id);
            }
            while self.eat("/")? {
                path.push('/');
                path.push_str(&self.word("module.path")?.id);
            }
            path
        };
        let path = path.strip_prefix("./").unwrap_or(&path);
        let (std, rest) = path
            .strip_prefix("std:")
            .map_or((false, path), |s| (true, s));
        if rest
            .split('/')
            .any(|s| s.is_empty() || s == "." || s == ".." || s.contains([':', '\\', '\0']))
        {
            return Err(Diagnostic::new(
                pos,
                "module.path",
                "expected a path relative to the entry directory",
            ));
        }
        if std {
            return Err(Diagnostic::new(
                pos,
                "module.std",
                "unknown standard module",
            ));
        }
        let alias = if self.eat("as")? {
            self.name("module.alias")?.id
        } else {
            rest.rsplit('/').next().unwrap().to_owned()
        };
        if self
            .uses
            .insert(
                alias,
                Name {
                    pos,
                    id: path.to_owned(),
                },
            )
            .is_some()
        {
            return Err(Diagnostic::new(
                pos,
                "module.alias",
                "duplicate module alias",
            ));
        }
        Ok(())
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
        if t.kind != Kind::Word
            || Ty::primitive(t.text).is_some()
            || matches!(
                t.text,
                "platform"
                    | "loop"
                    | "rev"
                    | "not"
                    | "elif"
                    | "self"
                    | "textbuf"
                    | "nothing"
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
        {
            return Err(self.error(code, "expected an identifier"));
        }
        if !snake(t.text, false) {
            return Err(self.error(
                "name.value",
                "expected a lowercase name with single separating underscores",
            ));
        }
        self.word(code)
    }

    fn ty(&mut self) -> Result<Ty> {
        let ty = Ty::primitive(self.token.text)
            .ok_or_else(|| self.error("type.unknown", "expected a type name"))?;
        self.advance()?;
        Ok(ty)
    }

    fn function(&mut self) -> Result<Func> {
        let implementation = self.eat("impl")?;
        if implementation && self.role != Role::Implementation {
            return Err(self.error("module.impl", "impl is only allowed in implementations"));
        }
        self.need("fn", "parse.fn")?;
        let mut name = self.name("parse.fn")?;
        name.id = qualify(self.module, &name.id);
        let main = name.id == "main";
        let code = if main {
            "entry.signature"
        } else {
            "parse.signature"
        };
        let open = self.token.start;
        self.need("(", code)?;
        let mut params = vec![];
        if main {
            for (ty, spec) in [
                (Ty::Cli, &["mut", "Cli"][..]),
                (Ty::Args, &["ref", "[", "text", "]"][..]),
            ] {
                if !params.is_empty() {
                    self.need(",", code)?;
                }
                let param = self.name("entry.parameter")?;
                self.need(":", code)?;
                for part in spec {
                    self.need(part, code)?;
                }
                params.push((param, ty));
            }
            self.more(open, ")")?;
        } else if self.token.text != ")" {
            loop {
                let param = self.name("parse.parameter")?;
                self.need(":", code)?;
                params.push((param, self.ty()?));
                if !self.more(open, ")")? {
                    break;
                }
            }
        }
        self.need(")", code)?;
        self.need("->", code)?;
        let ret = if main {
            for part in ["u8", "or", "CliError"] {
                self.need(part, code)?;
            }
            Ty::U8
        } else {
            self.ty()?
        };
        let body = if self.role == Role::Contract {
            self.need("stores", "contract.stores")?;
            self.need("nothing", "contract.stores")?;
            self.need("returns", "contract.returns")?;
            self.need("nothing", "contract.returns")?;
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
        if self.depth > 256 {
            return Err(self.error("src.nesting-limit", "nesting exceeds 256 levels"));
        }
        Ok(())
    }

    fn block(&mut self) -> Result<Block> {
        self.enter()?;
        self.need("{", "parse.body")?;
        self.eat("\n")?;
        let mut block = vec![];
        while !self.eat("}")? {
            if self.token.kind == Kind::End {
                return Err(self.error("parse.body", "expected '}'"));
            }
            block.push(self.stmt()?);
            self.sep(true)?;
        }
        self.depth -= 1;
        Ok(block)
    }

    fn stmt(&mut self) -> Result<Stmt> {
        let pos = self.token.start;
        let kind = match self.token.text {
            "fix" | "var" => {
                let mutable = self.advance()?.text == "var";
                let name = self.name("parse.binding")?;
                let ty = if self.eat(":")? {
                    Some(self.ty()?)
                } else {
                    None
                };
                self.need("=", "parse.binding")?;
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
            "if" | "elif" => {
                self.advance()?;
                let cond = self.expr()?;
                let yes = self.block()?;
                let no = if self.token.text == "elif" {
                    self.enter()?;
                    let nested = self.stmt()?;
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
                Statement::If(cond, yes, no)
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
                    self.name("for.variable")?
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
                    Statement::Assign(lhs, op, self.expr()?)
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
        self.enter()?;
        let t = self.token;
        let kind = match t.text {
            "(" => {
                self.advance()?;
                let e = self.expr()?;
                self.need(")", "parse.paren")?;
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
                let name = self.name("parse.expr")?;
                let callee = if self.eat(".")? {
                    let module = self
                        .uses
                        .get(&name.id)
                        .ok_or_else(|| {
                            Diagnostic::new(t.start, "module.alias", "unknown module alias")
                        })?
                        .id
                        .clone();
                    let member = self.name("parse.member")?;
                    if self.token.text != "(" {
                        return Err(self.error("parse.args", "expected argument list"));
                    }
                    qualify(&module, &member.id)
                } else {
                    qualify(self.module, &name.id)
                };
                if self.eat("(")? {
                    let open = self.prev;
                    let mut args = vec![];
                    if !self.eat(")")? {
                        loop {
                            args.push(self.expr()?);
                            if !self.more(open, ")")? {
                                self.need(")", "parse.args")?;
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
        let mut chain = 0;
        loop {
            let op = self.token;
            let level = match op.text {
                "||" => 1,
                "&&" => 2,
                "==" | "!=" | "<" | "<=" | ">" | ">=" => 4,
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
            chain += 1;
            if chain + self.depth > 256 {
                return Err(self.error("src.nesting-limit", "nesting exceeds 256 levels"));
            }
            if level == 4 {
                let mut pairs = vec![];
                let mut dir = None;
                let mut neq = false;
                while matches!(self.token.text, "==" | "!=" | "<" | "<=" | ">" | ">=") {
                    let symbol = self.advance()?;
                    let here = symbol
                        .text
                        .chars()
                        .next()
                        .filter(|c| matches!(c, '<' | '>'));
                    if neq
                        || symbol.text == "!=" && !pairs.is_empty()
                        || dir.is_some() && here.is_some() && dir != here
                    {
                        return Err(Diagnostic::new(
                            symbol.start,
                            "expr.comparison-chain",
                            "inconsistent comparison chain",
                        ));
                    }
                    dir = dir.or(here);
                    neq = symbol.text == "!=";
                    pairs.push((symbol.text.to_owned(), self.prec(5)?));
                }
                expr = Expr {
                    pos: op.start,
                    kind: Expression::Compare(Box::new(expr), pairs),
                };
                continue;
            }
            self.advance()?;
            let rhs = self.prec(level + 1)?;
            expr = Expr {
                pos: op.start,
                kind: Expression::Binary(op.text.into(), Box::new(expr), Box::new(rhs)),
            };
        }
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
