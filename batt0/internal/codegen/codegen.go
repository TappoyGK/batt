package codegen

import (
	_ "embed"
	"fmt"
	"strings"

	"batt0/internal/ast"
	"batt0/internal/checker"
	"batt0/internal/token"
)

//go:embed batt_runtime.h
var runtimeHeader string

func cTypeName(name string) string {
	switch name {
	case "bool":
		return "bool"
	case "u8":
		return "uint8_t"
	case "i64":
		return "int64_t"
	case "text":
		return "batt_text"
	default:
		return "batt_" + name
	}
}

func cType(te ast.TypeExpr) string {
	if te.IsSlice {
		if te.IsMut {
			return "batt_mut_slice_" + te.Name
		}
		return "batt_slice_" + te.Name
	}
	base := cTypeName(te.Name)
	if te.IsPtr {
		if te.IsMut {
			return base + " *"
		}
		return "const " + base + " *"
	}
	return base
}

func cResolvedType(t checker.Type) string {
	if t.Named == nil {
		return "void"
	}
	if t.IsSlice {
		if t.IsMut {
			return "batt_mut_slice_" + t.Named.SliceKey
		}
		return "batt_slice_" + t.Named.SliceKey
	}
	base := t.Named.CName
	if t.IsPtr {
		if t.IsMut {
			return base + " *"
		}
		return "const " + base + " *"
	}
	return base
}

func cResolvedReturnType(rt *checker.Type) string {
	if rt == nil {
		return "void"
	}
	return cResolvedType(*rt)
}

func formatResolvedParams(astSig ast.Signature, sig checker.ResolvedSig, leading string) (string, []string) {
	var parts []string
	var unusedNames []string
	if leading != "" {
		parts = append(parts, leading)
	}
	idx := 0
	appendParam := func(p ast.Param, rt checker.Type) {
		name := p.Name
		if name == "_" {
			name = fmt.Sprintf("_batt_unused_%d", idx)
			idx++
			unusedNames = append(unusedNames, name)
		}
		parts = append(parts, fmt.Sprintf("%s %s", cResolvedType(rt), name))
	}
	for i, p := range astSig.EffectParams {
		appendParam(p, sig.EffectParams[i])
	}
	for i, p := range astSig.PureParams {
		appendParam(p, sig.PureParams[i])
	}
	if len(parts) == 0 {
		return "void", unusedNames
	}
	return strings.Join(parts, ", "), unusedNames
}

func emitNamedStructBody(b *strings.Builder, nt *checker.NamedType) {
	fmt.Fprintf(b, "\nstruct %s {\n", nt.CName)
	for _, f := range nt.FieldList {
		fmt.Fprintf(b, "    %s %s;\n", cResolvedType(f.Type), f.Name)
	}
	b.WriteString("};\n")
}

func emitNamedTaggedEnumBody(b *strings.Builder, nt *checker.NamedType) {
	d := nt.EnumDecl
	fmt.Fprintf(b, "\ntypedef enum %s_tag : int32_t {\n", nt.CName)
	for i, item := range d.Items {
		fmt.Fprintf(b, "    %s_tag_%s = %d,\n", nt.CName, item.Name, i)
	}
	fmt.Fprintf(b, "} %s_tag;\n", nt.CName)

	fmt.Fprintf(b, "struct %s {\n", nt.CName)
	fmt.Fprintf(b, "    %s_tag tag;\n", nt.CName)
	if nt.HasAnyPayload() {
		b.WriteString("    union {\n")
		for _, vi := range nt.VariantList {
			if vi.Payload != nil {
				fmt.Fprintf(b, "        %s %s;\n", cResolvedType(*vi.Payload), vi.Name)
			}
		}
		b.WriteString("    } data;\n")
	}
	b.WriteString("};\n")
}

func emitNamedIntEnumDef(b *strings.Builder, nt *checker.NamedType) {
	d := nt.EnumDecl
	fmt.Fprintf(b, "\ntypedef enum %s : int32_t {\n", nt.CName)
	for _, item := range d.Items {
		fmt.Fprintf(b, "    %s_%s = %s,\n", nt.CName, item.Name, item.Value)
	}
	fmt.Fprintf(b, "} %s;\n", nt.CName)
	fmt.Fprintf(b, "BATT_DEFINE_SLICE(%s, %s)\n", nt.SliceKey, nt.CName)
}

func emitNamedTypeGroup(b *strings.Builder, types []*checker.NamedType) {
	if len(types) == 0 {
		return
	}
	inGroup := map[*checker.NamedType]bool{}
	for _, nt := range types {
		inGroup[nt] = true
	}

	// Pass 1: forward declare structs/tagged-enums & their slice structs; emit int enums & primitive refined types
	for _, nt := range types {
		switch nt.Kind {
		case checker.KindStruct, checker.KindTaggedEnum:
			fmt.Fprintf(b, "typedef struct %s %s;\n", nt.CName, nt.CName)
			fmt.Fprintf(b, "BATT_DECLARE_SLICE(%s, %s)\n", nt.SliceKey, nt.CName)
		case checker.KindEnum:
			emitNamedIntEnumDef(b, nt)
		case checker.KindRefined:
			u := nt.Underlying().Kind
			if u != checker.KindStruct && u != checker.KindTaggedEnum {
				fmt.Fprintf(b, "typedef %s %s;\n", nt.Base.CName, nt.CName)
				fmt.Fprintf(b, "BATT_DEFINE_SLICE(%s, %s)\n", nt.SliceKey, nt.CName)
			}
		}
	}

	// Pass 2: emit struct & tagged-enum bodies in topological order of direct value dependencies
	emitted := map[*checker.NamedType]bool{}
	var emitBody func(nt *checker.NamedType)
	emitBody = func(nt *checker.NamedType) {
		if emitted[nt] || !inGroup[nt] {
			return
		}
		emitted[nt] = true
		switch nt.Kind {
		case checker.KindStruct:
			for _, f := range nt.FieldList {
				if !f.Type.IsPtr && !f.Type.IsSlice && f.Type.Named != nil {
					emitBody(f.Type.Named.Underlying())
				}
			}
			emitNamedStructBody(b, nt)
		case checker.KindTaggedEnum:
			for _, v := range nt.VariantList {
				if v.Payload != nil && !v.Payload.IsPtr && !v.Payload.IsSlice && v.Payload.Named != nil {
					emitBody(v.Payload.Named.Underlying())
				}
			}
			emitNamedTaggedEnumBody(b, nt)
		}
	}
	for _, nt := range types {
		if nt.Kind == checker.KindStruct || nt.Kind == checker.KindTaggedEnum {
			emitBody(nt)
		}
	}

	// Pass 3: emit slice ops for structs/tagged-enums & struct/tagged-enum refined types
	for _, nt := range types {
		switch nt.Kind {
		case checker.KindStruct, checker.KindTaggedEnum:
			fmt.Fprintf(b, "BATT_DEFINE_SLICE_OPS(%s, %s)\n", nt.SliceKey, nt.CName)
		case checker.KindRefined:
			u := nt.Underlying().Kind
			if u == checker.KindStruct || u == checker.KindTaggedEnum {
				fmt.Fprintf(b, "typedef %s %s;\n", nt.Base.CName, nt.CName)
				fmt.Fprintf(b, "BATT_DEFINE_SLICE(%s, %s)\n", nt.SliceKey, nt.CName)
			}
		}
	}
	b.WriteString("\n")
}

func cReturnType(te *ast.TypeExpr) string {
	if te == nil {
		return "void"
	}
	return cType(*te)
}

func formatParams(sig ast.Signature, leading string) (string, []string) {
	var parts []string
	var unusedNames []string
	if leading != "" {
		parts = append(parts, leading)
	}
	idx := 0
	appendParam := func(p ast.Param) {
		name := p.Name
		if name == "_" {
			name = fmt.Sprintf("_batt_unused_%d", idx)
			idx++
			unusedNames = append(unusedNames, name)
		}
		parts = append(parts, fmt.Sprintf("%s %s", cType(p.Type), name))
	}
	for _, p := range sig.EffectParams {
		appendParam(p)
	}
	for _, p := range sig.PureParams {
		appendParam(p)
	}
	if len(parts) == 0 {
		return "void", unusedNames
	}
	return strings.Join(parts, ", "), unusedNames
}

