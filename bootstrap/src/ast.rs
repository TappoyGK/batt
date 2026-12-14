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
    Idx,
    Buffer,
    Ptr(bool, Box<Ty>),
    Slice(bool, Box<Ty>),
    Item(String, Box<Ty>),
    Text,
    Data(String),
}

impl std::fmt::Display for Ty {
    fn fmt(&self, f: &mut std::fmt::Formatter<'_>) -> std::fmt::Result {
        match self {
            Self::Int(signed, bits) => write!(f, "{}{bits}", if *signed { "i" } else { "u" }),
            Self::Bool => f.write_str("bool"),
            Self::Void => f.write_str("void"),
            Self::Cli => f.write_str("Cli"),
            Self::Idx => f.write_str("idx"),
            Self::Buffer => f.write_str("TextBuf"),
            Self::Text => f.write_str("text"),
            Self::Ptr(w, t) => write!(f, "{} {t}", if *w { "mut" } else { "ref" }),
            Self::Slice(w, t) => write!(f, "{} [{t}]", if *w { "mut" } else { "ref" }),
            Self::Item(..) => f.write_str("Item"),
            Self::Data(id) => f.write_str(id.rsplit("::").next().unwrap()),
        }
    }
}

impl Ty {
    pub const U8: Self = Self::Int(false, 8);
    pub const DEFAULT_INT: Self = Self::Int(true, 64);

