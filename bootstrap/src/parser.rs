use crate::Diagnostic;
use crate::ast::*;
use crate::lexer::{Kind, Lexer, Token};

struct Parser<'a> {
    lexer: Lexer<'a>,
    token: Token<'a>,
    depth: usize,
    module: &'a str,
    role: Role,
    uses: std::collections::BTreeMap<String, Name>,
}

pub fn parse(source: &str, role: Role, module: &str) -> Result<Parsed> {
    let mut lexer = Lexer::new(source);
    let token = lexer.next()?;
    let mut p = Parser {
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
    }
    while p.eat("use")? {
        p.import()?;
    }
    let mut funcs = vec![];
    while p.token.kind != Kind::End {
        if !matches!(p.token.text, "fn" | "impl") {
            return Err(p.error("parse.trailing", "トップレベルの宣言が必要です"));
        }
        funcs.push(p.function()?);
    }
    if role == Role::Main && !funcs.iter().any(|f| f.name.id == "main") {
        return Err(p.error("entry.main", "入口の main 関数が必要です"));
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
            Err(self.error(code, format!("ここには '{s}' が必要です")))
        }
    }

    fn import(&mut self) -> Result<()> {
        let pos = self.token.start;
        let path = if self.token.kind == Kind::String {
            let s = self.advance()?.text;
            s[1..s.len() - 1].to_owned()
        } else {
            let mut path = self.name("module.path")?.id;
            if self.eat(":")? {
                path.push(':');
                path.push_str(&self.name("module.path")?.id);
            }
            while self.eat("/")? {
                path.push('/');
                path.push_str(&self.name("module.path")?.id);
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
                "入口の親からの相対パスが必要です",
            ));
        }
        if std {
            return Err(Diagnostic::new(
                pos,
                "module.std",
                "未対応の標準モジュールです",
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
                "use の別名が重複しています",
            ));
        }
        Ok(())
    }

    fn name(&mut self, code: &'static str) -> Result<Name> {
        let t = self.token;
        if t.kind != Kind::Word
            || Ty::primitive(t.text).is_some()
            || matches!(
                t.text,
                "platform"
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
            return Err(self.error(code, "識別子が必要です"));
        }
        self.advance()?;
        Ok(Name {
            pos: t.start,
            id: t.text.into(),
        })
    }

    fn ty(&mut self) -> Result<Ty> {
        let ty = Ty::primitive(self.token.text)
            .ok_or_else(|| self.error("type.unknown", "型名が必要です"))?;
        self.advance()?;
        Ok(ty)
    }

    fn function(&mut self) -> Result<Func> {
        let implementation = self.eat("impl")?;
        if implementation && self.role != Role::Implementation {
            return Err(self.error("module.impl", "impl は実装ファイルにだけ書けます"));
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
        } else if self.token.text != ")" {
            loop {
                let param = self.name("parse.parameter")?;
                self.need(":", code)?;
                params.push((param, self.ty()?));
                if !self.eat(",")? {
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
            implementation,
            name,
            params,
            ret,
            body,
        })
    }

    fn enter(&mut self) -> Result<()> {
        self.depth += 1;
        if self.depth > 128 {
            return Err(self.error("parse.depth", "構文の入れ子が深すぎます"));
        }
        Ok(())
    }

    fn block(&mut self) -> Result<Block> {
        self.enter()?;
        self.need("{", "parse.body")?;
        let mut block = vec![];
        while !self.eat("}")? {
            if self.token.kind == Kind::End {
                return Err(self.error("parse.body", "閉じる } が必要です"));
            }
            block.push(self.stmt()?);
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
                Statement::Return(if self.token.text == "}" {
                    None
                } else {
                    Some(self.expr()?)
                })
            }
            "if" => {
                self.advance()?;
                let cond = self.expr()?;
                let yes = self.block()?;
                let no = if !self.eat("else")? {
                    vec![]
                } else if self.token.text == "if" {
                    self.enter()?;
                    let stmt = self.stmt()?;
                    self.depth -= 1;
                    vec![stmt]
                } else {
                    self.block()?
                };
                Statement::If(cond, yes, no)
            }
            "while" => {
                self.advance()?;
                Statement::While(self.expr()?, self.block()?)
            }
            "for" => {
                self.advance()?;
                let name = self.name("parse.loop")?;
                self.need("in", "parse.loop")?;
                let lo = self.expr()?;
                self.need("..", "parse.loop")?;
                Statement::For(name, lo, self.expr()?, self.block()?)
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
                if self.eat("=")? {
                    Statement::Assign(lhs, self.expr()?)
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
            "!" | "~" | "-" => {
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
                            Diagnostic::new(
                                t.start,
                                "module.alias",
                                "このファイルに use がありません",
                            )
                        })?
                        .id
                        .clone();
                    let member = self.name("parse.member")?;
                    if self.token.text != "(" {
                        return Err(self.error("parse.args", "関数の引数が必要です"));
                    }
                    qualify(&module, &member.id)
                } else {
                    qualify(self.module, &name.id)
                };
                if self.eat("(")? {
                    let mut args = vec![];
                    if !self.eat(")")? {
                        loop {
                            args.push(self.expr()?);
                            if self.eat(")")? {
                                break;
                            }
                            self.need(",", "parse.args")?;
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
                "==" | "!=" => 3,
                "<" | "<=" | ">" | ">=" => 4,
                "|" => 5,
                "^" => 6,
                "&" => 7,
                "<<" | ">>" => 8,
                "+" | "-" => 9,
                "*" | "/" | "%" => 10,
                _ => break,
            };
            if level < min {
                break;
            }
            chain += 1;
            if chain > 128 {
                return Err(self.error("parse.depth", "式が長すぎます"));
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
