package checker

import (
	"fmt"
	"math"
	"strconv"

	"batt0/internal/ast"
	"batt0/internal/token"
)

type TypeKind int

const (
	KindText TypeKind = iota
	KindOpaque
	KindEffect
	KindEnum
)

type NamedType struct {
	Name       string
	Kind       TypeKind
	EnumValues map[string]int32
	Ops        map[string]*OpInfo
}

type Type struct {
	IsMut bool
	Named *NamedType
}

func (t Type) String() string {
	if t.Named == nil {
		return "<void>"
	}
	if t.IsMut {
		return "mut " + t.Named.Name
	}
	return t.Named.Name
}

func (t Type) Equal(other Type) bool {
	return t.IsMut == other.IsMut && t.Named == other.Named
}

func (t Type) IsEffect() bool {
	return t.Named != nil && t.Named.Kind == KindEffect
}

type ResolvedSig struct {
	HasSemi      bool
	EffectParams []Type
	PureParams   []Type
	ReturnType   *Type
}

func (s ResolvedSig) Equal(other ResolvedSig) bool {
	if s.HasSemi != other.HasSemi {
		return false
	}
	if len(s.EffectParams) != len(other.EffectParams) || len(s.PureParams) != len(other.PureParams) {
		return false
	}
	for i := range s.EffectParams {
		if !s.EffectParams[i].Equal(other.EffectParams[i]) {
			return false
		}
	}
	for i := range s.PureParams {
		if !s.PureParams[i].Equal(other.PureParams[i]) {
			return false
		}
	}
	if (s.ReturnType == nil) != (other.ReturnType == nil) {
		return false
	}
	if s.ReturnType != nil && !s.ReturnType.Equal(*other.ReturnType) {
		return false
	}
	return true
}

type OpInfo struct {
	Owner  *NamedType
	Mutate bool
	Name   string
	Sig    ResolvedSig
}

type FuncInfo struct {
	Decl    *ast.FuncDecl
	Sig     ResolvedSig
	IsEntry bool
}

type CallTargetKind int

const (
	CallFunc CallTargetKind = iota
	CallOp
)

type CallResolution struct {
	Kind     CallTargetKind
	Func     *FuncInfo
	Op       *OpInfo
	Receiver ast.Expr // for CallOp (already unwrapped if Arrow is true? No, stores SelectorExpr.X)
	Arrow    bool     // true if p->op(...)
}

type SelectorResolution struct {
	IsEnumValue bool
	EnumType    *NamedType
	EnumName    string
	Op          *OpInfo
}

type CheckedProgram struct {
	Platform   *ast.PlatformFile
	Source     *ast.SourceFile
	Types      map[string]*NamedType
	Entries    map[string]ResolvedSig
	Funcs      map[string]*FuncInfo
	Calls      map[*ast.CallExpr]*CallResolution
	Selectors  map[*ast.SelectorExpr]*SelectorResolution
	ExprTypes  map[ast.Expr]Type
}

type checker struct {
	prog      *CheckedProgram
	textType  *NamedType
	curFunc   *FuncInfo
	params    map[string]Type
	usedEffs  map[string]bool
	effParams map[string]token.Pos
}

func Check(pf *ast.PlatformFile, sf *ast.SourceFile) (*CheckedProgram, error) {
	textType := &NamedType{Name: "text", Kind: KindText}
	prog := &CheckedProgram{
		Platform:  pf,
		Source:    sf,
		Types:     map[string]*NamedType{"text": textType},
		Entries:   map[string]ResolvedSig{},
		Funcs:     map[string]*FuncInfo{},
		Calls:     map[*ast.CallExpr]*CallResolution{},
		Selectors: map[*ast.SelectorExpr]*SelectorResolution{},
		ExprTypes: map[ast.Expr]Type{},
	}
	c := &checker{prog: prog, textType: textType}

	if err := c.checkPlatform(pf); err != nil {
		return nil, err
	}
	if sf == nil {
		return prog, nil
	}
	if err := c.checkSource(sf); err != nil {
		return nil, err
	}
	return prog, nil
}