func formatArgNames(sig ast.Signature, leading string) string {
	var parts []string
	if leading != "" {
		parts = append(parts, leading)
	}
	idx := 0
	appendArg := func(p ast.Param) {
		name := p.Name
		if name == "_" {
			name = fmt.Sprintf("_batt_unused_%d", idx)
			idx++
		}
		parts = append(parts, name)
	}
	for _, p := range sig.EffectParams {
		appendArg(p)
	}
	for _, p := range sig.PureParams {
		appendArg(p)
	}
	return strings.Join(parts, ", ")
}

func emitStructDef(b *strings.Builder, d *ast.StructDecl) {
	fmt.Fprintf(b, "\ntypedef struct batt_%s {\n", d.Name)
	for _, f := range d.Fields {
		fmt.Fprintf(b, "    %s %s;\n", cType(f.Type), f.Name)
	}
	fmt.Fprintf(b, "} batt_%s;\n", d.Name)
}

func emitEnumDef(b *strings.Builder, d *ast.EnumDecl) {
	if len(d.Items) > 0 && d.Items[0].Value != "" {
		fmt.Fprintf(b, "\ntypedef enum batt_%s : int32_t {\n", d.Name)
		for _, item := range d.Items {
			fmt.Fprintf(b, "    batt_%s_%s = %s,\n", d.Name, item.Name, item.Value)
		}
		fmt.Fprintf(b, "} batt_%s;\n", d.Name)
		return
	}
	fmt.Fprintf(b, "\ntypedef enum batt_%s_tag : int32_t {\n", d.Name)
	for i, item := range d.Items {
		fmt.Fprintf(b, "    batt_%s_tag_%s = %d,\n", d.Name, item.Name, i)
	}
	fmt.Fprintf(b, "} batt_%s_tag;\n", d.Name)

	hasPayload := false
	for _, item := range d.Items {
		if item.Payload != nil {
			hasPayload = true
			break
		}
	}
	fmt.Fprintf(b, "typedef struct batt_%s {\n", d.Name)
	fmt.Fprintf(b, "    batt_%s_tag tag;\n", d.Name)
	if hasPayload {
		b.WriteString("    union {\n")
		for _, item := range d.Items {
			if item.Payload != nil {
				fmt.Fprintf(b, "        %s %s;\n", cType(*item.Payload), item.Name)
			}
		}
		b.WriteString("    } data;\n")
	}
	fmt.Fprintf(b, "} batt_%s;\n", d.Name)
}

func EmitHeader(pf *ast.PlatformFile) string {
	return emitHeaderWithOptions(pf, false)
}

func EmitHeaderWithLines(pf *ast.PlatformFile) string {
	return emitHeaderWithOptions(pf, true)
}

func emitHeaderWithOptions(pf *ast.PlatformFile, emitLines bool) string {
	var b strings.Builder
	if emitLines {
		b.WriteString("#line 1 \"<batt runtime>\"\n")
	}
	b.WriteString(runtimeHeader)
	b.WriteString("\n")
	if emitLines {
		b.WriteString("#line 1 \"<batt generated>\"\n")
	}

	for _, decl := range pf.Decls {
		switch d := decl.(type) {
		case *ast.OpaqueTypeDecl:
			fmt.Fprintf(&b, "typedef struct batt_%s batt_%s;\n", d.Name, d.Name)
		case *ast.EffectDecl:
			fmt.Fprintf(&b, "typedef struct batt_%s batt_%s;\n", d.Name, d.Name)
		case *ast.RefinedTypeDecl:
			fmt.Fprintf(&b, "typedef %s batt_%s;\n", cTypeName(d.BaseName), d.Name)
			fmt.Fprintf(&b, "BATT_DEFINE_SLICE(%s, batt_%s)\n", d.Name, d.Name)
		case *ast.StructDecl:
			emitStructDef(&b, d)
			fmt.Fprintf(&b, "BATT_DEFINE_SLICE(%s, batt_%s)\n", d.Name, d.Name)
		case *ast.EnumDecl:
			emitEnumDef(&b, d)
			fmt.Fprintf(&b, "BATT_DEFINE_SLICE(%s, batt_%s)\n", d.Name, d.Name)
		case *ast.EntryDecl:
			params, _ := formatParams(d.Sig, "batt_arena *arena")
			fmt.Fprintf(&b, "\n%s batt_%s(%s);\n", cReturnType(d.Sig.ReturnType), d.Name, params)
		case *ast.OperationDecl:
			recv := fmt.Sprintf("batt_arena *arena, const batt_%s *self", d.TypeName)
			if d.Mutate {
				recv = fmt.Sprintf("batt_arena *arena, batt_%s *self", d.TypeName)
			}
			params, _ := formatParams(d.Sig, recv)
			fmt.Fprintf(&b, "%s batt_%s_%s(%s);\n", cReturnType(d.Sig.ReturnType), d.TypeName, d.Name, params)
		}
	}
	return b.String()
}

type emitter struct {
	prog           *checker.CheckedProgram
	emitLines      bool
	curFunc        *checker.FuncInfo
	paramRename    map[string]string
	matchSeq       int
	arenaSeq       int
	arenaMarks     []string
	loopArenaDepth []int
	newHelpers     map[string]checker.Type
	keepHelpers    map[string]checker.Type
	helperOrder    []string
	keepOrder      []string
}

func (em *emitter) emitLine(b *strings.Builder, pos token.Pos) {
	if !em.emitLines || pos.File == "" || pos.Line <= 0 {
		return
	}
	fmt.Fprintf(b, "#line %d %s\n", pos.Line, cStringLit(pos.File))
}

func (em *emitter) emitSyntheticLine(b *strings.Builder, tag string) {
	if !em.emitLines {
		return
	}
	fmt.Fprintf(b, "#line 1 %s\n", cStringLit(tag))
}

func typeHelperKey(t checker.Type) string {
	prefix := "val_"
	if t.IsSlice {
		if t.IsMut {
			prefix = "mutslice_"
		} else {
			prefix = "slice_"
		}
	} else if t.IsPtr {
		if t.IsMut {
			prefix = "mutptr_"
		} else {
			prefix = "ptr_"
		}
	}
	return prefix + t.Named.SliceKey
}

func (em *emitter) registerNewHelper(t checker.Type) string {
	// t is T* or mut T*; helper allocates T and returns T*
	key := t.Named.SliceKey
	if _, exists := em.newHelpers[key]; !exists {
		em.newHelpers[key] = t
		em.helperOrder = append(em.helperOrder, key)
	}
	return "_batt_new_" + key
}

func (em *emitter) registerKeepHelper(t checker.Type) string {
	key := typeHelperKey(t)
	if _, exists := em.keepHelpers[key]; !exists {
		em.keepHelpers[key] = t
		if t.IsPtr || t.IsSlice {
			em.registerKeepHelper(checker.Type{Named: t.Named})
		} else if t.Named != nil {
			u := t.Named.Underlying()
			switch u.Kind {
			case checker.KindStruct:
				for _, f := range u.FieldList {
					if f.Type.ContainsArenaRef() {
						em.registerKeepHelper(f.Type)
					}
				}
			case checker.KindTaggedEnum:
				for _, v := range u.VariantList {
					if v.Payload != nil && v.Payload.ContainsArenaRef() {
						em.registerKeepHelper(*v.Payload)
					}
				}
			}
		}
		em.keepOrder = append(em.keepOrder, key)
	}
	return "_batt_keep_" + key
}

