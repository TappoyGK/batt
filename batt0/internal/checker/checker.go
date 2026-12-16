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
	Module      string // empty for builtin/platform/main
	CName       string // e.g. "int64_t", "batt_Foo", "batt_m_tok_Token"
	SliceKey    string // e.g. "i64", "Foo", "m_tok_Token"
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
	IsPtr   bool
	IsSlice bool
	IsMut   bool // only true when IsPtr || IsSlice
	Named   *NamedType
}

func (t Type) String() string {
	if t.Named == nil {
		return "<void>"
	}
	if t.IsSlice {
		if t.IsMut {
			return "mut " + t.Named.Name + "[]"
		}
		return t.Named.Name + "[]"
	}
	if t.IsPtr {
		if t.IsMut {
			return "mut " + t.Named.Name + "*"
		}
		return t.Named.Name + "*"
	}
	return t.Named.Name
}

func (t Type) Equal(other Type) bool {
	return t.IsPtr == other.IsPtr && t.IsSlice == other.IsSlice && t.IsMut == other.IsMut && t.Named == other.Named
}

func (t Type) Underlying() Type {
	if t.Named == nil {
		return t
	}
	return Type{IsPtr: t.IsPtr, IsSlice: t.IsSlice, IsMut: t.IsMut, Named: t.Named.Underlying()}
}

// Compatible reports whether a value of type t can be passed or assigned where target is expected.
func (t Type) Compatible(target Type) bool {
	if t.IsPtr != target.IsPtr || t.IsSlice != target.IsSlice {
		return false
	}
	if (t.IsPtr || t.IsSlice) && !t.IsMut && target.IsMut {
		return false
	}
	if t.Named == nil || target.Named == nil {
		return t.Named == target.Named
	}
	return t.Named.Underlying() == target.Named.Underlying()
}

func (t Type) IsEffect() bool {
	return t.Named != nil && t.Named.Underlying().Kind == KindEffect
}

func (t Type) IsInt() bool {
	if t.IsPtr || t.IsSlice || t.Named == nil {
		return false
	}
	u := t.Named.Underlying().Kind
	return u == KindU8 || u == KindI64
}

func (t Type) IsRefined() bool {
	return !t.IsPtr && !t.IsSlice && t.Named != nil && t.Named.Kind == KindRefined
}

func (t Type) NeedsHashArg() bool {
	return (t.IsPtr || t.IsSlice) && t.IsMut
}

func (t Type) ContainsArenaRef() bool {
	return t.containsArenaRefSeen(map[*NamedType]bool{})
}

func (t Type) containsArenaRefSeen(seen map[*NamedType]bool) bool {
	if t.IsPtr || t.IsSlice {
		return true
	}
	if t.Named == nil {
		return false
	}
	u := t.Named.Underlying()
	if u.Kind == KindText {
		return true
	}
	if seen[u] {
		return false
	}
	seen[u] = true
	switch u.Kind {
	case KindStruct:
		for _, f := range u.FieldList {
			if f.Type.containsArenaRefSeen(seen) {
				return true
			}
		}
	case KindTaggedEnum:
		for _, v := range u.VariantList {
			if v.Payload != nil && v.Payload.containsArenaRefSeen(seen) {
				return true
			}
		}
	}
	return false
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
	Decl       *ast.OperationDecl // nil for builtin ops or batt-defined methods
	Func       *FuncInfo          // non-nil for batt-defined struct/enum methods
	IsBuiltin  bool
	NeedsArena bool
	Owner      *NamedType
	Mutate     bool
	Name       string
	Sig        ResolvedSig
}

type FuncInfo struct {
	Module                  string     // empty for main .bt
	RecvType                *NamedType // non-nil for struct/enum methods
	RecvMutate              bool
	CName                   string // e.g. "batt_cli_main", "batt_fn_foo", "batt_m_lex_tokenize"
	Decl                    *ast.FuncDecl
	HeaderDecl              *ast.FuncSigDecl // non-nil when public in .bh
	Sig                     ResolvedSig
	IsEntry                 bool
	IsPublic                bool
	Entry                   *EntryInfo // non-nil when IsEntry
	IsRecursive             bool
	RecursionGroup          int    // > 0 for recursive SCC members
	UnverifiedReason        string // non-empty when this recursive function is out of verification scope
	ReachesUnverifiedReason string // non-empty when this function reaches an unverified recursive function
}

func (fi *FuncInfo) HasMutPureParam() bool {
	for _, pt := range fi.Sig.PureParams {
		if pt.IsMut {
			return true
		}
	}
	return false
}

func (fi *FuncInfo) DisplayName() string {
	name := fi.Decl.Name
	if fi.RecvType != nil {
		name = fi.RecvType.Name + "." + name
	}
	if fi.Module != "" {
		name = fi.Module + "." + name
	}
	return name
}

func (fi *FuncInfo) EffectiveUnverifiedReason() string {
	if fi.UnverifiedReason != "" {
		return fi.UnverifiedReason
	}
	return fi.ReachesUnverifiedReason
}

type ModuleInfo struct {
	Name      string
	Module    *ast.Module
	PubTypes  map[string]*NamedType
	AllTypes  map[string]*NamedType
	PubFuncs  map[string]*FuncInfo
	AllFuncs  map[string]*FuncInfo
	TypeOrder []*NamedType
	FuncOrder []*FuncInfo
}

type CallTargetKind int

const (
	CallFunc CallTargetKind = iota
	CallOp
	CallVariant
	CallSliceLen
	CallSliceToText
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
	Arrow         bool
	EnumType      *NamedType
	EnumName      string
	Field         *FieldInfo
	Op            *OpInfo
}

type CheckedProgram struct {
	Platform      *ast.PlatformFile
	Modules       []*ModuleInfo // topological order (dependencies first)
	ModuleMap     map[string]*ModuleInfo
	Source        *ast.SourceFile
	Types         map[string]*NamedType // builtin + platform + main
	PlatformTypes map[string]*NamedType // platform-only types
	Entries       map[string]*EntryInfo
	Funcs         map[string]*FuncInfo
	MainFuncOrder []*FuncInfo // main functions & methods in declaration order
	Calls         map[*ast.CallExpr]*CallResolution
	Selectors     map[*ast.SelectorExpr]*SelectorResolution
	ExprTypes     map[ast.Expr]Type
	LetTypes      map[*ast.LetStmt]Type
	AssignTypes   map[*ast.AssignStmt]Type
	MatchTypes    map[*ast.MatchStmt]*NamedType
}

type varInfo struct {
	typ       Type
	isMut     bool
	isParam   bool
	declDepth int
	valDepth  int
}

type checker struct {
	prog             *CheckedProgram
	boolType         *NamedType
	u8Type           *NamedType
	i64Type          *NamedType
	textType         *NamedType
	curMod           *ModuleInfo
	curUses          map[string]*ModuleInfo
	curAllowPlatform bool
	curFunc          *FuncInfo
	curMethodSelf    *Type
	scopes           []map[string]*varInfo
	usedEffs         map[string]bool
	effParams        map[string]token.Pos
	loopDepth        int
	arenaDepth       int
	inContract       bool
	allowResult      bool
	allowSelf        bool
	contractRetType  *Type
	selfType         *Type
}

func Check(pf *ast.PlatformFile, sf *ast.SourceFile) (*CheckedProgram, error) {
	return CheckProgram(pf, nil, sf)
}

func CheckProgram(pf *ast.PlatformFile, modules []*ast.Module, sf *ast.SourceFile) (*CheckedProgram, error) {
	boolType := &NamedType{Name: "bool", CName: "bool", SliceKey: "bool", Kind: KindBool, Ops: map[string]*OpInfo{}}
	u8Type := &NamedType{Name: "u8", CName: "uint8_t", SliceKey: "u8", Kind: KindU8, Ops: map[string]*OpInfo{}}
	i64Type := &NamedType{Name: "i64", CName: "int64_t", SliceKey: "i64", Kind: KindI64, Ops: map[string]*OpInfo{}}
	textType := &NamedType{Name: "text", CName: "batt_text", SliceKey: "text", Kind: KindText, Ops: map[string]*OpInfo{}}

	i64Ret := Type{Named: i64Type}
	u8Ret := Type{Named: u8Type}
	boolRet := Type{Named: boolType}
	textParam := Type{Named: textType}
	textRet := Type{Named: textType}

	u8Type.Ops["to_i64"] = &OpInfo{
		IsBuiltin: true,
		Owner:     u8Type,
		Name:      "to_i64",
		Sig:       ResolvedSig{ReturnType: &i64Ret},
	}
	i64Type.Ops["to_u8"] = &OpInfo{
		IsBuiltin: true,
		Owner:     i64Type,
		Name:      "to_u8",
		Sig:       ResolvedSig{ReturnType: &u8Ret},
	}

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
	textType.Ops["concat"] = &OpInfo{
		IsBuiltin:  true,
		NeedsArena: true,
		Owner:      textType,
		Name:       "concat",
		Sig:        ResolvedSig{PureParams: []Type{textParam}, ReturnType: &textRet},
	}

	prog := &CheckedProgram{
		Platform:  pf,
		ModuleMap: map[string]*ModuleInfo{},
		Source:    sf,
		Types: map[string]*NamedType{
			"bool": boolType,
			"u8":   u8Type,
			"i64":  i64Type,
			"text": textType,
		},
		PlatformTypes: map[string]*NamedType{},
		Entries:       map[string]*EntryInfo{},
		Funcs:         map[string]*FuncInfo{},
		Calls:         map[*ast.CallExpr]*CallResolution{},
		Selectors:     map[*ast.SelectorExpr]*SelectorResolution{},
		ExprTypes:     map[ast.Expr]Type{},
		LetTypes:      map[*ast.LetStmt]Type{},
		AssignTypes:   map[*ast.AssignStmt]Type{},
		MatchTypes:    map[*ast.MatchStmt]*NamedType{},
	}
	c := &checker{
		prog:             prog,
		boolType:         boolType,
		u8Type:           u8Type,
		i64Type:          i64Type,
		textType:         textType,
		curAllowPlatform: true,
	}

	if err := c.checkPlatform(pf); err != nil {
		return nil, err
	}
	for _, mod := range modules {
		if err := c.checkModule(mod); err != nil {
			return nil, err
		}
	}
	if sf == nil {
		return prog, nil
	}
	c.curMod = nil
	c.curAllowPlatform = true
	if err := c.setUses(sf.Uses); err != nil {
		return nil, err
	}
	if err := c.checkSource(sf); err != nil {
		return nil, err
	}
	if err := analyzeRecursion(prog); err != nil {
		return nil, err
	}
	return prog, nil
}