func (c *checker) checkPlatform(pf *ast.PlatformFile) error {
	// Pass 1: register types (opaque, effect, enum)
	for _, decl := range pf.Decls {
		switch d := decl.(type) {
		case *ast.OpaqueTypeDecl:
			if err := c.declareType(d.Pos, d.Name, KindOpaque); err != nil {
				return err
			}
		case *ast.EffectDecl:
			if err := c.declareType(d.Pos, d.Name, KindEffect); err != nil {
				return err
			}
		case *ast.EnumDecl:
			if err := c.declareEnum(d); err != nil {
				return err
			}
		}
	}

	// Pass 2: register entries and operations
	for _, decl := range pf.Decls {
		switch d := decl.(type) {
		case *ast.EntryDecl:
			if d.Name == "_" {
				return fmt.Errorf("%s: 入口関数名に '_' は使用できません", d.Pos)
			}
			if _, exists := c.prog.Entries[d.Name]; exists {
				return fmt.Errorf("%s: 入口関数 %q が重複して宣言されています", d.Pos, d.Name)
			}
			sig, err := c.resolveSignature(d.Sig)
			if err != nil {
				return err
			}
			c.prog.Entries[d.Name] = sig
		case *ast.OperationDecl:
			if err := c.declareOperation(d); err != nil {
				return err
			}
		}
	}
	return nil
}

func (c *checker) declareType(pos token.Pos, name string, kind TypeKind) error {
	if name == "_" {
		return fmt.Errorf("%s: 型名に '_' は使用できません", pos)
	}
	if _, exists := c.prog.Types[name]; exists {
		return fmt.Errorf("%s: 型 %q が重複して宣言されています", pos, name)
	}
	c.prog.Types[name] = &NamedType{
		Name: name,
		Kind: kind,
		Ops:  map[string]*OpInfo{},
	}
	return nil
}

func (c *checker) declareEnum(d *ast.EnumDecl) error {
	if err := c.declareType(d.Pos, d.Name, KindEnum); err != nil {
		return err
	}
	nt := c.prog.Types[d.Name]
	nt.EnumValues = map[string]int32{}
	seenVals := map[int32]string{}

	for _, item := range d.Items {
		if item.Name == "_" {
			return fmt.Errorf("%s: 列挙値名に '_' は使用できません", item.Pos)
		}
		if _, exists := nt.EnumValues[item.Name]; exists {
			return fmt.Errorf("%s: 列挙型 %q 内で列挙値 %q が重複しています", item.Pos, d.Name, item.Name)
		}
		v, err := strconv.ParseInt(item.Value, 10, 64)
		if err != nil || v < 0 || v > math.MaxInt32 {
			return fmt.Errorf("%s: 列挙値 %q の整数値 %s は 0 以上 %d 以下である必要があります", item.Pos, item.Name, item.Value, math.MaxInt32)
		}
		iv := int32(v)
		if prev, dup := seenVals[iv]; dup {
			return fmt.Errorf("%s: 列挙型 %q で整数値 %d が %q と重複しています", item.Pos, d.Name, iv, prev)
		}
		seenVals[iv] = item.Name
		nt.EnumValues[item.Name] = iv
	}
	return nil
}

