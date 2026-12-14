use crate::Diagnostic;
use crate::ast::*;
use crate::lexer::{Kind, Lexer, Token};

struct Parser<'a> {
    lexer: Lexer<'a>,
    token: Token<'a>,
    depth: usize,
}

pub fn parse(source: &str) -> Result<Vec<Func>> {
    let mut lexer = Lexer::new(source);
    let token = lexer.next()?;
    let mut p = Parser {
        lexer,
        token,
        depth: 0,
    };
    for part in ["platform", "std", ":", "cli"] {
        p.need(part, "entry.platform")?;
    }
    let mut funcs = vec![];
    while p.token.kind != Kind::End {
        if p.token.text != "fn" {
            return Err(p.error("parse.trailing", "トップレベルには関数宣言が必要です"));
        }
        funcs.push(p.function()?);
    }
    if !funcs.iter().any(|f| f.name.id == "main") {
        return Err(p.error("entry.main", "入口の main 関数が必要です"));
    }
    Ok(funcs)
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
        self.need("fn", "parse.fn")?;
        let name = self.name("parse.fn")?;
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
        let body = self.block()?;
        Ok(Func {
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
                    Expression::Call(name.id, args)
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
