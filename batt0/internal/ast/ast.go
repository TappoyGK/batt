package ast

import "batt0/internal/token"

type TypeExpr struct {
	Pos   token.Pos
	IsMut bool
	Name  string
}

type Param struct {
	Pos  token.Pos
	Name string
	Type TypeExpr
}

type Signature struct {
	Pos          token.Pos
	HasSemi      bool
	EffectParams []Param
	PureParams   []Param
	ReturnType   *TypeExpr
}

// SourceFile (.bt)

type SourceFile struct {
	Filename     string
	PlatformPos  token.Pos
	PlatformName string
	Funcs        []*FuncDecl
}

type FuncDecl struct {
	Pos  token.Pos
	Name string
	Sig  Signature
	Body *Block
}

type Block struct {
	Pos   token.Pos
	Stmts []Stmt
}

type Stmt interface {
	stmtNode()
	Span() token.Pos
}

type CallStmt struct {
	Pos  token.Pos
	Expr Expr
}

func (*CallStmt) stmtNode()        {}
func (s *CallStmt) Span() token.Pos { return s.Pos }

type ReturnStmt struct {
	Pos   token.Pos
	Value Expr // nil if no value
}

func (*ReturnStmt) stmtNode()        {}
func (s *ReturnStmt) Span() token.Pos { return s.Pos }

type Expr interface {
	exprNode()
	Span() token.Pos
}

type IdentExpr struct {
	Pos  token.Pos
	Name string
}

func (*IdentExpr) exprNode()        {}
func (e *IdentExpr) Span() token.Pos { return e.Pos }

type StringLit struct {
	Pos   token.Pos
	Value string
}

func (*StringLit) exprNode()        {}
func (e *StringLit) Span() token.Pos { return e.Pos }

type ParenExpr struct {
	Pos  token.Pos
	Expr Expr
}

func (*ParenExpr) exprNode()        {}
func (e *ParenExpr) Span() token.Pos { return e.Pos }

type DerefExpr struct {
	Pos  token.Pos
	Expr Expr
}

func (*DerefExpr) exprNode()        {}
func (e *DerefExpr) Span() token.Pos { return e.Pos }

type SelectorExpr struct {
	Pos    token.Pos
	X      Expr
	Arrow  bool // true for ->, false for .
	Mutate bool // true for #
	Name   string
}

func (*SelectorExpr) exprNode()        {}
func (e *SelectorExpr) Span() token.Pos { return e.Pos }

type CallExpr struct {
	Pos        token.Pos
	Callee     Expr
	HasSemi    bool
	EffectArgs []Expr
	PureArgs   []Expr
}

func (*CallExpr) exprNode()        {}
func (e *CallExpr) Span() token.Pos { return e.Pos }

// PlatformFile (.bp)

type PlatformFile struct {
	Filename string
	Decls    []PlatformDecl
}

type PlatformDecl interface {
	platformDeclNode()
	Span() token.Pos
}

type OpaqueTypeDecl struct {
	Pos  token.Pos
	Name string
}

func (*OpaqueTypeDecl) platformDeclNode() {}
func (d *OpaqueTypeDecl) Span() token.Pos { return d.Pos }

type EffectDecl struct {
	Pos  token.Pos
	Name string
}

func (*EffectDecl) platformDeclNode() {}
func (d *EffectDecl) Span() token.Pos { return d.Pos }

type Enumerator struct {
	Pos   token.Pos
	Name  string
	Value string // decimal literal text
}

type EnumDecl struct {
	Pos   token.Pos
	Name  string
	Items []Enumerator
}

func (*EnumDecl) platformDeclNode() {}
func (d *EnumDecl) Span() token.Pos { return d.Pos }

type EntryDecl struct {
	Pos  token.Pos
	Name string
	Sig  Signature
}

func (*EntryDecl) platformDeclNode() {}
func (d *EntryDecl) Span() token.Pos { return d.Pos }

type OperationDecl struct {
	Pos      token.Pos
	TypeName string
	Mutate   bool
	Name     string
	Sig      Signature
}

func (*OperationDecl) platformDeclNode() {}
func (d *OperationDecl) Span() token.Pos { return d.Pos }
