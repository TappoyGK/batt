package checker

import (
	"fmt"
	"math"
	"sort"
	"strconv"

	"batt0/internal/ast"
	"batt0/internal/token"
)

type TypeKind int

const (
	KindBool TypeKind = iota
	KindU8
	KindI64
	KindText
	KindOpaque
	KindEffect
	KindStruct
	KindEnum       // integer enum
	KindTaggedEnum // tagged union / ADT
	KindRefined
)

type FieldInfo struct {
	Name string
	Type Type
}

type VariantInfo struct {
	Name    string
	Tag     int32
	Payload *Type // nil if no payload
}

type NamedType struct {
	Name        string
	Kind        TypeKind
	EnumValues  map[string]int32        // KindEnum
	Variants    map[string]*VariantInfo // KindTaggedEnum
	VariantList []*VariantInfo          // KindTaggedEnum (declaration order)
	Fields      map[string]*FieldInfo   // KindStruct
	FieldList   []*FieldInfo            // KindStruct (declaration order)
	Ops         map[string]*OpInfo
	Base        *NamedType           // KindRefined
	RefinedDecl *ast.RefinedTypeDecl // KindRefined
	StructDecl  *ast.StructDecl      // KindStruct
	EnumDecl    *ast.EnumDecl        // KindEnum / KindTaggedEnum
}

func (nt *NamedType) Underlying() *NamedType {
	cur := nt
	for cur != nil && cur.Kind == KindRefined && cur.Base != nil {
		cur = cur.Base
	}
	return cur
}