func (em *emitter) emitNewKeepHelpers(b *strings.Builder) {
	if len(em.helperOrder) > 0 || len(em.keepOrder) > 0 {
		em.emitSyntheticLine(b, "<batt generated>")
	}
	for _, key := range em.helperOrder {
		t := em.newHelpers[key]
		baseCType := t.Named.CName
		fmt.Fprintf(b, "static inline %s *_batt_new_%s(batt_arena *arena, %s val, const char *_batt_file, int _batt_line) {\n", baseCType, key, baseCType)
		b.WriteString("    (void)_batt_file;\n")
		b.WriteString("    (void)_batt_line;\n")
		if t.Named.Kind == checker.KindRefined {
			em.emitRefinementCheckAt(b, t.Named.SliceKey, "val", "    ")
		}
		fmt.Fprintf(b, "    %s *p = (%s *)batt_arena_alloc(arena, sizeof(%s), _Alignof(%s));\n", baseCType, baseCType, baseCType, baseCType)
		b.WriteString("    *p = val;\n")
		b.WriteString("    return p;\n")
		b.WriteString("}\n\n")
	}
	for _, key := range em.keepOrder {
		t := em.keepHelpers[key]
		ct := cResolvedType(t)
		fmt.Fprintf(b, "static inline %s _batt_keep_%s(batt_arena *arena, %s val);\n", ct, key, ct)
	}
	if len(em.keepOrder) > 0 {
		b.WriteString("\n")
	}
	for _, key := range em.keepOrder {
		t := em.keepHelpers[key]
		ct := cResolvedType(t)
		fmt.Fprintf(b, "static inline %s _batt_keep_%s(batt_arena *arena, %s val) {\n", ct, key, ct)
		if !t.ContainsArenaRef() {
			b.WriteString("    (void)arena;\n")
			b.WriteString("    return val;\n")
		} else if t.IsSlice {
			elem := checker.Type{Named: t.Named}
			baseCType := t.Named.CName
			innerFn := "_batt_keep_" + typeHelperKey(elem)
			fmt.Fprintf(b, "    if (val.len == 0) { return (%s){ .ptr = NULL, .len = 0 }; }\n", ct)
			fmt.Fprintf(b, "    %s *p = (%s *)batt_arena_keep_alloc(arena, val.len * sizeof(%s), _Alignof(%s));\n", baseCType, baseCType, baseCType, baseCType)
			if elem.ContainsArenaRef() {
				b.WriteString("    for (size_t i = 0; i < val.len; i++) {\n")
				fmt.Fprintf(b, "        p[i] = %s(arena, val.ptr[i]);\n", innerFn)
				b.WriteString("    }\n")
			} else {
				fmt.Fprintf(b, "    memcpy(p, val.ptr, val.len * sizeof(%s));\n", baseCType)
			}
			fmt.Fprintf(b, "    return (%s){ .ptr = p, .len = val.len };\n", ct)
		} else if t.IsPtr {
			pointee := checker.Type{Named: t.Named}
			baseCType := t.Named.CName
			innerFn := "_batt_keep_" + typeHelperKey(pointee)
			fmt.Fprintf(b, "    %s *p = (%s *)batt_arena_keep_alloc(arena, sizeof(%s), _Alignof(%s));\n", baseCType, baseCType, baseCType, baseCType)
			fmt.Fprintf(b, "    *p = %s(arena, *val);\n", innerFn)
			b.WriteString("    return p;\n")
		} else if t.Named.Underlying().Kind == checker.KindText {
			b.WriteString("    return batt_arena_keep_text(arena, val.ptr, val.len);\n")
		} else if t.Named.Underlying().Kind == checker.KindStruct {
			u := t.Named.Underlying()
			for _, f := range u.FieldList {
				if f.Type.ContainsArenaRef() {
					fn := "_batt_keep_" + typeHelperKey(f.Type)
					fmt.Fprintf(b, "    val.%s = %s(arena, val.%s);\n", f.Name, fn, f.Name)
				}
			}
			b.WriteString("    return val;\n")
		} else if t.Named.Underlying().Kind == checker.KindTaggedEnum {
			u := t.Named.Underlying()
			b.WriteString("    switch (val.tag) {\n")
			for _, v := range u.VariantList {
				if v.Payload != nil && v.Payload.ContainsArenaRef() {
					fn := "_batt_keep_" + typeHelperKey(*v.Payload)
					fmt.Fprintf(b, "    case %s_tag_%s:\n", u.CName, v.Name)
					fmt.Fprintf(b, "        val.data.%s = %s(arena, val.data.%s);\n", v.Name, fn, v.Name)
					b.WriteString("        break;\n")
				}
			}
			b.WriteString("    default:\n")
			b.WriteString("        break;\n")
			b.WriteString("    }\n")
			b.WriteString("    return val;\n")
		} else {
			b.WriteString("    (void)arena;\n")
			b.WriteString("    return val;\n")
		}
		b.WriteString("}\n\n")
	}
}

func (em *emitter) emitNamedRefinedPredFunc(b *strings.Builder, nt *checker.NamedType) {
	d := nt.RefinedDecl
	baseCType := nt.Base.CName
	cond := em.emitExpr(d.Cond)
	if nt.Base != nil && nt.Base.Kind == checker.KindRefined {
		cond = fmt.Sprintf("(_batt_pred_%s(_batt_self) && (%s))", nt.Base.SliceKey, cond)
	}
	pos := d.Cond.Span()
	if pos.File == "" || pos.Line <= 0 {
		pos = d.Pos
	}
	b.WriteString("#ifndef BATT_NO_CONTRACTS\n")
	em.emitLine(b, pos)
	fmt.Fprintf(b, "static inline bool _batt_pred_%s(%s _batt_self) {\n", nt.SliceKey, baseCType)
	em.emitLine(b, pos)
	fmt.Fprintf(b, "    return %s;\n", cond)
	b.WriteString("}\n")
	em.emitSyntheticLine(b, "<batt generated>")
	b.WriteString("#endif\n\n")
}

func (em *emitter) structHasRefinedField(nt *checker.NamedType) bool {
	for _, f := range nt.FieldList {
		if f.Type.IsRefined() {
			return true
		}
	}
	return false
}

func (em *emitter) emitStructCtor(b *strings.Builder, nt *checker.NamedType) {
	var params []string
	for _, f := range nt.FieldList {
		params = append(params, fmt.Sprintf("%s %s", cResolvedType(f.Type), f.Name))
	}
	params = append(params, "const char *_batt_file", "int _batt_line")
	fmt.Fprintf(b, "static inline %s _batt_make_%s(%s) {\n", nt.CName, nt.SliceKey, strings.Join(params, ", "))
	b.WriteString("    (void)_batt_file;\n")
	b.WriteString("    (void)_batt_line;\n")
	for _, f := range nt.FieldList {
		if f.Type.IsRefined() {
			em.emitRefinementCheckAt(b, f.Type.Named.SliceKey, f.Name, "    ")
		}
	}
	var inits []string
	for _, f := range nt.FieldList {
		inits = append(inits, fmt.Sprintf(".%s = %s", f.Name, f.Name))
	}
	fmt.Fprintf(b, "    return (%s){ %s };\n", nt.CName, strings.Join(inits, ", "))
	b.WriteString("}\n\n")
}

func (em *emitter) opNeedsWrapper(opDecl *ast.OperationDecl, op *checker.OpInfo) bool {
	if len(opDecl.Contracts) > 0 {
		return true
	}
	for _, pt := range op.Sig.PureParams {
		if pt.IsRefined() {
			return true
		}
	}
	if op.Sig.ReturnType != nil && op.Sig.ReturnType.IsRefined() {
		return true
	}
	return false
}

func (em *emitter) funcNeedsCallWrapper(fi *checker.FuncInfo) bool {
	if hasRequires(fi) {
		return true
	}
	for _, pt := range fi.Sig.PureParams {
		if pt.IsRefined() {
			return true
		}
	}
	return false
}

func EmitSource(prog *checker.CheckedProgram, headerName string) string {
	return emitSourceWithOptions(prog, headerName, false)
}

func EmitSourceWithLines(prog *checker.CheckedProgram, headerName string) string {
	return emitSourceWithOptions(prog, headerName, true)
}

