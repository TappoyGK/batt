//! パーサーと検査器が共有する構文木と論理名。
use crate::Diagnostic;

pub type Result<T> = std::result::Result<T, Diagnostic>;
pub type Block = Vec<Stmt>;

#[derive(Clone, Debug, PartialEq, Eq, PartialOrd, Ord)]
pub enum Ty {
    Int(bool, u8),
    Bool,
    Void,
    Cli,
    Args,
}

impl Ty {
    pub const U8: Self = Self::Int(false, 8);
    pub const DEFAULT_INT: Self = Self::Int(true, 64);

    pub fn primitive(name: &str) -> Option<Self> {
        Some(match name {
            "bool" => Self::Bool,
            "void" => Self::Void,
            "u8" => Self::U8,
            "u16" => Self::Int(false, 16),
            "u32" => Self::Int(false, 32),
            "u64" => Self::Int(false, 64),
            "i8" => Self::Int(true, 8),
            "i16" => Self::Int(true, 16),
            "i32" => Self::Int(true, 32),
            "i64" => Self::DEFAULT_INT,
            _ => return None,
        })
    }

    pub fn c(&self) -> String {
        match self {
            Self::Int(signed, bits) => format!("{}int{bits}_t", if *signed { "" } else { "u" }),
            Self::Bool => "bool".into(),
            Self::Void => "void".into(),
            Self::Cli => "BattCli *".into(),
            Self::Args => "BattArgs".into(),
        }
    }
}

#[derive(Debug, Clone)]
pub struct Name {
    pub pos: usize,
    pub id: String,
}

#[derive(Debug, Clone)]
pub struct Func {
    pub implementation: Option<usize>,
    pub name: Name,
    pub params: Vec<(Name, Ty)>,
    pub ret: Ty,
    pub body: Block,
    pub end: usize,
}

#[derive(Debug, Clone)]
pub struct Stmt {
    pub pos: usize,
    pub kind: Statement,
}

#[derive(Debug, Clone)]
pub enum Statement {
    Bind(bool, Name, Option<Ty>, Expr),
    Assign(Expr, String, usize, Expr),
    Scope(Block),
    Return(Option<Expr>),
    If(Expr, Block, Block),
    While(Expr, Block),
    For(Name, Expr, Expr, bool, bool, Block),
    Break,
    Continue,
    Eval(Expr),
}

#[derive(Debug, Clone)]
pub struct Expr {
    pub pos: usize,
    pub kind: Expression,
}

#[derive(Debug, Clone)]
pub enum Expression {
    Number(String),
    Bool(bool),
    Var(String),
    Unary(String, Box<Expr>),
    Binary(String, Box<Expr>, Box<Expr>),
    Call(Name, Vec<Expr>),
}
#[derive(Debug, Clone)]
pub struct Import {
    pub id: String,
    pub pos: usize,
    pub alias_pos: usize,
}

#[derive(Default, Debug)]
pub struct Parsed {
    pub uses: std::collections::BTreeMap<String, Import>,
    pub funcs: Vec<Func>,
}

#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum Role {
    Main,
    Contract,
    Implementation,
}

pub fn qualify(module: &str, id: &str) -> String {
    if module.is_empty() {
        id.into()
    } else {
        format!("{module}::{id}")
    }
}
pub fn mangle(name: &str) -> String {
    let mut out = String::new();
    for b in name.bytes() {
        if b.is_ascii_alphanumeric() {
            out.push(b as char);
        } else {
            out.push_str(&format!("_{b:02x}"));
        }
    }
    out
}