func (c *checker) declareOperation(d *ast.OperationDecl) error {
	if d.Name == "_" {
		return fmt.Errorf("%s: 操作名に '_' は使用できません", d.Pos)
	}
	nt, ok := c.prog.Types[d.TypeName]
	if !ok {
		return fmt.Errorf("%s: 未定義の型 %q に対する操作宣言です", d.Pos, d.TypeName)
	}
	if nt.Kind != KindOpaque && nt.Kind != KindEffect {
		return fmt.Errorf("%s: 型 %q には操作を宣言できません", d.Pos, d.TypeName)
	}
	if _, exists := nt.Ops[d.Name]; exists {
		return fmt.Errorf("%s: 型 %q に操作 %q が重複して宣言されています（# の有無のみが異なる同名操作も不可）", d.Pos, d.TypeName, d.Name)
	}
	sig, err := c.resolveSignature(d.Sig)
	if err != nil {
		return err
	}
	nt.Ops[d.Name] = &OpInfo{
		Owner:  nt,
		Mutate: d.Mutate,
		Name:   d.Name,
		Sig:    sig,
	}
	return nil
}

func (c *checker) resolveType(te ast.TypeExpr) (Type, error) {
	nt, ok := c.prog.Types[te.Name]
	if !ok {
		return Type{}, fmt.Errorf("%s: 未定義の型 %q", te.Pos, te.Name)
	}
	return Type{IsMut: te.IsMut, Named: nt}, nil
}

func (c *checker) resolveSignature(sig ast.Signature) (ResolvedSig, error) {
	rs := ResolvedSig{HasSemi: sig.HasSemi}
	seenParam := map[string]bool{}

	for _, p := range sig.EffectParams {
		if p.Name != "_" {
			if seenParam[p.Name] {
				return ResolvedSig{}, fmt.Errorf("%s: 仮引数 %q が重複しています", p.Pos, p.Name)
			}
			seenParam[p.Name] = true
		}
		t, err := c.resolveType(p.Type)
		if err != nil {
			return ResolvedSig{}, err
		}
		if !t.IsEffect() {
			return ResolvedSig{}, fmt.Errorf("%s: ';' の左側にはエフェクト型のみ指定できます（%s は非エフェクト型）", p.Pos, t)
		}
		rs.EffectParams = append(rs.EffectParams, t)
	}

	for _, p := range sig.PureParams {
		if p.Name != "_" {
			if seenParam[p.Name] {
				return ResolvedSig{}, fmt.Errorf("%s: 仮引数 %q が重複しています", p.Pos, p.Name)
			}
			seenParam[p.Name] = true
		}
		t, err := c.resolveType(p.Type)
		if err != nil {
			return ResolvedSig{}, err
		}
		if t.IsEffect() {
			return ResolvedSig{}, fmt.Errorf("%s: エフェクト型 %s は ';' の左側に指定する必要があります", p.Pos, t)
		}
		rs.PureParams = append(rs.PureParams, t)
	}

	if sig.ReturnType != nil {
		rt, err := c.resolveType(*sig.ReturnType)
		if err != nil {
			return ResolvedSig{}, err
		}
		rs.ReturnType = &rt
	}
	return rs, nil
}

func (c *checker) checkSource(sf *ast.SourceFile) error {
	// Pass 1: register all functions
	for _, fn := range sf.Funcs {
		if fn.Name == "_" {
			return fmt.Errorf("%s: 関数名に '_' は使用できません", fn.Pos)
		}
		if _, exists := c.prog.Funcs[fn.Name]; exists {
			return fmt.Errorf("%s: 関数 %q が重複して定義されています", fn.Pos, fn.Name)
		}
		sig, err := c.resolveSignature(fn.Sig)
		if err != nil {
			return err
		}
		_, isEntry := c.prog.Entries[fn.Name]
		c.prog.Funcs[fn.Name] = &FuncInfo{
			Decl:    fn,
			Sig:     sig,
			IsEntry: isEntry,
		}
	}

	// Verify every entry declaration has a matching definition
	for name, entrySig := range c.prog.Entries {
		fn, ok := c.prog.Funcs[name]
		if !ok {
			return fmt.Errorf("%s: 入口関数 %q の定義がありません", sf.Filename, name)
		}
		if !fn.Sig.Equal(entrySig) {
			return fmt.Errorf("%s: 入口関数 %q のシグネチャがプラットフォーム宣言と一致しません", fn.Decl.Pos, name)
		}
	}

	// Pass 2: type-check function bodies
	for _, fn := range sf.Funcs {
		fi := c.prog.Funcs[fn.Name]
		if err := c.checkFuncBody(fi); err != nil {
			return err
		}
	}
	return nil
}