func funcLeadingParam(fi *checker.FuncInfo) (string, string) {
	if fi.RecvType == nil {
		return "batt_arena *arena", "arena"
	}
	if fi.RecvMutate {
		return fmt.Sprintf("batt_arena *arena, %s *self", fi.RecvType.CName), "arena, self"
	}
	return fmt.Sprintf("batt_arena *arena, const %s *self", fi.RecvType.CName), "arena, self"
}

func emitSourceWithOptions(prog *checker.CheckedProgram, headerName string, emitLines bool) string {
	var b strings.Builder
	em := &emitter{
		prog:        prog,
		emitLines:   emitLines,
		newHelpers:  map[string]checker.Type{},
		keepHelpers: map[string]checker.Type{},
	}
	fmt.Fprintf(&b, "#include %q\n\n", headerName)
	em.emitSyntheticLine(&b, "<batt generated>")

	// Types declared in modules (topological order)
	for _, mi := range prog.Modules {
		emitNamedTypeGroup(&b, mi.TypeOrder)
	}

	// Types declared in main source file
	var mainTypes []*checker.NamedType
	for _, d := range prog.Source.Types {
		mainTypes = append(mainTypes, prog.Types[d.Name])
	}
	for _, d := range prog.Source.Structs {
		mainTypes = append(mainTypes, prog.Types[d.Name])
	}
	for _, d := range prog.Source.Enums {
		mainTypes = append(mainTypes, prog.Types[d.Name])
	}
	emitNamedTypeGroup(&b, mainTypes)

	// Refinement predicate helpers for platform, modules, and source refined types
	for _, decl := range prog.Platform.Decls {
		if d, ok := decl.(*ast.RefinedTypeDecl); ok {
			em.emitNamedRefinedPredFunc(&b, prog.Types[d.Name])
		}
	}
	for _, mi := range prog.Modules {
		for _, nt := range mi.TypeOrder {
			if nt.Kind == checker.KindRefined {
				em.emitNamedRefinedPredFunc(&b, nt)
			}
		}
	}
	for _, d := range prog.Source.Types {
		em.emitNamedRefinedPredFunc(&b, prog.Types[d.Name])
	}

	// Struct constructors (for checking refined fields on construction)
	for _, decl := range prog.Platform.Decls {
		if d, ok := decl.(*ast.StructDecl); ok {
			nt := prog.Types[d.Name]
			if em.structHasRefinedField(nt) {
				em.emitStructCtor(&b, nt)
			}
		}
	}
	for _, mi := range prog.Modules {
		for _, nt := range mi.TypeOrder {
			if nt.Kind == checker.KindStruct && em.structHasRefinedField(nt) {
				em.emitStructCtor(&b, nt)
			}
		}
	}
	for _, d := range prog.Source.Structs {
		nt := prog.Types[d.Name]
		if em.structHasRefinedField(nt) {
			em.emitStructCtor(&b, nt)
		}
	}

	// Contract / refinement call wrappers for platform operations
	for _, decl := range prog.Platform.Decls {
		opDecl, ok := decl.(*ast.OperationDecl)
		if !ok {
			continue
		}
		op := prog.Types[opDecl.TypeName].Ops[opDecl.Name]
		if !em.opNeedsWrapper(opDecl, op) {
			continue
		}
		recv := fmt.Sprintf("batt_arena *arena, const batt_%s *self", opDecl.TypeName)
		if opDecl.Mutate {
			recv = fmt.Sprintf("batt_arena *arena, batt_%s *self", opDecl.TypeName)
		}
		params, _ := formatResolvedParams(opDecl.Sig, op.Sig, recv)
		argNames := formatArgNames(opDecl.Sig, "arena, self")
		retType := cResolvedReturnType(op.Sig.ReturnType)
		fmt.Fprintf(&b, "static inline %s _batt_call_%s_%s(%s, const char *_batt_file, int _batt_line) {\n", retType, opDecl.TypeName, opDecl.Name, params)
		b.WriteString("    (void)_batt_file;\n")
		b.WriteString("    (void)_batt_line;\n")
		em.emitParamRefinementChecksAt(&b, opDecl.Sig, op.Sig, "    ")
		emitContractChecksIndented(&b, em, opDecl.Contracts, false, true, opDecl.TypeName+"."+opDecl.Name, "    ")
		if opDecl.Sig.ReturnType == nil {
			fmt.Fprintf(&b, "    batt_%s_%s(%s);\n", opDecl.TypeName, opDecl.Name, argNames)
			emitContractChecksIndented(&b, em, opDecl.Contracts, true, true, opDecl.TypeName+"."+opDecl.Name, "    ")
		} else {
			fmt.Fprintf(&b, "    %s _batt_result = batt_%s_%s(%s);\n", retType, opDecl.TypeName, opDecl.Name, argNames)
			if op.Sig.ReturnType.IsRefined() {
				em.emitRefinementCheckAt(&b, op.Sig.ReturnType.Named.SliceKey, "_batt_result", "    ")
			}
			emitContractChecksIndented(&b, em, opDecl.Contracts, true, true, opDecl.TypeName+"."+opDecl.Name, "    ")
			b.WriteString("    return _batt_result;\n")
		}
		b.WriteString("}\n\n")
	}

	// Collect all functions and methods (modules in topological order, then main source)
	var allFuncs []*checker.FuncInfo
	for _, mi := range prog.Modules {
		allFuncs = append(allFuncs, mi.FuncOrder...)
	}
	allFuncs = append(allFuncs, prog.MainFuncOrder...)

	// Forward declarations for non-entry functions and methods
	hasForward := false
	for _, fi := range allFuncs {
		if fi.IsEntry {
			continue
		}
		leading, _ := funcLeadingParam(fi)
		params, _ := formatResolvedParams(fi.Decl.Sig, fi.Sig, leading)
		fmt.Fprintf(&b, "static %s %s(%s);\n", cResolvedReturnType(fi.Sig.ReturnType), fi.CName, params)
		hasForward = true
	}
	if hasForward {
		b.WriteString("\n")
	}

	// Contract / refinement call wrappers for all functions and methods
	for _, fi := range allFuncs {
		if !em.funcNeedsCallWrapper(fi) {
			continue
		}
		em.curFunc = fi
		leading, leadingArgs := funcLeadingParam(fi)
		params, _ := formatResolvedParams(fi.Decl.Sig, fi.Sig, leading)
		argNames := formatArgNames(fi.Decl.Sig, leadingArgs)
		retType := cResolvedReturnType(fi.Sig.ReturnType)
		fmt.Fprintf(&b, "static inline %s _batt_call_fn_%s(%s, const char *_batt_file, int _batt_line) {\n", retType, fi.CName, params)
		b.WriteString("    (void)_batt_file;\n")
		b.WriteString("    (void)_batt_line;\n")
		em.emitParamRefinementChecksAt(&b, fi.Decl.Sig, fi.Sig, "    ")
		em.emitFuncRequires(&b, fi, true)
		if fi.Sig.ReturnType == nil {
			fmt.Fprintf(&b, "    %s(%s);\n", fi.CName, argNames)
		} else {
			fmt.Fprintf(&b, "    return %s(%s);\n", fi.CName, argNames)
		}
		b.WriteString("}\n\n")
	}
	em.curFunc = nil

	// Function and method definitions (buffered so new/keep helpers can be emitted first)
	var funcBuf strings.Builder
	for i, fi := range allFuncs {
		if i > 0 {
			funcBuf.WriteString("\n")
		}
		fn := fi.Decl
		em.curFunc = fi
		em.arenaMarks = nil
		em.loopArenaDepth = nil
		leading, _ := funcLeadingParam(fi)
		params, unused := formatResolvedParams(fn.Sig, fi.Sig, leading)
		em.emitLine(&funcBuf, fn.Pos)
		if fi.IsEntry {
			fmt.Fprintf(&funcBuf, "%s %s(%s) {\n", cResolvedReturnType(fi.Sig.ReturnType), fi.CName, params)
		} else {
			fmt.Fprintf(&funcBuf, "static %s %s(%s) {\n", cResolvedReturnType(fi.Sig.ReturnType), fi.CName, params)
		}
		funcBuf.WriteString("    (void)arena;\n")
		if fi.RecvType != nil {
			funcBuf.WriteString("    (void)self;\n")
		}
		for _, u := range unused {
			fmt.Fprintf(&funcBuf, "    (void)%s;\n", u)
		}
		if fi.IsEntry {
			em.emitParamRefinementChecks(&funcBuf, fn.Sig, fi.Sig, "    ")
			em.emitFuncRequires(&funcBuf, fi, false)
		}
		for _, stmt := range fn.Body.Stmts {
			em.emitStmt(&funcBuf, stmt, "    ")
		}
		if fn.Sig.ReturnType == nil && hasEnsures(fi) {
			em.emitFuncEnsures(&funcBuf, fi, "    ")
		}
		funcBuf.WriteString("}\n")
	}
	em.emitNewKeepHelpers(&b)
	b.WriteString(funcBuf.String())
	return b.String()
}

