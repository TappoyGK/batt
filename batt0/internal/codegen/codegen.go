package codegen

import (
	"fmt"
	"sort"
	"strings"

	"batt0/internal/ast"
	"batt0/internal/checker"
	"batt0/internal/token"
)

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
	base := cTypeName(t.Named.Name)
	if t.IsPtr {
		if t.IsMut {
			return base + " *"
		}
		return "const " + base + " *"
	}
	return base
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
	var b strings.Builder
	b.WriteString("#pragma once\n\n")
	b.WriteString("#include <stdbool.h>\n")
	b.WriteString("#include <stddef.h>\n")
	b.WriteString("#include <stdint.h>\n")
	b.WriteString("#include <stdlib.h>\n")
	b.WriteString("#include <string.h>\n\n")
	b.WriteString("typedef struct {\n")
	b.WriteString("    const uint8_t *ptr;\n")
	b.WriteString("    size_t len;\n")
	b.WriteString("} batt_text;\n\n")

	b.WriteString("#define BATT_TEXT(lit) ((batt_text){ .ptr = (const uint8_t *)(lit), .len = sizeof(lit) - 1 })\n\n")

	b.WriteString("static inline batt_text batt_text_from_cstr(const char *s) {\n")
	b.WriteString("    if (s == NULL) {\n")
	b.WriteString("        return (batt_text){ .ptr = NULL, .len = 0 };\n")
	b.WriteString("    }\n")
	b.WriteString("    return (batt_text){ .ptr = (const uint8_t *)s, .len = strlen(s) };\n")
	b.WriteString("}\n\n")

	b.WriteString("static inline batt_text batt_text_from_bytes(const void *ptr, size_t len) {\n")
	b.WriteString("    return (batt_text){ .ptr = (const uint8_t *)ptr, .len = len };\n")
	b.WriteString("}\n\n")

	b.WriteString("static inline int64_t batt_text_len(batt_text s) {\n")
	b.WriteString("    return (int64_t)s.len;\n")
	b.WriteString("}\n\n")

	b.WriteString("static inline uint8_t batt_text_byte(batt_text s, int64_t index) {\n")
	b.WriteString("#ifdef __CPROVER__\n")
	b.WriteString("    __CPROVER_assert(index >= 0 && (size_t)index < s.len, \"text.byte index out of bounds\");\n")
	b.WriteString("#endif\n")
	b.WriteString("    return s.ptr[index];\n")
	b.WriteString("}\n\n")

	b.WriteString("static inline bool batt_text_eq(batt_text a, batt_text b) {\n")
	b.WriteString("    if (a.len != b.len) { return false; }\n")
	b.WriteString("    for (size_t i = 0; i < a.len; i++) {\n")
	b.WriteString("        if (a.ptr[i] != b.ptr[i]) { return false; }\n")
	b.WriteString("    }\n")
	b.WriteString("    return true;\n")
	b.WriteString("}\n\n")

	b.WriteString("static inline bool batt_text_starts_with(batt_text s, batt_text prefix) {\n")
	b.WriteString("    if (prefix.len > s.len) { return false; }\n")
	b.WriteString("    for (size_t i = 0; i < prefix.len; i++) {\n")
	b.WriteString("        if (s.ptr[i] != prefix.ptr[i]) { return false; }\n")
	b.WriteString("    }\n")
	b.WriteString("    return true;\n")
	b.WriteString("}\n\n")

	b.WriteString("static inline bool batt_text_ends_with(batt_text s, batt_text suffix) {\n")
	b.WriteString("    if (suffix.len > s.len) { return false; }\n")
	b.WriteString("    size_t off = s.len - suffix.len;\n")
	b.WriteString("    for (size_t i = 0; i < suffix.len; i++) {\n")
	b.WriteString("        if (s.ptr[off + i] != suffix.ptr[i]) { return false; }\n")
	b.WriteString("    }\n")
	b.WriteString("    return true;\n")
	b.WriteString("}\n\n")

	b.WriteString("typedef struct batt_arena_chunk {\n")
	b.WriteString("    struct batt_arena_chunk *next;\n")
	b.WriteString("    uint8_t *base;\n")
	b.WriteString("    size_t cap;\n")
	b.WriteString("    size_t pos;\n")
	b.WriteString("} batt_arena_chunk;\n\n")

	b.WriteString("typedef struct batt_arena_lane {\n")
	b.WriteString("    uint8_t *fixed_base;\n")
	b.WriteString("    size_t fixed_cap;\n")
	b.WriteString("    size_t fixed_pos;\n")
	b.WriteString("    batt_arena_chunk *head;\n")
	b.WriteString("    batt_arena_chunk *cur;\n")
	b.WriteString("} batt_arena_lane;\n\n")

	b.WriteString("typedef struct batt_arena {\n")
	b.WriteString("    batt_arena_lane lanes[2];\n")
	b.WriteString("    int active;\n")
	b.WriteString("    bool growable;\n")
	b.WriteString("    size_t chunk_size;\n")
	b.WriteString("} batt_arena;\n\n")

	b.WriteString("typedef struct batt_arena_mark {\n")
	b.WriteString("    int prev_active;\n")
	b.WriteString("    batt_arena_chunk *cur;\n")
	b.WriteString("    size_t pos;\n")
	b.WriteString("} batt_arena_mark;\n\n")

	b.WriteString("static inline batt_arena batt_arena_init_fixed(void *buf, size_t size) {\n")
	b.WriteString("    size_t half = size / 2;\n")
	b.WriteString("    uint8_t *raw = (uint8_t *)buf;\n")
	b.WriteString("    batt_arena a = {0};\n")
	b.WriteString("    a.lanes[0].fixed_base = raw;\n")
	b.WriteString("    a.lanes[0].fixed_cap = half;\n")
	b.WriteString("    a.lanes[1].fixed_base = raw + half;\n")
	b.WriteString("    a.lanes[1].fixed_cap = size - half;\n")
	b.WriteString("    a.active = 0;\n")
	b.WriteString("    a.growable = false;\n")
	b.WriteString("    return a;\n")
	b.WriteString("}\n\n")

	b.WriteString("static inline batt_arena batt_arena_init_growable(size_t initial_chunk_size) {\n")
	b.WriteString("    batt_arena a = {0};\n")
	b.WriteString("    a.active = 0;\n")
	b.WriteString("    a.growable = true;\n")
	b.WriteString("    a.chunk_size = initial_chunk_size > 0 ? initial_chunk_size : 4096;\n")
	b.WriteString("    return a;\n")
	b.WriteString("}\n\n")

	b.WriteString("static inline void batt_arena_destroy(batt_arena *arena) {\n")
	b.WriteString("    if (!arena->growable) { return; }\n")
	b.WriteString("    for (int i = 0; i < 2; i++) {\n")
	b.WriteString("        batt_arena_chunk *c = arena->lanes[i].head;\n")
	b.WriteString("        while (c != NULL) {\n")
	b.WriteString("            batt_arena_chunk *next = c->next;\n")
	b.WriteString("            free(c->base);\n")
	b.WriteString("            free(c);\n")
	b.WriteString("            c = next;\n")
	b.WriteString("        }\n")
	b.WriteString("        arena->lanes[i].head = NULL;\n")
	b.WriteString("        arena->lanes[i].cur = NULL;\n")
	b.WriteString("    }\n")
	b.WriteString("}\n\n")

	b.WriteString("static inline void *_batt_arena_alloc_lane(batt_arena *arena, int lane_idx, size_t size, size_t align) {\n")
	b.WriteString("    if (align == 0) { align = 1; }\n")
	b.WriteString("    batt_arena_lane *lane = &arena->lanes[lane_idx];\n")
	b.WriteString("    if (!arena->growable) {\n")
	b.WriteString("        size_t off = (lane->fixed_pos + (align - 1)) & ~(align - 1);\n")
	b.WriteString("        bool ok = (off >= lane->fixed_pos) && (size <= lane->fixed_cap) && (off <= lane->fixed_cap - size);\n")
	b.WriteString("#ifdef __CPROVER__\n")
	b.WriteString("        __CPROVER_assert(ok, \"arena out of memory\");\n")
	b.WriteString("#else\n")
	b.WriteString("        if (!ok) { abort(); }\n")
	b.WriteString("#endif\n")
	b.WriteString("        void *p = lane->fixed_base + off;\n")
	b.WriteString("        lane->fixed_pos = off + size;\n")
	b.WriteString("        return p;\n")
	b.WriteString("    }\n")
	b.WriteString("    while (lane->cur != NULL) {\n")
	b.WriteString("        size_t off = (lane->cur->pos + (align - 1)) & ~(align - 1);\n")
	b.WriteString("        if (off >= lane->cur->pos && size <= lane->cur->cap && off <= lane->cur->cap - size) {\n")
	b.WriteString("            void *p = lane->cur->base + off;\n")
	b.WriteString("            lane->cur->pos = off + size;\n")
	b.WriteString("            return p;\n")
	b.WriteString("        }\n")
	b.WriteString("        if (lane->cur->next == NULL) {\n")
	b.WriteString("            break;\n")
	b.WriteString("        }\n")
	b.WriteString("        lane->cur = lane->cur->next;\n")
	b.WriteString("    }\n")
	b.WriteString("    size_t cap = arena->chunk_size;\n")
	b.WriteString("    if (size + align > cap) { cap = size + align; }\n")
	b.WriteString("    batt_arena_chunk *chunk = (batt_arena_chunk *)malloc(sizeof(batt_arena_chunk));\n")
	b.WriteString("    uint8_t *base = (uint8_t *)malloc(cap);\n")
	b.WriteString("#ifdef __CPROVER__\n")
	b.WriteString("    __CPROVER_assert(chunk != NULL && base != NULL, \"arena out of memory\");\n")
	b.WriteString("#else\n")
	b.WriteString("    if (chunk == NULL || base == NULL) { abort(); }\n")
	b.WriteString("#endif\n")
	b.WriteString("    chunk->next = NULL;\n")
	b.WriteString("    chunk->base = base;\n")
	b.WriteString("    chunk->cap = cap;\n")
	b.WriteString("    chunk->pos = size;\n")
	b.WriteString("    if (lane->head == NULL) {\n")
	b.WriteString("        lane->head = chunk;\n")
	b.WriteString("    } else {\n")
	b.WriteString("        lane->cur->next = chunk;\n")
	b.WriteString("    }\n")
	b.WriteString("    lane->cur = chunk;\n")
	b.WriteString("    return base;\n")
	b.WriteString("}\n\n")

	b.WriteString("static inline void *batt_arena_alloc(batt_arena *arena, size_t size, size_t align) {\n")
	b.WriteString("    return _batt_arena_alloc_lane(arena, arena->active, size, align);\n")
	b.WriteString("}\n\n")

	b.WriteString("static inline void *batt_arena_keep_alloc(batt_arena *arena, size_t size, size_t align) {\n")
	b.WriteString("    return _batt_arena_alloc_lane(arena, 1 - arena->active, size, align);\n")
	b.WriteString("}\n\n")

	b.WriteString("#define BATT_ARENA_NEW(arena, T) ((T *)batt_arena_alloc((arena), sizeof(T), _Alignof(T)))\n")
	b.WriteString("#define BATT_ARENA_KEEP_NEW(arena, T) ((T *)batt_arena_keep_alloc((arena), sizeof(T), _Alignof(T)))\n\n")

	b.WriteString("static inline batt_text batt_arena_copy_text(batt_arena *arena, const void *src, size_t len) {\n")
	b.WriteString("    if (len == 0) { return BATT_TEXT(\"\"); }\n")
	b.WriteString("    uint8_t *dst = (uint8_t *)batt_arena_alloc(arena, len, 1);\n")
	b.WriteString("    memcpy(dst, src, len);\n")
	b.WriteString("    return (batt_text){ .ptr = dst, .len = len };\n")
	b.WriteString("}\n\n")

	b.WriteString("static inline batt_text batt_arena_keep_text(batt_arena *arena, const void *src, size_t len) {\n")
	b.WriteString("    if (len == 0) { return BATT_TEXT(\"\"); }\n")
	b.WriteString("    uint8_t *dst = (uint8_t *)batt_arena_keep_alloc(arena, len, 1);\n")
	b.WriteString("    memcpy(dst, src, len);\n")
	b.WriteString("    return (batt_text){ .ptr = dst, .len = len };\n")
	b.WriteString("}\n\n")

	b.WriteString("static inline batt_arena_mark batt_arena_enter(batt_arena *arena) {\n")
	b.WriteString("    int prev = arena->active;\n")
	b.WriteString("    int next = 1 - prev;\n")
	b.WriteString("    batt_arena_lane *lane = &arena->lanes[next];\n")
	b.WriteString("    batt_arena_mark m;\n")
	b.WriteString("    m.prev_active = prev;\n")
	b.WriteString("    m.cur = lane->cur;\n")
	b.WriteString("    m.pos = arena->growable ? (lane->cur != NULL ? lane->cur->pos : 0) : lane->fixed_pos;\n")
	b.WriteString("    arena->active = next;\n")
	b.WriteString("    return m;\n")
	b.WriteString("}\n\n")

	b.WriteString("static inline void batt_arena_leave(batt_arena *arena, batt_arena_mark mark) {\n")
	b.WriteString("    batt_arena_lane *lane = &arena->lanes[arena->active];\n")
	b.WriteString("    if (!arena->growable) {\n")
	b.WriteString("        lane->fixed_pos = mark.pos;\n")
	b.WriteString("    } else {\n")
	b.WriteString("        if (mark.cur != NULL) {\n")
	b.WriteString("            lane->cur = mark.cur;\n")
	b.WriteString("            lane->cur->pos = mark.pos;\n")
	b.WriteString("            for (batt_arena_chunk *c = lane->cur->next; c != NULL; c = c->next) {\n")
	b.WriteString("                c->pos = 0;\n")
	b.WriteString("            }\n")
	b.WriteString("        } else {\n")
	b.WriteString("            for (batt_arena_chunk *c = lane->head; c != NULL; c = c->next) {\n")
	b.WriteString("                c->pos = 0;\n")
	b.WriteString("            }\n")
	b.WriteString("            lane->cur = lane->head;\n")
	b.WriteString("        }\n")
	b.WriteString("    }\n")
	b.WriteString("    arena->active = mark.prev_active;\n")
	b.WriteString("}\n\n")

	for _, decl := range pf.Decls {
		switch d := decl.(type) {
		case *ast.OpaqueTypeDecl:
			fmt.Fprintf(&b, "typedef struct batt_%s batt_%s;\n", d.Name, d.Name)
		case *ast.EffectDecl:
			fmt.Fprintf(&b, "typedef struct batt_%s batt_%s;\n", d.Name, d.Name)
		case *ast.RefinedTypeDecl:
			fmt.Fprintf(&b, "typedef %s batt_%s;\n", cTypeName(d.BaseName), d.Name)
		case *ast.StructDecl:
			emitStructDef(&b, d)
		case *ast.EnumDecl:
			emitEnumDef(&b, d)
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

func typeHelperKey(t checker.Type) string {
	prefix := "val_"
	if t.IsPtr {
		if t.IsMut {
			prefix = "mutptr_"
		} else {
			prefix = "ptr_"
		}
	}
	return prefix + t.Named.Name
}

func (em *emitter) registerNewHelper(t checker.Type) string {
	// t is T* or mut T*; helper allocates T and returns T*
	key := t.Named.Name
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
		if t.IsPtr {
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
	for _, key := range em.helperOrder {
		t := em.newHelpers[key]
		baseCType := cTypeName(t.Named.Name)
		fmt.Fprintf(b, "static inline %s *_batt_new_%s(batt_arena *arena, %s val) {\n", baseCType, key, baseCType)
		if t.Named.Kind == checker.KindRefined {
			emitRefinementCheck(b, t.Named.Name, "val", true, "    ")
		}
		fmt.Fprintf(b, "    %s *p = (%s *)batt_arena_alloc(arena, sizeof(%s), _Alignof(%s));\n", baseCType, baseCType, baseCType, baseCType)
		b.WriteString("    *p = val;\n")
		b.WriteString("    return p;\n")
		b.WriteString("}\n\n")
	}
	for _, key := range em.keepOrder {
		t := em.keepHelpers[key]
		ct := cResolvedType(t)
		fmt.Fprintf(b, "static inline %s _batt_keep_%s(batt_arena *arena, %s val) {\n", ct, key, ct)
		if !t.ContainsArenaRef() {
			b.WriteString("    (void)arena;\n")
			b.WriteString("    return val;\n")
		} else if t.IsPtr {
			pointee := checker.Type{Named: t.Named}
			baseCType := cTypeName(t.Named.Name)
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
					fmt.Fprintf(b, "    case batt_%s_tag_%s:\n", u.Name, v.Name)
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

func (em *emitter) emitRefinedPredFunc(b *strings.Builder, d *ast.RefinedTypeDecl) {
	nt := em.prog.Types[d.Name]
	baseCType := cTypeName(d.BaseName)
	cond := em.emitExpr(d.Cond)
	if nt.Base != nil && nt.Base.Kind == checker.KindRefined {
		cond = fmt.Sprintf("(_batt_pred_%s(_batt_self) && (%s))", nt.Base.Name, cond)
	}
	b.WriteString("#ifdef __CPROVER__\n")
	fmt.Fprintf(b, "static inline bool _batt_pred_%s(%s _batt_self) {\n", d.Name, baseCType)
	fmt.Fprintf(b, "    return %s;\n", cond)
	b.WriteString("}\n")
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
	fmt.Fprintf(b, "static inline batt_%s _batt_make_%s(%s) {\n", nt.Name, nt.Name, strings.Join(params, ", "))
	for _, f := range nt.FieldList {
		if f.Type.IsRefined() {
			emitRefinementCheck(b, f.Type.Named.Name, f.Name, true, "    ")
		}
	}
	var inits []string
	for _, f := range nt.FieldList {
		inits = append(inits, fmt.Sprintf(".%s = %s", f.Name, f.Name))
	}
	fmt.Fprintf(b, "    return (batt_%s){ %s };\n", nt.Name, strings.Join(inits, ", "))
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
	return emitSourceWithMode(prog, headerName, false)
}

// EmitSourceModular emits C23 source where pure functions that have loops and contracts/refined return
// are replaced with contract summary stubs for modular CBMC verification of callers.
func EmitSourceModular(prog *checker.CheckedProgram, headerName string) string {
	return emitSourceWithMode(prog, headerName, true)
}

func HasLoopInvariant(stmts []ast.Stmt) bool {
	for _, st := range stmts {
		switch s := st.(type) {
		case *ast.WhileStmt:
			if len(s.Invariants) > 0 || HasLoopInvariant(s.Body.Stmts) {
				return true
			}
		case *ast.IfStmt:
			if HasLoopInvariant(s.Then.Stmts) {
				return true
			}
			if s.ElseIf != nil && HasLoopInvariant([]ast.Stmt{s.ElseIf}) {
				return true
			}
			if s.ElseBody != nil && HasLoopInvariant(s.ElseBody.Stmts) {
				return true
			}
		case *ast.MatchStmt:
			for _, arm := range s.Arms {
				if HasLoopInvariant(arm.Body.Stmts) {
					return true
				}
			}
		case *ast.ArenaStmt:
			if HasLoopInvariant(s.Body.Stmts) {
				return true
			}
		}
	}
	return false
}

func collectLoopAssignedVars(stmts []ast.Stmt, localDecls map[string]bool, assigned map[string]bool) {
	scopeDecls := map[string]bool{}
	for k, v := range localDecls {
		scopeDecls[k] = v
	}
	for _, st := range stmts {
		switch s := st.(type) {
		case *ast.LetStmt:
			scopeDecls[s.Name] = true
		case *ast.AssignStmt:
			if s.DerefExpr == nil && len(s.Target) > 0 {
				root := s.Target[0]
				if !scopeDecls[root] {
					assigned[root] = true
				}
			}
		case *ast.IfStmt:
			collectLoopAssignedVars(s.Then.Stmts, scopeDecls, assigned)
			if s.ElseIf != nil {
				collectLoopAssignedVars([]ast.Stmt{s.ElseIf}, scopeDecls, assigned)
			}
			if s.ElseBody != nil {
				collectLoopAssignedVars(s.ElseBody.Stmts, scopeDecls, assigned)
			}
		case *ast.WhileStmt:
			collectLoopAssignedVars(s.Body.Stmts, scopeDecls, assigned)
		case *ast.MatchStmt:
			for _, arm := range s.Arms {
				armDecls := map[string]bool{}
				for k, v := range scopeDecls {
					armDecls[k] = v
				}
				if arm.BindName != "" && arm.BindName != "_" {
					armDecls[arm.BindName] = true
				}
				collectLoopAssignedVars(arm.Body.Stmts, armDecls, assigned)
			}
		case *ast.ArenaStmt:
			collectLoopAssignedVars(s.Body.Stmts, scopeDecls, assigned)
		}
	}
}

func HasLoop(stmts []ast.Stmt) bool {
	for _, st := range stmts {
		switch s := st.(type) {
		case *ast.WhileStmt:
			return true
		case *ast.IfStmt:
			if HasLoop(s.Then.Stmts) {
				return true
			}
			if s.ElseIf != nil && HasLoop([]ast.Stmt{s.ElseIf}) {
				return true
			}
			if s.ElseBody != nil && HasLoop(s.ElseBody.Stmts) {
				return true
			}
		case *ast.MatchStmt:
			for _, arm := range s.Arms {
				if HasLoop(arm.Body.Stmts) {
					return true
				}
			}
		case *ast.ArenaStmt:
			if HasLoop(s.Body.Stmts) {
				return true
			}
		}
	}
	return false
}

func canSummarize(fi *checker.FuncInfo) bool {
	if fi.IsEntry || fi.Sig.HasSemi {
		return false
	}
	if !HasLoop(fi.Decl.Body.Stmts) {
		return false
	}
	if hasEnsures(fi) {
		return true
	}
	if fi.Sig.ReturnType != nil && fi.Sig.ReturnType.IsRefined() {
		return true
	}
	return false
}

func emitSourceWithMode(prog *checker.CheckedProgram, headerName string, modular bool) string {
	var b strings.Builder
	em := &emitter{
		prog:        prog,
		newHelpers:  map[string]checker.Type{},
		keepHelpers: map[string]checker.Type{},
	}
	fmt.Fprintf(&b, "#include %q\n\n", headerName)
	if modular {
		b.WriteString("#ifdef __CPROVER__\n")
		b.WriteString("extern bool nondet_bool(void);\n")
		b.WriteString("extern uint8_t nondet_uint8_t(void);\n")
		b.WriteString("extern int32_t nondet_int32_t(void);\n")
		b.WriteString("extern int64_t nondet_int64_t(void);\n")
		b.WriteString("#endif\n\n")
	}

	// Types declared in source file
	for _, d := range prog.Source.Types {
		fmt.Fprintf(&b, "typedef %s batt_%s;\n", cTypeName(d.BaseName), d.Name)
	}
	for _, d := range prog.Source.Structs {
		emitStructDef(&b, d)
	}
	for _, d := range prog.Source.Enums {
		emitEnumDef(&b, d)
	}
	if len(prog.Source.Types) > 0 || len(prog.Source.Structs) > 0 || len(prog.Source.Enums) > 0 {
		b.WriteString("\n")
	}

	// Refinement predicate helpers for platform & source refined types
	for _, decl := range prog.Platform.Decls {
		if d, ok := decl.(*ast.RefinedTypeDecl); ok {
			em.emitRefinedPredFunc(&b, d)
		}
	}
	for _, d := range prog.Source.Types {
		em.emitRefinedPredFunc(&b, d)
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
		params, _ := formatParams(opDecl.Sig, recv)
		argNames := formatArgNames(opDecl.Sig, "arena, self")
		retType := cReturnType(opDecl.Sig.ReturnType)
		fmt.Fprintf(&b, "static inline %s _batt_call_%s_%s(%s) {\n", retType, opDecl.TypeName, opDecl.Name, params)
		emitParamRefinementChecks(&b, opDecl.Sig, op.Sig, true, "    ")
		emitContractChecks(&b, em, opDecl.Contracts, false, true, opDecl.TypeName+"."+opDecl.Name)
		if opDecl.Sig.ReturnType == nil {
			fmt.Fprintf(&b, "    batt_%s_%s(%s);\n", opDecl.TypeName, opDecl.Name, argNames)
			emitContractChecks(&b, em, opDecl.Contracts, true, false, opDecl.TypeName+"."+opDecl.Name)
		} else {
			fmt.Fprintf(&b, "    %s _batt_result = batt_%s_%s(%s);\n", retType, opDecl.TypeName, opDecl.Name, argNames)
			if op.Sig.ReturnType.IsRefined() {
				emitRefinementCheck(&b, op.Sig.ReturnType.Named.Name, "_batt_result", false, "    ")
			}
			emitContractChecks(&b, em, opDecl.Contracts, true, false, opDecl.TypeName+"."+opDecl.Name)
			b.WriteString("    return _batt_result;\n")
		}
		b.WriteString("}\n\n")
	}

	// Forward declarations for internal (non-entry) functions
	hasForward := false
	for _, fn := range prog.Source.Funcs {
		fi := prog.Funcs[fn.Name]
		if fi.IsEntry {
			continue
		}
		params, _ := formatParams(fn.Sig, "batt_arena *arena")
		fmt.Fprintf(&b, "static %s batt_fn_%s(%s);\n", cReturnType(fn.Sig.ReturnType), fn.Name, params)
		hasForward = true
	}
	if hasForward {
		b.WriteString("\n")
	}

	// Contract / refinement call wrappers for source functions
	for _, fn := range prog.Source.Funcs {
		fi := prog.Funcs[fn.Name]
		if !em.funcNeedsCallWrapper(fi) {
			continue
		}
		params, _ := formatParams(fn.Sig, "batt_arena *arena")
		argNames := formatArgNames(fn.Sig, "arena")
		retType := cReturnType(fn.Sig.ReturnType)
		target := "batt_fn_" + fn.Name
		if fi.IsEntry {
			target = "batt_" + fn.Name
		}
		fmt.Fprintf(&b, "static inline %s _batt_call_fn_%s(%s) {\n", retType, fn.Name, params)
		emitParamRefinementChecks(&b, fn.Sig, fi.Sig, true, "    ")
		em.emitFuncRequires(&b, fi, true)
		if fn.Sig.ReturnType == nil {
			fmt.Fprintf(&b, "    %s(%s);\n", target, argNames)
		} else {
			fmt.Fprintf(&b, "    return %s(%s);\n", target, argNames)
		}
		b.WriteString("}\n\n")
	}

	// Function definitions (buffered so new/keep helpers can be emitted first)
	var funcBuf strings.Builder
	for i, fn := range prog.Source.Funcs {
		if i > 0 {
			funcBuf.WriteString("\n")
		}
		fi := prog.Funcs[fn.Name]
		em.curFunc = fi
		em.arenaMarks = nil
		em.loopArenaDepth = nil
		params, unused := formatParams(fn.Sig, "batt_arena *arena")
		if fi.IsEntry {
			fmt.Fprintf(&funcBuf, "%s batt_%s(%s) {\n", cReturnType(fn.Sig.ReturnType), fn.Name, params)
		} else {
			fmt.Fprintf(&funcBuf, "static %s batt_fn_%s(%s) {\n", cReturnType(fn.Sig.ReturnType), fn.Name, params)
		}
		funcBuf.WriteString("    (void)arena;\n")
		for _, u := range unused {
			fmt.Fprintf(&funcBuf, "    (void)%s;\n", u)
		}
		if modular && canSummarize(fi) {
			em.emitSummaryBody(&funcBuf, fi)
			funcBuf.WriteString("}\n")
			continue
		}
		emitParamRefinementChecks(&funcBuf, fn.Sig, fi.Sig, false, "    ")
		em.emitFuncRequires(&funcBuf, fi, false)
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

func emitRefinementCheck(b *strings.Builder, typeName, exprStr string, isAssert bool, indent string) {
	b.WriteString("#ifdef __CPROVER__\n")
	if isAssert {
		fmt.Fprintf(b, "%s__CPROVER_assert(_batt_pred_%s(%s), \"refinement failed: %s\");\n", indent, typeName, exprStr, typeName)
	} else {
		fmt.Fprintf(b, "%s__CPROVER_assume(_batt_pred_%s(%s));\n", indent, typeName, exprStr)
	}
	b.WriteString("#endif\n")
}

func emitParamRefinementChecks(b *strings.Builder, astSig ast.Signature, sig checker.ResolvedSig, isAssert bool, indent string) {
	for i, p := range astSig.PureParams {
		if p.Name == "_" {
			continue
		}
		if sig.PureParams[i].IsRefined() {
			emitRefinementCheck(b, sig.PureParams[i].Named.Name, p.Name, isAssert, indent)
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

func (em *emitter) emitFuncRequires(b *strings.Builder, fi *checker.FuncInfo, isAssert bool) {
	if fi.Entry != nil && len(fi.Entry.Decl.Contracts) > 0 {
		em.paramRename = buildParamRename(fi.Entry.Decl.Sig, fi.Decl.Sig)
		emitContractChecks(b, em, fi.Entry.Decl.Contracts, false, isAssert, fi.Decl.Name)
		em.paramRename = nil
	}
	emitContractChecks(b, em, fi.Decl.Contracts, false, isAssert, fi.Decl.Name)
}

func (em *emitter) emitFuncEnsures(b *strings.Builder, fi *checker.FuncInfo, indent string) {
	if fi.Entry != nil && len(fi.Entry.Decl.Contracts) > 0 {
		em.paramRename = buildParamRename(fi.Entry.Decl.Sig, fi.Decl.Sig)
		emitContractChecksIndented(b, em, fi.Entry.Decl.Contracts, true, true, fi.Decl.Name, indent)
		em.paramRename = nil
	}
	emitContractChecksIndented(b, em, fi.Decl.Contracts, true, true, fi.Decl.Name, indent)
}

func emitContractChecks(b *strings.Builder, em *emitter, contracts []ast.ContractClause, wantEnsures bool, isAssert bool, label string) {
	emitContractChecksIndented(b, em, contracts, wantEnsures, isAssert, label, "    ")
}

func emitContractChecksIndented(b *strings.Builder, em *emitter, contracts []ast.ContractClause, wantEnsures bool, isAssert bool, label string, indent string) {
	var matching []ast.ContractClause
	for _, cl := range contracts {
		if cl.IsEnsures == wantEnsures {
			matching = append(matching, cl)
		}
	}
	if len(matching) == 0 {
		return
	}
	b.WriteString("#ifdef __CPROVER__\n")
	kind := "requires"
	if wantEnsures {
		kind = "ensures"
	}
	for _, cl := range matching {
		cond := em.emitExpr(cl.Cond)
		if isAssert {
			fmt.Fprintf(b, "%s__CPROVER_assert((%s), \"%s failed: %s\");\n", indent, cond, kind, label)
		} else {
			fmt.Fprintf(b, "%s__CPROVER_assume((%s));\n", indent, cond)
		}
	}
	b.WriteString("#endif\n")
}

func (em *emitter) emitStmt(b *strings.Builder, stmt ast.Stmt, indent string) {
	switch s := stmt.(type) {
	case *ast.LetStmt:
		t := em.prog.LetTypes[s]
		fmt.Fprintf(b, "%s%s %s = %s;\n", indent, cResolvedType(t), s.Name, em.emitExpr(s.Value))
		if t.IsRefined() {
			emitRefinementCheck(b, t.Named.Name, s.Name, true, indent)
		}

	case *ast.AssignStmt:
		t := em.prog.AssignTypes[s]
		var lhs string
		if s.DerefExpr != nil {
			lhs = "(*" + em.emitExpr(s.DerefExpr) + ")"
		} else {
			lhs = strings.Join(s.Target, ".")
		}
		fmt.Fprintf(b, "%s%s = %s;\n", indent, lhs, em.emitExpr(s.Value))
		if t.IsRefined() {
			emitRefinementCheck(b, t.Named.Name, lhs, true, indent)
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
		if len(s.Invariants) == 0 {
			fmt.Fprintf(b, "%swhile (%s) {\n", indent, em.emitCond(s.Cond))
		} else {
			fmt.Fprintf(b, "%swhile (%s)\n", indent, em.emitCond(s.Cond))
			b.WriteString("#ifdef __CPROVER__\n")
			assigned := map[string]bool{}
			collectLoopAssignedVars(s.Body.Stmts, map[string]bool{}, assigned)
			if len(assigned) > 0 {
				var vars []string
				for v := range assigned {
					vars = append(vars, v)
				}
				sort.Strings(vars)
				fmt.Fprintf(b, "%s    __CPROVER_assigns(%s)\n", indent, strings.Join(vars, ", "))
			}
			for _, inv := range s.Invariants {
				fmt.Fprintf(b, "%s    __CPROVER_loop_invariant((%s))\n", indent, em.emitExpr(inv))
			}
			b.WriteString("#endif\n")
			fmt.Fprintf(b, "%s{\n", indent)
		}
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
				fmt.Fprintf(b, "%scase batt_%s_%s: {\n", indent, arm.TypeName, arm.ItemName)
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
			fmt.Fprintf(b, "%s    batt_%s %s = %s;\n", indent, enumType.Name, tmp, em.emitExpr(s.Target))
			fmt.Fprintf(b, "%s    switch (%s.tag) {\n", indent, tmp)
			for _, arm := range s.Arms {
				vi := enumType.Variants[arm.ItemName]
				fmt.Fprintf(b, "%s    case batt_%s_tag_%s: {\n", indent, arm.TypeName, arm.ItemName)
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
			retType := cReturnType(em.curFunc.Decl.Sig.ReturnType)
			fmt.Fprintf(b, "%s{\n", indent)
			fmt.Fprintf(b, "%s    %s _batt_result = %s;\n", indent, retType, em.emitExpr(s.Value))
			if em.curFunc.Sig.ReturnType != nil && em.curFunc.Sig.ReturnType.IsRefined() {
				emitRefinementCheck(b, em.curFunc.Sig.ReturnType.Named.Name, "_batt_result", true, indent+"    ")
			}
			if hasEnsures(em.curFunc) {
				em.emitFuncEnsures(b, em.curFunc, indent+"    ")
			}
			for i := len(em.arenaMarks) - 1; i >= 0; i-- {
				fmt.Fprintf(b, "%s    batt_arena_leave(arena, %s);\n", indent, em.arenaMarks[i])
			}
			fmt.Fprintf(b, "%s    return _batt_result;\n", indent)
			fmt.Fprintf(b, "%s}\n", indent)
		} else {
			fmt.Fprintf(b, "%sreturn %s;\n", indent, em.emitExpr(s.Value))
		}
	}
}

func (em *emitter) emitElseIf(b *strings.Builder, s *ast.IfStmt, indent string) {
	fmt.Fprintf(b, "if (%s) {\n", em.emitCond(s.Cond))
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
		nt := em.prog.Types[e.TypeName]
		valByName := map[string]string{}
		for _, f := range e.Fields {
			valByName[f.Name] = em.emitExpr(f.Value)
		}
		if em.structHasRefinedField(nt) {
			var args []string
			for _, f := range nt.FieldList {
				args = append(args, valByName[f.Name])
			}
			return fmt.Sprintf("_batt_make_%s(%s)", nt.Name, strings.Join(args, ", "))
		}
		var inits []string
		for _, f := range nt.FieldList {
			inits = append(inits, fmt.Sprintf(".%s = %s", f.Name, valByName[f.Name]))
		}
		return fmt.Sprintf("((batt_%s){ %s })", nt.Name, strings.Join(inits, ", "))
	case *ast.ParenExpr:
		return "(" + em.emitExpr(e.Expr) + ")"
	case *ast.NewExpr:
		t := em.prog.ExprTypes[e]
		helper := em.registerNewHelper(t)
		return fmt.Sprintf("%s(arena, %s)", helper, em.emitExpr(e.Expr))
	case *ast.KeepExpr:
		t := em.prog.ExprTypes[e]
		helper := em.registerKeepHelper(t)
		return fmt.Sprintf("%s(arena, %s)", helper, em.emitExpr(e.Expr))
	case *ast.DerefExpr:
		return "(*" + em.emitExpr(e.Expr) + ")"
	case *ast.UnaryExpr:
		switch e.Op {
		case token.MINUS:
			return "(-(" + em.emitExpr(e.Expr) + "))"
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
		return fmt.Sprintf("(%s %s %s)", em.emitExpr(e.Left), e.Op.String(), em.emitExpr(e.Right))
	case *ast.SelectorExpr:
		if sel, ok := em.prog.Selectors[e]; ok {
			if sel.IsEnumValue {
				return fmt.Sprintf("batt_%s_%s", sel.EnumType.Name, sel.EnumName)
			}
			if sel.IsTaggedValue {
				return fmt.Sprintf("((batt_%s){ .tag = batt_%s_tag_%s })", sel.EnumType.Name, sel.EnumType.Name, sel.EnumName)
			}
			if sel.IsField {
				if sel.Arrow {
					return fmt.Sprintf("%s->%s", em.emitExpr(e.X), sel.Field.Name)
				}
				return fmt.Sprintf("%s.%s", em.emitExpr(e.X), sel.Field.Name)
			}
		}
		return em.emitExpr(e.X) + "." + e.Name
	case *ast.CallExpr:
		res := em.prog.Calls[e]
		if res.Kind == checker.CallVariant {
			return fmt.Sprintf("((batt_%s){ .tag = batt_%s_tag_%s, .data = { .%s = %s } })",
				res.EnumType.Name, res.EnumType.Name, res.Variant.Name, res.Variant.Name, em.emitExpr(e.PureArgs[0].Expr))
		}
		var args []string
		if res.Kind == checker.CallOp {
			if res.Op.IsBuiltin {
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
			args = append(args, "arena")
		}
		for _, a := range e.EffectArgs {
			args = append(args, em.emitExpr(a.Expr))
		}
		for _, a := range e.PureArgs {
			args = append(args, em.emitExpr(a.Expr))
		}
		var callee string
		if res.Kind == checker.CallOp {
			if res.Op.IsBuiltin {
				callee = fmt.Sprintf("batt_%s_%s", res.Op.Owner.Name, res.Op.Name)
			} else if res.Op.Decl != nil && em.opNeedsWrapper(res.Op.Decl, res.Op) {
				callee = fmt.Sprintf("_batt_call_%s_%s", res.Op.Owner.Name, res.Op.Name)
			} else {
				callee = fmt.Sprintf("batt_%s_%s", res.Op.Owner.Name, res.Op.Name)
			}
		} else if em.funcNeedsCallWrapper(res.Func) {
			callee = "_batt_call_fn_" + res.Func.Decl.Name
		} else if res.Func.IsEntry {
			callee = "batt_" + res.Func.Decl.Name
		} else {
			callee = "batt_fn_" + res.Func.Decl.Name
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

func (em *emitter) emitSummaryBody(b *strings.Builder, fi *checker.FuncInfo) {
	if fi.Sig.ReturnType == nil {
		for _, p := range fi.Decl.Sig.PureParams {
			if p.Name != "_" {
				fmt.Fprintf(b, "    (void)%s;\n", p.Name)
			}
		}
		return
	}
	rt := *fi.Sig.ReturnType
	emitNondetInit(b, em.prog, rt, "_batt_result", "ret", "    ")
	if rt.IsRefined() {
		emitRefinementCheck(b, rt.Named.Name, "_batt_result", false, "    ")
	}
	if rt.Named != nil && rt.Named.Underlying().Kind == checker.KindStruct {
		st := rt.Named.Underlying()
		for _, f := range st.FieldList {
			if f.Type.IsRefined() {
				emitRefinementCheck(b, f.Type.Named.Name, "_batt_result."+f.Name, false, "    ")
			}
		}
	}
	emitContractChecksIndented(b, em, fi.Decl.Contracts, true, false, fi.Decl.Name, "    ")
	b.WriteString("    return _batt_result;\n")
}

func emitNondetInit(b *strings.Builder, prog *checker.CheckedProgram, pt checker.Type, varName, suffix, indent string) {
	if pt.IsPtr {
		pointee := checker.Type{Named: pt.Named}
		valName := varName + "_val"
		emitNondetInit(b, prog, pointee, valName, suffix+"_pt", indent)
		if pointee.IsRefined() {
			fmt.Fprintf(b, "%s__CPROVER_assume(_batt_pred_%s(%s));\n", indent, pointee.Named.Name, valName)
		}
		fmt.Fprintf(b, "%s%s %s = &%s;\n", indent, cResolvedType(pt), varName, valName)
		return
	}
	u := pt.Named.Underlying()
	switch u.Kind {
	case checker.KindBool:
		fmt.Fprintf(b, "%s%s %s = nondet_bool();\n", indent, cResolvedType(pt), varName)
	case checker.KindU8:
		fmt.Fprintf(b, "%s%s %s = nondet_uint8_t();\n", indent, cResolvedType(pt), varName)
	case checker.KindI64:
		fmt.Fprintf(b, "%s%s %s = nondet_int64_t();\n", indent, cResolvedType(pt), varName)
	case checker.KindEnum:
		fmt.Fprintf(b, "%sint32_t raw_%s = nondet_int32_t();\n", indent, suffix)
		var conds []string
		for _, item := range u.EnumDecl.Items {
			conds = append(conds, fmt.Sprintf("raw_%s == batt_%s_%s", suffix, u.Name, item.Name))
		}
		if len(conds) > 0 {
			fmt.Fprintf(b, "%s__CPROVER_assume(%s);\n", indent, strings.Join(conds, " || "))
		}
		fmt.Fprintf(b, "%s%s %s = (%s)raw_%s;\n", indent, cResolvedType(pt), varName, cResolvedType(pt), suffix)
	case checker.KindTaggedEnum:
		fmt.Fprintf(b, "%sint32_t tag_%s = nondet_int32_t();\n", indent, suffix)
		var conds []string
		for _, vi := range u.VariantList {
			conds = append(conds, fmt.Sprintf("tag_%s == batt_%s_tag_%s", suffix, u.Name, vi.Name))
		}
		if len(conds) > 0 {
			fmt.Fprintf(b, "%s__CPROVER_assume(%s);\n", indent, strings.Join(conds, " || "))
		}
		fmt.Fprintf(b, "%s%s %s = {0};\n", indent, cResolvedType(pt), varName)
		fmt.Fprintf(b, "%s%s.tag = (batt_%s_tag)tag_%s;\n", indent, varName, u.Name, suffix)
		if u.HasAnyPayload() {
			for _, vi := range u.VariantList {
				if vi.Payload != nil {
					fmt.Fprintf(b, "%sif (%s.tag == batt_%s_tag_%s) {\n", indent, varName, u.Name, vi.Name)
					emitNondetInit(b, prog, *vi.Payload, fmt.Sprintf("pay_%s_%s", suffix, vi.Name), suffix+"_"+vi.Name, indent+"    ")
					fmt.Fprintf(b, "%s    %s.data.%s = pay_%s_%s;\n", indent, varName, vi.Name, suffix, vi.Name)
					fmt.Fprintf(b, "%s}\n", indent)
				}
			}
		}
	case checker.KindStruct:
		fmt.Fprintf(b, "%s%s %s;\n", indent, cResolvedType(pt), varName)
		for _, f := range u.FieldList {
			fv := fmt.Sprintf("f_%s_%s", suffix, f.Name)
			emitNondetInit(b, prog, f.Type, fv, suffix+"_"+f.Name, indent)
			if f.Type.IsRefined() {
				fmt.Fprintf(b, "%s__CPROVER_assume(_batt_pred_%s(%s));\n", indent, f.Type.Named.Name, fv)
			}
			fmt.Fprintf(b, "%s%s.%s = %s;\n", indent, varName, f.Name, fv)
		}
	case checker.KindText:
		b.WriteString("#ifdef BATT_VERIFY_CI\n")
		fmt.Fprintf(b, "%suint8_t buf_%s[4];\n", indent, suffix)
		fmt.Fprintf(b, "%sfor (size_t k_%s = 0; k_%s < 4; k_%s++) { buf_%s[k_%s] = nondet_uint8_t(); }\n", indent, suffix, suffix, suffix, suffix, suffix)
		fmt.Fprintf(b, "%sint64_t len_%s = nondet_int64_t();\n", indent, suffix)
		fmt.Fprintf(b, "%s__CPROVER_assume(len_%s >= 0 && len_%s <= 4);\n", indent, suffix, suffix)
		b.WriteString("#else\n")
		fmt.Fprintf(b, "%suint8_t buf_%s[2];\n", indent, suffix)
		fmt.Fprintf(b, "%sfor (size_t k_%s = 0; k_%s < 2; k_%s++) { buf_%s[k_%s] = nondet_uint8_t(); }\n", indent, suffix, suffix, suffix, suffix, suffix)
		fmt.Fprintf(b, "%sint64_t len_%s = nondet_int64_t();\n", indent, suffix)
		fmt.Fprintf(b, "%s__CPROVER_assume(len_%s >= 0 && len_%s <= 2);\n", indent, suffix, suffix)
		b.WriteString("#endif\n")
		fmt.Fprintf(b, "%s%s %s = { .ptr = buf_%s, .len = (size_t)len_%s };\n", indent, cResolvedType(pt), varName, suffix, suffix)
	default:
		fmt.Fprintf(b, "%s%s %s = {0};\n", indent, cResolvedType(pt), varName)
	}
}

// EmitPureHarness appends a CBMC verification harness for a pure function.
func EmitPureHarness(prog *checker.CheckedProgram, fn *ast.FuncDecl) string {
	var b strings.Builder
	fi := prog.Funcs[fn.Name]
	b.WriteString("\nextern bool nondet_bool(void);\n")
	b.WriteString("extern uint8_t nondet_uint8_t(void);\n")
	b.WriteString("extern int32_t nondet_int32_t(void);\n")
	b.WriteString("extern int64_t nondet_int64_t(void);\n")
	fmt.Fprintf(&b, "void batt_verify_%s(void) {\n", fn.Name)
	b.WriteString("    uint8_t _batt_arena_buf[128];\n")
	b.WriteString("    batt_arena _batt_arena = batt_arena_init_fixed(_batt_arena_buf, sizeof(_batt_arena_buf));\n")
	callArgs := []string{"&_batt_arena"}
	for i, pt := range fi.Sig.PureParams {
		argName := fmt.Sprintf("arg_%d", i)
		emitNondetInit(&b, prog, pt, argName, fmt.Sprintf("%d", i), "    ")
		if pt.IsRefined() {
			fmt.Fprintf(&b, "    __CPROVER_assume(_batt_pred_%s(%s));\n", pt.Named.Name, argName)
		}
		callArgs = append(callArgs, argName)
	}
	callee := "batt_fn_" + fn.Name
	if fi.IsEntry {
		callee = "batt_" + fn.Name
	}
	if fi.Sig.ReturnType == nil {
		fmt.Fprintf(&b, "    %s(%s);\n", callee, strings.Join(callArgs, ", "))
	} else {
		fmt.Fprintf(&b, "    %s _ret = %s(%s);\n", cResolvedType(*fi.Sig.ReturnType), callee, strings.Join(callArgs, ", "))
		b.WriteString("    (void)_ret;\n")
	}
	b.WriteString("}\n")
	return b.String()
}