func (c *checker) checkFuncBody(fi *FuncInfo) error {
	c.curFunc = fi
	c.params = map[string]Type{}
	c.usedEffs = map[string]bool{}
	c.effParams = map[string]token.Pos{}

	for i, p := range fi.Decl.Sig.EffectParams {
		if p.Name != "_" {
			c.params[p.Name] = fi.Sig.EffectParams[i]
			c.effParams[p.Name] = p.Pos
		}
	}
	for i, p := range fi.Decl.Sig.PureParams {
		if p.Name != "_" {
			c.params[p.Name] = fi.Sig.PureParams[i]
		}
	}

	for _, stmt := range fi.Decl.Body.Stmts {
		if err := c.checkStmt(stmt); err != nil {
			return err
		}
	}

	// Terminating statement check
	if fi.Sig.ReturnType != nil {
		if len(fi.Decl.Body.Stmts) == 0 {
			return fmt.Errorf("%s: 戻り値のある関数 %q は return 文で終わる必要があります", fi.Decl.Pos, fi.Decl.Name)
		}
		if _, ok := fi.Decl.Body.Stmts[len(fi.Decl.Body.Stmts)-1].(*ast.ReturnStmt); !ok {
			return fmt.Errorf("%s: 戻り値のある関数 %q は return 文で終わる必要があります", fi.Decl.Pos, fi.Decl.Name)
		}
	}

	// Unused effect parameter check (excluding '_')
	for _, p := range fi.Decl.Sig.EffectParams {
		if p.Name != "_" && !c.usedEffs[p.Name] {
			return fmt.Errorf("%s: エフェクト仮引数 %q が関数本体内で使用されていません（不要な場合は '_' を使用してください）", p.Pos, p.Name)
		}
	}
	return nil
}

func (c *checker) checkStmt(stmt ast.Stmt) error {
	switch s := stmt.(type) {
	case *ast.CallStmt:
		call, ok := s.Expr.(*ast.CallExpr)
		if !ok {
			return fmt.Errorf("%s: 呼び出し文の式は呼び出しである必要があります", s.Pos)
		}
		_, _, err := c.checkCall(call)
		return err
	case *ast.ReturnStmt:
		if c.curFunc.Sig.ReturnType == nil {
			if s.Value != nil {
				return fmt.Errorf("%s: 戻り値のない関数で return に式を指定できません", s.Pos)
			}
			return nil
		}
		if s.Value == nil {
			return fmt.Errorf("%s: 戻り値のある関数では return に %s 型の式が必要です", s.Pos, *c.curFunc.Sig.ReturnType)
		}
		vt, _, err := c.checkExpr(s.Value)
		if err != nil {
			return err
		}
		if !vt.Equal(*c.curFunc.Sig.ReturnType) {
			return fmt.Errorf("%s: return の型 %s が関数の戻り値型 %s と一致しません", s.Pos, vt, *c.curFunc.Sig.ReturnType)
		}
		return nil
	default:
		return fmt.Errorf("%s: 未対応の文です", stmt.Span())
	}
}

func (c *checker) markEffectUsed(expr ast.Expr) {
	switch e := expr.(type) {
	case *ast.IdentExpr:
		if _, isEff := c.effParams[e.Name]; isEff {
			c.usedEffs[e.Name] = true
		}
	case *ast.ParenExpr:
		c.markEffectUsed(e.Expr)
	case *ast.DerefExpr:
		c.markEffectUsed(e.Expr)
	}
}