func (em *emitter) emitRefinementCheck(b *strings.Builder, pos token.Pos, typeName, exprStr, indent string) {
	b.WriteString("#ifndef BATT_NO_CONTRACTS\n")
	em.emitLine(b, pos)
	fmt.Fprintf(b, "%s_BATT_CONTRACT(_batt_pred_%s(%s), \"refinement failed: %s\");\n", indent, typeName, exprStr, typeName)
	b.WriteString("#endif\n")
}

func (em *emitter) emitRefinementCheckAt(b *strings.Builder, typeName, exprStr, indent string) {
	b.WriteString("#ifndef BATT_NO_CONTRACTS\n")
	fmt.Fprintf(b, "%s_BATT_CONTRACT_AT(_batt_pred_%s(%s), \"refinement failed: %s\", _batt_file, _batt_line);\n", indent, typeName, exprStr, typeName)
	b.WriteString("#endif\n")
}

func (em *emitter) emitParamRefinementChecks(b *strings.Builder, astSig ast.Signature, sig checker.ResolvedSig, indent string) {
	for i, p := range astSig.PureParams {
		if p.Name == "_" {
			continue
		}
		if sig.PureParams[i].IsRefined() {
			em.emitRefinementCheck(b, p.Pos, sig.PureParams[i].Named.SliceKey, p.Name, indent)
		}
	}
}

func (em *emitter) emitParamRefinementChecksAt(b *strings.Builder, astSig ast.Signature, sig checker.ResolvedSig, indent string) {
	for i, p := range astSig.PureParams {
		if p.Name == "_" {
			continue
		}
		if sig.PureParams[i].IsRefined() {
			em.emitRefinementCheckAt(b, sig.PureParams[i].Named.SliceKey, p.Name, indent)
		}
	}
}

func hasRequires(fi *checker.FuncInfo) bool {
	for _, cl := range fi.Decl.Contracts {
		if !cl.IsEnsures {
			return true
		}
	}
	if fi.Entry != nil {
		for _, cl := range fi.Entry.Decl.Contracts {
			if !cl.IsEnsures {
				return true
			}
		}
	}
	if fi.HeaderDecl != nil {
		for _, cl := range fi.HeaderDecl.Contracts {
			if !cl.IsEnsures {
				return true
			}
		}
	}
	return false
}

func hasEnsures(fi *checker.FuncInfo) bool {
	for _, cl := range fi.Decl.Contracts {
		if cl.IsEnsures {
			return true
		}
	}
	if fi.Entry != nil {
		for _, cl := range fi.Entry.Decl.Contracts {
			if cl.IsEnsures {
				return true
			}
		}
	}
	if fi.HeaderDecl != nil {
		for _, cl := range fi.HeaderDecl.Contracts {
			if cl.IsEnsures {
				return true
			}
		}
	}
	return false
}

func needsReturnCheck(fi *checker.FuncInfo) bool {
	if hasEnsures(fi) {
		return true
	}
	return fi.Sig.ReturnType != nil && fi.Sig.ReturnType.IsRefined()
}

func buildParamRename(entrySig, fnSig ast.Signature) map[string]string {
	m := map[string]string{}
	for i := range entrySig.EffectParams {
		if entrySig.EffectParams[i].Name != "_" && fnSig.EffectParams[i].Name != "_" {
			m[entrySig.EffectParams[i].Name] = fnSig.EffectParams[i].Name
		}
	}
	for i := range entrySig.PureParams {
		if entrySig.PureParams[i].Name != "_" && fnSig.PureParams[i].Name != "_" {
			m[entrySig.PureParams[i].Name] = fnSig.PureParams[i].Name
		}
	}
	return m
}

func (em *emitter) emitFuncRequires(b *strings.Builder, fi *checker.FuncInfo, atCallSite bool) {
	if fi.Entry != nil && len(fi.Entry.Decl.Contracts) > 0 {
		em.paramRename = buildParamRename(fi.Entry.Decl.Sig, fi.Decl.Sig)
		emitContractChecksIndented(b, em, fi.Entry.Decl.Contracts, false, atCallSite, fi.Decl.Name, "    ")
		em.paramRename = nil
	}
	if fi.HeaderDecl != nil && len(fi.HeaderDecl.Contracts) > 0 {
		em.paramRename = buildParamRename(fi.HeaderDecl.Sig, fi.Decl.Sig)
		emitContractChecksIndented(b, em, fi.HeaderDecl.Contracts, false, atCallSite, fi.Decl.Name, "    ")
		em.paramRename = nil
	}
	emitContractChecksIndented(b, em, fi.Decl.Contracts, false, atCallSite, fi.Decl.Name, "    ")
}

func (em *emitter) emitFuncEnsures(b *strings.Builder, fi *checker.FuncInfo, indent string) {
	if fi.Entry != nil && len(fi.Entry.Decl.Contracts) > 0 {
		em.paramRename = buildParamRename(fi.Entry.Decl.Sig, fi.Decl.Sig)
		emitContractChecksIndented(b, em, fi.Entry.Decl.Contracts, true, false, fi.Decl.Name, indent)
		em.paramRename = nil
	}
	if fi.HeaderDecl != nil && len(fi.HeaderDecl.Contracts) > 0 {
		em.paramRename = buildParamRename(fi.HeaderDecl.Sig, fi.Decl.Sig)
		emitContractChecksIndented(b, em, fi.HeaderDecl.Contracts, true, false, fi.Decl.Name, indent)
		em.paramRename = nil
	}
	emitContractChecksIndented(b, em, fi.Decl.Contracts, true, false, fi.Decl.Name, indent)
}

func emitContractChecksIndented(b *strings.Builder, em *emitter, contracts []ast.ContractClause, wantEnsures bool, atCallSite bool, label string, indent string) {
	var matching []ast.ContractClause
	for _, cl := range contracts {
		if cl.IsEnsures == wantEnsures {
			matching = append(matching, cl)
		}
	}
	if len(matching) == 0 {
		return
	}
	b.WriteString("#ifndef BATT_NO_CONTRACTS\n")
	kind := "requires"
	if wantEnsures {
		kind = "ensures"
	}
	for _, cl := range matching {
		cond := em.emitExpr(cl.Cond)
		if atCallSite {
			msg := fmt.Sprintf("%s failed: %s", kind, label)
			if cl.Pos.File != "" && cl.Pos.Line > 0 {
				msg = fmt.Sprintf("%s failed: %s (declared at %s:%d)", kind, label, cl.Pos.File, cl.Pos.Line)
			}
			fmt.Fprintf(b, "%s_BATT_CONTRACT_AT((%s), %s, _batt_file, _batt_line);\n", indent, cond, cStringLit(msg))
		} else {
			em.emitLine(b, cl.Pos)
			msg := fmt.Sprintf("%s failed: %s", kind, label)
			fmt.Fprintf(b, "%s_BATT_CONTRACT((%s), %s);\n", indent, cond, cStringLit(msg))
		}
	}
	b.WriteString("#endif\n")
}