    pub fn primitive(name: &str) -> Option<Self> {
        Some(match name {
            "bool" => Self::Bool,
            "Cli" => Self::Cli,
            "idx" => Self::Idx,
            "TextBuf" => Self::Buffer,
            "text" => Self::Text,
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
            Self::Cli => "BattCli".into(),
            Self::Idx => "size_t".into(),
            Self::Buffer => "BattBuffer".into(),
            Self::Ptr(_, t) => format!("{} *", t.c()),
            Self::Slice(..) => "BattSlice".into(),
            Self::Item(_, t) => t.c(),
            Self::Text => "BattText".into(),
            Self::Data(id) if id.starts_with("std:list<") => "BattBuffer".into(),
            Self::Data(id) => format!("t_{}", mangle(id)),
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
    pub contract: Contract,
    pub method: Option<bool>,
    pub implementation: Option<usize>,
    pub name: Name,
    pub params: Vec<(Name, Ty)>,
    pub ret: Ty,
    pub err: Option<Ty>,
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
    Fail(Option<Expr>),
    Panic(Expr),
    Match(Expr, Vec<Arm>),
    If(Expr, Block, Block),
    While(Expr, Vec<Expr>, Block),
    Region(bool, Block),
    Each(Option<Name>, Name, Expr, bool, Block),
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
    Init(Ty, Vec<(Name, Expr)>),
    Variant(Ty, Name, Option<Box<Expr>>),
    Field(Box<Expr>, Name),
    Choice(Box<Expr>, Box<Expr>, Box<Expr>),
    Match(Box<Expr>, Vec<Arm>),
    Or(Box<Expr>, Box<Stmt>),
    Text(String),
    Template(Vec<Expr>),
    Buffer(Option<Box<Expr>>, Box<Expr>),
    Method(Box<Expr>, Name, bool, Vec<Expr>),
    Cast(Box<Expr>, Ty),
    Index(Box<Expr>, Box<Expr>),
    Slice(Box<Expr>, Option<Box<Expr>>, Option<Box<Expr>>),
    Array(bool, Vec<Expr>, Option<Box<Expr>>),
    Number(String),
    Bool(bool),
    Var(String),
    Unary(String, Box<Expr>),
    Binary(String, Box<Expr>, Box<Expr>),
    Call(Name, Vec<Expr>),
}
#[derive(Debug, Clone)]
pub struct Import {
    pub path: String,
    pub item: Option<Ty>,
    pub id: String,
    pub pos: usize,
    pub alias_pos: usize,
}

#[derive(Default, Debug)]
pub struct Parsed {
    pub param: bool,
    pub constants: Vec<(Name, Option<Ty>, Expr)>,
    pub allows: Vec<(usize, usize, Name)>,
    pub uses: std::collections::BTreeMap<String, Import>,
    pub funcs: Vec<Func>,
    pub types: Vec<Data>,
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
#[derive(Debug, Clone)]
pub struct Arm {
    pub pat: Expr,
    pub end: Option<(Expr, bool)>,
    pub body: Block,
}

#[derive(Debug, Clone)]
pub struct Data {
    pub name: Name,
    pub base: Option<Ty>,
    pub fields: Vec<(Name, Ty)>,
}
impl Data {
    pub fn plain(&self) -> bool {
        self.base.is_some() && self.fields.iter().all(|f| f.1 == Ty::Void)
    }
    pub fn member(&self, n: &Name) -> Result<(usize, Ty)> {
        self.fields
            .iter()
            .enumerate()
            .find(|(_, f)| f.0.id == n.id)
            .map(|(i, f)| (i, f.1.clone()))
            .ok_or_else(|| {
                Diagnostic::new(
                    n.pos,
                    if self.base.is_some() {
                        "enum.variant"
                    } else {
                        "struct.access"
                    },
                    format!("unknown member '{}'", n.id),
                )
            })
    }
}
impl Ty {
    pub fn limits(&self) -> Option<(i128, i128)> {
        match self {
            Self::Idx => Some((0, u64::MAX as i128)),
            Self::Int(true, b) => Some((-(1i128 << (b - 1)), (1i128 << (b - 1)) - 1)),
            Self::Int(false, b) => Some((0, (1i128 << b) - 1)),
            _ => None,
        }
    }
}

impl Ty {
    pub fn platform_name(id: &str) -> bool {
        matches!(
            id,
            "Cli" | "CliError" | "Exit" | "DirEntry" | "DirKind" | "Utf8Error"
        )
    }
    pub fn named(module: &str, id: &str) -> Self {
        Self::Data(if Self::platform_name(id) {
            id.into()
        } else {
            qualify(module, id)
        })
    }
}

impl Expr {
    pub fn binding(&self) -> Result<Name> {
        if let Expression::Var(id) = &self.kind {
            return Ok(Name {
                pos: self.pos,
                id: id.clone(),
            });
        }
        Err(Diagnostic::new(
            self.pos,
            "match.payload",
            "expected a binding or '_'",
        ))
    }
}

#[derive(Debug, Clone, Default)]
pub struct Contract {
    pub clauses: std::collections::BTreeMap<usize, String>,
    pub expects: Vec<Expr>,
    pub ensures: Vec<Expr>,
    pub stores: Vec<(String, String)>,
    pub returns: Vec<String>,
    pub public: bool,
}
impl Ty {
    pub fn write(&self) -> bool {
        matches!(self, Self::Ptr(true, _) | Self::Slice(true, _))
    }
    pub fn readonly(&self) -> Self {
        match self {
            Self::Ptr(_, t) => Self::Ptr(false, t.clone()),
            Self::Slice(_, t) => Self::Slice(false, t.clone()),
            _ => self.clone(),
        }
    }
    pub fn forbidden(&self) -> bool {
        match self {
            Self::Cli | Self::Void => true,
            Self::Ptr(_, t) | Self::Slice(_, t) | Self::Item(_, t) => t.forbidden(),
            _ => false,
        }
    }
    pub fn inner(&self) -> Option<&Self> {
        match self {
            Self::Ptr(_, t) | Self::Slice(_, t) => Some(t),
            _ => None,
        }
    }
    pub fn key(&self) -> String {
        match self {
            Self::Data(id) => id.clone(),
            Self::Ptr(w, t) => format!("p{w}{}", t.key()),
            Self::Slice(w, t) => format!("s{w}{}", t.key()),
            Self::Item(_, t) => t.key(),
            _ => self.c(),
        }
    }
}