func (nt *NamedType) HasAnyPayload() bool {
	for _, v := range nt.VariantList {
		if v.Payload != nil {
			return true
		}
	}
	return false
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

func (t Type) Underlying() Type {
	if t.Named == nil {
		return t
	}
	return Type{IsMut: t.IsMut, Named: t.Named.Underlying()}
}

func (t Type) Compatible(other Type) bool {
	if t.IsMut != other.IsMut {
		return false
	}
	if t.Named == nil || other.Named == nil {
		return t.Named == other.Named
	}
	return t.Named.Underlying() == other.Named.Underlying()
}

func (t Type) IsEffect() bool {
	return t.Named != nil && t.Named.Underlying().Kind == KindEffect
}

func (t Type) IsInt() bool {
	if t.IsMut || t.Named == nil {
		return false
	}
	u := t.Named.Underlying().Kind
	return u == KindU8 || u == KindI64
}

func (t Type) IsRefined() bool {
	return !t.IsMut && t.Named != nil && t.Named.Kind == KindRefined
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

type EntryInfo struct {
	Decl *ast.EntryDecl
	Sig  ResolvedSig
}

type OpInfo struct {
	Decl      *ast.OperationDecl // nil for builtin ops
	IsBuiltin bool
	Owner     *NamedType
	Mutate    bool
	Name      string
	Sig       ResolvedSig
}

type FuncInfo struct {
	Decl    *ast.FuncDecl
	Sig     ResolvedSig
	IsEntry bool
	Entry   *EntryInfo // non-nil when IsEntry
}

type CallTargetKind int

const (
	CallFunc CallTargetKind = iota
	CallOp
	CallVariant
)

type CallResolution struct {
	Kind     CallTargetKind
	Func     *FuncInfo
	Op       *OpInfo
	Receiver ast.Expr
	Arrow    bool
	EnumType *NamedType
	Variant  *VariantInfo
}

type SelectorResolution struct {
	IsEnumValue   bool
	IsTaggedValue bool
	IsField       bool
	EnumType      *NamedType
	EnumName      string
	Field         *FieldInfo
	Op            *OpInfo
}

type CheckedProgram struct {
	Platform    *ast.PlatformFile
	Source      *ast.SourceFile
	Types       map[string]*NamedType
	Entries     map[string]*EntryInfo
	Funcs       map[string]*FuncInfo
	Calls       map[*ast.CallExpr]*CallResolution
	Selectors   map[*ast.SelectorExpr]*SelectorResolution
	ExprTypes   map[ast.Expr]Type
	LetTypes    map[*ast.LetStmt]Type
	AssignTypes map[*ast.AssignStmt]Type
	MatchTypes  map[*ast.MatchStmt]*NamedType
}

type varInfo struct {
	typ     Type
	isMut   bool
	isParam bool
}

type checker struct {
	prog            *CheckedProgram
	boolType        *NamedType
	u8Type          *NamedType
	i64Type         *NamedType
	textType        *NamedType
	curFunc         *FuncInfo
	scopes          []map[string]*varInfo
	usedEffs        map[string]bool
	effParams       map[string]token.Pos
	loopDepth       int
	inContract      bool
	allowResult     bool
	allowSelf       bool
	contractRetType *Type
	selfType        *Type
}

func Check(pf *ast.PlatformFile, sf *ast.SourceFile) (*CheckedProgram, error) {
	boolType := &NamedType{Name: "bool", Kind: KindBool, Ops: map[string]*OpInfo{}}
	u8Type := &NamedType{Name: "u8", Kind: KindU8, Ops: map[string]*OpInfo{}}
	i64Type := &NamedType{Name: "i64", Kind: KindI64, Ops: map[string]*OpInfo{}}
	textType := &NamedType{Name: "text", Kind: KindText, Ops: map[string]*OpInfo{}}

	i64Ret := Type{Named: i64Type}
	u8Ret := Type{Named: u8Type}
	boolRet := Type{Named: boolType}
	textParam := Type{Named: textType}

	textType.Ops["len"] = &OpInfo{
		IsBuiltin: true,
		Owner:     textType,
		Name:      "len",
		Sig:       ResolvedSig{ReturnType: &i64Ret},
	}
	textType.Ops["byte"] = &OpInfo{
		IsBuiltin: true,
		Owner:     textType,
		Name:      "byte",
		Sig:       ResolvedSig{PureParams: []Type{{Named: i64Type}}, ReturnType: &u8Ret},
	}
	textType.Ops["eq"] = &OpInfo{
		IsBuiltin: true,
		Owner:     textType,
		Name:      "eq",
		Sig:       ResolvedSig{PureParams: []Type{textParam}, ReturnType: &boolRet},
	}
	textType.Ops["starts_with"] = &OpInfo{
		IsBuiltin: true,
		Owner:     textType,
		Name:      "starts_with",
		Sig:       ResolvedSig{PureParams: []Type{textParam}, ReturnType: &boolRet},
	}
	textType.Ops["ends_with"] = &OpInfo{
		IsBuiltin: true,
		Owner:     textType,
		Name:      "ends_with",
		Sig:       ResolvedSig{PureParams: []Type{textParam}, ReturnType: &boolRet},
	}

	prog := &CheckedProgram{
		Platform: pf,
		Source:   sf,
		Types: map[string]*NamedType{
			"bool": boolType,
			"u8":   u8Type,
			"i64":  i64Type,
			"text": textType,
		},
		Entries:     map[string]*EntryInfo{},
		Funcs:       map[string]*FuncInfo{},
		Calls:       map[*ast.CallExpr]*CallResolution{},
		Selectors:   map[*ast.SelectorExpr]*SelectorResolution{},
		ExprTypes:   map[ast.Expr]Type{},
		LetTypes:    map[*ast.LetStmt]Type{},
		AssignTypes: map[*ast.AssignStmt]Type{},
		MatchTypes:  map[*ast.MatchStmt]*NamedType{},
	}
	c := &checker{
		prog:     prog,
		boolType: boolType,
		u8Type:   u8Type,
		i64Type:  i64Type,
		textType: textType,
	}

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

func (c *checker) pushScope() {
	c.scopes = append(c.scopes, map[string]*varInfo{})
}

func (c *checker) popScope() {
	c.scopes = c.scopes[:len(c.scopes)-1]
}

func (c *checker) lookupVar(name string) (*varInfo, bool) {
	for i := len(c.scopes) - 1; i >= 0; i-- {
		if v, ok := c.scopes[i][name]; ok {
			return v, true
		}
	}
	return nil, false
}

func (c *checker) declareVar(pos token.Pos, name string, info *varInfo) error {
	top := c.scopes[len(c.scopes)-1]
	if _, exists := top[name]; exists {
		return fmt.Errorf("%s: duplicate variable declaration %q in the same block", pos, name)
	}
	top[name] = info
	return nil
}

func (c *checker) checkPlatform(pf *ast.PlatformFile) error {
	var refinedDecls []*ast.RefinedTypeDecl
	var structDecls []*ast.StructDecl
	var enumDecls []*ast.EnumDecl

	// Pass 1: register type names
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
		case *ast.StructDecl:
			if err := c.declareType(d.Pos, d.Name, KindStruct); err != nil {
				return err
			}
			c.prog.Types[d.Name].StructDecl = d
			structDecls = append(structDecls, d)
		case *ast.EnumDecl:
			if err := c.registerEnumHeader(d); err != nil {
				return err
			}
			enumDecls = append(enumDecls, d)
		case *ast.RefinedTypeDecl:
			if err := c.declareType(d.Pos, d.Name, KindRefined); err != nil {
				return err
			}
			c.prog.Types[d.Name].RefinedDecl = d
			refinedDecls = append(refinedDecls, d)
		}
	}

	// Pass 1.5: resolve refined bases, struct fields, enum variants
	if err := c.resolveRefinedBases(refinedDecls); err != nil {
		return err
	}
	if err := c.resolveStructFields(structDecls); err != nil {
		return err
	}
	if err := c.resolveEnumBodies(enumDecls); err != nil {
		return err
	}

	// Pass 2: register entries and operations
	for _, decl := range pf.Decls {
		switch d := decl.(type) {
		case *ast.EntryDecl:
			if d.Name == "_" {
				return fmt.Errorf("%s: entry function name cannot be '_'", d.Pos)
			}
			if _, exists := c.prog.Entries[d.Name]; exists {
				return fmt.Errorf("%s: duplicate entry function declaration %q", d.Pos, d.Name)
			}
			sig, err := c.resolveSignature(d.Sig)
			if err != nil {
				return err
			}
			c.prog.Entries[d.Name] = &EntryInfo{Decl: d, Sig: sig}
		case *ast.OperationDecl:
			if err := c.declareOperation(d); err != nil {
				return err
			}
		}
	}

	// Pass 3: check refined predicates and platform contracts
	if err := c.checkRefinedPredicates(refinedDecls); err != nil {
		return err
	}
	for _, decl := range pf.Decls {
		switch d := decl.(type) {
		case *ast.EntryDecl:
			ei := c.prog.Entries[d.Name]
			if err := c.checkContracts(d.Sig, ei.Sig, d.Contracts); err != nil {
				return err
			}
		case *ast.OperationDecl:
			nt := c.prog.Types[d.TypeName]
			op := nt.Ops[d.Name]
			if err := c.checkContracts(d.Sig, op.Sig, d.Contracts); err != nil {
				return err
			}
		}
	}
	return nil
}

func (c *checker) resolveRefinedBases(decls []*ast.RefinedTypeDecl) error {
	for _, d := range decls {
		base, ok := c.prog.Types[d.BaseName]
		if !ok {
			return fmt.Errorf("%s: undefined base type %q for refined type %q", d.Pos, d.BaseName, d.Name)
		}
		if base.Kind == KindOpaque || base.Kind == KindEffect {
			return fmt.Errorf("%s: cannot refine opaque or effect type %q", d.Pos, d.BaseName)
		}
		c.prog.Types[d.Name].Base = base
	}
	for _, d := range decls {
		seen := map[*NamedType]bool{}
		cur := c.prog.Types[d.Name]
		for cur != nil && cur.Kind == KindRefined {
			if seen[cur] {
				return fmt.Errorf("%s: cyclic refined type definition involving %q", d.Pos, d.Name)
			}
			seen[cur] = true
			cur = cur.Base
		}
	}
	return nil
}

func (c *checker) resolveStructFields(decls []*ast.StructDecl) error {
	for _, d := range decls {
		nt := c.prog.Types[d.Name]
		nt.Fields = map[string]*FieldInfo{}
		for _, f := range d.Fields {
			if f.Name == "_" {
				return fmt.Errorf("%s: struct field name cannot be '_'", f.Pos)
			}
			if _, exists := nt.Fields[f.Name]; exists {
				return fmt.Errorf("%s: duplicate field %q in struct %q", f.Pos, f.Name, d.Name)
			}
			ft, err := c.resolveType(f.Type)
			if err != nil {
				return err
			}
			if ft.IsMut || ft.IsEffect() {
				return fmt.Errorf("%s: struct field %q cannot have reference or effect type %s", f.Pos, f.Name, ft)
			}
			fi := &FieldInfo{Name: f.Name, Type: ft}
			nt.Fields[f.Name] = fi
			nt.FieldList = append(nt.FieldList, fi)
		}
	}
	return nil
}

func (c *checker) registerEnumHeader(d *ast.EnumDecl) error {
	hasInt := false
	hasTagged := false
	for _, item := range d.Items {
		if item.Value != "" {
			hasInt = true
		} else {
			hasTagged = true
		}
	}
	if hasInt && hasTagged {
		return fmt.Errorf("%s: enum %q cannot mix integer values and tagged variants", d.Pos, d.Name)
	}
	kind := KindTaggedEnum
	if hasInt {
		kind = KindEnum
	}
	if err := c.declareType(d.Pos, d.Name, kind); err != nil {
		return err
	}
	c.prog.Types[d.Name].EnumDecl = d
	return nil
}

func (c *checker) resolveEnumBodies(decls []*ast.EnumDecl) error {
	for _, d := range decls {
		nt := c.prog.Types[d.Name]
		if nt.Kind == KindEnum {
			nt.EnumValues = map[string]int32{}
			seenVals := map[int32]string{}
			for _, item := range d.Items {
				if item.Name == "_" {
					return fmt.Errorf("%s: enumerator name cannot be '_'", item.Pos)
				}
				if _, exists := nt.EnumValues[item.Name]; exists {
					return fmt.Errorf("%s: duplicate enumerator %q in enum %q", item.Pos, item.Name, d.Name)
				}
				v, err := strconv.ParseInt(item.Value, 10, 64)
				if err != nil || v < 0 || v > math.MaxInt32 {
					return fmt.Errorf("%s: enumerator %q value %s out of range (0..%d)", item.Pos, item.Name, item.Value, math.MaxInt32)
				}
				iv := int32(v)
				if prev, dup := seenVals[iv]; dup {
					return fmt.Errorf("%s: duplicate enum value %d in enum %q (already used by %q)", item.Pos, iv, d.Name, prev)
				}
				seenVals[iv] = item.Name
				nt.EnumValues[item.Name] = iv
			}
		} else {
			nt.Variants = map[string]*VariantInfo{}
			for i, item := range d.Items {
				if item.Name == "_" {
					return fmt.Errorf("%s: variant name cannot be '_'", item.Pos)
				}
				if _, exists := nt.Variants[item.Name]; exists {
					return fmt.Errorf("%s: duplicate variant %q in enum %q", item.Pos, item.Name, d.Name)
				}
				vi := &VariantInfo{Name: item.Name, Tag: int32(i)}
				if item.Payload != nil {
					pt, err := c.resolveType(*item.Payload)
					if err != nil {
						return err
					}
					if pt.IsMut || pt.IsEffect() {
						return fmt.Errorf("%s: enum variant %q payload cannot have reference or effect type %s", item.Pos, item.Name, pt)
					}
					vi.Payload = &pt
				}
				nt.Variants[item.Name] = vi
				nt.VariantList = append(nt.VariantList, vi)
			}
		}
	}
	return nil
}

func (c *checker) checkRefinedPredicates(decls []*ast.RefinedTypeDecl) error {
	for _, d := range decls {
		nt := c.prog.Types[d.Name]
		selfT := Type{Named: nt.Base}
		prevScopes := c.scopes
		c.scopes = nil
		c.inContract = true
		c.allowSelf = true
		c.allowResult = false
		c.selfType = &selfT

		boolT := Type{Named: c.boolType}
		t, _, err := c.checkExprExpected(d.Cond, &boolT)

		c.inContract = false
		c.allowSelf = false
		c.selfType = nil
		c.scopes = prevScopes

		if err != nil {
			return err
		}
		if !t.Underlying().Equal(boolT) {
			return fmt.Errorf("%s: where predicate for %q must be bool, got %s", d.Pos, d.Name, t)
		}
	}
	return nil
}

func (c *checker) declareType(pos token.Pos, name string, kind TypeKind) error {
	if name == "_" {
		return fmt.Errorf("%s: type name cannot be '_'", pos)
	}
	if _, exists := c.prog.Types[name]; exists {
		return fmt.Errorf("%s: duplicate type declaration %q", pos, name)
	}
	c.prog.Types[name] = &NamedType{
		Name: name,
		Kind: kind,
		Ops:  map[string]*OpInfo{},
	}
	return nil
}

func (c *checker) declareOperation(d *ast.OperationDecl) error {
	if d.Name == "_" {
		return fmt.Errorf("%s: operation name cannot be '_'", d.Pos)
	}
	nt, ok := c.prog.Types[d.TypeName]
	if !ok {
		return fmt.Errorf("%s: operation declared on undefined type %q", d.Pos, d.TypeName)
	}
	if nt.Kind != KindOpaque && nt.Kind != KindEffect {
		return fmt.Errorf("%s: cannot declare operations on type %q", d.Pos, d.TypeName)
	}
	if _, exists := nt.Ops[d.Name]; exists {
		return fmt.Errorf("%s: duplicate operation %q on type %q (cannot differ only by '#')", d.Pos, d.Name, d.TypeName)
	}
	sig, err := c.resolveSignature(d.Sig)
	if err != nil {
		return err
	}
	nt.Ops[d.Name] = &OpInfo{
		Decl:   d,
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
		return Type{}, fmt.Errorf("%s: undefined type %q", te.Pos, te.Name)
	}
	return Type{IsMut: te.IsMut, Named: nt}, nil
}

func (c *checker) resolveSignature(sig ast.Signature) (ResolvedSig, error) {
	rs := ResolvedSig{HasSemi: sig.HasSemi}
	seenParam := map[string]bool{}

	for _, p := range sig.EffectParams {
		if p.Name != "_" {
			if seenParam[p.Name] {
				return ResolvedSig{}, fmt.Errorf("%s: duplicate parameter %q", p.Pos, p.Name)
			}
			seenParam[p.Name] = true
		}
		t, err := c.resolveType(p.Type)
		if err != nil {
			return ResolvedSig{}, err
		}
		if !t.IsEffect() {
			return ResolvedSig{}, fmt.Errorf("%s: only effect types are allowed before ';' (%s is not an effect type)", p.Pos, t)
		}
		rs.EffectParams = append(rs.EffectParams, t)
	}

	for _, p := range sig.PureParams {
		if p.Name != "_" {
			if seenParam[p.Name] {
				return ResolvedSig{}, fmt.Errorf("%s: duplicate parameter %q", p.Pos, p.Name)
			}
			seenParam[p.Name] = true
		}
		t, err := c.resolveType(p.Type)
		if err != nil {
			return ResolvedSig{}, err
		}
		if t.IsEffect() {
			return ResolvedSig{}, fmt.Errorf("%s: effect type %s must be declared before ';'", p.Pos, t)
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

func (c *checker) checkContracts(astSig ast.Signature, sig ResolvedSig, contracts []ast.ContractClause) error {
	if len(contracts) == 0 {
		return nil
	}
	prevScopes := c.scopes
	c.scopes = nil
	c.pushScope()
	for i, p := range astSig.EffectParams {
		if p.Name != "_" {
			c.scopes[0][p.Name] = &varInfo{typ: sig.EffectParams[i], isParam: true}
		}
	}
	for i, p := range astSig.PureParams {
		if p.Name != "_" {
			c.scopes[0][p.Name] = &varInfo{typ: sig.PureParams[i], isParam: true}
		}
	}

	c.inContract = true
	c.allowSelf = false
	c.contractRetType = sig.ReturnType
	defer func() {
		c.inContract = false
		c.allowResult = false
		c.contractRetType = nil
		c.scopes = prevScopes
	}()

	boolT := Type{Named: c.boolType}
	for _, cl := range contracts {
		c.allowResult = cl.IsEnsures
		t, _, err := c.checkExprExpected(cl.Cond, &boolT)
		if err != nil {
			return err
		}
		if !t.Underlying().Equal(boolT) {
			return fmt.Errorf("%s: contract condition must be bool, got %s", cl.Pos, t)
		}
	}
	return nil
}

func (c *checker) checkSource(sf *ast.SourceFile) error {
	// Pass 0: register types declared in source file
	for _, d := range sf.Structs {
		if err := c.declareType(d.Pos, d.Name, KindStruct); err != nil {
			return err
		}
		c.prog.Types[d.Name].StructDecl = d
	}
	for _, d := range sf.Enums {
		if err := c.registerEnumHeader(d); err != nil {
			return err
		}
	}
	for _, d := range sf.Types {
		if err := c.declareType(d.Pos, d.Name, KindRefined); err != nil {
			return err
		}
		c.prog.Types[d.Name].RefinedDecl = d
	}
	if err := c.resolveRefinedBases(sf.Types); err != nil {
		return err
	}
	if err := c.resolveStructFields(sf.Structs); err != nil {
		return err
	}
	if err := c.resolveEnumBodies(sf.Enums); err != nil {
		return err
	}

	// Pass 1: register all functions
	for _, fn := range sf.Funcs {
		if fn.Name == "_" {
			return fmt.Errorf("%s: function name cannot be '_'", fn.Pos)
		}
		if _, exists := c.prog.Funcs[fn.Name]; exists {
			return fmt.Errorf("%s: duplicate function definition %q", fn.Pos, fn.Name)
		}
		sig, err := c.resolveSignature(fn.Sig)
		if err != nil {
			return err
		}
		ei, isEntry := c.prog.Entries[fn.Name]
		c.prog.Funcs[fn.Name] = &FuncInfo{
			Decl:    fn,
			Sig:     sig,
			IsEntry: isEntry,
			Entry:   ei,
		}
	}

	// Verify every entry declaration has a matching definition (exact type match)
	for name, ei := range c.prog.Entries {
		fn, ok := c.prog.Funcs[name]
		if !ok {
			return fmt.Errorf("%s: missing definition for entry function %q", sf.Filename, name)
		}
		if !fn.Sig.Equal(ei.Sig) {
			return fmt.Errorf("%s: entry function %q signature does not match platform declaration", fn.Decl.Pos, name)
		}
	}

	// Pass 1.5: check source refined type predicates
	if err := c.checkRefinedPredicates(sf.Types); err != nil {
		return err
	}

	// Pass 2: check contracts and function bodies
	for _, fn := range sf.Funcs {
		fi := c.prog.Funcs[fn.Name]
		if err := c.checkContracts(fn.Sig, fi.Sig, fn.Contracts); err != nil {
			return err
		}
		if err := c.checkFuncBody(fi); err != nil {
			return err
		}
	}
	return nil
}

func (c *checker) checkFuncBody(fi *FuncInfo) error {
	c.curFunc = fi
	c.scopes = nil
	c.loopDepth = 0
	c.pushScope()
	c.usedEffs = map[string]bool{}
	c.effParams = map[string]token.Pos{}

	for i, p := range fi.Decl.Sig.EffectParams {
		if p.Name != "_" {
			c.scopes[0][p.Name] = &varInfo{typ: fi.Sig.EffectParams[i], isParam: true}
			c.effParams[p.Name] = p.Pos
		}
	}
	for i, p := range fi.Decl.Sig.PureParams {
		if p.Name != "_" {
			c.scopes[0][p.Name] = &varInfo{typ: fi.Sig.PureParams[i], isParam: true}
		}
	}

	for _, stmt := range fi.Decl.Body.Stmts {
		if err := c.checkStmt(stmt); err != nil {
			return err
		}
	}

	if fi.Sig.ReturnType != nil && !endsWithTerminating(fi.Decl.Body.Stmts) {
		return fmt.Errorf("%s: function %q with return type must end with a return statement", fi.Decl.Pos, fi.Decl.Name)
	}

	for _, p := range fi.Decl.Sig.EffectParams {
		if p.Name != "_" && !c.usedEffs[p.Name] {
			return fmt.Errorf("%s: unused effect parameter %q (use '_' to ignore)", p.Pos, p.Name)
		}
	}
	return nil
}

func endsWithTerminating(stmts []ast.Stmt) bool {
	if len(stmts) == 0 {
		return false
	}
	switch last := stmts[len(stmts)-1].(type) {
	case *ast.ReturnStmt:
		return true
	case *ast.IfStmt:
		if !endsWithTerminating(last.Then.Stmts) {
			return false
		}
		if last.ElseIf != nil {
			return endsWithTerminating([]ast.Stmt{last.ElseIf})
		}
		if last.ElseBody != nil {
			return endsWithTerminating(last.ElseBody.Stmts)
		}
		return false
	case *ast.MatchStmt:
		if len(last.Arms) == 0 {
			return false
		}
		for _, arm := range last.Arms {
			if !endsWithTerminating(arm.Body.Stmts) {
				return false
			}
		}
		return true
	default:
		return false
	}
}

func (c *checker) checkBlock(b *ast.Block) error {
	c.pushScope()
	defer c.popScope()
	for _, stmt := range b.Stmts {
		if err := c.checkStmt(stmt); err != nil {
			return err
		}
	}
	return nil
}

func (c *checker) checkStmt(stmt ast.Stmt) error {
	switch s := stmt.(type) {
	case *ast.LetStmt:
		if s.Name == "_" {
			return fmt.Errorf("%s: variable name cannot be '_'", s.Pos)
		}
		var expected *Type
		if s.Type != nil {
			t, err := c.resolveType(*s.Type)
			if err != nil {
				return err
			}
			expected = &t
		}
		valType, _, err := c.checkExprExpected(s.Value, expected)
		if err != nil {
			return err
		}
		if valType.IsEffect() {
			return fmt.Errorf("%s: effect type %s cannot be bound to a local variable", s.Pos, valType)
		}
		finalType := valType
		if expected != nil {
			if !valType.Compatible(*expected) {
				return fmt.Errorf("%s: variable %q type mismatch: got %s, want %s", s.Pos, s.Name, valType, *expected)
			}
			finalType = *expected
		}
		if err := c.declareVar(s.Pos, s.Name, &varInfo{typ: finalType, isMut: s.IsMut}); err != nil {
			return err
		}
		c.prog.LetTypes[s] = finalType
		return nil

	case *ast.AssignStmt:
		rootName := s.Target[0]
		if rootName == "_" {
			return fmt.Errorf("%s: cannot assign to '_'", s.Pos)
		}
		v, ok := c.lookupVar(rootName)
		if !ok {
			return fmt.Errorf("%s: undefined variable %q", s.Pos, rootName)
		}
		if !v.isMut {
			return fmt.Errorf("%s: cannot assign to immutable variable %q", s.Pos, rootName)
		}
		curType := v.typ
		for _, fieldName := range s.Target[1:] {
			u := curType.Named.Underlying()
			if curType.IsMut || u.Kind != KindStruct {
				return fmt.Errorf("%s: type %s has no field %q", s.Pos, curType, fieldName)
			}
			fi, exists := u.Fields[fieldName]
			if !exists {
				return fmt.Errorf("%s: struct %q has no field %q", s.Pos, u.Name, fieldName)
			}
			curType = fi.Type
		}
		valType, _, err := c.checkExprExpected(s.Value, &curType)
		if err != nil {
			return err
		}
		if !valType.Compatible(curType) {
			return fmt.Errorf("%s: assignment type mismatch for %q: got %s, want %s", s.Pos, rootName, valType, curType)
		}
		c.prog.AssignTypes[s] = curType
		return nil

	case *ast.IfStmt:
		boolT := Type{Named: c.boolType}
		condType, _, err := c.checkExprExpected(s.Cond, &boolT)
		if err != nil {
			return err
		}
		if !condType.Underlying().Equal(boolT) {
			return fmt.Errorf("%s: if condition must be bool, got %s", s.Cond.Span(), condType)
		}
		if err := c.checkBlock(s.Then); err != nil {
			return err
		}
		if s.ElseIf != nil {
			return c.checkStmt(s.ElseIf)
		}
		if s.ElseBody != nil {
			return c.checkBlock(s.ElseBody)
		}
		return nil

	case *ast.WhileStmt:
		boolT := Type{Named: c.boolType}
		condType, _, err := c.checkExprExpected(s.Cond, &boolT)
		if err != nil {
			return err
		}
		if !condType.Underlying().Equal(boolT) {
			return fmt.Errorf("%s: while condition must be bool, got %s", s.Cond.Span(), condType)
		}
		if len(s.Invariants) > 0 {
			prevInContract := c.inContract
			prevAllowResult := c.allowResult
			prevAllowSelf := c.allowSelf
			c.inContract = true
			c.allowResult = false
			c.allowSelf = false
			for _, inv := range s.Invariants {
				it, _, err := c.checkExprExpected(inv, &boolT)
				if err != nil {
					c.inContract = prevInContract
					c.allowResult = prevAllowResult
					c.allowSelf = prevAllowSelf
					return err
				}
				if !it.Underlying().Equal(boolT) {
					c.inContract = prevInContract
					c.allowResult = prevAllowResult
					c.allowSelf = prevAllowSelf
					return fmt.Errorf("%s: loop invariant must be bool, got %s", inv.Span(), it)
				}
			}
			c.inContract = prevInContract
			c.allowResult = prevAllowResult
			c.allowSelf = prevAllowSelf
		}
		c.loopDepth++
		err = c.checkBlock(s.Body)
		c.loopDepth--
		return err

	case *ast.BreakStmt:
		if c.loopDepth == 0 {
			return fmt.Errorf("%s: 'break' is only allowed inside a while loop", s.Pos)
		}
		return nil

	case *ast.ContinueStmt:
		if c.loopDepth == 0 {
			return fmt.Errorf("%s: 'continue' is only allowed inside a while loop", s.Pos)
		}
		return nil

	case *ast.MatchStmt:
		targetType, _, err := c.checkExprExpected(s.Target, nil)
		if err != nil {
			return err
		}
		if targetType.IsMut || targetType.Named == nil {
			return fmt.Errorf("%s: match target must be an enum type, got %s", s.Target.Span(), targetType)
		}
		enumType := targetType.Named.Underlying()
		if enumType.Kind != KindEnum && enumType.Kind != KindTaggedEnum {
			return fmt.Errorf("%s: match target must be an enum type, got %s", s.Target.Span(), targetType)
		}
		c.prog.MatchTypes[s] = enumType
		seen := map[string]bool{}
		for _, arm := range s.Arms {
			if arm.TypeName != enumType.Name {
				return fmt.Errorf("%s: match arm type %q does not match target enum %q", arm.Pos, arm.TypeName, enumType.Name)
			}
			if seen[arm.ItemName] {
				return fmt.Errorf("%s: duplicate match arm %s.%s", arm.Pos, enumType.Name, arm.ItemName)
			}
			if enumType.Kind == KindEnum {
				if _, ok := enumType.EnumValues[arm.ItemName]; !ok {
					return fmt.Errorf("%s: enum %q has no enumerator %q", arm.Pos, enumType.Name, arm.ItemName)
				}
				if arm.BindName != "" {
					return fmt.Errorf("%s: enum variant %s.%s has no payload", arm.Pos, enumType.Name, arm.ItemName)
				}
				seen[arm.ItemName] = true
				if err := c.checkBlock(arm.Body); err != nil {
					return err
				}
			} else {
				vi, ok := enumType.Variants[arm.ItemName]
				if !ok {
					return fmt.Errorf("%s: enum %q has no variant %q", arm.Pos, enumType.Name, arm.ItemName)
				}
				if vi.Payload != nil && arm.BindName == "" {
					return fmt.Errorf("%s: variant %s.%s requires a payload binding", arm.Pos, enumType.Name, arm.ItemName)
				}
				if vi.Payload == nil && arm.BindName != "" {
					return fmt.Errorf("%s: variant %s.%s has no payload", arm.Pos, enumType.Name, arm.ItemName)
				}
				seen[arm.ItemName] = true
				c.pushScope()
				if vi.Payload != nil && arm.BindName != "_" {
					c.scopes[len(c.scopes)-1][arm.BindName] = &varInfo{typ: *vi.Payload, isMut: false}
				}
				var armErr error
				for _, st := range arm.Body.Stmts {
					if err := c.checkStmt(st); err != nil {
						armErr = err
						break
					}
				}
				c.popScope()
				if armErr != nil {
					return armErr
				}
			}
		}

		total := len(enumType.EnumValues)
		if enumType.Kind == KindTaggedEnum {
			total = len(enumType.Variants)
		}
		if len(seen) != total {
			var missing []string
			if enumType.Kind == KindEnum {
				for name := range enumType.EnumValues {
					if !seen[name] {
						missing = append(missing, enumType.Name+"."+name)
					}
				}
			} else {
				for _, vi := range enumType.VariantList {
					if !seen[vi.Name] {
						missing = append(missing, enumType.Name+"."+vi.Name)
					}
				}
			}
			sort.Strings(missing)
			return fmt.Errorf("%s: non-exhaustive match on %s (missing: %s)", s.Pos, enumType.Name, joinNames(missing))
		}
		return nil

	case *ast.CallStmt:
		call, ok := s.Expr.(*ast.CallExpr)
		if !ok {
			return fmt.Errorf("%s: call statement expression must be a call", s.Pos)
		}
		_, _, err := c.checkCall(call)
		return err

	case *ast.ReturnStmt:
		if c.curFunc.Sig.ReturnType == nil {
			if s.Value != nil {
				return fmt.Errorf("%s: cannot return a value from a void function", s.Pos)
			}
			return nil
		}
		if s.Value == nil {
			return fmt.Errorf("%s: missing return value of type %s", s.Pos, *c.curFunc.Sig.ReturnType)
		}
		vt, _, err := c.checkExprExpected(s.Value, c.curFunc.Sig.ReturnType)
		if err != nil {
			return err
		}
		if !vt.Compatible(*c.curFunc.Sig.ReturnType) {
			return fmt.Errorf("%s: return type mismatch: got %s, want %s", s.Pos, vt, *c.curFunc.Sig.ReturnType)
		}
		return nil

	default:
		return fmt.Errorf("%s: unsupported statement", stmt.Span())
	}
}

func joinNames(names []string) string {
	out := ""
	for i, n := range names {
		if i > 0 {
			out += ", "
		}
		out += n
	}
	return out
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

func (c *checker) checkExpr(expr ast.Expr) (Type, bool, error) {
	return c.checkExprExpected(expr, nil)
}

func (c *checker) checkExprExpected(expr ast.Expr, expected *Type) (Type, bool, error) {
	switch e := expr.(type) {
	case *ast.IdentExpr:
		if e.Name == "_" {
			return Type{}, false, fmt.Errorf("%s: cannot reference blank identifier '_' in expression", e.Pos)
		}
		if v, ok := c.lookupVar(e.Name); ok {
			c.prog.ExprTypes[e] = v.typ
			return v.typ, false, nil
		}
		return Type{}, false, fmt.Errorf("%s: undefined identifier %q", e.Pos, e.Name)

	case *ast.ResultExpr:
		if !c.inContract || !c.allowResult {
			return Type{}, false, fmt.Errorf("%s: 'result' can only be used inside an ensures clause", e.Pos)
		}
		if c.contractRetType == nil {
			return Type{}, false, fmt.Errorf("%s: 'result' cannot be used in a void function", e.Pos)
		}
		c.prog.ExprTypes[e] = *c.contractRetType
		return *c.contractRetType, false, nil

	case *ast.SelfExpr:
		if !c.inContract || !c.allowSelf || c.selfType == nil {
			return Type{}, false, fmt.Errorf("%s: 'self' can only be used inside a where clause", e.Pos)
		}
		c.prog.ExprTypes[e] = *c.selfType
		return *c.selfType, false, nil

	case *ast.IntLit:
		target := Type{Named: c.i64Type}
		if expected != nil && expected.IsInt() {
			target = expected.Underlying()
		}
		v, err := strconv.ParseUint(e.Value, 10, 64)
		if err != nil {
			return Type{}, false, fmt.Errorf("%s: integer literal %s out of range", e.Pos, e.Value)
		}
		if target.Named.Kind == KindU8 && v > math.MaxUint8 {
			return Type{}, false, fmt.Errorf("%s: integer literal %s out of range for u8 (0..255)", e.Pos, e.Value)
		}
		if target.Named.Kind == KindI64 && v > math.MaxInt64 {
			return Type{}, false, fmt.Errorf("%s: integer literal %s out of range for i64", e.Pos, e.Value)
		}
		c.prog.ExprTypes[e] = target
		return target, false, nil

	case *ast.ByteLit:
		t := Type{Named: c.u8Type}
		c.prog.ExprTypes[e] = t
		return t, false, nil

	case *ast.BoolLit:
		t := Type{Named: c.boolType}
		c.prog.ExprTypes[e] = t
		return t, false, nil

	case *ast.StringLit:
		t := Type{Named: c.textType}
		c.prog.ExprTypes[e] = t
		return t, false, nil

	case *ast.StructLit:
		nt, ok := c.prog.Types[e.TypeName]
		if !ok {
			return Type{}, false, fmt.Errorf("%s: undefined struct type %q", e.Pos, e.TypeName)
		}
		if nt.Kind != KindStruct {
			return Type{}, false, fmt.Errorf("%s: %q is not a struct type", e.Pos, e.TypeName)
		}
		seen := map[string]bool{}
		for _, fi := range e.Fields {
			fieldInfo, exists := nt.Fields[fi.Name]
			if !exists {
				return Type{}, false, fmt.Errorf("%s: struct %q has no field %q", fi.Pos, nt.Name, fi.Name)
			}
			if seen[fi.Name] {
				return Type{}, false, fmt.Errorf("%s: duplicate field %q in struct literal %q", fi.Pos, fi.Name, nt.Name)
			}
			seen[fi.Name] = true
			vt, _, err := c.checkExprExpected(fi.Value, &fieldInfo.Type)
			if err != nil {
				return Type{}, false, err
			}
			if !vt.Compatible(fieldInfo.Type) {
				return Type{}, false, fmt.Errorf("%s: field %q type mismatch: got %s, want %s", fi.Pos, fi.Name, vt, fieldInfo.Type)
			}
		}
		if len(seen) != len(nt.Fields) {
			var missing []string
			for _, f := range nt.FieldList {
				if !seen[f.Name] {
					missing = append(missing, f.Name)
				}
			}
			return Type{}, false, fmt.Errorf("%s: incomplete struct literal %q (missing fields: %s)", e.Pos, nt.Name, joinNames(missing))
		}
		t := Type{Named: nt}
		c.prog.ExprTypes[e] = t
		return t, false, nil

	case *ast.ParenExpr:
		t, mut, err := c.checkExprExpected(e.Expr, expected)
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
			return Type{}, false, fmt.Errorf("%s: cannot dereference non-reference type %s", e.Pos, t)
		}
		deref := Type{IsMut: false, Named: t.Named}
		c.prog.ExprTypes[e] = deref
		return deref, true, nil

	case *ast.UnaryExpr:
		switch e.Op {
		case token.MINUS:
			i64T := Type{Named: c.i64Type}
			t, _, err := c.checkExprExpected(e.Expr, &i64T)
			if err != nil {
				return Type{}, false, err
			}
			if !t.Underlying().Equal(i64T) {
				return Type{}, false, fmt.Errorf("%s: unary '-' requires i64, got %s", e.Pos, t)
			}
			c.prog.ExprTypes[e] = i64T
			return i64T, false, nil
		case token.BANG:
			boolT := Type{Named: c.boolType}
			t, _, err := c.checkExprExpected(e.Expr, &boolT)
			if err != nil {
				return Type{}, false, err
			}
			if !t.Underlying().Equal(boolT) {
				return Type{}, false, fmt.Errorf("%s: unary '!' requires bool, got %s", e.Pos, t)
			}
			c.prog.ExprTypes[e] = boolT
			return boolT, false, nil
		default:
			return Type{}, false, fmt.Errorf("%s: unsupported unary operator %s", e.Pos, e.Op)
		}

	case *ast.BinaryExpr:
		return c.checkBinaryExpr(e, expected)

	case *ast.SelectorExpr:
		if !e.Arrow && !e.Mutate {
			// Enum value / unit variant: T.m
			if id, ok := e.X.(*ast.IdentExpr); ok {
				if _, isVar := c.lookupVar(id.Name); !isVar {
					if nt, isType := c.prog.Types[id.Name]; isType {
						if nt.Kind == KindEnum {
							if _, ok := nt.EnumValues[e.Name]; !ok {
								return Type{}, false, fmt.Errorf("%s: enum %q has no enumerator %q", e.Pos, nt.Name, e.Name)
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
						if nt.Kind == KindTaggedEnum {
							vi, ok := nt.Variants[e.Name]
							if !ok {
								return Type{}, false, fmt.Errorf("%s: enum %q has no variant %q", e.Pos, nt.Name, e.Name)
							}
							if vi.Payload != nil {
								return Type{}, false, fmt.Errorf("%s: variant %s.%s requires a payload argument", e.Pos, nt.Name, e.Name)
							}
							c.prog.Selectors[e] = &SelectorResolution{
								IsTaggedValue: true,
								EnumType:      nt,
								EnumName:      e.Name,
							}
							t := Type{Named: nt}
							c.prog.ExprTypes[e] = t
							return t, false, nil
						}
					}
				}
			}
			// Struct field access: x.field
			xt, _, err := c.checkExpr(e.X)
			if err != nil {
				return Type{}, false, err
			}
			u := xt.Named.Underlying()
			if !xt.IsMut && u.Kind == KindStruct {
				fi, ok := u.Fields[e.Name]
				if !ok {
					return Type{}, false, fmt.Errorf("%s: struct %q has no field %q", e.Pos, u.Name, e.Name)
				}
				c.prog.Selectors[e] = &SelectorResolution{
					IsField: true,
					Field:   fi,
				}
				c.prog.ExprTypes[e] = fi.Type
				return fi.Type, false, nil
			}
		}
		return Type{}, false, fmt.Errorf("%s: operation selector can only be used as a call target", e.Pos)

	case *ast.CallExpr:
		rt, hasRet, err := c.checkCall(e)
		if err != nil {
			return Type{}, false, err
		}
		if !hasRet {
			return Type{}, false, fmt.Errorf("%s: void call cannot be used as a value", e.Pos)
		}
		c.prog.ExprTypes[e] = rt
		return rt, false, nil

	default:
		return Type{}, false, fmt.Errorf("%s: unsupported expression", expr.Span())
	}
}

func (c *checker) checkBinaryExpr(e *ast.BinaryExpr, expected *Type) (Type, bool, error) {
	boolT := Type{Named: c.boolType}
	switch e.Op {
	case token.AND, token.OR:
		lt, _, err := c.checkExprExpected(e.Left, &boolT)
		if err != nil {
			return Type{}, false, err
		}
		rt, _, err := c.checkExprExpected(e.Right, &boolT)
		if err != nil {
			return Type{}, false, err
		}
		if !lt.Underlying().Equal(boolT) || !rt.Underlying().Equal(boolT) {
			return Type{}, false, fmt.Errorf("%s: operator %s requires bool operands, got %s and %s", e.Pos, e.Op, lt, rt)
		}
		c.prog.ExprTypes[e] = boolT
		return boolT, false, nil

	case token.PLUS, token.MINUS, token.STAR, token.SLASH, token.PERCENT:
		lt, rt, err := c.checkBinaryOperands(e.Left, e.Right, expected)
		if err != nil {
			return Type{}, false, err
		}
		if !lt.IsInt() || !lt.Compatible(rt) {
			return Type{}, false, fmt.Errorf("%s: operator %s requires matching integer operands, got %s and %s", e.Pos, e.Op, lt, rt)
		}
		res := lt.Underlying()
		c.prog.ExprTypes[e] = res
		return res, false, nil

	case token.LT, token.LE, token.GT, token.GE:
		lt, rt, err := c.checkBinaryOperands(e.Left, e.Right, nil)
		if err != nil {
			return Type{}, false, err
		}
		if !lt.IsInt() || !lt.Compatible(rt) {
			return Type{}, false, fmt.Errorf("%s: operator %s requires matching integer operands, got %s and %s", e.Pos, e.Op, lt, rt)
		}
		c.prog.ExprTypes[e] = boolT
		return boolT, false, nil

	case token.EQ, token.NEQ:
		lt, rt, err := c.checkBinaryOperands(e.Left, e.Right, nil)
		if err != nil {
			return Type{}, false, err
		}
		if !lt.Compatible(rt) {
			return Type{}, false, fmt.Errorf("%s: operator %s requires matching operand types, got %s and %s", e.Pos, e.Op, lt, rt)
		}
		u := lt.Named.Underlying()
		okEq := !lt.IsMut && (u.Kind == KindBool || u.Kind == KindU8 || u.Kind == KindI64 || u.Kind == KindEnum || (u.Kind == KindTaggedEnum && !u.HasAnyPayload()))
		if !okEq {
			return Type{}, false, fmt.Errorf("%s: operator %s is not supported for type %s", e.Pos, e.Op, lt)
		}
		c.prog.ExprTypes[e] = boolT
		return boolT, false, nil

	default:
		return Type{}, false, fmt.Errorf("%s: unsupported binary operator %s", e.Pos, e.Op)
	}
}

func (c *checker) checkBinaryOperands(left, right ast.Expr, expected *Type) (Type, Type, error) {
	_, leftIsIntLit := left.(*ast.IntLit)
	_, rightIsIntLit := right.(*ast.IntLit)
	if leftIsIntLit && !rightIsIntLit {
		rt, _, err := c.checkExprExpected(right, expected)
		if err != nil {
			return Type{}, Type{}, err
		}
		lt, _, err := c.checkExprExpected(left, &rt)
		if err != nil {
			return Type{}, Type{}, err
		}
		return lt, rt, nil
	}
	lt, _, err := c.checkExprExpected(left, expected)
	if err != nil {
		return Type{}, Type{}, err
	}
	rt, _, err := c.checkExprExpected(right, &lt)
	if err != nil {
		return Type{}, Type{}, err
	}
	return lt, rt, nil
}

func (c *checker) checkCall(call *ast.CallExpr) (Type, bool, error) {
	switch callee := call.Callee.(type) {
	case *ast.IdentExpr:
		if callee.Name == "_" {
			return Type{}, false, fmt.Errorf("%s: cannot call '_'", callee.Pos)
		}
		fi, ok := c.prog.Funcs[callee.Name]
		if !ok {
			return Type{}, false, fmt.Errorf("%s: undefined function %q", callee.Pos, callee.Name)
		}
		if c.inContract && fi.Sig.HasSemi {
			return Type{}, false, fmt.Errorf("%s: effectful function %q cannot be called inside a contract", callee.Pos, callee.Name)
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
		// Check tagged enum payload constructor: EnumType.Variant(arg)
		if !callee.Arrow && !callee.Mutate {
			if id, ok := callee.X.(*ast.IdentExpr); ok {
				if _, isVar := c.lookupVar(id.Name); !isVar {
					if nt, isType := c.prog.Types[id.Name]; isType && nt.Kind == KindTaggedEnum {
						vi, exists := nt.Variants[callee.Name]
						if !exists {
							return Type{}, false, fmt.Errorf("%s: enum %q has no variant %q", callee.Pos, nt.Name, callee.Name)
						}
						if vi.Payload == nil {
							return Type{}, false, fmt.Errorf("%s: variant %s.%s takes no payload", callee.Pos, nt.Name, callee.Name)
						}
						if call.HasSemi || len(call.EffectArgs) != 0 || len(call.PureArgs) != 1 {
							return Type{}, false, fmt.Errorf("%s: variant %s.%s expects exactly 1 payload argument", call.Pos, nt.Name, callee.Name)
						}
						argT, _, err := c.checkExprExpected(call.PureArgs[0], vi.Payload)
						if err != nil {
							return Type{}, false, err
						}
						if !argT.Compatible(*vi.Payload) {
							return Type{}, false, fmt.Errorf("%s: payload type mismatch for %s.%s: got %s, want %s", call.PureArgs[0].Span(), nt.Name, callee.Name, argT, *vi.Payload)
						}
						c.prog.Calls[call] = &CallResolution{
							Kind:     CallVariant,
							EnumType: nt,
							Variant:  vi,
						}
						return Type{Named: nt}, true, nil
					}
				}
			}
		}

		recvType, recvMutable, err := c.checkExpr(callee.X)
		if err != nil {
			return Type{}, false, err
		}
		var targetType *NamedType
		var canMutate bool
		if callee.Arrow {
			if !recvType.IsMut {
				return Type{}, false, fmt.Errorf("%s: cannot use '->' on non-reference type %s", callee.Pos, recvType)
			}
			targetType = recvType.Named
			canMutate = true
		} else {
			if recvType.IsMut {
				return Type{}, false, fmt.Errorf("%s: direct selection on %s has no operation %q", callee.Pos, recvType, callee.Name)
			}
			targetType = recvType.Named.Underlying()
			canMutate = recvMutable
		}

		if c.inContract && targetType.Kind == KindEffect {
			return Type{}, false, fmt.Errorf("%s: effect operation %s.%s cannot be called inside a contract", callee.Pos, targetType.Name, callee.Name)
		}

		op, ok := targetType.Ops[callee.Name]
		if !ok {
			return Type{}, false, fmt.Errorf("%s: type %q has no operation %q", callee.Pos, targetType.Name, callee.Name)
		}
		if op.Mutate && !callee.Mutate {
			return Type{}, false, fmt.Errorf("%s: operation %s.#%s requires '#' at call site", callee.Pos, targetType.Name, callee.Name)
		}
		if !op.Mutate && callee.Mutate {
			return Type{}, false, fmt.Errorf("%s: non-mutating operation %s.%s cannot be called with '#'", callee.Pos, targetType.Name, callee.Name)
		}
		if op.Mutate && !canMutate {
			return Type{}, false, fmt.Errorf("%s: target of type %s is not mutable", callee.Pos, targetType.Name)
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
		return Type{}, false, fmt.Errorf("%s: expression is not callable", call.Pos)
	}
}

func (c *checker) checkCallArgs(call *ast.CallExpr, sig ResolvedSig) error {
	if call.HasSemi != sig.HasSemi {
		if sig.HasSemi {
			return fmt.Errorf("%s: call requires ';' to separate effect arguments", call.Pos)
		}
		return fmt.Errorf("%s: unexpected ';' in pure call", call.Pos)
	}
	if len(call.EffectArgs) != len(sig.EffectParams) {
		return fmt.Errorf("%s: wrong number of effect arguments: got %d, want %d", call.Pos, len(call.EffectArgs), len(sig.EffectParams))
	}
	if len(call.PureArgs) != len(sig.PureParams) {
		return fmt.Errorf("%s: wrong number of arguments: got %d, want %d", call.Pos, len(call.PureArgs), len(sig.PureParams))
	}
	for i, arg := range call.EffectArgs {
		t, _, err := c.checkExprExpected(arg, &sig.EffectParams[i])
		if err != nil {
			return err
		}
		if !t.Compatible(sig.EffectParams[i]) {
			return fmt.Errorf("%s: effect argument %d type mismatch: got %s, want %s", arg.Span(), i+1, t, sig.EffectParams[i])
		}
		c.markEffectUsed(arg)
	}
	for i, arg := range call.PureArgs {
		t, _, err := c.checkExprExpected(arg, &sig.PureParams[i])
		if err != nil {
			return err
		}
		if !t.Compatible(sig.PureParams[i]) {
			return fmt.Errorf("%s: argument %d type mismatch: got %s, want %s", arg.Span(), i+1, t, sig.PureParams[i])
		}
	}
	return nil
}