func (em *emitter) emitExprAs(expr ast.Expr, target checker.Type) string {
	val := em.emitExpr(expr)
	src, ok := em.prog.ExprTypes[expr]
	if ok && target.IsSlice && src.IsSlice {
		if !target.IsMut && src.IsMut && target.Named == src.Named {
			return fmt.Sprintf("_batt_as_ro_slice_%s(%s)", target.Named.SliceKey, val)
		}
		if target.Named != src.Named || target.IsMut != src.IsMut {
			return fmt.Sprintf("((%s){ .ptr = (%s).ptr, .len = (%s).len })", cResolvedType(target), val, val)
		}
	}
	return val
}

func (em *emitter) emitStmt(b *strings.Builder, stmt ast.Stmt, indent string) {
	em.emitLine(b, stmt.Span())
	switch s := stmt.(type) {
	case *ast.LetStmt:
		t := em.prog.LetTypes[s]
		fmt.Fprintf(b, "%s%s %s = %s;\n", indent, cResolvedType(t), s.Name, em.emitExprAs(s.Value, t))
		if t.IsRefined() {
			em.emitRefinementCheck(b, s.Pos, t.Named.SliceKey, s.Name, indent)
		}

	case *ast.AssignStmt:
		t := em.prog.AssignTypes[s]
		if s.PtrTarget != "" {
			if s.IndexExpr != nil {
				idx := em.emitExpr(s.IndexExpr)
				val := em.emitExprAs(s.Value, t)
				target := fmt.Sprintf("%s->%s", s.PtrTarget, s.PtrField)
				if t.IsRefined() {
					fmt.Fprintf(b, "%s{\n", indent)
					fmt.Fprintf(b, "%s    %s _batt_elem = %s;\n", indent, cResolvedType(t), val)
					em.emitRefinementCheck(b, s.Pos, t.Named.SliceKey, "_batt_elem", indent+"    ")
					em.emitLine(b, s.Pos)
					fmt.Fprintf(b, "%s    _batt_mut_slice_set_%s(%s, %s, _batt_elem, __FILE__, __LINE__);\n", indent, t.Named.SliceKey, target, idx)
					fmt.Fprintf(b, "%s}\n", indent)
				} else {
					fmt.Fprintf(b, "%s_batt_mut_slice_set_%s(%s, %s, %s, __FILE__, __LINE__);\n", indent, t.Named.SliceKey, target, idx, val)
				}
				return
			}
			lhs := fmt.Sprintf("%s->%s", s.PtrTarget, s.PtrField)
			fmt.Fprintf(b, "%s%s = %s;\n", indent, lhs, em.emitExprAs(s.Value, t))
			if t.IsRefined() {
				em.emitRefinementCheck(b, s.Pos, t.Named.SliceKey, lhs, indent)
			}
			return
		}
		if s.IndexTarget != "" {
			idx := em.emitExpr(s.IndexExpr)
			val := em.emitExprAs(s.Value, t)
			if t.IsRefined() {
				fmt.Fprintf(b, "%s{\n", indent)
				fmt.Fprintf(b, "%s    %s _batt_elem = %s;\n", indent, cResolvedType(t), val)
				em.emitRefinementCheck(b, s.Pos, t.Named.SliceKey, "_batt_elem", indent+"    ")
				em.emitLine(b, s.Pos)
				fmt.Fprintf(b, "%s    _batt_mut_slice_set_%s(%s, %s, _batt_elem, __FILE__, __LINE__);\n", indent, t.Named.SliceKey, s.IndexTarget, idx)
				fmt.Fprintf(b, "%s}\n", indent)
			} else {
				fmt.Fprintf(b, "%s_batt_mut_slice_set_%s(%s, %s, %s, __FILE__, __LINE__);\n", indent, t.Named.SliceKey, s.IndexTarget, idx, val)
			}
			return
		}
		var lhs string
		if s.DerefExpr != nil {
			lhs = "(*" + em.emitExpr(s.DerefExpr) + ")"
		} else {
			lhs = strings.Join(s.Target, ".")
		}
		fmt.Fprintf(b, "%s%s = %s;\n", indent, lhs, em.emitExprAs(s.Value, t))
		if t.IsRefined() {
			em.emitRefinementCheck(b, s.Pos, t.Named.SliceKey, lhs, indent)
		}

	case *ast.IfStmt:
		fmt.Fprintf(b, "%sif (%s) {\n", indent, em.emitCond(s.Cond))
		for _, st := range s.Then.Stmts {
			em.emitStmt(b, st, indent+"    ")
		}
		if s.ElseIf != nil {
			fmt.Fprintf(b, "%s} else ", indent)
			em.emitElseIf(b, s.ElseIf, indent)
		} else if s.ElseBody != nil {
			fmt.Fprintf(b, "%s} else {\n", indent)
			for _, st := range s.ElseBody.Stmts {
				em.emitStmt(b, st, indent+"    ")
			}
			fmt.Fprintf(b, "%s}\n", indent)
		} else {
			fmt.Fprintf(b, "%s}\n", indent)
		}

	case *ast.WhileStmt:
		fmt.Fprintf(b, "%swhile (%s) {\n", indent, em.emitCond(s.Cond))
		em.loopArenaDepth = append(em.loopArenaDepth, len(em.arenaMarks))
		for _, st := range s.Body.Stmts {
			em.emitStmt(b, st, indent+"    ")
		}
		em.loopArenaDepth = em.loopArenaDepth[:len(em.loopArenaDepth)-1]
		fmt.Fprintf(b, "%s}\n", indent)

	case *ast.ArenaStmt:
		mark := fmt.Sprintf("_batt_mark_%d", em.arenaSeq)
		em.arenaSeq++
		fmt.Fprintf(b, "%s{\n", indent)
		fmt.Fprintf(b, "%s    batt_arena_mark %s = batt_arena_enter(arena);\n", indent, mark)
		em.arenaMarks = append(em.arenaMarks, mark)
		for _, st := range s.Body.Stmts {
			em.emitStmt(b, st, indent+"    ")
		}
		em.arenaMarks = em.arenaMarks[:len(em.arenaMarks)-1]
		fmt.Fprintf(b, "%s    batt_arena_leave(arena, %s);\n", indent, mark)
		fmt.Fprintf(b, "%s}\n", indent)

	case *ast.BreakStmt:
		base := 0
		if len(em.loopArenaDepth) > 0 {
			base = em.loopArenaDepth[len(em.loopArenaDepth)-1]
		}
		for i := len(em.arenaMarks) - 1; i >= base; i-- {
			fmt.Fprintf(b, "%sbatt_arena_leave(arena, %s);\n", indent, em.arenaMarks[i])
		}
		fmt.Fprintf(b, "%sbreak;\n", indent)

	case *ast.ContinueStmt:
		base := 0
		if len(em.loopArenaDepth) > 0 {
			base = em.loopArenaDepth[len(em.loopArenaDepth)-1]
		}
		for i := len(em.arenaMarks) - 1; i >= base; i-- {
			fmt.Fprintf(b, "%sbatt_arena_leave(arena, %s);\n", indent, em.arenaMarks[i])
		}
		fmt.Fprintf(b, "%scontinue;\n", indent)

	case *ast.MatchStmt:
		enumType := em.prog.MatchTypes[s]
		if enumType.Kind == checker.KindEnum {
			fmt.Fprintf(b, "%sswitch (%s) {\n", indent, em.emitExpr(s.Target))
			for _, arm := range s.Arms {
				fmt.Fprintf(b, "%scase %s_%s: {\n", indent, enumType.CName, arm.ItemName)
				for _, st := range arm.Body.Stmts {
					em.emitStmt(b, st, indent+"    ")
				}
				fmt.Fprintf(b, "%s    break;\n", indent)
				fmt.Fprintf(b, "%s}\n", indent)
			}
			fmt.Fprintf(b, "%s}\n", indent)
		} else {
			tmp := fmt.Sprintf("_batt_match_%d", em.matchSeq)
			em.matchSeq++
			fmt.Fprintf(b, "%s{\n", indent)
			fmt.Fprintf(b, "%s    %s %s = %s;\n", indent, enumType.CName, tmp, em.emitExpr(s.Target))
			fmt.Fprintf(b, "%s    switch (%s.tag) {\n", indent, tmp)
			for _, arm := range s.Arms {
				vi := enumType.Variants[arm.ItemName]
				fmt.Fprintf(b, "%s    case %s_tag_%s: {\n", indent, enumType.CName, arm.ItemName)
				if vi.Payload != nil && arm.BindName != "_" {
					fmt.Fprintf(b, "%s        %s %s = %s.data.%s;\n", indent, cResolvedType(*vi.Payload), arm.BindName, tmp, arm.ItemName)
				}
				for _, st := range arm.Body.Stmts {
					em.emitStmt(b, st, indent+"        ")
				}
				fmt.Fprintf(b, "%s        break;\n", indent)
				fmt.Fprintf(b, "%s    }\n", indent)
			}
			fmt.Fprintf(b, "%s    }\n", indent)
			fmt.Fprintf(b, "%s}\n", indent)
		}

	case *ast.CallStmt:
		fmt.Fprintf(b, "%s%s;\n", indent, em.emitExpr(s.Expr))

	case *ast.ReturnStmt:
		if s.Value == nil {
			if hasEnsures(em.curFunc) {
				em.emitFuncEnsures(b, em.curFunc, indent)
			}
			for i := len(em.arenaMarks) - 1; i >= 0; i-- {
				fmt.Fprintf(b, "%sbatt_arena_leave(arena, %s);\n", indent, em.arenaMarks[i])
			}
			fmt.Fprintf(b, "%sreturn;\n", indent)
		} else if needsReturnCheck(em.curFunc) || len(em.arenaMarks) > 0 {
			retType := cResolvedReturnType(em.curFunc.Sig.ReturnType)
			fmt.Fprintf(b, "%s{\n", indent)
			fmt.Fprintf(b, "%s    %s _batt_result = %s;\n", indent, retType, em.emitExprAs(s.Value, *em.curFunc.Sig.ReturnType))
			if em.curFunc.Sig.ReturnType != nil && em.curFunc.Sig.ReturnType.IsRefined() {
				em.emitRefinementCheck(b, s.Pos, em.curFunc.Sig.ReturnType.Named.SliceKey, "_batt_result", indent+"    ")
			}
			if hasEnsures(em.curFunc) {
				em.emitFuncEnsures(b, em.curFunc, indent+"    ")
				em.emitLine(b, s.Pos)
			}
			for i := len(em.arenaMarks) - 1; i >= 0; i-- {
				fmt.Fprintf(b, "%s    batt_arena_leave(arena, %s);\n", indent, em.arenaMarks[i])
			}
			fmt.Fprintf(b, "%s    return _batt_result;\n", indent)
			fmt.Fprintf(b, "%s}\n", indent)
		} else {
			fmt.Fprintf(b, "%sreturn %s;\n", indent, em.emitExprAs(s.Value, *em.curFunc.Sig.ReturnType))
		}
	}
}