// checkExpr returns (type, isMutableTarget, error).
func (c *checker) checkExpr(expr ast.Expr) (Type, bool, error) {
	switch e := expr.(type) {
	case *ast.IdentExpr:
		if e.Name == "_" {
			return Type{}, false, fmt.Errorf("%s: ブランク識別子 '_' は式の中で参照できません", e.Pos)
		}
		if t, ok := c.params[e.Name]; ok {
			c.prog.ExprTypes[e] = t
			return t, false, nil
		}
		return Type{}, false, fmt.Errorf("%s: 未定義の識別子 %q", e.Pos, e.Name)
	case *ast.StringLit:
		t := Type{Named: c.textType}
		c.prog.ExprTypes[e] = t
		return t, false, nil
	case *ast.ParenExpr:
		t, mut, err := c.checkExpr(e.Expr)
		if err != nil {
			return Type{}, false, err
		}
		c.prog.ExprTypes[e] = t
		return t, mut, nil
	case *ast.DerefExpr:
		t, _, err := c.checkExpr(e.Expr)
		if err != nil {
			return Type{}, false, err
		}
		if !t.IsMut {
			return Type{}, false, fmt.Errorf("%s: 参照型ではない %s に '*' は適用できません", e.Pos, t)
		}
		deref := Type{IsMut: false, Named: t.Named}
		c.prog.ExprTypes[e] = deref
		return deref, true, nil
	case *ast.SelectorExpr:
		// Enum value selection: T.m
		if !e.Arrow && !e.Mutate {
			if id, ok := e.X.(*ast.IdentExpr); ok {
				if _, isParam := c.params[id.Name]; !isParam {
					if nt, isType := c.prog.Types[id.Name]; isType && nt.Kind == KindEnum {
						if _, ok := nt.EnumValues[e.Name]; !ok {
							return Type{}, false, fmt.Errorf("%s: 列挙型 %q に値 %q は存在しません", e.Pos, nt.Name, e.Name)
						}
						c.prog.Selectors[e] = &SelectorResolution{
							IsEnumValue: true,
							EnumType:    nt,
							EnumName:    e.Name,
						}
						t := Type{Named: nt}
						c.prog.ExprTypes[e] = t
						return t, false, nil
					}
				}
			}
		}
		return Type{}, false, fmt.Errorf("%s: 操作の選択は呼び出しの対象としてのみ使用できます", e.Pos)
	case *ast.CallExpr:
		rt, hasRet, err := c.checkCall(e)
		if err != nil {
			return Type{}, false, err
		}
		if !hasRet {
			return Type{}, false, fmt.Errorf("%s: 戻り値のない呼び出しは値が必要な位置に書けません", e.Pos)
		}
		c.prog.ExprTypes[e] = rt
		return rt, false, nil
	default:
		return Type{}, false, fmt.Errorf("%s: 未対応の式です", expr.Span())
	}
}