func (c *checker) setUses(uses []ast.UseDecl) error {
	m := map[string]*ModuleInfo{}
	for _, u := range uses {
		if u.Alias == "_" {
			return fmt.Errorf("%s: module alias cannot be '_'", u.Pos)
		}
		if _, dup := m[u.Alias]; dup {
			return fmt.Errorf("%s: duplicate module import alias %q", u.Pos, u.Alias)
		}
		mi, ok := c.prog.ModuleMap[u.Name]
		if !ok {
			return fmt.Errorf("%s: unknown module %q", u.Pos, u.Name)
		}
		m[u.Alias] = mi
	}
	c.curUses = m
	return nil
}

func (c *checker) lookupType(pos token.Pos, modAlias, name string) (*NamedType, error) {
	if modAlias != "" {
		mi, ok := c.curUses[modAlias]
		if !ok {
			return nil, fmt.Errorf("%s: undefined module %q", pos, modAlias)
		}
		nt, ok := mi.PubTypes[name]
		if !ok {
			return nil, fmt.Errorf("%s: module %q has no public type %q", pos, mi.Name, name)
		}
		return nt, nil
	}
	if c.curMod != nil {
		if nt, ok := c.curMod.AllTypes[name]; ok {
			return nt, nil
		}
		if name == "bool" || name == "u8" || name == "i64" || name == "text" {
			return c.prog.Types[name], nil
		}
		if nt, ok := c.prog.PlatformTypes[name]; ok {
			if !c.curAllowPlatform {
				return nil, fmt.Errorf("%s: platform type %q cannot be referenced in a module without a 'platform' clause", pos, name)
			}
			return nt, nil
		}
		return nil, fmt.Errorf("%s: undefined type %q", pos, name)
	}
	nt, ok := c.prog.Types[name]
	if !ok {
		return nil, fmt.Errorf("%s: undefined type %q", pos, name)
	}
	return nt, nil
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
			if err := c.declarePlatformType(d.Pos, d.Name, KindOpaque); err != nil {
				return err
			}
		case *ast.EffectDecl:
			if err := c.declarePlatformType(d.Pos, d.Name, KindEffect); err != nil {
				return err
			}
		case *ast.StructDecl:
			if err := c.declarePlatformType(d.Pos, d.Name, KindStruct); err != nil {
				return err
			}
			c.prog.Types[d.Name].StructDecl = d
			structDecls = append(structDecls, d)
		case *ast.EnumDecl:
			if err := c.registerEnumHeader(d, true, false); err != nil {
				return err
			}
			enumDecls = append(enumDecls, d)
		case *ast.RefinedTypeDecl:
			if err := c.declarePlatformType(d.Pos, d.Name, KindRefined); err != nil {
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
	if err := c.checkValueCycles(c.collectNamedTypes(structDecls, enumDecls)); err != nil {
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

func (c *checker) lookupLocalDeclaredType(name string) *NamedType {
	if c.curMod != nil {
		return c.curMod.AllTypes[name]
	}
	return c.prog.Types[name]
}

func (c *checker) resolveRefinedBases(decls []*ast.RefinedTypeDecl) error {
	for _, d := range decls {
		base, err := c.lookupType(d.Pos, d.BaseModule, d.BaseName)
		if err != nil {
			return err
		}
		if base.Kind == KindOpaque || base.Kind == KindEffect {
			return fmt.Errorf("%s: cannot refine opaque or effect type %q", d.Pos, d.BaseName)
		}
		c.lookupLocalDeclaredType(d.Name).Base = base
	}
	for _, d := range decls {
		seen := map[*NamedType]bool{}
		cur := c.lookupLocalDeclaredType(d.Name)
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
		nt := c.lookupLocalDeclaredType(d.Name)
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
			if ft.IsEffect() {
				return fmt.Errorf("%s: struct field %q cannot have effect type %s", f.Pos, f.Name, ft)
			}
			fi := &FieldInfo{Name: f.Name, Type: ft}
			nt.Fields[f.Name] = fi
			nt.FieldList = append(nt.FieldList, fi)
		}
	}
	return nil
}

func (c *checker) registerEnumHeader(d *ast.EnumDecl, isPlatform bool, isModPub bool) error {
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
	var err error
	if isPlatform {
		err = c.declarePlatformType(d.Pos, d.Name, kind)
	} else {
		err = c.declareType(d.Pos, d.Name, kind, isModPub)
	}
	if err != nil {
		return err
	}
	c.lookupLocalDeclaredType(d.Name).EnumDecl = d
	return nil
}

func (c *checker) resolveEnumBodies(decls []*ast.EnumDecl) error {
	for _, d := range decls {
		nt := c.lookupLocalDeclaredType(d.Name)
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
					if pt.IsEffect() {
						return fmt.Errorf("%s: enum variant %q payload cannot have effect type %s", item.Pos, item.Name, pt)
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

func (c *checker) collectNamedTypes(structs []*ast.StructDecl, enums []*ast.EnumDecl) []*NamedType {
	var list []*NamedType
	for _, d := range structs {
		if nt := c.lookupLocalDeclaredType(d.Name); nt != nil {
			list = append(list, nt)
		}
	}
	for _, d := range enums {
		if nt := c.lookupLocalDeclaredType(d.Name); nt != nil {
			list = append(list, nt)
		}
	}
	return list
}

func (c *checker) checkValueCycles(types []*NamedType) error {
	const (
		unvisited = 0
		visiting  = 1
		visited   = 2
	)
	state := map[*NamedType]int{}
	var dfs func(nt *NamedType) error
	dfs = func(nt *NamedType) error {
		u := nt.Underlying()
		if state[u] == visited {
			return nil
		}
		if state[u] == visiting {
			return fmt.Errorf("cyclic value type definition involving %q (use a pointer or slice to break the cycle)", u.Name)
		}
		state[u] = visiting
		switch u.Kind {
		case KindStruct:
			for _, f := range u.FieldList {
				if !f.Type.IsPtr && !f.Type.IsSlice && f.Type.Named != nil {
					if err := dfs(f.Type.Named); err != nil {
						return err
					}
				}
			}
		case KindTaggedEnum:
			for _, v := range u.VariantList {
				if v.Payload != nil && !v.Payload.IsPtr && !v.Payload.IsSlice && v.Payload.Named != nil {
					if err := dfs(v.Payload.Named); err != nil {
						return err
					}
				}
			}
		}
		state[u] = visited
		return nil
	}
	for _, nt := range types {
		if err := dfs(nt); err != nil {
			return err
		}
	}
	return nil
}

func (c *checker) checkRefinedPredicates(decls []*ast.RefinedTypeDecl) error {
	for _, d := range decls {
		nt := c.lookupLocalDeclaredType(d.Name)
		selfT := Type{Named: nt.Base}
		prevScopes := c.scopes
		c.scopes = nil
		c.inContract = true
		c.allowSelf = true
		c.allowResult = false
		c.selfType = &selfT

		boolT := Type{Named: c.boolType}
		t, _, _, err := c.checkExprExpected(d.Cond, &boolT)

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

func (c *checker) declarePlatformType(pos token.Pos, name string, kind TypeKind) error {
	if err := c.declareType(pos, name, kind, false); err != nil {
		return err
	}
	c.prog.PlatformTypes[name] = c.prog.Types[name]
	return nil
}

func (c *checker) declareType(pos token.Pos, name string, kind TypeKind, isModPub bool) error {
	if name == "_" {
		return fmt.Errorf("%s: type name cannot be '_'", pos)
	}
	if c.curMod != nil {
		if name == "bool" || name == "u8" || name == "i64" || name == "text" {
			return fmt.Errorf("%s: cannot redeclare built-in type %q", pos, name)
		}
		if _, exists := c.curMod.AllTypes[name]; exists {
			return fmt.Errorf("%s: duplicate type declaration %q in module %q", pos, name, c.curMod.Name)
		}
		nt := &NamedType{
			Name:     name,
			Module:   c.curMod.Name,
			CName:    "batt_m_" + c.curMod.Name + "_" + name,
			SliceKey: "m_" + c.curMod.Name + "_" + name,
			Kind:     kind,
			Ops:      map[string]*OpInfo{},
		}
		c.curMod.AllTypes[name] = nt
		if isModPub {
			c.curMod.PubTypes[name] = nt
		}
		c.curMod.TypeOrder = append(c.curMod.TypeOrder, nt)
		return nil
	}
	if _, exists := c.prog.Types[name]; exists {
		return fmt.Errorf("%s: duplicate type declaration %q", pos, name)
	}
	c.prog.Types[name] = &NamedType{
		Name:     name,
		CName:    "batt_" + name,
		SliceKey: name,
		Kind:     kind,
		Ops:      map[string]*OpInfo{},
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
	nt, err := c.lookupType(te.Pos, te.Module, te.Name)
	if err != nil {
		return Type{}, err
	}
	if te.IsSlice && nt.Underlying().Kind == KindEffect {
		return Type{}, fmt.Errorf("%s: cannot create slice of effect type %q", te.Pos, te.Name)
	}
	return Type{IsPtr: te.IsPtr, IsSlice: te.IsSlice, IsMut: te.IsMut, Named: nt}, nil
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
	return c.checkContractsWithSelf(astSig, sig, contracts, nil)
}

func (c *checker) checkContractsWithSelf(astSig ast.Signature, sig ResolvedSig, contracts []ast.ContractClause, methodSelf *Type) error {
	if len(contracts) == 0 {
		return nil
	}
	prevScopes := c.scopes
	prevMethodSelf := c.curMethodSelf
	c.scopes = nil
	c.curMethodSelf = methodSelf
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
		c.curMethodSelf = prevMethodSelf
		c.scopes = prevScopes
	}()

	boolT := Type{Named: c.boolType}
	for _, cl := range contracts {
		c.allowResult = cl.IsEnsures
		t, _, _, err := c.checkExprExpected(cl.Cond, &boolT)
		if err != nil {
			return err
		}
		if !t.Underlying().Equal(boolT) {
			return fmt.Errorf("%s: contract condition must be bool, got %s", cl.Pos, t)
		}
	}
	return nil
}

func (c *checker) checkModule(mod *ast.Module) error {
	mi := &ModuleInfo{
		Name:     mod.Name,
		Module:   mod,
		PubTypes: map[string]*NamedType{},
		AllTypes: map[string]*NamedType{},
		PubFuncs: map[string]*FuncInfo{},
		AllFuncs: map[string]*FuncInfo{},
	}
	c.curMod = mi
	defer func() { c.curMod = nil }()

	// 1. Header (.bh) declarations
	hf := mod.Header
	c.curAllowPlatform = hf.PlatformName != ""
	if err := c.setUses(hf.Uses); err != nil {
		return err
	}
	for _, d := range hf.Structs {
		if err := c.declareType(d.Pos, d.Name, KindStruct, true); err != nil {
			return err
		}
		mi.AllTypes[d.Name].StructDecl = d
	}
	for _, d := range hf.Enums {
		if err := c.registerEnumHeader(d, false, true); err != nil {
			return err
		}
	}
	for _, d := range hf.Types {
		if err := c.declareType(d.Pos, d.Name, KindRefined, true); err != nil {
			return err
		}
		mi.AllTypes[d.Name].RefinedDecl = d
	}
	if err := c.resolveRefinedBases(hf.Types); err != nil {
		return err
	}
	if err := c.resolveStructFields(hf.Structs); err != nil {
		return err
	}
	if err := c.resolveEnumBodies(hf.Enums); err != nil {
		return err
	}
	if err := c.checkValueCycles(mi.TypeOrder); err != nil {
		return err
	}
	for _, fs := range hf.FuncSigs {
		if fs.Name == "_" {
			return fmt.Errorf("%s: function name cannot be '_'", fs.Pos)
		}
		sig, err := c.resolveSignature(fs.Sig)
		if err != nil {
			return err
		}
		if fs.RecvType != "" {
			nt, ok := mi.AllTypes[fs.RecvType]
			if !ok {
				return fmt.Errorf("%s: method declared on undefined type %q in %s.bh", fs.Pos, fs.RecvType, mod.Name)
			}
			if nt.Kind != KindStruct && nt.Kind != KindEnum && nt.Kind != KindTaggedEnum {
				return fmt.Errorf("%s: cannot declare method on type %q", fs.Pos, fs.RecvType)
			}
			if nt.Kind == KindStruct {
				if _, isField := nt.Fields[fs.Name]; isField {
					return fmt.Errorf("%s: method %q conflicts with field of struct %q", fs.Pos, fs.Name, nt.Name)
				}
			}
			if _, exists := nt.Ops[fs.Name]; exists {
				return fmt.Errorf("%s: duplicate method %q on type %q (cannot differ only by '#')", fs.Pos, fs.Name, nt.Name)
			}
			fi := &FuncInfo{
				Module:     mod.Name,
				RecvType:   nt,
				RecvMutate: fs.RecvMutate,
				CName:      nt.CName + "_" + fs.Name,
				HeaderDecl: fs,
				Sig:        sig,
				IsPublic:   true,
			}
			nt.Ops[fs.Name] = &OpInfo{
				Func:   fi,
				Owner:  nt,
				Mutate: fs.RecvMutate,
				Name:   fs.Name,
				Sig:    sig,
			}
			continue
		}
		if _, exists := mi.PubFuncs[fs.Name]; exists {
			return fmt.Errorf("%s: duplicate function declaration %q in %s.bh", fs.Pos, fs.Name, mod.Name)
		}
		fi := &FuncInfo{
			Module:     mod.Name,
			CName:      "batt_m_" + mod.Name + "_" + fs.Name,
			HeaderDecl: fs,
			Sig:        sig,
			IsPublic:   true,
		}
		mi.PubFuncs[fs.Name] = fi
		mi.AllFuncs[fs.Name] = fi
	}
	if err := c.checkRefinedPredicates(hf.Types); err != nil {
		return err
	}
	for _, fs := range hf.FuncSigs {
		if fs.RecvType != "" {
			nt := mi.AllTypes[fs.RecvType]
			op := nt.Ops[fs.Name]
			selfT := Type{IsPtr: true, IsMut: fs.RecvMutate, Named: nt}
			if err := c.checkContractsWithSelf(fs.Sig, op.Sig, fs.Contracts, &selfT); err != nil {
				return err
			}
		} else {
			fi := mi.PubFuncs[fs.Name]
			if err := c.checkContracts(fs.Sig, fi.Sig, fs.Contracts); err != nil {
				return err
			}
		}
	}

	// 2. Module implementation files (a.bt or a.bt/*.bt)
	// Pass A: register private types across all files (cat semantics)
	for _, sf := range mod.Files {
		for _, d := range sf.Structs {
			if err := c.declareType(d.Pos, d.Name, KindStruct, false); err != nil {
				return err
			}
			mi.AllTypes[d.Name].StructDecl = d
		}
		for _, d := range sf.Enums {
			if err := c.registerEnumHeader(d, false, false); err != nil {
				return err
			}
		}
		for _, d := range sf.Types {
			if err := c.declareType(d.Pos, d.Name, KindRefined, false); err != nil {
				return err
			}
			mi.AllTypes[d.Name].RefinedDecl = d
		}
	}
	// Pass B: resolve types & register functions per file (per-file use & platform)
	for _, sf := range mod.Files {
		c.curAllowPlatform = sf.PlatformName != ""
		if err := c.setUses(sf.Uses); err != nil {
			return err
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
		for _, fn := range sf.Funcs {
			if fn.Name == "_" {
				return fmt.Errorf("%s: function name cannot be '_'", fn.Pos)
			}
			sig, err := c.resolveSignature(fn.Sig)
			if err != nil {
				return err
			}
			if fn.RecvType != "" {
				nt, ok := mi.AllTypes[fn.RecvType]
				if !ok {
					return fmt.Errorf("%s: method defined on undefined type %q in module %q", fn.Pos, fn.RecvType, mod.Name)
				}
				if nt.Kind != KindStruct && nt.Kind != KindEnum && nt.Kind != KindTaggedEnum {
					return fmt.Errorf("%s: cannot define method on type %q", fn.Pos, fn.RecvType)
				}
				if op, exists := nt.Ops[fn.Name]; exists && op.Func != nil && op.Func.HeaderDecl != nil {
					if op.Func.Decl != nil {
						return fmt.Errorf("%s: duplicate method definition %s.%s in module %q", fn.Pos, nt.Name, fn.Name, mod.Name)
					}
					if op.Mutate != fn.RecvMutate || !sig.Equal(op.Sig) {
						return fmt.Errorf("%s: method %s.%s signature does not match %s.bh declaration", fn.Pos, nt.Name, fn.Name, mod.Name)
					}
					op.Func.Decl = fn
					mi.FuncOrder = append(mi.FuncOrder, op.Func)
				} else {
					if nt.Kind == KindStruct {
						if _, isField := nt.Fields[fn.Name]; isField {
							return fmt.Errorf("%s: method %q conflicts with field of struct %q", fn.Pos, fn.Name, nt.Name)
						}
					}
					if _, exists := nt.Ops[fn.Name]; exists {
						return fmt.Errorf("%s: duplicate method %q on type %q (cannot differ only by '#')", fn.Pos, fn.Name, nt.Name)
					}
					fi := &FuncInfo{
						Module:     mod.Name,
						RecvType:   nt,
						RecvMutate: fn.RecvMutate,
						CName:      nt.CName + "_fn_" + fn.Name,
						Decl:       fn,
						Sig:        sig,
					}
					nt.Ops[fn.Name] = &OpInfo{
						Func:   fi,
						Owner:  nt,
						Mutate: fn.RecvMutate,
						Name:   fn.Name,
						Sig:    sig,
					}
					mi.FuncOrder = append(mi.FuncOrder, fi)
				}
				continue
			}
			if pub, isPub := mi.PubFuncs[fn.Name]; isPub {
				if pub.Decl != nil {
					return fmt.Errorf("%s: duplicate function definition %q in module %q", fn.Pos, fn.Name, mod.Name)
				}
				if !sig.Equal(pub.Sig) {
					return fmt.Errorf("%s: function %q signature does not match %s.bh declaration", fn.Pos, fn.Name, mod.Name)
				}
				pub.Decl = fn
				mi.FuncOrder = append(mi.FuncOrder, pub)
			} else {
				if _, exists := mi.AllFuncs[fn.Name]; exists {
					return fmt.Errorf("%s: duplicate function definition %q in module %q", fn.Pos, fn.Name, mod.Name)
				}
				fi := &FuncInfo{
					Module: mod.Name,
					CName:  "batt_m_" + mod.Name + "_fn_" + fn.Name,
					Decl:   fn,
					Sig:    sig,
				}
				mi.AllFuncs[fn.Name] = fi
				mi.FuncOrder = append(mi.FuncOrder, fi)
			}
		}
	}

	// Verify no direct value cycles across module types
	if err := c.checkValueCycles(mi.TypeOrder); err != nil {
		return err
	}

	// Verify every .bh function and method has an implementation
	for _, fs := range hf.FuncSigs {
		if fs.RecvType != "" {
			nt := mi.AllTypes[fs.RecvType]
			if nt.Ops[fs.Name].Func.Decl == nil {
				return fmt.Errorf("%s: missing definition for header method %s.%s in module %q", fs.Pos, fs.RecvType, fs.Name, mod.Name)
			}
		} else if mi.PubFuncs[fs.Name].Decl == nil {
			return fmt.Errorf("%s: missing definition for header function %q in module %q", fs.Pos, fs.Name, mod.Name)
		}
	}

	// Pass C: check refined predicates, contracts, and function/method bodies per file
	for _, sf := range mod.Files {
		c.curAllowPlatform = sf.PlatformName != ""
		if err := c.setUses(sf.Uses); err != nil {
			return err
		}
		if err := c.checkRefinedPredicates(sf.Types); err != nil {
			return err
		}
		for _, fn := range sf.Funcs {
			var fi *FuncInfo
			if fn.RecvType != "" {
				fi = mi.AllTypes[fn.RecvType].Ops[fn.Name].Func
			} else {
				fi = mi.AllFuncs[fn.Name]
			}
			var selfT *Type
			if fi.RecvType != nil {
				st := Type{IsPtr: true, IsMut: fi.RecvMutate, Named: fi.RecvType}
				selfT = &st
			}
			if err := c.checkContractsWithSelf(fn.Sig, fi.Sig, fn.Contracts, selfT); err != nil {
				return err
			}
			if err := c.checkFuncBody(fi); err != nil {
				return err
			}
		}
	}

	c.prog.ModuleMap[mod.Name] = mi
	c.prog.Modules = append(c.prog.Modules, mi)
	return nil
}

func (c *checker) checkSource(sf *ast.SourceFile) error {
	// Pass 0: register types declared in source file
	for _, d := range sf.Structs {
		if err := c.declareType(d.Pos, d.Name, KindStruct, false); err != nil {
			return err
		}
		c.prog.Types[d.Name].StructDecl = d
	}
	for _, d := range sf.Enums {
		if err := c.registerEnumHeader(d, false, false); err != nil {
			return err
		}
	}
	for _, d := range sf.Types {
		if err := c.declareType(d.Pos, d.Name, KindRefined, false); err != nil {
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
	if err := c.checkValueCycles(c.collectNamedTypes(sf.Structs, sf.Enums)); err != nil {
		return err
	}

	// Pass 1: register all functions and methods
	for _, fn := range sf.Funcs {
		if fn.Name == "_" {
			return fmt.Errorf("%s: function name cannot be '_'", fn.Pos)
		}
		sig, err := c.resolveSignature(fn.Sig)
		if err != nil {
			return err
		}
		if fn.RecvType != "" {
			nt, ok := c.prog.Types[fn.RecvType]
			if !ok {
				return fmt.Errorf("%s: method defined on undefined type %q", fn.Pos, fn.RecvType)
			}
			if _, isPlat := c.prog.PlatformTypes[fn.RecvType]; isPlat {
				return fmt.Errorf("%s: cannot define method on platform type %q in source file", fn.Pos, fn.RecvType)
			}
			if nt.Kind != KindStruct && nt.Kind != KindEnum && nt.Kind != KindTaggedEnum {
				return fmt.Errorf("%s: cannot define method on type %q", fn.Pos, fn.RecvType)
			}
			if nt.Kind == KindStruct {
				if _, isField := nt.Fields[fn.Name]; isField {
					return fmt.Errorf("%s: method %q conflicts with field of struct %q", fn.Pos, fn.Name, nt.Name)
				}
			}
			if _, exists := nt.Ops[fn.Name]; exists {
				return fmt.Errorf("%s: duplicate method %q on type %q (cannot differ only by '#')", fn.Pos, fn.Name, nt.Name)
			}
			fi := &FuncInfo{
				RecvType:   nt,
				RecvMutate: fn.RecvMutate,
				CName:      nt.CName + "_" + fn.Name,
				Decl:       fn,
				Sig:        sig,
			}
			nt.Ops[fn.Name] = &OpInfo{
				Func:   fi,
				Owner:  nt,
				Mutate: fn.RecvMutate,
				Name:   fn.Name,
				Sig:    sig,
			}
			c.prog.MainFuncOrder = append(c.prog.MainFuncOrder, fi)
			continue
		}
		if _, exists := c.prog.Funcs[fn.Name]; exists {
			return fmt.Errorf("%s: duplicate function definition %q", fn.Pos, fn.Name)
		}
		ei, isEntry := c.prog.Entries[fn.Name]
		cname := "batt_fn_" + fn.Name
		if isEntry {
			cname = "batt_" + fn.Name
		}
		fi := &FuncInfo{
			CName:   cname,
			Decl:    fn,
			Sig:     sig,
			IsEntry: isEntry,
			Entry:   ei,
		}
		c.prog.Funcs[fn.Name] = fi
		c.prog.MainFuncOrder = append(c.prog.MainFuncOrder, fi)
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

	// Pass 2: check contracts and function/method bodies
	for _, fi := range c.prog.MainFuncOrder {
		var selfT *Type
		if fi.RecvType != nil {
			st := Type{IsPtr: true, IsMut: fi.RecvMutate, Named: fi.RecvType}
			selfT = &st
		}
		if err := c.checkContractsWithSelf(fi.Decl.Sig, fi.Sig, fi.Decl.Contracts, selfT); err != nil {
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
	prevMethodSelf := c.curMethodSelf
	if fi.RecvType != nil {
		st := Type{IsPtr: true, IsMut: fi.RecvMutate, Named: fi.RecvType}
		c.curMethodSelf = &st
	} else {
		c.curMethodSelf = nil
	}
	defer func() { c.curMethodSelf = prevMethodSelf }()
	c.scopes = nil
	c.loopDepth = 0
	c.arenaDepth = 0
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
	case *ast.ArenaStmt:
		return endsWithTerminating(last.Body.Stmts)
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
		valType, _, valDepth, err := c.checkExprExpected(s.Value, expected)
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
		if !finalType.ContainsArenaRef() {
			valDepth = 0
		}
		if err := c.declareVar(s.Pos, s.Name, &varInfo{
			typ:       finalType,
			isMut:     s.IsMut,
			declDepth: c.arenaDepth,
			valDepth:  valDepth,
		}); err != nil {
			return err
		}
		c.prog.LetTypes[s] = finalType
		return nil

	case *ast.AssignStmt:
		if s.PtrTarget != "" {
			var pt Type
			var pDepth int
			if s.PtrTarget == "self" {
				if c.curMethodSelf == nil {
					return fmt.Errorf("%s: 'self' can only be used inside a method", s.Pos)
				}
				pt = *c.curMethodSelf
				pDepth = 0
			} else {
				if s.PtrTarget == "_" {
					return fmt.Errorf("%s: cannot assign to '_'", s.Pos)
				}
				v, ok := c.lookupVar(s.PtrTarget)
				if !ok {
					return fmt.Errorf("%s: undefined variable %q", s.Pos, s.PtrTarget)
				}
				pt = v.typ
				pDepth = v.valDepth
			}
			if !pt.IsPtr || !pt.IsMut {
				return fmt.Errorf("%s: cannot assign field through non-mutable pointer type %s", s.Pos, pt)
			}
			u := pt.Named.Underlying()
			if u.Kind != KindStruct {
				return fmt.Errorf("%s: type %s has no field %q", s.Pos, pt, s.PtrField)
			}
			fi, exists := u.Fields[s.PtrField]
			if !exists {
				return fmt.Errorf("%s: struct %q has no field %q", s.Pos, u.Name, s.PtrField)
			}
			if s.IndexExpr != nil {
				if !fi.Type.IsSlice || !fi.Type.IsMut {
					return fmt.Errorf("%s: cannot assign element of non-mutable slice field %q (type %s)", s.Pos, s.PtrField, fi.Type)
				}
				i64T := Type{Named: c.i64Type}
				idxT, _, _, err := c.checkExprExpected(s.IndexExpr, &i64T)
				if err != nil {
					return err
				}
				if !idxT.Underlying().Equal(i64T) {
					return fmt.Errorf("%s: slice index must be i64, got %s", s.IndexExpr.Span(), idxT)
				}
				elemType := Type{Named: fi.Type.Named}
				valType, _, valDepth, err := c.checkExprExpected(s.Value, &elemType)
				if err != nil {
					return err
				}
				if !valType.Compatible(elemType) {
					return fmt.Errorf("%s: slice element assignment type mismatch: got %s, want %s", s.Pos, valType, elemType)
				}
				if elemType.ContainsArenaRef() && valDepth > pDepth {
					return fmt.Errorf("%s: cannot store arena-local value into outer pointer field without 'keep'", s.Pos)
				}
				c.prog.AssignTypes[s] = elemType
				return nil
			}
			valType, _, valDepth, err := c.checkExprExpected(s.Value, &fi.Type)
			if err != nil {
				return err
			}
			if !valType.Compatible(fi.Type) {
				return fmt.Errorf("%s: field assignment type mismatch for %q: got %s, want %s", s.Pos, s.PtrField, valType, fi.Type)
			}
			if fi.Type.ContainsArenaRef() && valDepth > pDepth {
				return fmt.Errorf("%s: cannot store arena-local value into outer pointer field without 'keep'", s.Pos)
			}
			c.prog.AssignTypes[s] = fi.Type
			return nil
		}
		if s.IndexTarget != "" {
			if s.IndexTarget == "_" {
				return fmt.Errorf("%s: cannot assign to '_'", s.Pos)
			}
			v, ok := c.lookupVar(s.IndexTarget)
			if !ok {
				return fmt.Errorf("%s: undefined variable %q", s.Pos, s.IndexTarget)
			}
			if !v.typ.IsSlice || !v.typ.IsMut {
				return fmt.Errorf("%s: cannot assign element of non-mutable slice type %s", s.Pos, v.typ)
			}
			i64T := Type{Named: c.i64Type}
			idxT, _, _, err := c.checkExprExpected(s.IndexExpr, &i64T)
			if err != nil {
				return err
			}
			if !idxT.Underlying().Equal(i64T) {
				return fmt.Errorf("%s: slice index must be i64, got %s", s.IndexExpr.Span(), idxT)
			}
			elemType := Type{Named: v.typ.Named}
			valType, _, valDepth, err := c.checkExprExpected(s.Value, &elemType)
			if err != nil {
				return err
			}
			if !valType.Compatible(elemType) {
				return fmt.Errorf("%s: slice element assignment type mismatch: got %s, want %s", s.Pos, valType, elemType)
			}
			if elemType.ContainsArenaRef() && valDepth > v.valDepth {
				return fmt.Errorf("%s: cannot store arena-local value into outer slice %q without 'keep'", s.Pos, s.IndexTarget)
			}
			c.prog.AssignTypes[s] = elemType
			return nil
		}
		if s.DerefExpr != nil {
			pt, _, pDepth, err := c.checkExpr(s.DerefExpr)
			if err != nil {
				return err
			}
			if !pt.IsPtr || !pt.IsMut {
				return fmt.Errorf("%s: cannot assign through non-mutable pointer type %s", s.Pos, pt)
			}
			targetType := Type{Named: pt.Named}
			valType, _, valDepth, err := c.checkExprExpected(s.Value, &targetType)
			if err != nil {
				return err
			}
			if !valType.Compatible(targetType) {
				return fmt.Errorf("%s: assignment type mismatch: got %s, want %s", s.Pos, valType, targetType)
			}
			if targetType.ContainsArenaRef() && valDepth > pDepth {
				return fmt.Errorf("%s: cannot store arena-local value into outer pointer without 'keep'", s.Pos)
			}
			c.prog.AssignTypes[s] = targetType
			return nil
		}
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
			if curType.IsPtr || curType.IsSlice || u.Kind != KindStruct {
				return fmt.Errorf("%s: type %s has no field %q", s.Pos, curType, fieldName)
			}
			fi, exists := u.Fields[fieldName]
			if !exists {
				return fmt.Errorf("%s: struct %q has no field %q", s.Pos, u.Name, fieldName)
			}
			curType = fi.Type
		}
		valType, _, valDepth, err := c.checkExprExpected(s.Value, &curType)
		if err != nil {
			return err
		}
		if !valType.Compatible(curType) {
			return fmt.Errorf("%s: assignment type mismatch for %q: got %s, want %s", s.Pos, rootName, valType, curType)
		}
		if curType.ContainsArenaRef() && valDepth > v.declDepth {
			return fmt.Errorf("%s: cannot assign arena-local value to outer variable %q without 'keep'", s.Pos, rootName)
		}
		if curType.ContainsArenaRef() && valDepth > v.valDepth {
			v.valDepth = valDepth
		}
		c.prog.AssignTypes[s] = curType
		return nil

	case *ast.IfStmt:
		boolT := Type{Named: c.boolType}
		condType, _, _, err := c.checkExprExpected(s.Cond, &boolT)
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
		condType, _, _, err := c.checkExprExpected(s.Cond, &boolT)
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
				it, _, _, err := c.checkExprExpected(inv, &boolT)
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

	case *ast.ArenaStmt:
		c.arenaDepth++
		err := c.checkBlock(s.Body)
		c.arenaDepth--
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
		targetType, _, targetDepth, err := c.checkExprExpected(s.Target, nil)
		if err != nil {
			return err
		}
		if targetType.IsPtr || targetType.IsSlice || targetType.Named == nil {
			return fmt.Errorf("%s: match target must be an enum type, got %s", s.Target.Span(), targetType)
		}
		enumType := targetType.Named.Underlying()
		if enumType.Kind != KindEnum && enumType.Kind != KindTaggedEnum {
			return fmt.Errorf("%s: match target must be an enum type, got %s", s.Target.Span(), targetType)
		}
		c.prog.MatchTypes[s] = enumType
		seen := map[string]bool{}
		for _, arm := range s.Arms {
			armType, err := c.lookupType(arm.Pos, arm.Module, arm.TypeName)
			if err != nil {
				return err
			}
			if armType != enumType {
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
					bindDepth := 0
					if vi.Payload.ContainsArenaRef() {
						bindDepth = targetDepth
					}
					c.scopes[len(c.scopes)-1][arm.BindName] = &varInfo{
						typ:       *vi.Payload,
						isMut:     false,
						declDepth: c.arenaDepth,
						valDepth:  bindDepth,
					}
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
		_, _, _, err := c.checkCall(call)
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
		vt, _, valDepth, err := c.checkExprExpected(s.Value, c.curFunc.Sig.ReturnType)
		if err != nil {
			return err
		}
		if !vt.Compatible(*c.curFunc.Sig.ReturnType) {
			return fmt.Errorf("%s: return type mismatch: got %s, want %s", s.Pos, vt, *c.curFunc.Sig.ReturnType)
		}
		if c.curFunc.Sig.ReturnType.ContainsArenaRef() && valDepth > 0 {
			return fmt.Errorf("%s: cannot return arena-local value without 'keep'", s.Pos)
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

func (c *checker) checkExpr(expr ast.Expr) (Type, bool, int, error) {
	return c.checkExprExpected(expr, nil)
}

func (c *checker) checkExprExpected(expr ast.Expr, expected *Type) (Type, bool, int, error) {
	switch e := expr.(type) {
	case *ast.IdentExpr:
		if e.Name == "_" {
			return Type{}, false, 0, fmt.Errorf("%s: cannot reference blank identifier '_' in expression", e.Pos)
		}
		if v, ok := c.lookupVar(e.Name); ok {
			c.prog.ExprTypes[e] = v.typ
			return v.typ, v.isMut, v.valDepth, nil
		}
		return Type{}, false, 0, fmt.Errorf("%s: undefined identifier %q", e.Pos, e.Name)

	case *ast.ResultExpr:
		if !c.inContract || !c.allowResult {
			return Type{}, false, 0, fmt.Errorf("%s: 'result' can only be used inside an ensures clause", e.Pos)
		}
		if c.contractRetType == nil {
			return Type{}, false, 0, fmt.Errorf("%s: 'result' cannot be used in a void function", e.Pos)
		}
		c.prog.ExprTypes[e] = *c.contractRetType
		return *c.contractRetType, false, 0, nil

	case *ast.SelfExpr:
		if c.inContract && c.allowSelf && c.selfType != nil {
			c.prog.ExprTypes[e] = *c.selfType
			return *c.selfType, false, 0, nil
		}
		if c.curMethodSelf != nil {
			c.prog.ExprTypes[e] = *c.curMethodSelf
			return *c.curMethodSelf, false, 0, nil
		}
		return Type{}, false, 0, fmt.Errorf("%s: 'self' can only be used inside a where clause or a method", e.Pos)

	case *ast.IntLit:
		target := Type{Named: c.i64Type}
		if expected != nil && expected.IsInt() {
			target = expected.Underlying()
		}
		v, err := strconv.ParseUint(e.Value, 10, 64)
		if err != nil {
			return Type{}, false, 0, fmt.Errorf("%s: integer literal %s out of range", e.Pos, e.Value)
		}
		if target.Named.Kind == KindU8 && v > math.MaxUint8 {
			return Type{}, false, 0, fmt.Errorf("%s: integer literal %s out of range for u8 (0..255)", e.Pos, e.Value)
		}
		if target.Named.Kind == KindI64 && v > math.MaxInt64 {
			return Type{}, false, 0, fmt.Errorf("%s: integer literal %s out of range for i64", e.Pos, e.Value)
		}
		c.prog.ExprTypes[e] = target
		return target, false, 0, nil

	case *ast.ByteLit:
		t := Type{Named: c.u8Type}
		c.prog.ExprTypes[e] = t
		return t, false, 0, nil

	case *ast.BoolLit:
		t := Type{Named: c.boolType}
		c.prog.ExprTypes[e] = t
		return t, false, 0, nil

	case *ast.StringLit:
		t := Type{Named: c.textType}
		c.prog.ExprTypes[e] = t
		return t, false, 0, nil

	case *ast.StructLit:
		nt, err := c.lookupType(e.Pos, e.Module, e.TypeName)
		if err != nil {
			return Type{}, false, 0, err
		}
		if nt.Kind != KindStruct {
			return Type{}, false, 0, fmt.Errorf("%s: %q is not a struct type", e.Pos, e.TypeName)
		}
		seen := map[string]bool{}
		maxDepth := 0
		for _, fi := range e.Fields {
			fieldInfo, exists := nt.Fields[fi.Name]
			if !exists {
				return Type{}, false, 0, fmt.Errorf("%s: struct %q has no field %q", fi.Pos, nt.Name, fi.Name)
			}
			if seen[fi.Name] {
				return Type{}, false, 0, fmt.Errorf("%s: duplicate field %q in struct literal %q", fi.Pos, fi.Name, nt.Name)
			}
			seen[fi.Name] = true
			vt, _, fd, err := c.checkExprExpected(fi.Value, &fieldInfo.Type)
			if err != nil {
				return Type{}, false, 0, err
			}
			if !vt.Compatible(fieldInfo.Type) {
				return Type{}, false, 0, fmt.Errorf("%s: field %q type mismatch: got %s, want %s", fi.Pos, fi.Name, vt, fieldInfo.Type)
			}
			if fd > maxDepth {
				maxDepth = fd
			}
		}
		if len(seen) != len(nt.Fields) {
			var missing []string
			for _, f := range nt.FieldList {
				if !seen[f.Name] {
					missing = append(missing, f.Name)
				}
			}
			return Type{}, false, 0, fmt.Errorf("%s: incomplete struct literal %q (missing fields: %s)", e.Pos, nt.Name, joinNames(missing))
		}
		t := Type{Named: nt}
		if !t.ContainsArenaRef() {
			maxDepth = 0
		}
		c.prog.ExprTypes[e] = t
		return t, false, maxDepth, nil

	case *ast.ParenExpr:
		t, mut, d, err := c.checkExprExpected(e.Expr, expected)
		if err != nil {
			return Type{}, false, 0, err
		}
		c.prog.ExprTypes[e] = t
		return t, mut, d, nil

	case *ast.NewExpr:
		if c.inContract {
			return Type{}, false, 0, fmt.Errorf("%s: 'new' cannot be used inside a contract", e.Pos)
		}
		var innerExpected *Type
		if expected != nil && expected.IsPtr {
			et := Type{Named: expected.Named}
			innerExpected = &et
		}
		vt, _, _, err := c.checkExprExpected(e.Expr, innerExpected)
		if err != nil {
			return Type{}, false, 0, err
		}
		if vt.IsEffect() {
			return Type{}, false, 0, fmt.Errorf("%s: cannot allocate effect type %s with 'new'", e.Pos, vt)
		}
		if vt.IsPtr || vt.IsSlice {
			return Type{}, false, 0, fmt.Errorf("%s: cannot allocate pointer or slice type %s with 'new'", e.Pos, vt)
		}
		named := vt.Named
		isMut := false
		if expected != nil && expected.IsPtr {
			if vt.Compatible(Type{Named: expected.Named}) {
				named = expected.Named
			}
			isMut = expected.IsMut
		}
		res := Type{IsPtr: true, IsMut: isMut, Named: named}
		c.prog.ExprTypes[e] = res
		return res, false, c.arenaDepth, nil

	case *ast.NewSliceExpr:
		if c.inContract {
			return Type{}, false, 0, fmt.Errorf("%s: 'new' cannot be used inside a contract", e.Pos)
		}
		if e.Init != nil {
			i64T := Type{Named: c.i64Type}
			lenT, _, _, err := c.checkExprExpected(e.LenExpr, &i64T)
			if err != nil {
				return Type{}, false, 0, err
			}
			if !lenT.Underlying().Equal(i64T) {
				return Type{}, false, 0, fmt.Errorf("%s: slice length must be i64, got %s", e.LenExpr.Span(), lenT)
			}
			var elemExpected *Type
			if expected != nil && expected.IsSlice {
				et := Type{Named: expected.Named}
				elemExpected = &et
			}
			vt, _, _, err := c.checkExprExpected(e.Init, elemExpected)
			if err != nil {
				return Type{}, false, 0, err
			}
			if vt.IsEffect() || vt.IsPtr || vt.IsSlice {
				return Type{}, false, 0, fmt.Errorf("%s: cannot create slice of type %s", e.Pos, vt)
			}
			named := vt.Named
			isMut := false
			if expected != nil && expected.IsSlice {
				if vt.Compatible(Type{Named: expected.Named}) {
					named = expected.Named
				}
				isMut = expected.IsMut
			}
			res := Type{IsSlice: true, IsMut: isMut, Named: named}
			c.prog.ExprTypes[e] = res
			return res, false, c.arenaDepth, nil
		}
		if len(e.Elems) == 0 {
			if expected == nil || !expected.IsSlice {
				return Type{}, false, 0, fmt.Errorf("%s: empty slice 'new []' requires a slice type from context", e.Pos)
			}
			c.prog.ExprTypes[e] = *expected
			return *expected, false, 0, nil
		}
		var elemExpected *Type
		if expected != nil && expected.IsSlice {
			et := Type{Named: expected.Named}
			elemExpected = &et
		}
		firstT, _, _, err := c.checkExprExpected(e.Elems[0], elemExpected)
		if err != nil {
			return Type{}, false, 0, err
		}
		if firstT.IsEffect() || firstT.IsPtr || firstT.IsSlice {
			return Type{}, false, 0, fmt.Errorf("%s: cannot create slice of type %s", e.Pos, firstT)
		}
		elemTarget := firstT
		if elemExpected != nil && firstT.Compatible(*elemExpected) {
			elemTarget = *elemExpected
		}
		for _, el := range e.Elems[1:] {
			et, _, _, err := c.checkExprExpected(el, &elemTarget)
			if err != nil {
				return Type{}, false, 0, err
			}
			if !et.Compatible(elemTarget) {
				return Type{}, false, 0, fmt.Errorf("%s: slice element type mismatch: got %s, want %s", el.Span(), et, elemTarget)
			}
		}
		isMut := expected != nil && expected.IsSlice && expected.IsMut
		res := Type{IsSlice: true, IsMut: isMut, Named: elemTarget.Named}
		c.prog.ExprTypes[e] = res
		return res, false, c.arenaDepth, nil

	case *ast.IndexExpr:
		xt, _, xd, err := c.checkExpr(e.X)
		if err != nil {
			return Type{}, false, 0, err
		}
		if !xt.IsSlice {
			return Type{}, false, 0, fmt.Errorf("%s: cannot index non-slice type %s", e.Pos, xt)
		}
		i64T := Type{Named: c.i64Type}
		idxT, _, _, err := c.checkExprExpected(e.Index, &i64T)
		if err != nil {
			return Type{}, false, 0, err
		}
		if !idxT.Underlying().Equal(i64T) {
			return Type{}, false, 0, fmt.Errorf("%s: slice index must be i64, got %s", e.Index.Span(), idxT)
		}
		elemType := Type{Named: xt.Named}
		d := 0
		if elemType.ContainsArenaRef() {
			d = xd
		}
		c.prog.ExprTypes[e] = elemType
		return elemType, false, d, nil

	case *ast.SliceExpr:
		xt, _, xd, err := c.checkExpr(e.X)
		if err != nil {
			return Type{}, false, 0, err
		}
		isText := !xt.IsPtr && !xt.IsSlice && xt.Named != nil && xt.Named.Underlying().Kind == KindText
		if !xt.IsSlice && !isText {
			return Type{}, false, 0, fmt.Errorf("%s: cannot slice type %s", e.Pos, xt)
		}
		i64T := Type{Named: c.i64Type}
		if e.Low != nil {
			lt, _, _, err := c.checkExprExpected(e.Low, &i64T)
			if err != nil {
				return Type{}, false, 0, err
			}
			if !lt.Underlying().Equal(i64T) {
				return Type{}, false, 0, fmt.Errorf("%s: slice low bound must be i64, got %s", e.Low.Span(), lt)
			}
		}
		if e.High != nil {
			ht, _, _, err := c.checkExprExpected(e.High, &i64T)
			if err != nil {
				return Type{}, false, 0, err
			}
			if !ht.Underlying().Equal(i64T) {
				return Type{}, false, 0, fmt.Errorf("%s: slice high bound must be i64, got %s", e.High.Span(), ht)
			}
		}
		c.prog.ExprTypes[e] = xt
		return xt, false, xd, nil

	case *ast.KeepExpr:
		if c.inContract {
			return Type{}, false, 0, fmt.Errorf("%s: 'keep' cannot be used inside a contract", e.Pos)
		}
		if c.arenaDepth == 0 {
			return Type{}, false, 0, fmt.Errorf("%s: 'keep' can only be used inside an 'arena' block", e.Pos)
		}
		vt, _, valDepth, err := c.checkExprExpected(e.Expr, expected)
		if err != nil {
			return Type{}, false, 0, err
		}
		if vt.IsEffect() {
			return Type{}, false, 0, fmt.Errorf("%s: cannot use 'keep' on effect type %s", e.Pos, vt)
		}
		outDepth := valDepth
		if outDepth >= c.arenaDepth {
			outDepth = c.arenaDepth - 1
		}
		if !vt.ContainsArenaRef() {
			outDepth = 0
		}
		c.prog.ExprTypes[e] = vt
		return vt, false, outDepth, nil

	case *ast.DerefExpr:
		t, _, d, err := c.checkExpr(e.Expr)
		if err != nil {
			return Type{}, false, 0, err
		}
		if !t.IsPtr {
			return Type{}, false, 0, fmt.Errorf("%s: cannot dereference non-pointer type %s", e.Pos, t)
		}
		deref := Type{IsPtr: false, IsMut: false, Named: t.Named}
		if !deref.ContainsArenaRef() {
			d = 0
		}
		c.prog.ExprTypes[e] = deref
		return deref, t.IsMut, d, nil

	case *ast.UnaryExpr:
		switch e.Op {
		case token.MINUS:
			i64T := Type{Named: c.i64Type}
			t, _, _, err := c.checkExprExpected(e.Expr, &i64T)
			if err != nil {
				return Type{}, false, 0, err
			}
			if !t.Underlying().Equal(i64T) {
				return Type{}, false, 0, fmt.Errorf("%s: unary '-' requires i64, got %s", e.Pos, t)
			}
			c.prog.ExprTypes[e] = i64T
			return i64T, false, 0, nil
		case token.BANG:
			boolT := Type{Named: c.boolType}
			t, _, _, err := c.checkExprExpected(e.Expr, &boolT)
			if err != nil {
				return Type{}, false, 0, err
			}
			if !t.Underlying().Equal(boolT) {
				return Type{}, false, 0, fmt.Errorf("%s: unary '!' requires bool, got %s", e.Pos, t)
			}
			c.prog.ExprTypes[e] = boolT
			return boolT, false, 0, nil
		default:
			return Type{}, false, 0, fmt.Errorf("%s: unsupported unary operator %s", e.Pos, e.Op)
		}

	case *ast.BinaryExpr:
		return c.checkBinaryExpr(e, expected)

	case *ast.SelectorExpr:
		if !e.Mutate {
			if !e.Arrow {
				// Enum value / unit variant: T.m or mod.T.m
				var enumNT *NamedType
				if id, ok := e.X.(*ast.IdentExpr); ok {
					if _, isVar := c.lookupVar(id.Name); !isVar {
						if nt, err := c.lookupType(id.Pos, "", id.Name); err == nil {
							enumNT = nt
						}
					}
				} else if subSel, ok := e.X.(*ast.SelectorExpr); ok && !subSel.Arrow && !subSel.Mutate {
					if modID, ok := subSel.X.(*ast.IdentExpr); ok {
						if _, isVar := c.lookupVar(modID.Name); !isVar {
							if _, isMod := c.curUses[modID.Name]; isMod {
								nt, err := c.lookupType(subSel.Pos, modID.Name, subSel.Name)
								if err != nil {
									return Type{}, false, 0, err
								}
								enumNT = nt
							}
						}
					}
				}
				if enumNT != nil {
					if enumNT.Kind == KindEnum {
						if _, ok := enumNT.EnumValues[e.Name]; !ok {
							return Type{}, false, 0, fmt.Errorf("%s: enum %q has no enumerator %q", e.Pos, enumNT.Name, e.Name)
						}
						c.prog.Selectors[e] = &SelectorResolution{
							IsEnumValue: true,
							EnumType:    enumNT,
							EnumName:    e.Name,
						}
						t := Type{Named: enumNT}
						c.prog.ExprTypes[e] = t
						return t, false, 0, nil
					}
					if enumNT.Kind == KindTaggedEnum {
						vi, ok := enumNT.Variants[e.Name]
						if !ok {
							return Type{}, false, 0, fmt.Errorf("%s: enum %q has no variant %q", e.Pos, enumNT.Name, e.Name)
						}
						if vi.Payload != nil {
							return Type{}, false, 0, fmt.Errorf("%s: variant %s.%s requires a payload argument", e.Pos, enumNT.Name, e.Name)
						}
						c.prog.Selectors[e] = &SelectorResolution{
							IsTaggedValue: true,
							EnumType:      enumNT,
							EnumName:      e.Name,
						}
						t := Type{Named: enumNT}
						c.prog.ExprTypes[e] = t
						return t, false, 0, nil
					}
				}
			}
			// Struct field access: x.field or p->field
			xt, _, xd, err := c.checkExpr(e.X)
			if err != nil {
				return Type{}, false, 0, err
			}
			u := xt.Named.Underlying()
			if e.Arrow && xt.IsPtr && u.Kind == KindStruct {
				fi, ok := u.Fields[e.Name]
				if !ok {
					return Type{}, false, 0, fmt.Errorf("%s: struct %q has no field %q", e.Pos, u.Name, e.Name)
				}
				c.prog.Selectors[e] = &SelectorResolution{
					IsField: true,
					Arrow:   true,
					Field:   fi,
				}
				fd := 0
				if fi.Type.ContainsArenaRef() {
					fd = xd
				}
				c.prog.ExprTypes[e] = fi.Type
				return fi.Type, false, fd, nil
			}
			if !e.Arrow && !xt.IsPtr && u.Kind == KindStruct {
				fi, ok := u.Fields[e.Name]
				if !ok {
					return Type{}, false, 0, fmt.Errorf("%s: struct %q has no field %q", e.Pos, u.Name, e.Name)
				}
				c.prog.Selectors[e] = &SelectorResolution{
					IsField: true,
					Arrow:   false,
					Field:   fi,
				}
				fd := 0
				if fi.Type.ContainsArenaRef() {
					fd = xd
				}
				c.prog.ExprTypes[e] = fi.Type
				return fi.Type, false, fd, nil
			}
		}
		return Type{}, false, 0, fmt.Errorf("%s: operation selector can only be used as a call target", e.Pos)

	case *ast.CallExpr:
		rt, hasRet, d, err := c.checkCall(e)
		if err != nil {
			return Type{}, false, 0, err
		}
		if !hasRet {
			return Type{}, false, 0, fmt.Errorf("%s: void call cannot be used as a value", e.Pos)
		}
		c.prog.ExprTypes[e] = rt
		return rt, false, d, nil

	default:
		return Type{}, false, 0, fmt.Errorf("%s: unsupported expression", expr.Span())
	}
}

func (c *checker) checkBinaryExpr(e *ast.BinaryExpr, expected *Type) (Type, bool, int, error) {
	boolT := Type{Named: c.boolType}
	switch e.Op {
	case token.AND, token.OR:
		lt, _, _, err := c.checkExprExpected(e.Left, &boolT)
		if err != nil {
			return Type{}, false, 0, err
		}
		rt, _, _, err := c.checkExprExpected(e.Right, &boolT)
		if err != nil {
			return Type{}, false, 0, err
		}
		if !lt.Underlying().Equal(boolT) || !rt.Underlying().Equal(boolT) {
			return Type{}, false, 0, fmt.Errorf("%s: operator %s requires bool operands, got %s and %s", e.Pos, e.Op, lt, rt)
		}
		c.prog.ExprTypes[e] = boolT
		return boolT, false, 0, nil

	case token.PLUS, token.MINUS, token.STAR, token.SLASH, token.PERCENT:
		lt, rt, err := c.checkBinaryOperands(e.Left, e.Right, expected)
		if err != nil {
			return Type{}, false, 0, err
		}
		if !lt.IsInt() || !lt.Compatible(rt) {
			return Type{}, false, 0, fmt.Errorf("%s: operator %s requires matching integer operands, got %s and %s", e.Pos, e.Op, lt, rt)
		}
		res := lt.Underlying()
		c.prog.ExprTypes[e] = res
		return res, false, 0, nil

	case token.LT, token.LE, token.GT, token.GE:
		lt, rt, err := c.checkBinaryOperands(e.Left, e.Right, nil)
		if err != nil {
			return Type{}, false, 0, err
		}
		if !lt.IsInt() || !lt.Compatible(rt) {
			return Type{}, false, 0, fmt.Errorf("%s: operator %s requires matching integer operands, got %s and %s", e.Pos, e.Op, lt, rt)
		}
		c.prog.ExprTypes[e] = boolT
		return boolT, false, 0, nil

	case token.EQ, token.NEQ:
		lt, rt, err := c.checkBinaryOperands(e.Left, e.Right, nil)
		if err != nil {
			return Type{}, false, 0, err
		}
		if !lt.Compatible(rt) {
			return Type{}, false, 0, fmt.Errorf("%s: operator %s requires matching operand types, got %s and %s", e.Pos, e.Op, lt, rt)
		}
		u := lt.Named.Underlying()
		okEq := !lt.IsPtr && !lt.IsSlice && (u.Kind == KindBool || u.Kind == KindU8 || u.Kind == KindI64 || u.Kind == KindEnum || (u.Kind == KindTaggedEnum && !u.HasAnyPayload()))
		if !okEq {
			return Type{}, false, 0, fmt.Errorf("%s: operator %s is not supported for type %s", e.Pos, e.Op, lt)
		}
		c.prog.ExprTypes[e] = boolT
		return boolT, false, 0, nil

	default:
		return Type{}, false, 0, fmt.Errorf("%s: unsupported binary operator %s", e.Pos, e.Op)
	}
}

func (c *checker) checkBinaryOperands(left, right ast.Expr, expected *Type) (Type, Type, error) {
	_, leftIsIntLit := left.(*ast.IntLit)
	_, rightIsIntLit := right.(*ast.IntLit)
	if leftIsIntLit && !rightIsIntLit {
		rt, _, _, err := c.checkExprExpected(right, expected)
		if err != nil {
			return Type{}, Type{}, err
		}
		lt, _, _, err := c.checkExprExpected(left, &rt)
		if err != nil {
			return Type{}, Type{}, err
		}
		return lt, rt, nil
	}
	lt, _, _, err := c.checkExprExpected(left, expected)
	if err != nil {
		return Type{}, Type{}, err
	}
	rt, _, _, err := c.checkExprExpected(right, &lt)
	if err != nil {
		return Type{}, Type{}, err
	}
	return lt, rt, nil
}

func (c *checker) checkCall(call *ast.CallExpr) (Type, bool, int, error) {
	switch callee := call.Callee.(type) {
	case *ast.IdentExpr:
		if callee.Name == "_" {
			return Type{}, false, 0, fmt.Errorf("%s: cannot call '_'", callee.Pos)
		}
		var fi *FuncInfo
		var ok bool
		if c.curMod != nil {
			fi, ok = c.curMod.AllFuncs[callee.Name]
		} else {
			fi, ok = c.prog.Funcs[callee.Name]
		}
		if !ok {
			return Type{}, false, 0, fmt.Errorf("%s: undefined function %q", callee.Pos, callee.Name)
		}
		if c.inContract && fi.Sig.HasSemi {
			return Type{}, false, 0, fmt.Errorf("%s: effectful function %q cannot be called inside a contract", callee.Pos, callee.Name)
		}
		if err := c.checkCallArgs(call, fi.Sig); err != nil {
			return Type{}, false, 0, err
		}
		c.prog.Calls[call] = &CallResolution{
			Kind: CallFunc,
			Func: fi,
		}
		if fi.Sig.ReturnType == nil {
			return Type{}, false, 0, nil
		}
		d := 0
		if fi.Sig.ReturnType.ContainsArenaRef() {
			d = c.arenaDepth
		}
		return *fi.Sig.ReturnType, true, d, nil

	case *ast.SelectorExpr:
		// Check module function call: mod.func(...)
		if !callee.Arrow && !callee.Mutate {
			if modID, ok := callee.X.(*ast.IdentExpr); ok {
				if _, isVar := c.lookupVar(modID.Name); !isVar {
					if mi, isMod := c.curUses[modID.Name]; isMod {
						fi, ok := mi.PubFuncs[callee.Name]
						if !ok {
							return Type{}, false, 0, fmt.Errorf("%s: module %q has no public function %q", callee.Pos, mi.Name, callee.Name)
						}
						if c.inContract && fi.Sig.HasSemi {
							return Type{}, false, 0, fmt.Errorf("%s: effectful function %s.%s cannot be called inside a contract", callee.Pos, mi.Name, callee.Name)
						}
						if err := c.checkCallArgs(call, fi.Sig); err != nil {
							return Type{}, false, 0, err
						}
						c.prog.Calls[call] = &CallResolution{
							Kind: CallFunc,
							Func: fi,
						}
						if fi.Sig.ReturnType == nil {
							return Type{}, false, 0, nil
						}
						d := 0
						if fi.Sig.ReturnType.ContainsArenaRef() {
							d = c.arenaDepth
						}
						return *fi.Sig.ReturnType, true, d, nil
					}
				}
			}
		}

		// Check tagged enum payload constructor: EnumType.Variant(arg) or mod.EnumType.Variant(arg)
		if !callee.Arrow && !callee.Mutate {
			var nt *NamedType
			if id, ok := callee.X.(*ast.IdentExpr); ok {
				if _, isVar := c.lookupVar(id.Name); !isVar {
					if found, err := c.lookupType(id.Pos, "", id.Name); err == nil && found.Kind == KindTaggedEnum {
						nt = found
					}
				}
			} else if subSel, ok := callee.X.(*ast.SelectorExpr); ok && !subSel.Arrow && !subSel.Mutate {
				if modID, ok := subSel.X.(*ast.IdentExpr); ok {
					if _, isVar := c.lookupVar(modID.Name); !isVar {
						if _, isMod := c.curUses[modID.Name]; isMod {
							found, err := c.lookupType(subSel.Pos, modID.Name, subSel.Name)
							if err != nil {
								return Type{}, false, 0, err
							}
							if found.Kind == KindTaggedEnum {
								nt = found
							}
						}
					}
				}
			}
			if nt != nil {
				vi, exists := nt.Variants[callee.Name]
				if !exists {
					return Type{}, false, 0, fmt.Errorf("%s: enum %q has no variant %q", callee.Pos, nt.Name, callee.Name)
				}
				if vi.Payload == nil {
					return Type{}, false, 0, fmt.Errorf("%s: variant %s.%s takes no payload", callee.Pos, nt.Name, callee.Name)
				}
				if call.HasSemi || len(call.EffectArgs) != 0 || len(call.PureArgs) != 1 {
					return Type{}, false, 0, fmt.Errorf("%s: variant %s.%s expects exactly 1 payload argument", call.Pos, nt.Name, callee.Name)
				}
				parg := call.PureArgs[0]
				if parg.Mutate && !vi.Payload.NeedsHashArg() {
					return Type{}, false, 0, fmt.Errorf("%s: payload argument cannot use '#' for non-mutable type %s", parg.Pos, *vi.Payload)
				}
				if !parg.Mutate && vi.Payload.NeedsHashArg() {
					return Type{}, false, 0, fmt.Errorf("%s: mutable argument payload requires '#' at call site", parg.Pos)
				}
				argT, _, argD, err := c.checkExprExpected(parg.Expr, vi.Payload)
				if err != nil {
					return Type{}, false, 0, err
				}
				if !argT.Compatible(*vi.Payload) {
					return Type{}, false, 0, fmt.Errorf("%s: payload type mismatch for %s.%s: got %s, want %s", parg.Pos, nt.Name, callee.Name, argT, *vi.Payload)
				}
				c.prog.Calls[call] = &CallResolution{
					Kind:     CallVariant,
					EnumType: nt,
					Variant:  vi,
				}
				resT := Type{Named: nt}
				if !resT.ContainsArenaRef() {
					argD = 0
				}
				return resT, true, argD, nil
			}
		}

		recvType, recvMutable, recvDepth, err := c.checkExpr(callee.X)
		if err != nil {
			return Type{}, false, 0, err
		}
		if recvType.IsSlice {
			if callee.Arrow {
				return Type{}, false, 0, fmt.Errorf("%s: cannot use '->' on slice type %s", callee.Pos, recvType)
			}
			if callee.Name == "len" && !callee.Mutate {
				if call.HasSemi || len(call.EffectArgs) != 0 || len(call.PureArgs) != 0 {
					return Type{}, false, 0, fmt.Errorf("%s: slice .len() takes no arguments", call.Pos)
				}
				c.prog.Calls[call] = &CallResolution{
					Kind:     CallSliceLen,
					Receiver: callee.X,
				}
				return Type{Named: c.i64Type}, true, 0, nil
			}
			if callee.Name == "to_text" && !callee.Mutate && recvType.Named.Underlying().Kind == KindU8 {
				if call.HasSemi || len(call.EffectArgs) != 0 || len(call.PureArgs) != 0 {
					return Type{}, false, 0, fmt.Errorf("%s: u8[].to_text() takes no arguments", call.Pos)
				}
				c.prog.Calls[call] = &CallResolution{
					Kind:     CallSliceToText,
					Receiver: callee.X,
				}
				return Type{Named: c.textType}, true, c.arenaDepth, nil
			}
			return Type{}, false, 0, fmt.Errorf("%s: slice type %s has no operation %q", callee.Pos, recvType, callee.Name)
		}
		var targetType *NamedType
		var canMutate bool
		if callee.Arrow {
			if !recvType.IsPtr {
				return Type{}, false, 0, fmt.Errorf("%s: cannot use '->' on non-pointer type %s", callee.Pos, recvType)
			}
			targetType = recvType.Named
			canMutate = recvType.IsMut
		} else {
			if recvType.IsPtr {
				return Type{}, false, 0, fmt.Errorf("%s: direct selection on pointer type %s requires '->'", callee.Pos, recvType)
			}
			targetType = recvType.Named.Underlying()
			canMutate = recvMutable
		}

		if c.inContract && targetType.Kind == KindEffect {
			return Type{}, false, 0, fmt.Errorf("%s: effect operation %s.%s cannot be called inside a contract", callee.Pos, targetType.Name, callee.Name)
		}

		op, ok := targetType.Ops[callee.Name]
		if !ok {
			return Type{}, false, 0, fmt.Errorf("%s: type %q has no operation %q", callee.Pos, targetType.Name, callee.Name)
		}
		if op.Func != nil && op.Func.Module != "" && (c.curMod == nil || c.curMod.Name != op.Func.Module) && !op.Func.IsPublic {
			return Type{}, false, 0, fmt.Errorf("%s: method %s.%s is not public", callee.Pos, targetType.Name, callee.Name)
		}
		if op.Func != nil && c.inContract && op.Sig.HasSemi {
			return Type{}, false, 0, fmt.Errorf("%s: effectful method %s.%s cannot be called inside a contract", callee.Pos, targetType.Name, callee.Name)
		}
		if op.Mutate && !callee.Mutate {
			return Type{}, false, 0, fmt.Errorf("%s: operation %s.#%s requires '#' at call site", callee.Pos, targetType.Name, callee.Name)
		}
		if !op.Mutate && callee.Mutate {
			return Type{}, false, 0, fmt.Errorf("%s: non-mutating operation %s.%s cannot be called with '#'", callee.Pos, targetType.Name, callee.Name)
		}
		if op.Mutate && !canMutate {
			return Type{}, false, 0, fmt.Errorf("%s: target of type %s is not mutable", callee.Pos, targetType.Name)
		}
		if c.arenaDepth > 0 && op.Mutate && targetType.Kind != KindEffect && recvDepth < c.arenaDepth && (Type{Named: targetType}).ContainsArenaRef() {
			return Type{}, false, 0, fmt.Errorf("%s: cannot call mutating method %s.#%s on outer receiver containing references inside an 'arena' block", callee.Pos, targetType.Name, callee.Name)
		}
		if err := c.checkCallArgs(call, op.Sig); err != nil {
			return Type{}, false, 0, err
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
			return Type{}, false, 0, nil
		}
		d := 0
		if op.Sig.ReturnType.ContainsArenaRef() {
			d = c.arenaDepth
		}
		return *op.Sig.ReturnType, true, d, nil

	default:
		return Type{}, false, 0, fmt.Errorf("%s: expression is not callable", call.Pos)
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
		pt := sig.EffectParams[i]
		needsHash := pt.NeedsHashArg()
		if needsHash && !arg.Mutate {
			return fmt.Errorf("%s: mutable effect argument %d requires '#' at call site", arg.Pos, i+1)
		}
		if !needsHash && arg.Mutate {
			return fmt.Errorf("%s: effect argument %d cannot use '#' for non-mutable parameter type %s", arg.Pos, i+1, pt)
		}
		t, _, _, err := c.checkExprExpected(arg.Expr, &pt)
		if err != nil {
			return err
		}
		if !t.Compatible(pt) {
			return fmt.Errorf("%s: effect argument %d type mismatch: got %s, want %s", arg.Pos, i+1, t, pt)
		}
		c.markEffectUsed(arg.Expr)
	}
	for i, arg := range call.PureArgs {
		pt := sig.PureParams[i]
		needsHash := pt.NeedsHashArg()
		if needsHash && !arg.Mutate {
			return fmt.Errorf("%s: mutable argument %d requires '#' at call site", arg.Pos, i+1)
		}
		if !needsHash && arg.Mutate {
			return fmt.Errorf("%s: argument %d cannot use '#' for non-mutable parameter type %s", arg.Pos, i+1, pt)
		}
		t, _, argDepth, err := c.checkExprExpected(arg.Expr, &pt)
		if err != nil {
			return err
		}
		if !t.Compatible(pt) {
			return fmt.Errorf("%s: argument %d type mismatch: got %s, want %s", arg.Pos, i+1, t, pt)
		}
		if c.arenaDepth > 0 && needsHash && argDepth < c.arenaDepth && (Type{Named: pt.Named}).ContainsArenaRef() {
			return fmt.Errorf("%s: cannot pass outer mutable argument %d (type %s) containing references into a call inside an 'arena' block", arg.Pos, i+1, pt)
		}
	}
	return nil
}