func (em *emitter) emitElseIf(b *strings.Builder, s *ast.IfStmt, indent string) {
	if em.emitLines && s.Pos.File != "" && s.Pos.Line > 0 {
		b.WriteString("\n")
		em.emitLine(b, s.Pos)
		fmt.Fprintf(b, "%sif (%s) {\n", indent, em.emitCond(s.Cond))
	} else {
		fmt.Fprintf(b, "if (%s) {\n", em.emitCond(s.Cond))
	}
	for _, st := range s.Then.Stmts {
		em.emitStmt(b, st, indent+"    ")
	}
	if s.ElseIf != nil {
		fmt.Fprintf(b, "%s} else ", indent)
		em.emitElseIf(b, s.ElseIf, indent)
	} else if s.ElseBody != nil {
		fmt.Fprintf(b, "%s} else {\n", indent)
		for _, st := range s.ElseBody.Stmts {
			em.emitStmt(b, st, indent+"    ")
		}
		fmt.Fprintf(b, "%s}\n", indent)
	} else {
		fmt.Fprintf(b, "%s}\n", indent)
	}
}

func (em *emitter) emitCond(expr ast.Expr) string {
	s := em.emitExpr(expr)
	if len(s) >= 2 && s[0] == '(' && s[len(s)-1] == ')' {
		return s[1 : len(s)-1]
	}
	return s
}

