package ast

import "batt0/internal/token"

type TypeExpr struct {
	Pos     token.Pos
	IsMut   bool
	IsPtr   bool
	IsSlice bool
	Module  string // optional module name or alias
	Name    string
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

type ContractClause struct {
	Pos       token.Pos
	IsEnsures bool // false = requires, true = ensures
	Cond      Expr
}

type UseDecl struct {
	Pos   token.Pos
	Name  string
	Alias string
}

type FuncSigDecl struct {
	Pos        token.Pos
	RecvType   string // non-empty for method `fn T.f` or `fn T.#f`
	RecvMutate bool
	Name       string
	Sig        Signature
	Contracts  []ContractClause
}

// HeaderFile (.bh)

type HeaderFile struct {
	Filename     string
	PlatformPos  token.Pos
	PlatformName string // optional
	Uses         []UseDecl
	Types        []*RefinedTypeDecl
	Structs      []*StructDecl
	Enums        []*EnumDecl
	FuncSigs     []*FuncSigDecl
}

// SourceFile (.bt)

type SourceFile struct {
	Filename     string
	PlatformPos  token.Pos
	PlatformName string // optional for module .bt
	Uses         []UseDecl
	Types        []*RefinedTypeDecl
	Structs      []*StructDecl
	Enums        []*EnumDecl
	Funcs        []*FuncDecl
}

type Module struct {
	Name   string
	Header *HeaderFile
	Files  []*SourceFile // a.bt or sorted a.bt/*.bt
}

type FuncDecl struct {
	Pos        token.Pos
	RecvType   string // non-empty for method `fn T.f` or `fn T.#f`
	RecvMutate bool
	Name       string
	Sig        Signature
	Contracts  []ContractClause
	Body       *Block
}

type Block struct {
	Pos   token.Pos
	Stmts []Stmt
}

type Stmt interface {
	stmtNode()
	Span() token.Pos
}

type LetStmt struct {
	Pos   token.Pos
	IsMut bool
	Name  string
	Type  *TypeExpr // optional
	Value Expr
}

func (*LetStmt) stmtNode()        {}
func (s *LetStmt) Span() token.Pos { return s.Pos }

type AssignStmt struct {
	Pos         token.Pos
	DerefExpr   Expr     // non-nil for `*expr = value`
	PtrTarget   string   // non-empty for `p->field = value` or `p->field[i] = value`
	PtrField    string   // non-empty when PtrTarget != ""
	IndexTarget string   // non-empty for `ident[index] = value`
	IndexExpr   Expr     // non-nil for `ident[index] = value` or `p->field[index] = value`
	Target      []string // e.g. ["x"] or ["x", "code"] when others are empty
	Value       Expr
}

func (*AssignStmt) stmtNode()        {}
func (s *AssignStmt) Span() token.Pos { return s.Pos }

type IfStmt struct {
	Pos      token.Pos
	Cond     Expr
	Then     *Block
	ElseIf   *IfStmt // optional
	ElseBody *Block  // optional
}

func (*IfStmt) stmtNode()        {}
func (s *IfStmt) Span() token.Pos { return s.Pos }

type WhileStmt struct {
	Pos        token.Pos
	Cond       Expr
	Invariants []Expr
	Body       *Block
}

func (*WhileStmt) stmtNode()        {}
func (s *WhileStmt) Span() token.Pos { return s.Pos }

type MatchArm struct {
	Pos      token.Pos
	Module   string // optional module name or alias
	TypeName string
	ItemName string
	BindName string // non-empty if payload binding (e.g. "content" or "_")
	Body     *Block
}

type MatchStmt struct {
	Pos    token.Pos
	Target Expr
	Arms   []MatchArm
}

func (*MatchStmt) stmtNode()        {}
func (s *MatchStmt) Span() token.Pos { return s.Pos }

type ArenaStmt struct {
	Pos  token.Pos
	Body *Block
}

func (*ArenaStmt) stmtNode()        {}
func (s *ArenaStmt) Span() token.Pos { return s.Pos }

type BreakStmt struct {
	Pos token.Pos
}

func (*BreakStmt) stmtNode()        {}
func (s *BreakStmt) Span() token.Pos { return s.Pos }

type ContinueStmt struct {
	Pos token.Pos
}

func (*ContinueStmt) stmtNode()        {}
func (s *ContinueStmt) Span() token.Pos { return s.Pos }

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

type ResultExpr struct {
	Pos token.Pos
}

func (*ResultExpr) exprNode()        {}
func (e *ResultExpr) Span() token.Pos { return e.Pos }

type SelfExpr struct {
	Pos token.Pos
}

func (*SelfExpr) exprNode()        {}
func (e *SelfExpr) Span() token.Pos { return e.Pos }

type IntLit struct {
	Pos   token.Pos
	Value string
}

func (*IntLit) exprNode()        {}
func (e *IntLit) Span() token.Pos { return e.Pos }

type ByteLit struct {
	Pos   token.Pos
	Value byte
}

func (*ByteLit) exprNode()        {}
func (e *ByteLit) Span() token.Pos { return e.Pos }

type BoolLit struct {
	Pos   token.Pos
	Value bool
}

func (*BoolLit) exprNode()        {}
func (e *BoolLit) Span() token.Pos { return e.Pos }

type StringLit struct {
	Pos   token.Pos
	Value string
}

func (*StringLit) exprNode()        {}
func (e *StringLit) Span() token.Pos { return e.Pos }

type FieldInit struct {
	Pos   token.Pos
	Name  string
	Value Expr
}

type StructLit struct {
	Pos      token.Pos
	Module   string // optional module name or alias
	TypeName string
	Fields   []FieldInit
}

func (*StructLit) exprNode()        {}
func (e *StructLit) Span() token.Pos { return e.Pos }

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

type UnaryExpr struct {
	Pos  token.Pos
	Op   token.Kind // MINUS or BANG
	Expr Expr
}

func (*UnaryExpr) exprNode()        {}
func (e *UnaryExpr) Span() token.Pos { return e.Pos }

type NewExpr struct {
	Pos  token.Pos
	Expr Expr
}

func (*NewExpr) exprNode()        {}
func (e *NewExpr) Span() token.Pos { return e.Pos }

type NewSliceExpr struct {
	Pos     token.Pos
	Elems   []Expr // non-empty for `new [e1, e2, ...]`, empty for `new []` (when Init == nil)
	Init    Expr   // non-nil for `new [init; len]`
	LenExpr Expr   // non-nil for `new [init; len]`
}

func (*NewSliceExpr) exprNode()        {}
func (e *NewSliceExpr) Span() token.Pos { return e.Pos }

type IndexExpr struct {
	Pos   token.Pos
	X     Expr
	Index Expr
}

func (*IndexExpr) exprNode()        {}
func (e *IndexExpr) Span() token.Pos { return e.Pos }

type SliceExpr struct {
	Pos  token.Pos
	X    Expr
	Low  Expr // nil if omitted
	High Expr // nil if omitted
}

func (*SliceExpr) exprNode()        {}
func (e *SliceExpr) Span() token.Pos { return e.Pos }

type KeepExpr struct {
	Pos  token.Pos
	Expr Expr
}

func (*KeepExpr) exprNode()        {}
func (e *KeepExpr) Span() token.Pos { return e.Pos }

type BinaryExpr struct {
	Pos   token.Pos
	Op    token.Kind
	Left  Expr
	Right Expr
}

func (*BinaryExpr) exprNode()        {}
func (e *BinaryExpr) Span() token.Pos { return e.Pos }

type SelectorExpr struct {
	Pos    token.Pos
	X      Expr
	Arrow  bool // true for ->, false for .
	Mutate bool // true for #
	Name   string
}

func (*SelectorExpr) exprNode()        {}
func (e *SelectorExpr) Span() token.Pos { return e.Pos }

type CallArg struct {
	Pos    token.Pos
	Mutate bool // true for `#expr`
	Expr   Expr
}

type CallExpr struct {
	Pos        token.Pos
	Callee     Expr
	HasSemi    bool
	EffectArgs []CallArg
	PureArgs   []CallArg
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

type RefinedTypeDecl struct {
	Pos        token.Pos
	Name       string
	BaseModule string // optional module name or alias
	BaseName   string
	Cond       Expr
}

func (*RefinedTypeDecl) platformDeclNode() {}
func (d *RefinedTypeDecl) Span() token.Pos { return d.Pos }

type FieldDecl struct {
	Pos  token.Pos
	Name string
	Type TypeExpr
}

type StructDecl struct {
	Pos    token.Pos
	Name   string
	Fields []FieldDecl
}

func (*StructDecl) platformDeclNode() {}
func (d *StructDecl) Span() token.Pos { return d.Pos }

type Enumerator struct {
	Pos     token.Pos
	Name    string
	Value   string    // non-empty for integer enum
	Payload *TypeExpr // non-nil for tagged enum variant with payload
}

type EnumDecl struct {
	Pos   token.Pos
	Name  string
	Items []Enumerator
}

func (*EnumDecl) platformDeclNode() {}
func (d *EnumDecl) Span() token.Pos { return d.Pos }

type EntryDecl struct {
	Pos       token.Pos
	Name      string
	Sig       Signature
	Contracts []ContractClause
}

func (*EntryDecl) platformDeclNode() {}
func (d *EntryDecl) Span() token.Pos { return d.Pos }

type OperationDecl struct {
	Pos       token.Pos
	TypeName  string
	Mutate    bool
	Name      string
	Sig       Signature
	Contracts []ContractClause
}

func (*OperationDecl) platformDeclNode() {}
func (d *OperationDecl) Span() token.Pos { return d.Pos }