func (c *checker) checkCall(call *ast.CallExpr) (Type, bool, error) {
	switch callee := call.Callee.(type) {
	case *ast.IdentExpr:
		if callee.Name == "_" {
			return Type{}, false, fmt.Errorf("%s: '_' は呼び出せません", callee.Pos)
		}
		fi, ok := c.prog.Funcs[callee.Name]
		if !ok {
			return Type{}, false, fmt.Errorf("%s: 未定義の関数 %q", callee.Pos, callee.Name)
		}
		if err := c.checkCallArgs(call, fi.Sig); err != nil {
			return Type{}, false, err
		}
		c.prog.Calls[call] = &CallResolution{
			Kind: CallFunc,
			Func: fi,
		}
		if fi.Sig.ReturnType == nil {
			return Type{}, false, nil
		}
		return *fi.Sig.ReturnType, true, nil

	case *ast.SelectorExpr:
		recvType, recvMutable, err := c.checkExpr(callee.X)
		if err != nil {
			return Type{}, false, err
		}
		var targetType *NamedType
		var canMutate bool
		if callee.Arrow {
			if !recvType.IsMut {
				return Type{}, false, fmt.Errorf("%s: 参照型ではない %s に '->' は適用できません", callee.Pos, recvType)
			}
			targetType = recvType.Named
			canMutate = true
		} else {
			if recvType.IsMut {
				return Type{}, false, fmt.Errorf("%s: 直接選択の対象の型 %s に操作 %q の宣言がありません", callee.Pos, recvType, callee.Name)
			}
			targetType = recvType.Named
			canMutate = recvMutable
		}

		op, ok := targetType.Ops[callee.Name]
		if !ok {
			return Type{}, false, fmt.Errorf("%s: 型 %q に操作 %q の宣言がありません", callee.Pos, targetType.Name, callee.Name)
		}
		if op.Mutate && !callee.Mutate {
			return Type{}, false, fmt.Errorf("%s: 操作 %s.#%s の呼び出しには '#' が必要です", callee.Pos, targetType.Name, callee.Name)
		}
		if !op.Mutate && callee.Mutate {
			return Type{}, false, fmt.Errorf("%s: 操作 %s.%s は更新対象を取らないため '#' を付けられません", callee.Pos, targetType.Name, callee.Name)
		}
		if op.Mutate && !canMutate {
			return Type{}, false, fmt.Errorf("%s: 更新対象 %s が更新可能ではありません", callee.Pos, targetType.Name)
		}
		if err := c.checkCallArgs(call, op.Sig); err != nil {
			return Type{}, false, err
		}

		if targetType.Kind == KindEffect {
			c.markEffectUsed(callee.X)
		}

		c.prog.Selectors[callee] = &SelectorResolution{Op: op}
		c.prog.Calls[call] = &CallResolution{
			Kind:     CallOp,
			Op:       op,
			Receiver: callee.X,
			Arrow:    callee.Arrow,
		}
		if op.Sig.ReturnType == nil {
			return Type{}, false, nil
		}
		return *op.Sig.ReturnType, true, nil

	default:
		return Type{}, false, fmt.Errorf("%s: 呼び出し不可能な式です", call.Pos)
	}
}

func (c *checker) checkCallArgs(call *ast.CallExpr, sig ResolvedSig) error {
	if call.HasSemi != sig.HasSemi {
		if sig.HasSemi {
			return fmt.Errorf("%s: エフェクト引数と純粋引数を ';' で区切る必要があります", call.Pos)
		}
		return fmt.Errorf("%s: エフェクトを持たない呼び出しに ';' は書けません", call.Pos)
	}
	if len(call.EffectArgs) != len(sig.EffectParams) {
		return fmt.Errorf("%s: エフェクト実引数の個数が一致しません（期待 %d, 実際 %d）", call.Pos, len(sig.EffectParams), len(call.EffectArgs))
	}
	if len(call.PureArgs) != len(sig.PureParams) {
		return fmt.Errorf("%s: 実引数の個数が一致しません（期待 %d, 実際 %d）", call.Pos, len(sig.PureParams), len(call.PureArgs))
	}
	for i, arg := range call.EffectArgs {
		t, _, err := c.checkExpr(arg)
		if err != nil {
			return err
		}
		if !t.Equal(sig.EffectParams[i]) {
			return fmt.Errorf("%s: エフェクト実引数 %d の型 %s が仮引数の型 %s と一致しません", arg.Span(), i+1, t, sig.EffectParams[i])
		}
		c.markEffectUsed(arg)
	}
	for i, arg := range call.PureArgs {
		t, _, err := c.checkExpr(arg)
		if err != nil {
			return err
		}
		if !t.Equal(sig.PureParams[i]) {
			return fmt.Errorf("%s: 実引数 %d の型 %s が仮引数の型 %s と一致しません", arg.Span(), i+1, t, sig.PureParams[i])
		}
	}
	return nil
}