func (em *emitter) emitExpr(expr ast.Expr) string {
	switch e := expr.(type) {
	case *ast.IdentExpr:
		if em.paramRename != nil {
			if mapped, ok := em.paramRename[e.Name]; ok {
				return mapped
			}
		}
		return e.Name
	case *ast.ResultExpr:
		return "_batt_result"
	case *ast.SelfExpr:
		if em.curFunc != nil && em.curFunc.RecvType != nil {
			return "self"
		}
		return "_batt_self"
	case *ast.IntLit:
		t := em.prog.ExprTypes[e]
		if t.Named != nil && t.Named.Underlying().Kind == checker.KindU8 {
			return fmt.Sprintf("((uint8_t)%s)", e.Value)
		}
		return fmt.Sprintf("INT64_C(%s)", e.Value)
	case *ast.ByteLit:
		return fmt.Sprintf("((uint8_t)%d)", e.Value)
	case *ast.BoolLit:
		if e.Value {
			return "true"
		}
		return "false"
	case *ast.StringLit:
		return fmt.Sprintf("((batt_text){ .ptr = (const uint8_t *)%s, .len = %d })", cStringLit(e.Value), len(e.Value))
	case *ast.StructLit:
		nt := em.prog.ExprTypes[e].Named
		valByName := map[string]string{}
		for _, f := range e.Fields {
			valByName[f.Name] = em.emitExprAs(f.Value, nt.Fields[f.Name].Type)
		}
		if em.structHasRefinedField(nt) {
			var args []string
			for _, f := range nt.FieldList {
				args = append(args, valByName[f.Name])
			}
			args = append(args, "__FILE__", "__LINE__")
			return fmt.Sprintf("_batt_make_%s(%s)", nt.SliceKey, strings.Join(args, ", "))
		}
		var inits []string
		for _, f := range nt.FieldList {
			inits = append(inits, fmt.Sprintf(".%s = %s", f.Name, valByName[f.Name]))
		}
		return fmt.Sprintf("((%s){ %s })", nt.CName, strings.Join(inits, ", "))
	case *ast.ParenExpr:
		return "(" + em.emitExpr(e.Expr) + ")"
	case *ast.NewExpr:
		t := em.prog.ExprTypes[e]
		helper := em.registerNewHelper(t)
		return fmt.Sprintf("%s(arena, %s, __FILE__, __LINE__)", helper, em.emitExpr(e.Expr))
	case *ast.NewSliceExpr:
		t := em.prog.ExprTypes[e]
		elemKey := t.Named.SliceKey
		elemCType := t.Named.CName
		if e.Init != nil {
			res := fmt.Sprintf("_batt_new_slice_fill_%s(arena, %s, %s, __FILE__, __LINE__)", elemKey, em.emitExpr(e.Init), em.emitExpr(e.LenExpr))
			if !t.IsMut {
				return fmt.Sprintf("_batt_as_ro_slice_%s(%s)", elemKey, res)
			}
			return res
		}
		if len(e.Elems) == 0 {
			return fmt.Sprintf("((%s){ .ptr = NULL, .len = 0 })", cResolvedType(t))
		}
		var elemStrs []string
		for _, el := range e.Elems {
			elemStrs = append(elemStrs, em.emitExpr(el))
		}
		res := fmt.Sprintf("_batt_new_slice_copy_%s(arena, (const %s[]){ %s }, %d)", elemKey, elemCType, strings.Join(elemStrs, ", "), len(e.Elems))
		if !t.IsMut {
			return fmt.Sprintf("_batt_as_ro_slice_%s(%s)", elemKey, res)
		}
		return res
	case *ast.IndexExpr:
		xt := em.prog.ExprTypes[e.X]
		if xt.IsMut {
			return fmt.Sprintf("_batt_mut_slice_get_%s(%s, %s, __FILE__, __LINE__)", xt.Named.SliceKey, em.emitExpr(e.X), em.emitExpr(e.Index))
		}
		return fmt.Sprintf("_batt_slice_get_%s(%s, %s, __FILE__, __LINE__)", xt.Named.SliceKey, em.emitExpr(e.X), em.emitExpr(e.Index))
	case *ast.SliceExpr:
		xt := em.prog.ExprTypes[e.X]
		lo := "INT64_C(0)"
		if e.Low != nil {
			lo = em.emitExpr(e.Low)
		}
		hasHi := "false"
		hi := "INT64_C(0)"
		if e.High != nil {
			hasHi = "true"
			hi = em.emitExpr(e.High)
		}
		if xt.IsSlice {
			if xt.IsMut {
				return fmt.Sprintf("_batt_mut_slice_sub_%s(%s, %s, %s, %s, __FILE__, __LINE__)", xt.Named.SliceKey, em.emitExpr(e.X), lo, hasHi, hi)
			}
			return fmt.Sprintf("_batt_slice_sub_%s(%s, %s, %s, %s, __FILE__, __LINE__)", xt.Named.SliceKey, em.emitExpr(e.X), lo, hasHi, hi)
		}
		return fmt.Sprintf("batt_text_sub(%s, %s, %s, %s)", em.emitExpr(e.X), lo, hasHi, hi)
	case *ast.KeepExpr:
		t := em.prog.ExprTypes[e]
		helper := em.registerKeepHelper(t)
		return fmt.Sprintf("%s(arena, %s)", helper, em.emitExpr(e.Expr))
	case *ast.DerefExpr:
		return "(*" + em.emitExpr(e.Expr) + ")"
	case *ast.UnaryExpr:
		switch e.Op {
		case token.MINUS:
			return "batt_neg_i64(" + em.emitExpr(e.Expr) + ")"
		case token.BANG:
			return "(!(" + em.emitExpr(e.Expr) + "))"
		}
		return ""
	case *ast.BinaryExpr:
		if e.Op == token.EQ || e.Op == token.NEQ {
			lt := em.prog.ExprTypes[e.Left]
			if lt.Named != nil && lt.Named.Underlying().Kind == checker.KindTaggedEnum {
				return fmt.Sprintf("((%s).tag %s (%s).tag)", em.emitExpr(e.Left), e.Op.String(), em.emitExpr(e.Right))
			}
		}
		switch e.Op {
		case token.PLUS, token.MINUS, token.STAR, token.SLASH, token.PERCENT:
			suffix := "i64"
			if lt := em.prog.ExprTypes[e.Left]; lt.Named != nil && lt.Named.Underlying().Kind == checker.KindU8 {
				suffix = "u8"
			}
			var opName string
			switch e.Op {
			case token.PLUS:
				opName = "add"
			case token.MINUS:
				opName = "sub"
			case token.STAR:
				opName = "mul"
			case token.SLASH:
				opName = "div"
			case token.PERCENT:
				opName = "mod"
			}
			return fmt.Sprintf("batt_%s_%s(%s, %s)", opName, suffix, em.emitExpr(e.Left), em.emitExpr(e.Right))
		}
		return fmt.Sprintf("(%s %s %s)", em.emitExpr(e.Left), e.Op.String(), em.emitExpr(e.Right))
	case *ast.SelectorExpr:
		if sel, ok := em.prog.Selectors[e]; ok {
			if sel.IsEnumValue {
				return fmt.Sprintf("%s_%s", sel.EnumType.CName, sel.EnumName)
			}
			if sel.IsTaggedValue {
				return fmt.Sprintf("((%s){ .tag = %s_tag_%s })", sel.EnumType.CName, sel.EnumType.CName, sel.EnumName)
			}
			if sel.IsField {
				if sel.Arrow {
					access := fmt.Sprintf("%s->%s", em.emitExpr(e.X), sel.Field.Name)
					if sel.Field.Type.IsSlice && sel.Field.Type.IsMut {
						if et, ok := em.prog.ExprTypes[e]; ok && !et.IsMut {
							return fmt.Sprintf("_batt_as_ro_slice_%s(%s)", sel.Field.Type.Named.SliceKey, access)
						}
					}
					return access
				}
				return fmt.Sprintf("%s.%s", em.emitExpr(e.X), sel.Field.Name)
			}
		}
		return em.emitExpr(e.X) + "." + e.Name
	case *ast.CallExpr:
		res := em.prog.Calls[e]
		if res.Kind == checker.CallSliceLen {
			return fmt.Sprintf("((int64_t)(%s).len)", em.emitExpr(res.Receiver))
		}
		if res.Kind == checker.CallSliceToText {
			xt := em.prog.ExprTypes[res.Receiver]
			if xt.IsMut {
				return fmt.Sprintf("batt_mut_u8_slice_to_text(arena, %s)", em.emitExpr(res.Receiver))
			}
			return fmt.Sprintf("batt_u8_slice_to_text(arena, %s)", em.emitExpr(res.Receiver))
		}
		if res.Kind == checker.CallVariant {
			return fmt.Sprintf("((%s){ .tag = %s_tag_%s, .data = { .%s = %s } })",
				res.EnumType.CName, res.EnumType.CName, res.Variant.Name, res.Variant.Name, em.emitExprAs(e.PureArgs[0].Expr, *res.Variant.Payload))
		}
		var args []string
		var pureParamTypes []checker.Type
		if res.Kind == checker.CallOp {
			pureParamTypes = res.Op.Sig.PureParams
			if res.Op.IsBuiltin {
				if res.Op.NeedsArena {
					args = append(args, "arena")
				}
				args = append(args, em.emitExpr(res.Receiver))
			} else {
				args = append(args, "arena")
				if res.Arrow {
					args = append(args, em.emitExpr(res.Receiver))
				} else {
					args = append(args, "&("+em.emitExpr(res.Receiver)+")")
				}
			}
		} else {
			pureParamTypes = res.Func.Sig.PureParams
			args = append(args, "arena")
		}
		for _, a := range e.EffectArgs {
			args = append(args, em.emitExpr(a.Expr))
		}
		for i, a := range e.PureArgs {
			if i < len(pureParamTypes) {
				args = append(args, em.emitExprAs(a.Expr, pureParamTypes[i]))
			} else {
				args = append(args, em.emitExpr(a.Expr))
			}
		}
		var callee string
		passFileLine := false
		if res.Kind == checker.CallOp {
			if res.Op.IsBuiltin {
				callee = fmt.Sprintf("batt_%s_%s", res.Op.Owner.Name, res.Op.Name)
			} else if res.Op.Func != nil {
				if em.funcNeedsCallWrapper(res.Op.Func) {
					callee = "_batt_call_fn_" + res.Op.Func.CName
					passFileLine = true
				} else {
					callee = res.Op.Func.CName
				}
			} else if res.Op.Decl != nil && em.opNeedsWrapper(res.Op.Decl, res.Op) {
				callee = fmt.Sprintf("_batt_call_%s_%s", res.Op.Owner.Name, res.Op.Name)
				passFileLine = true
			} else {
				callee = fmt.Sprintf("batt_%s_%s", res.Op.Owner.Name, res.Op.Name)
			}
		} else if em.funcNeedsCallWrapper(res.Func) {
			callee = "_batt_call_fn_" + res.Func.CName
			passFileLine = true
		} else {
			callee = res.Func.CName
		}
		if passFileLine {
			args = append(args, "__FILE__", "__LINE__")
		}
		return fmt.Sprintf("%s(%s)", callee, strings.Join(args, ", "))
	default:
		return ""
	}
}

func cStringLit(s string) string {
	var b strings.Builder
	b.WriteByte('"')
	for i := 0; i < len(s); i++ {
		c := s[i]
		switch c {
		case '"':
			b.WriteString(`\"`)
		case '\\':
			b.WriteString(`\\`)
		case '\n':
			b.WriteString(`\n`)
		case '\r':
			b.WriteString(`\r`)
		default:
			b.WriteByte(c)
		}
	}
	b.WriteByte('"')
	return b.String()
}
