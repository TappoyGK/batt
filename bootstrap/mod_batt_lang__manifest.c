#include "_batt_plat.h"
#include "mod_batt_lang__manifest.h"
#include "mod_util__diag.h"
#include "mod_util__strbuf.h"
#include "mod_util__toml.h"
#include "mod_util__list__T_text.h"

typedef struct batt_m_batt_lang__manifest_PackageGraph batt_m_batt_lang__manifest_PackageGraph;
BATT_DECLARE_SLICE(m_batt_lang__manifest_PackageGraph, batt_m_batt_lang__manifest_PackageGraph)
struct batt_m_batt_lang__manifest_PackageGraph {
    batt_m_batt_lang__manifest_Manifest root_pkg;
    bool has_plat;
    batt_m_batt_lang__manifest_Manifest plat_pkg;
    batt_slice_m_batt_lang__manifest_Manifest pkgs;
};

#ifndef _BATT_OPT_i64
#define _BATT_OPT_i64
typedef struct batt_opt_i64 { bool ok; int64_t value; } batt_opt_i64;
#endif

#ifndef _BATT_OP_new_empty_m_batt_lang__manifest_DepEntry
#define _BATT_OP_new_empty_m_batt_lang__manifest_DepEntry
BATT_DEFINE_NEW_SLICE_EMPTY(m_batt_lang__manifest_DepEntry, batt_m_batt_lang__manifest_DepEntry)
#endif
#ifndef _BATT_OP_as_ro_m_batt_lang__manifest_DepEntry
#define _BATT_OP_as_ro_m_batt_lang__manifest_DepEntry
BATT_DEFINE_SLICE_AS_RO(m_batt_lang__manifest_DepEntry, batt_m_batt_lang__manifest_DepEntry)
#endif
#ifndef _BATT_OP_new_empty_m_batt_lang__manifest_OsBuildEntry
#define _BATT_OP_new_empty_m_batt_lang__manifest_OsBuildEntry
BATT_DEFINE_NEW_SLICE_EMPTY(m_batt_lang__manifest_OsBuildEntry, batt_m_batt_lang__manifest_OsBuildEntry)
#endif
#ifndef _BATT_OP_as_ro_m_batt_lang__manifest_OsBuildEntry
#define _BATT_OP_as_ro_m_batt_lang__manifest_OsBuildEntry
BATT_DEFINE_SLICE_AS_RO(m_batt_lang__manifest_OsBuildEntry, batt_m_batt_lang__manifest_OsBuildEntry)
#endif
#ifndef _BATT_OP_new_cap_m_batt_lang__manifest_DepEntry
#define _BATT_OP_new_cap_m_batt_lang__manifest_DepEntry
BATT_DEFINE_NEW_SLICE_CAP(m_batt_lang__manifest_DepEntry, batt_m_batt_lang__manifest_DepEntry)
#endif
#ifndef _BATT_OP_new_cap_m_batt_lang__manifest_OsBuildEntry
#define _BATT_OP_new_cap_m_batt_lang__manifest_OsBuildEntry
BATT_DEFINE_NEW_SLICE_CAP(m_batt_lang__manifest_OsBuildEntry, batt_m_batt_lang__manifest_OsBuildEntry)
#endif
#ifndef _BATT_OP_mut_push_m_batt_lang__manifest_DepEntry
#define _BATT_OP_mut_push_m_batt_lang__manifest_DepEntry
BATT_DEFINE_MUT_SLICE_PUSH(m_batt_lang__manifest_DepEntry, batt_m_batt_lang__manifest_DepEntry)
#endif
#ifndef _BATT_OP_mut_push_m_batt_lang__manifest_OsBuildEntry
#define _BATT_OP_mut_push_m_batt_lang__manifest_OsBuildEntry
BATT_DEFINE_MUT_SLICE_PUSH(m_batt_lang__manifest_OsBuildEntry, batt_m_batt_lang__manifest_OsBuildEntry)
#endif
#ifndef _BATT_OP_mut_get_m_batt_lang__manifest_OsBuildEntry
#define _BATT_OP_mut_get_m_batt_lang__manifest_OsBuildEntry
BATT_DEFINE_MUT_SLICE_GET(m_batt_lang__manifest_OsBuildEntry, batt_m_batt_lang__manifest_OsBuildEntry)
#endif
#ifndef _BATT_OP_mut_set_m_batt_lang__manifest_OsBuildEntry
#define _BATT_OP_mut_set_m_batt_lang__manifest_OsBuildEntry
BATT_DEFINE_MUT_SLICE_SET(m_batt_lang__manifest_OsBuildEntry, batt_m_batt_lang__manifest_OsBuildEntry)
#endif
#ifndef _BATT_OP_get_m_batt_lang__manifest_Manifest
#define _BATT_OP_get_m_batt_lang__manifest_Manifest
BATT_DEFINE_SLICE_GET(m_batt_lang__manifest_Manifest, batt_m_batt_lang__manifest_Manifest)
#endif
#ifndef _BATT_OP_sub_m_batt_lang__manifest_Manifest
#define _BATT_OP_sub_m_batt_lang__manifest_Manifest
BATT_DEFINE_SLICE_SUB(m_batt_lang__manifest_Manifest, batt_m_batt_lang__manifest_Manifest)
#endif

static batt_m_batt_lang__manifest_BuildConfig batt_m_batt_lang__manifest_fn_empty_build_config(batt_arena *arena);
static batt_m_util__diag_Diag batt_m_batt_lang__manifest_BuildConfig_apply_key(batt_arena *arena, batt_m_batt_lang__manifest_BuildConfig *self, batt_text filename, int64_t line, batt_text key, batt_m_util__toml_Value val);
static batt_opt_i64 batt_m_batt_lang__manifest_fn_find_pkg_idx(batt_arena *arena, batt_slice_m_batt_lang__manifest_Manifest pkgs, int64_t cnt, batt_text name);

static inline batt_m_batt_lang__manifest_PackageGraph *_batt_new_m_batt_lang__manifest_PackageGraph(batt_arena *arena, batt_m_batt_lang__manifest_PackageGraph val) {
    batt_m_batt_lang__manifest_PackageGraph *p = BATT_ARENA_NEW(arena, batt_m_batt_lang__manifest_PackageGraph);
    *p = val;
    return p;
}

static batt_m_batt_lang__manifest_PackageGraph _batt_keep_m_batt_lang__manifest_PackageGraph(batt_arena *arena, batt_keep_map *map, batt_m_batt_lang__manifest_PackageGraph val);
static batt_m_batt_lang__manifest_Manifest _batt_keep_m_batt_lang__manifest_Manifest(batt_arena *arena, batt_keep_map *map, batt_m_batt_lang__manifest_Manifest val);
static batt_text _batt_keep_text(batt_arena *arena, batt_keep_map *map, batt_text val);
static batt_m_batt_lang__manifest_PackageKind _batt_keep_m_batt_lang__manifest_PackageKind(batt_arena *arena, batt_keep_map *map, batt_m_batt_lang__manifest_PackageKind val);
static batt_slice_text _batt_keep_slice_text(batt_arena *arena, batt_keep_map *map, batt_slice_text val);
static batt_slice_m_batt_lang__manifest_DepEntry _batt_keep_slice_m_batt_lang__manifest_DepEntry(batt_arena *arena, batt_keep_map *map, batt_slice_m_batt_lang__manifest_DepEntry val);
static batt_m_batt_lang__manifest_DepEntry _batt_keep_m_batt_lang__manifest_DepEntry(batt_arena *arena, batt_keep_map *map, batt_m_batt_lang__manifest_DepEntry val);
static batt_m_batt_lang__manifest_BuildConfig _batt_keep_m_batt_lang__manifest_BuildConfig(batt_arena *arena, batt_keep_map *map, batt_m_batt_lang__manifest_BuildConfig val);
static batt_slice_m_batt_lang__manifest_OsBuildEntry _batt_keep_slice_m_batt_lang__manifest_OsBuildEntry(batt_arena *arena, batt_keep_map *map, batt_slice_m_batt_lang__manifest_OsBuildEntry val);
static batt_m_batt_lang__manifest_OsBuildEntry _batt_keep_m_batt_lang__manifest_OsBuildEntry(batt_arena *arena, batt_keep_map *map, batt_m_batt_lang__manifest_OsBuildEntry val);
static bool _batt_keep_bool(batt_arena *arena, batt_keep_map *map, bool val);
static batt_slice_m_batt_lang__manifest_Manifest _batt_keep_slice_m_batt_lang__manifest_Manifest(batt_arena *arena, batt_keep_map *map, batt_slice_m_batt_lang__manifest_Manifest val);

static batt_m_batt_lang__manifest_PackageGraph _batt_keep_m_batt_lang__manifest_PackageGraph(batt_arena *arena, batt_keep_map *map, batt_m_batt_lang__manifest_PackageGraph val) {
    return (batt_m_batt_lang__manifest_PackageGraph){
        .root_pkg = _batt_keep_m_batt_lang__manifest_Manifest(arena, map, val.root_pkg),
        .has_plat = _batt_keep_bool(arena, map, val.has_plat),
        .plat_pkg = _batt_keep_m_batt_lang__manifest_Manifest(arena, map, val.plat_pkg),
        .pkgs = _batt_keep_slice_m_batt_lang__manifest_Manifest(arena, map, val.pkgs),
    };
}

static batt_m_batt_lang__manifest_Manifest _batt_keep_m_batt_lang__manifest_Manifest(batt_arena *arena, batt_keep_map *map, batt_m_batt_lang__manifest_Manifest val) {
    return (batt_m_batt_lang__manifest_Manifest){
        .dir = _batt_keep_text(arena, map, val.dir),
        .name = _batt_keep_text(arena, map, val.name),
        .version = _batt_keep_text(arena, map, val.version),
        .kind = _batt_keep_m_batt_lang__manifest_PackageKind(arena, map, val.kind),
        .entry_file = _batt_keep_text(arena, map, val.entry_file),
        .platform_name = _batt_keep_text(arena, map, val.platform_name),
        .def_file = _batt_keep_text(arena, map, val.def_file),
        .impl_files = _batt_keep_slice_text(arena, map, val.impl_files),
        .mock_files = _batt_keep_slice_text(arena, map, val.mock_files),
        .deps = _batt_keep_slice_m_batt_lang__manifest_DepEntry(arena, map, val.deps),
        .build = _batt_keep_m_batt_lang__manifest_BuildConfig(arena, map, val.build),
        .build_os = _batt_keep_slice_m_batt_lang__manifest_OsBuildEntry(arena, map, val.build_os),
    };
}

static batt_text _batt_keep_text(batt_arena *arena, batt_keep_map *map, batt_text val) {
    return batt_arena_keep_text_mapped(arena, map, val);
}

static batt_m_batt_lang__manifest_PackageKind _batt_keep_m_batt_lang__manifest_PackageKind(batt_arena *, batt_keep_map *, batt_m_batt_lang__manifest_PackageKind val) {
    return val;
}

static batt_slice_text _batt_keep_slice_text(batt_arena *arena, batt_keep_map *map, batt_slice_text val) {
    if (!batt_arena_in_active_lane(arena, val)) { return val; }
    void *existing_hdr = batt_keep_map_get(map, val, 0);
    if (existing_hdr != nullptr) { return (batt_slice_text)existing_hdr; }
    batt_slice_hdr_text *nh = BATT_ARENA_KEEP_NEW(arena, batt_slice_hdr_text);
    batt_keep_map_put(arena, map, val, 0, nh);
    if (val->cap == 0 || val->ptr == nullptr) {
        *nh = (batt_slice_hdr_text){ .ptr = nullptr, .len = 0, .cap = 0 };
        return nh;
    }
    if (!batt_arena_in_active_lane(arena, val->ptr)) {
        *nh = (batt_slice_hdr_text){ .ptr = val->ptr, .len = val->len, .cap = val->cap };
        return nh;
    }
    const batt_slice_span *sp = batt_arena_find_slice_span(arena, val->ptr);
    const batt_text *base = val->ptr;
    size_t full_cap = val->cap;
    size_t off = 0;
    if (sp != nullptr) {
        base = (const batt_text *)sp->base;
        full_cap = sp->size / sizeof(batt_text);
        off = (size_t)(val->ptr - base);
    }
    void *existing = batt_keep_map_get(map, base, full_cap);
    batt_text *p = nullptr;
    if (existing != nullptr) {
        p = (batt_text *)existing;
    } else {
        size_t bytes = full_cap * sizeof(batt_text);
        p = (batt_text *)batt_arena_keep_alloc(arena, bytes, alignof(batt_text));
        memset(p, 0, bytes);
        batt_arena_record_keep_slice_span(arena, p, bytes);
        batt_keep_map_put(arena, map, base, full_cap, p);
    }
    for (size_t i = 0; i < val->len; i++) {
        p[off + i] = _batt_keep_text(arena, map, val->ptr[i]);
    }
    *nh = (batt_slice_hdr_text){ .ptr = p + off, .len = val->len, .cap = val->cap };
    return nh;
}

static batt_slice_m_batt_lang__manifest_DepEntry _batt_keep_slice_m_batt_lang__manifest_DepEntry(batt_arena *arena, batt_keep_map *map, batt_slice_m_batt_lang__manifest_DepEntry val) {
    if (!batt_arena_in_active_lane(arena, val)) { return val; }
    void *existing_hdr = batt_keep_map_get(map, val, 0);
    if (existing_hdr != nullptr) { return (batt_slice_m_batt_lang__manifest_DepEntry)existing_hdr; }
    batt_slice_hdr_m_batt_lang__manifest_DepEntry *nh = BATT_ARENA_KEEP_NEW(arena, batt_slice_hdr_m_batt_lang__manifest_DepEntry);
    batt_keep_map_put(arena, map, val, 0, nh);
    if (val->cap == 0 || val->ptr == nullptr) {
        *nh = (batt_slice_hdr_m_batt_lang__manifest_DepEntry){ .ptr = nullptr, .len = 0, .cap = 0 };
        return nh;
    }
    if (!batt_arena_in_active_lane(arena, val->ptr)) {
        *nh = (batt_slice_hdr_m_batt_lang__manifest_DepEntry){ .ptr = val->ptr, .len = val->len, .cap = val->cap };
        return nh;
    }
    const batt_slice_span *sp = batt_arena_find_slice_span(arena, val->ptr);
    const batt_m_batt_lang__manifest_DepEntry *base = val->ptr;
    size_t full_cap = val->cap;
    size_t off = 0;
    if (sp != nullptr) {
        base = (const batt_m_batt_lang__manifest_DepEntry *)sp->base;
        full_cap = sp->size / sizeof(batt_m_batt_lang__manifest_DepEntry);
        off = (size_t)(val->ptr - base);
    }
    void *existing = batt_keep_map_get(map, base, full_cap);
    batt_m_batt_lang__manifest_DepEntry *p = nullptr;
    if (existing != nullptr) {
        p = (batt_m_batt_lang__manifest_DepEntry *)existing;
    } else {
        size_t bytes = full_cap * sizeof(batt_m_batt_lang__manifest_DepEntry);
        p = (batt_m_batt_lang__manifest_DepEntry *)batt_arena_keep_alloc(arena, bytes, alignof(batt_m_batt_lang__manifest_DepEntry));
        memset(p, 0, bytes);
        batt_arena_record_keep_slice_span(arena, p, bytes);
        batt_keep_map_put(arena, map, base, full_cap, p);
    }
    for (size_t i = 0; i < val->len; i++) {
        p[off + i] = _batt_keep_m_batt_lang__manifest_DepEntry(arena, map, val->ptr[i]);
    }
    *nh = (batt_slice_hdr_m_batt_lang__manifest_DepEntry){ .ptr = p + off, .len = val->len, .cap = val->cap };
    return nh;
}

static batt_m_batt_lang__manifest_DepEntry _batt_keep_m_batt_lang__manifest_DepEntry(batt_arena *arena, batt_keep_map *map, batt_m_batt_lang__manifest_DepEntry val) {
    return (batt_m_batt_lang__manifest_DepEntry){
        .name = _batt_keep_text(arena, map, val.name),
        .path = _batt_keep_text(arena, map, val.path),
    };
}

static batt_m_batt_lang__manifest_BuildConfig _batt_keep_m_batt_lang__manifest_BuildConfig(batt_arena *arena, batt_keep_map *map, batt_m_batt_lang__manifest_BuildConfig val) {
    return (batt_m_batt_lang__manifest_BuildConfig){
        .pkg_config = _batt_keep_slice_text(arena, map, val.pkg_config),
        .cflags = _batt_keep_slice_text(arena, map, val.cflags),
        .ldflags = _batt_keep_slice_text(arena, map, val.ldflags),
    };
}

static batt_slice_m_batt_lang__manifest_OsBuildEntry _batt_keep_slice_m_batt_lang__manifest_OsBuildEntry(batt_arena *arena, batt_keep_map *map, batt_slice_m_batt_lang__manifest_OsBuildEntry val) {
    if (!batt_arena_in_active_lane(arena, val)) { return val; }
    void *existing_hdr = batt_keep_map_get(map, val, 0);
    if (existing_hdr != nullptr) { return (batt_slice_m_batt_lang__manifest_OsBuildEntry)existing_hdr; }
    batt_slice_hdr_m_batt_lang__manifest_OsBuildEntry *nh = BATT_ARENA_KEEP_NEW(arena, batt_slice_hdr_m_batt_lang__manifest_OsBuildEntry);
    batt_keep_map_put(arena, map, val, 0, nh);
    if (val->cap == 0 || val->ptr == nullptr) {
        *nh = (batt_slice_hdr_m_batt_lang__manifest_OsBuildEntry){ .ptr = nullptr, .len = 0, .cap = 0 };
        return nh;
    }
    if (!batt_arena_in_active_lane(arena, val->ptr)) {
        *nh = (batt_slice_hdr_m_batt_lang__manifest_OsBuildEntry){ .ptr = val->ptr, .len = val->len, .cap = val->cap };
        return nh;
    }
    const batt_slice_span *sp = batt_arena_find_slice_span(arena, val->ptr);
    const batt_m_batt_lang__manifest_OsBuildEntry *base = val->ptr;
    size_t full_cap = val->cap;
    size_t off = 0;
    if (sp != nullptr) {
        base = (const batt_m_batt_lang__manifest_OsBuildEntry *)sp->base;
        full_cap = sp->size / sizeof(batt_m_batt_lang__manifest_OsBuildEntry);
        off = (size_t)(val->ptr - base);
    }
    void *existing = batt_keep_map_get(map, base, full_cap);
    batt_m_batt_lang__manifest_OsBuildEntry *p = nullptr;
    if (existing != nullptr) {
        p = (batt_m_batt_lang__manifest_OsBuildEntry *)existing;
    } else {
        size_t bytes = full_cap * sizeof(batt_m_batt_lang__manifest_OsBuildEntry);
        p = (batt_m_batt_lang__manifest_OsBuildEntry *)batt_arena_keep_alloc(arena, bytes, alignof(batt_m_batt_lang__manifest_OsBuildEntry));
        memset(p, 0, bytes);
        batt_arena_record_keep_slice_span(arena, p, bytes);
        batt_keep_map_put(arena, map, base, full_cap, p);
    }
    for (size_t i = 0; i < val->len; i++) {
        p[off + i] = _batt_keep_m_batt_lang__manifest_OsBuildEntry(arena, map, val->ptr[i]);
    }
    *nh = (batt_slice_hdr_m_batt_lang__manifest_OsBuildEntry){ .ptr = p + off, .len = val->len, .cap = val->cap };
    return nh;
}

static batt_m_batt_lang__manifest_OsBuildEntry _batt_keep_m_batt_lang__manifest_OsBuildEntry(batt_arena *arena, batt_keep_map *map, batt_m_batt_lang__manifest_OsBuildEntry val) {
    return (batt_m_batt_lang__manifest_OsBuildEntry){
        .os_name = _batt_keep_text(arena, map, val.os_name),
        .config = _batt_keep_m_batt_lang__manifest_BuildConfig(arena, map, val.config),
    };
}

static bool _batt_keep_bool(batt_arena *, batt_keep_map *, bool val) {
    return val;
}

static batt_slice_m_batt_lang__manifest_Manifest _batt_keep_slice_m_batt_lang__manifest_Manifest(batt_arena *arena, batt_keep_map *map, batt_slice_m_batt_lang__manifest_Manifest val) {
    if (!batt_arena_in_active_lane(arena, val)) { return val; }
    void *existing_hdr = batt_keep_map_get(map, val, 0);
    if (existing_hdr != nullptr) { return (batt_slice_m_batt_lang__manifest_Manifest)existing_hdr; }
    batt_slice_hdr_m_batt_lang__manifest_Manifest *nh = BATT_ARENA_KEEP_NEW(arena, batt_slice_hdr_m_batt_lang__manifest_Manifest);
    batt_keep_map_put(arena, map, val, 0, nh);
    if (val->cap == 0 || val->ptr == nullptr) {
        *nh = (batt_slice_hdr_m_batt_lang__manifest_Manifest){ .ptr = nullptr, .len = 0, .cap = 0 };
        return nh;
    }
    if (!batt_arena_in_active_lane(arena, val->ptr)) {
        *nh = (batt_slice_hdr_m_batt_lang__manifest_Manifest){ .ptr = val->ptr, .len = val->len, .cap = val->cap };
        return nh;
    }
    const batt_slice_span *sp = batt_arena_find_slice_span(arena, val->ptr);
    const batt_m_batt_lang__manifest_Manifest *base = val->ptr;
    size_t full_cap = val->cap;
    size_t off = 0;
    if (sp != nullptr) {
        base = (const batt_m_batt_lang__manifest_Manifest *)sp->base;
        full_cap = sp->size / sizeof(batt_m_batt_lang__manifest_Manifest);
        off = (size_t)(val->ptr - base);
    }
    void *existing = batt_keep_map_get(map, base, full_cap);
    batt_m_batt_lang__manifest_Manifest *p = nullptr;
    if (existing != nullptr) {
        p = (batt_m_batt_lang__manifest_Manifest *)existing;
    } else {
        size_t bytes = full_cap * sizeof(batt_m_batt_lang__manifest_Manifest);
        p = (batt_m_batt_lang__manifest_Manifest *)batt_arena_keep_alloc(arena, bytes, alignof(batt_m_batt_lang__manifest_Manifest));
        memset(p, 0, bytes);
        batt_arena_record_keep_slice_span(arena, p, bytes);
        batt_keep_map_put(arena, map, base, full_cap, p);
    }
    for (size_t i = 0; i < val->len; i++) {
        p[off + i] = _batt_keep_m_batt_lang__manifest_Manifest(arena, map, val->ptr[i]);
    }
    *nh = (batt_slice_hdr_m_batt_lang__manifest_Manifest){ .ptr = p + off, .len = val->len, .cap = val->cap };
    return nh;
}

batt_m_batt_lang__manifest_Manifest batt_m_batt_lang__manifest_PackageGraph_root(batt_arena *, const batt_m_batt_lang__manifest_PackageGraph *self) {
    return self->root_pkg;
}

bool batt_m_batt_lang__manifest_PackageGraph_has_platform(batt_arena *, const batt_m_batt_lang__manifest_PackageGraph *self) {
    return self->has_plat;
}

batt_m_batt_lang__manifest_Manifest batt_m_batt_lang__manifest_PackageGraph_plat(batt_arena *, const batt_m_batt_lang__manifest_PackageGraph *self) {
    return self->plat_pkg;
}

batt_slice_m_batt_lang__manifest_Manifest batt_m_batt_lang__manifest_PackageGraph_packages(batt_arena *, const batt_m_batt_lang__manifest_PackageGraph *self) {
    return self->pkgs;
}

batt_opt_i64 batt_m_batt_lang__manifest_PackageGraph_find_pkg(batt_arena *arena, const batt_m_batt_lang__manifest_PackageGraph *self, batt_text name) {
    {
        batt_opt_i64 _batt_opt = batt_m_batt_lang__manifest_fn_find_pkg_idx(arena, self->pkgs, (int64_t)self->pkgs->len, name);
#ifndef BATT_NO_CONTRACTS
        if (_batt_opt.ok) {
            int64_t _batt_result = _batt_opt.value;
            _BATT_CONTRACT(((_batt_result >= INT64_C(0)) && (_batt_result < (int64_t)batt_m_batt_lang__manifest_PackageGraph_packages(arena, self)->len)), "ensures failed: find_pkg");
        }
#endif
        return _batt_opt;
    }
}

batt_m_batt_lang__manifest_Manifest batt_m_batt_lang__manifest_empty_manifest(batt_arena *arena) {
    batt_slice_text empty_s = _batt_as_ro_slice_text(_batt_new_slice_empty_text(arena));
    batt_slice_m_batt_lang__manifest_DepEntry empty_d = _batt_as_ro_slice_m_batt_lang__manifest_DepEntry(_batt_new_slice_empty_m_batt_lang__manifest_DepEntry(arena));
    batt_slice_m_batt_lang__manifest_OsBuildEntry empty_o = _batt_as_ro_slice_m_batt_lang__manifest_OsBuildEntry(_batt_new_slice_empty_m_batt_lang__manifest_OsBuildEntry(arena));
    return (batt_m_batt_lang__manifest_Manifest){ .dir = BATT_TEXT(""), .name = BATT_TEXT(""), .version = BATT_TEXT(""), .kind = ((batt_m_batt_lang__manifest_PackageKind){ .tag = batt_m_batt_lang__manifest_PackageKind_tag_Lib }), .entry_file = BATT_TEXT(""), .platform_name = BATT_TEXT(""), .def_file = BATT_TEXT(""), .impl_files = empty_s, .mock_files = empty_s, .deps = empty_d, .build = batt_m_batt_lang__manifest_fn_empty_build_config(arena), .build_os = empty_o };
}

batt_m_batt_lang__manifest_Manifest batt_m_batt_lang__manifest_with_dir(batt_arena *, batt_m_batt_lang__manifest_Manifest m, batt_text dir) {
    return (batt_m_batt_lang__manifest_Manifest){ .dir = dir, .name = m.name, .version = m.version, .kind = m.kind, .entry_file = m.entry_file, .platform_name = m.platform_name, .def_file = m.def_file, .impl_files = m.impl_files, .mock_files = m.mock_files, .deps = m.deps, .build = m.build, .build_os = m.build_os };
}

batt_m_batt_lang__manifest_ManifestResult batt_m_batt_lang__manifest_parse_manifest(batt_arena *arena, batt_text filename, batt_text content) {
    batt_m_util__toml_ParseResult _batt_m_0 = batt_m_util__toml_parse(arena, filename, content);
    if (_batt_m_0.tag != batt_m_util__toml_ParseResult_tag_Ok) {
        return (batt_m_batt_lang__manifest_ManifestResult){ .tag = batt_m_batt_lang__manifest_ManifestResult_tag_Err, .data = { .Err = _batt_m_0.data.Err } };
    }
    batt_m_util__toml_Document doc = _batt_m_0.data.Ok;
    batt_text name = BATT_TEXT("");
    batt_text version = BATT_TEXT("");
    batt_text kind_str = BATT_TEXT("");
    batt_text entry_file = BATT_TEXT("");
    batt_text platform_name = BATT_TEXT("");
    batt_text def_file = BATT_TEXT("");
    batt_slice_text impl_files = _batt_as_ro_slice_text(_batt_new_slice_empty_text(arena));
    batt_slice_text mock_files = _batt_as_ro_slice_text(_batt_new_slice_empty_text(arena));
    batt_m_batt_lang__manifest_BuildConfig build = batt_m_batt_lang__manifest_fn_empty_build_config(arena);
    batt_mut_slice_m_batt_lang__manifest_DepEntry deps = _batt_new_slice_cap_m_batt_lang__manifest_DepEntry(arena, INT64_C(4), __FILE__, __LINE__);
    batt_mut_slice_m_batt_lang__manifest_OsBuildEntry os_entries = _batt_new_slice_cap_m_batt_lang__manifest_OsBuildEntry(arena, INT64_C(4), __FILE__, __LINE__);
    {
        batt_slice_m_util__toml_Entry _batt_it_1 = doc.entries;
        for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
            batt_m_util__toml_Entry e = _batt_it_1->ptr[_batt_i_1];
            if (batt_text_eq(e.section, BATT_TEXT("package"))) {
                if (batt_text_eq(e.key, BATT_TEXT("name"))) {
                    batt_m_util__toml_Value _batt_m_2 = e.value;
                    if (_batt_m_2.tag != batt_m_util__toml_Value_tag_Str) {
                        return (batt_m_batt_lang__manifest_ManifestResult){ .tag = batt_m_batt_lang__manifest_ManifestResult_tag_Err, .data = { .Err = batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, filename, e.line, INT64_C(0), __FILE__, __LINE__), BATT_TEXT("package.name: expected string")) } };
                    }
                    batt_text s = _batt_m_2.data.Str;
                    name = s;
                } else if (batt_text_eq(e.key, BATT_TEXT("version"))) {
                    batt_m_util__toml_Value _batt_m_3 = e.value;
                    if (_batt_m_3.tag != batt_m_util__toml_Value_tag_Str) {
                        return (batt_m_batt_lang__manifest_ManifestResult){ .tag = batt_m_batt_lang__manifest_ManifestResult_tag_Err, .data = { .Err = batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, filename, e.line, INT64_C(0), __FILE__, __LINE__), BATT_TEXT("package.version: expected string")) } };
                    }
                    batt_text s = _batt_m_3.data.Str;
                    version = s;
                } else if (batt_text_eq(e.key, BATT_TEXT("kind"))) {
                    batt_m_util__toml_Value _batt_m_4 = e.value;
                    if (_batt_m_4.tag != batt_m_util__toml_Value_tag_Str) {
                        return (batt_m_batt_lang__manifest_ManifestResult){ .tag = batt_m_batt_lang__manifest_ManifestResult_tag_Err, .data = { .Err = batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, filename, e.line, INT64_C(0), __FILE__, __LINE__), BATT_TEXT("package.kind: expected string")) } };
                    }
                    batt_text s = _batt_m_4.data.Str;
                    kind_str = s;
                } else {
                    return (batt_m_batt_lang__manifest_ManifestResult){ .tag = batt_m_batt_lang__manifest_ManifestResult_tag_Err, .data = { .Err = batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, filename, e.line, INT64_C(0), __FILE__, __LINE__), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("unknown key '"), e.key, BATT_TEXT("' in [package]") }, 3)) } };
                }
            } else if (batt_text_eq(e.section, BATT_TEXT("app"))) {
                if (batt_text_eq(e.key, BATT_TEXT("entry"))) {
                    batt_m_util__toml_Value _batt_m_5 = e.value;
                    if (_batt_m_5.tag != batt_m_util__toml_Value_tag_Str) {
                        return (batt_m_batt_lang__manifest_ManifestResult){ .tag = batt_m_batt_lang__manifest_ManifestResult_tag_Err, .data = { .Err = batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, filename, e.line, INT64_C(0), __FILE__, __LINE__), BATT_TEXT("app.entry: expected string")) } };
                    }
                    batt_text s = _batt_m_5.data.Str;
                    entry_file = s;
                } else if (batt_text_eq(e.key, BATT_TEXT("platform"))) {
                    batt_m_util__toml_Value _batt_m_6 = e.value;
                    if (_batt_m_6.tag != batt_m_util__toml_Value_tag_Str) {
                        return (batt_m_batt_lang__manifest_ManifestResult){ .tag = batt_m_batt_lang__manifest_ManifestResult_tag_Err, .data = { .Err = batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, filename, e.line, INT64_C(0), __FILE__, __LINE__), BATT_TEXT("app.platform: expected string")) } };
                    }
                    batt_text s = _batt_m_6.data.Str;
                    platform_name = s;
                } else {
                    return (batt_m_batt_lang__manifest_ManifestResult){ .tag = batt_m_batt_lang__manifest_ManifestResult_tag_Err, .data = { .Err = batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, filename, e.line, INT64_C(0), __FILE__, __LINE__), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("unknown key '"), e.key, BATT_TEXT("' in [app]") }, 3)) } };
                }
            } else if (batt_text_eq(e.section, BATT_TEXT("platform")) || batt_text_eq(e.section, BATT_TEXT("effect"))) {
                if (batt_text_eq(e.key, BATT_TEXT("def"))) {
                    batt_m_util__toml_Value _batt_m_7 = e.value;
                    if (_batt_m_7.tag != batt_m_util__toml_Value_tag_Str) {
                        return (batt_m_batt_lang__manifest_ManifestResult){ .tag = batt_m_batt_lang__manifest_ManifestResult_tag_Err, .data = { .Err = batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, filename, e.line, INT64_C(0), __FILE__, __LINE__), batt_text_join(arena, (const batt_text[]){ e.section, BATT_TEXT(".def: expected string") }, 2)) } };
                    }
                    batt_text s = _batt_m_7.data.Str;
                    def_file = s;
                } else if (batt_text_eq(e.key, BATT_TEXT("impl"))) {
                    batt_m_util__toml_Value _batt_m_8 = e.value;
                    if (_batt_m_8.tag != batt_m_util__toml_Value_tag_StrList) {
                        return (batt_m_batt_lang__manifest_ManifestResult){ .tag = batt_m_batt_lang__manifest_ManifestResult_tag_Err, .data = { .Err = batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, filename, e.line, INT64_C(0), __FILE__, __LINE__), batt_text_join(arena, (const batt_text[]){ e.section, BATT_TEXT(".impl: expected string array") }, 2)) } };
                    }
                    batt_slice_text arr = _batt_m_8.data.StrList;
                    impl_files = arr;
                } else if (batt_text_eq(e.key, BATT_TEXT("mock"))) {
                    batt_m_util__toml_Value _batt_m_9 = e.value;
                    if (_batt_m_9.tag != batt_m_util__toml_Value_tag_StrList) {
                        return (batt_m_batt_lang__manifest_ManifestResult){ .tag = batt_m_batt_lang__manifest_ManifestResult_tag_Err, .data = { .Err = batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, filename, e.line, INT64_C(0), __FILE__, __LINE__), batt_text_join(arena, (const batt_text[]){ e.section, BATT_TEXT(".mock: expected string array") }, 2)) } };
                    }
                    batt_slice_text arr = _batt_m_9.data.StrList;
                    mock_files = arr;
                } else {
                    return (batt_m_batt_lang__manifest_ManifestResult){ .tag = batt_m_batt_lang__manifest_ManifestResult_tag_Err, .data = { .Err = batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, filename, e.line, INT64_C(0), __FILE__, __LINE__), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("unknown key '"), e.key, BATT_TEXT("' in ["), e.section, BATT_TEXT("]") }, 5)) } };
                }
            } else if (batt_text_starts_with(e.section, BATT_TEXT("dependencies."))) {
                batt_text dep_name = batt_text_sub(e.section, INT64_C(13), false, INT64_C(0));
                if (batt_text_is_empty(dep_name)) {
                    return (batt_m_batt_lang__manifest_ManifestResult){ .tag = batt_m_batt_lang__manifest_ManifestResult_tag_Err, .data = { .Err = batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, filename, e.line, INT64_C(0), __FILE__, __LINE__), BATT_TEXT("empty dependency name")) } };
                }
                if (!batt_text_eq(e.key, BATT_TEXT("path"))) {
                    return (batt_m_batt_lang__manifest_ManifestResult){ .tag = batt_m_batt_lang__manifest_ManifestResult_tag_Err, .data = { .Err = batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, filename, e.line, INT64_C(0), __FILE__, __LINE__), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("unknown key '"), e.key, BATT_TEXT("' in ["), e.section, BATT_TEXT("] (expected 'path')") }, 5)) } };
                }
                batt_m_util__toml_Value _batt_m_10 = e.value;
                if (_batt_m_10.tag != batt_m_util__toml_Value_tag_Str) {
                    return (batt_m_batt_lang__manifest_ManifestResult){ .tag = batt_m_batt_lang__manifest_ManifestResult_tag_Err, .data = { .Err = batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, filename, e.line, INT64_C(0), __FILE__, __LINE__), batt_text_join(arena, (const batt_text[]){ e.section, BATT_TEXT(".path: expected string") }, 2)) } };
                }
                batt_text dep_path = _batt_m_10.data.Str;
                {
                    batt_mut_slice_m_batt_lang__manifest_DepEntry _batt_it_11 = deps;
                    for (size_t _batt_i_11 = 0; _batt_i_11 < _batt_it_11->len; _batt_i_11++) {
                        batt_m_batt_lang__manifest_DepEntry d = _batt_it_11->ptr[_batt_i_11];
                        if (batt_text_eq(d.name, dep_name)) {
                            return (batt_m_batt_lang__manifest_ManifestResult){ .tag = batt_m_batt_lang__manifest_ManifestResult_tag_Err, .data = { .Err = batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, filename, e.line, INT64_C(0), __FILE__, __LINE__), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("duplicate dependency '"), dep_name, BATT_TEXT("'") }, 3)) } };
                        }
                    }
                }
                if ((int64_t)deps->len == (int64_t)deps->cap) {
                    batt_mut_slice_m_batt_lang__manifest_DepEntry nd = _batt_new_slice_cap_m_batt_lang__manifest_DepEntry(arena, batt_mul_i64((int64_t)deps->cap, INT64_C(2)), __FILE__, __LINE__);
                    {
                        batt_mut_slice_m_batt_lang__manifest_DepEntry _batt_it_12 = deps;
                        for (size_t _batt_i_12 = 0; _batt_i_12 < _batt_it_12->len; _batt_i_12++) {
                            batt_m_batt_lang__manifest_DepEntry prev = _batt_it_12->ptr[_batt_i_12];
                            _batt_mut_slice_push_m_batt_lang__manifest_DepEntry(nd, prev, __FILE__, __LINE__);
                        }
                    }
                    deps = nd;
                }
                _batt_mut_slice_push_m_batt_lang__manifest_DepEntry(deps, (batt_m_batt_lang__manifest_DepEntry){ .name = dep_name, .path = dep_path }, __FILE__, __LINE__);
            } else if (batt_text_eq(e.section, BATT_TEXT("build"))) {
                batt_m_util__diag_Diag err = batt_m_batt_lang__manifest_BuildConfig_apply_key(arena, &build, filename, e.line, e.key, e.value);
                if (!batt_text_is_empty(err.message)) {
                    return (batt_m_batt_lang__manifest_ManifestResult){ .tag = batt_m_batt_lang__manifest_ManifestResult_tag_Err, .data = { .Err = err } };
                }
            } else if (batt_text_starts_with(e.section, BATT_TEXT("build."))) {
                batt_text os_key = batt_text_sub(e.section, INT64_C(6), false, INT64_C(0));
                int64_t found = batt_neg_i64(INT64_C(1));
                {
                    batt_mut_slice_m_batt_lang__manifest_OsBuildEntry _batt_it_13 = os_entries;
                    for (size_t _batt_i_13 = 0; _batt_i_13 < _batt_it_13->len; _batt_i_13++) {
                        int64_t j = (int64_t)_batt_i_13;
                        batt_m_batt_lang__manifest_OsBuildEntry oe = _batt_it_13->ptr[_batt_i_13];
                        if (batt_text_eq(oe.os_name, os_key)) {
                            found = j;
                            break;
                        }
                    }
                }
                if (found < INT64_C(0)) {
                    if ((int64_t)os_entries->len == (int64_t)os_entries->cap) {
                        batt_mut_slice_m_batt_lang__manifest_OsBuildEntry ne = _batt_new_slice_cap_m_batt_lang__manifest_OsBuildEntry(arena, batt_mul_i64((int64_t)os_entries->cap, INT64_C(2)), __FILE__, __LINE__);
                        {
                            batt_mut_slice_m_batt_lang__manifest_OsBuildEntry _batt_it_14 = os_entries;
                            for (size_t _batt_i_14 = 0; _batt_i_14 < _batt_it_14->len; _batt_i_14++) {
                                batt_m_batt_lang__manifest_OsBuildEntry prev = _batt_it_14->ptr[_batt_i_14];
                                _batt_mut_slice_push_m_batt_lang__manifest_OsBuildEntry(ne, prev, __FILE__, __LINE__);
                            }
                        }
                        os_entries = ne;
                    }
                    found = (int64_t)os_entries->len;
                    _batt_mut_slice_push_m_batt_lang__manifest_OsBuildEntry(os_entries, (batt_m_batt_lang__manifest_OsBuildEntry){ .os_name = os_key, .config = batt_m_batt_lang__manifest_fn_empty_build_config(arena) }, __FILE__, __LINE__);
                }
                batt_m_batt_lang__manifest_BuildConfig cfg = _batt_mut_slice_get_m_batt_lang__manifest_OsBuildEntry(os_entries, found, __FILE__, __LINE__).config;
                batt_m_util__diag_Diag err = batt_m_batt_lang__manifest_BuildConfig_apply_key(arena, &cfg, filename, e.line, e.key, e.value);
                if (!batt_text_is_empty(err.message)) {
                    return (batt_m_batt_lang__manifest_ManifestResult){ .tag = batt_m_batt_lang__manifest_ManifestResult_tag_Err, .data = { .Err = err } };
                }
                _batt_mut_slice_set_m_batt_lang__manifest_OsBuildEntry(os_entries, found, (batt_m_batt_lang__manifest_OsBuildEntry){ .os_name = os_key, .config = cfg }, __FILE__, __LINE__);
            } else {
                return (batt_m_batt_lang__manifest_ManifestResult){ .tag = batt_m_batt_lang__manifest_ManifestResult_tag_Err, .data = { .Err = batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, filename, e.line, INT64_C(0), __FILE__, __LINE__), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("unknown section ["), e.section, BATT_TEXT("]") }, 3)) } };
            }
        }
    }
    if (batt_text_is_empty(name)) {
        return (batt_m_batt_lang__manifest_ManifestResult){ .tag = batt_m_batt_lang__manifest_ManifestResult_tag_Err, .data = { .Err = batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, filename, INT64_C(0), INT64_C(0), __FILE__, __LINE__), BATT_TEXT("missing required field 'package.name'")) } };
    }
    if (batt_text_is_empty(version)) {
        return (batt_m_batt_lang__manifest_ManifestResult){ .tag = batt_m_batt_lang__manifest_ManifestResult_tag_Err, .data = { .Err = batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, filename, INT64_C(0), INT64_C(0), __FILE__, __LINE__), BATT_TEXT("missing required field 'package.version'")) } };
    }
    if (batt_text_is_empty(kind_str)) {
        return (batt_m_batt_lang__manifest_ManifestResult){ .tag = batt_m_batt_lang__manifest_ManifestResult_tag_Err, .data = { .Err = batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, filename, INT64_C(0), INT64_C(0), __FILE__, __LINE__), BATT_TEXT("missing required field 'package.kind'")) } };
    }
    batt_m_batt_lang__manifest_PackageKind kind = ((batt_m_batt_lang__manifest_PackageKind){ .tag = batt_m_batt_lang__manifest_PackageKind_tag_Lib });
    if (batt_text_eq(kind_str, BATT_TEXT("app"))) {
        kind = ((batt_m_batt_lang__manifest_PackageKind){ .tag = batt_m_batt_lang__manifest_PackageKind_tag_App });
        if (batt_text_is_empty(entry_file)) {
            return (batt_m_batt_lang__manifest_ManifestResult){ .tag = batt_m_batt_lang__manifest_ManifestResult_tag_Err, .data = { .Err = batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, filename, INT64_C(0), INT64_C(0), __FILE__, __LINE__), BATT_TEXT("missing required field 'app.entry'")) } };
        }
        if (!batt_text_ends_with(entry_file, BATT_TEXT(".p.bt"))) {
            return (batt_m_batt_lang__manifest_ManifestResult){ .tag = batt_m_batt_lang__manifest_ManifestResult_tag_Err, .data = { .Err = batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, filename, INT64_C(0), INT64_C(0), __FILE__, __LINE__), BATT_TEXT("app.entry must be a '.p.bt' file")) } };
        }
        if (batt_text_is_empty(platform_name)) {
            return (batt_m_batt_lang__manifest_ManifestResult){ .tag = batt_m_batt_lang__manifest_ManifestResult_tag_Err, .data = { .Err = batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, filename, INT64_C(0), INT64_C(0), __FILE__, __LINE__), BATT_TEXT("missing required field 'app.platform'")) } };
        }
    } else if (batt_text_eq(kind_str, BATT_TEXT("platform"))) {
        kind = ((batt_m_batt_lang__manifest_PackageKind){ .tag = batt_m_batt_lang__manifest_PackageKind_tag_Platform });
        if (batt_text_is_empty(def_file)) {
            return (batt_m_batt_lang__manifest_ManifestResult){ .tag = batt_m_batt_lang__manifest_ManifestResult_tag_Err, .data = { .Err = batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, filename, INT64_C(0), INT64_C(0), __FILE__, __LINE__), BATT_TEXT("missing required field 'platform.def'")) } };
        }
        if (!batt_text_ends_with(def_file, BATT_TEXT(".platform.bt"))) {
            return (batt_m_batt_lang__manifest_ManifestResult){ .tag = batt_m_batt_lang__manifest_ManifestResult_tag_Err, .data = { .Err = batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, filename, INT64_C(0), INT64_C(0), __FILE__, __LINE__), BATT_TEXT("platform.def must be a '.platform.bt' file")) } };
        }
        if (impl_files->len == 0) {
            return (batt_m_batt_lang__manifest_ManifestResult){ .tag = batt_m_batt_lang__manifest_ManifestResult_tag_Err, .data = { .Err = batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, filename, INT64_C(0), INT64_C(0), __FILE__, __LINE__), BATT_TEXT("'platform.impl' must contain at least one file")) } };
        }
    } else if (batt_text_eq(kind_str, BATT_TEXT("effect"))) {
        kind = ((batt_m_batt_lang__manifest_PackageKind){ .tag = batt_m_batt_lang__manifest_PackageKind_tag_Effect });
        if (batt_text_is_empty(def_file)) {
            return (batt_m_batt_lang__manifest_ManifestResult){ .tag = batt_m_batt_lang__manifest_ManifestResult_tag_Err, .data = { .Err = batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, filename, INT64_C(0), INT64_C(0), __FILE__, __LINE__), BATT_TEXT("missing required field 'effect.def'")) } };
        }
        if (!batt_text_ends_with(def_file, BATT_TEXT(".effect.bt"))) {
            return (batt_m_batt_lang__manifest_ManifestResult){ .tag = batt_m_batt_lang__manifest_ManifestResult_tag_Err, .data = { .Err = batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, filename, INT64_C(0), INT64_C(0), __FILE__, __LINE__), BATT_TEXT("effect.def must be a '.effect.bt' file")) } };
        }
        if (impl_files->len == 0) {
            return (batt_m_batt_lang__manifest_ManifestResult){ .tag = batt_m_batt_lang__manifest_ManifestResult_tag_Err, .data = { .Err = batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, filename, INT64_C(0), INT64_C(0), __FILE__, __LINE__), BATT_TEXT("'effect.impl' must contain at least one file")) } };
        }
    } else if (batt_text_eq(kind_str, BATT_TEXT("lib"))) {
        kind = ((batt_m_batt_lang__manifest_PackageKind){ .tag = batt_m_batt_lang__manifest_PackageKind_tag_Lib });
    } else {
        return (batt_m_batt_lang__manifest_ManifestResult){ .tag = batt_m_batt_lang__manifest_ManifestResult_tag_Err, .data = { .Err = batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, filename, INT64_C(0), INT64_C(0), __FILE__, __LINE__), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("invalid package.kind '"), kind_str, BATT_TEXT("' (expected 'app', 'lib', 'platform', or 'effect')") }, 3)) } };
    }
    return (batt_m_batt_lang__manifest_ManifestResult){ .tag = batt_m_batt_lang__manifest_ManifestResult_tag_Ok, .data = { .Ok = (batt_m_batt_lang__manifest_Manifest){ .dir = BATT_TEXT(""), .name = name, .version = version, .kind = kind, .entry_file = entry_file, .platform_name = platform_name, .def_file = def_file, .impl_files = impl_files, .mock_files = mock_files, .deps = _batt_as_ro_slice_m_batt_lang__manifest_DepEntry(deps), .build = build, .build_os = _batt_as_ro_slice_m_batt_lang__manifest_OsBuildEntry(os_entries) } } };
}

batt_m_batt_lang__manifest_GraphResult batt_m_batt_lang__manifest_build_graph(batt_arena *arena, batt_m_batt_lang__manifest_Manifest root, batt_slice_m_batt_lang__manifest_Manifest pkgs) {
    {
        batt_m_batt_lang__manifest_PackageKind _batt_m_0 = root.kind;
        switch (_batt_m_0.tag) {
        case batt_m_batt_lang__manifest_PackageKind_tag_App: {
            bool found_direct = false;
            {
                batt_slice_m_batt_lang__manifest_DepEntry _batt_it_1 = root.deps;
                for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
                    batt_m_batt_lang__manifest_DepEntry dep = _batt_it_1->ptr[_batt_i_1];
                    if (batt_text_eq(dep.name, root.platform_name)) {
                        found_direct = true;
                        break;
                    }
                }
            }
            if (!found_direct) {
                return (batt_m_batt_lang__manifest_GraphResult){ .tag = batt_m_batt_lang__manifest_GraphResult_tag_Err, .data = { .Err = batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, batt_m_util__strbuf_path_join(arena, root.dir, BATT_TEXT("batt.toml")), INT64_C(0), INT64_C(0), __FILE__, __LINE__), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("app platform '"), root.platform_name, BATT_TEXT("' must be declared in [dependencies."), root.platform_name, BATT_TEXT("]") }, 5)) } };
            }
            batt_opt_i64 _batt_m_2 = batt_m_batt_lang__manifest_fn_find_pkg_idx(arena, pkgs, (int64_t)pkgs->len, root.platform_name);
            if (!_batt_m_2.ok) {
                return (batt_m_batt_lang__manifest_GraphResult){ .tag = batt_m_batt_lang__manifest_GraphResult_tag_Err, .data = { .Err = batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, batt_m_util__strbuf_path_join(arena, root.dir, BATT_TEXT("batt.toml")), INT64_C(0), INT64_C(0), __FILE__, __LINE__), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("platform package '"), root.platform_name, BATT_TEXT("' not found") }, 3)) } };
            }
            int64_t pidx = _batt_m_2.value;
            batt_m_batt_lang__manifest_Manifest plat = _batt_slice_get_m_batt_lang__manifest_Manifest(pkgs, pidx, __FILE__, __LINE__);
            batt_m_batt_lang__manifest_PackageKind _batt_m_3 = plat.kind;
            if (_batt_m_3.tag != batt_m_batt_lang__manifest_PackageKind_tag_Platform) {
                return (batt_m_batt_lang__manifest_GraphResult){ .tag = batt_m_batt_lang__manifest_GraphResult_tag_Err, .data = { .Err = batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, batt_m_util__strbuf_path_join(arena, plat.dir, BATT_TEXT("batt.toml")), INT64_C(0), INT64_C(0), __FILE__, __LINE__), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("dependency '"), root.platform_name, BATT_TEXT("' is not a platform package") }, 3)) } };
            }
            return (batt_m_batt_lang__manifest_GraphResult){ .tag = batt_m_batt_lang__manifest_GraphResult_tag_Ok, .data = { .Ok = _batt_new_m_batt_lang__manifest_PackageGraph(arena, (batt_m_batt_lang__manifest_PackageGraph){ .root_pkg = root, .has_plat = true, .plat_pkg = plat, .pkgs = pkgs }) } };
        }
        case batt_m_batt_lang__manifest_PackageKind_tag_Platform: {
            return (batt_m_batt_lang__manifest_GraphResult){ .tag = batt_m_batt_lang__manifest_GraphResult_tag_Ok, .data = { .Ok = _batt_new_m_batt_lang__manifest_PackageGraph(arena, (batt_m_batt_lang__manifest_PackageGraph){ .root_pkg = root, .has_plat = true, .plat_pkg = root, .pkgs = pkgs }) } };
        }
        case batt_m_batt_lang__manifest_PackageKind_tag_Lib:
        case batt_m_batt_lang__manifest_PackageKind_tag_Effect: {
            return (batt_m_batt_lang__manifest_GraphResult){ .tag = batt_m_batt_lang__manifest_GraphResult_tag_Ok, .data = { .Ok = _batt_new_m_batt_lang__manifest_PackageGraph(arena, (batt_m_batt_lang__manifest_PackageGraph){ .root_pkg = root, .has_plat = false, .plat_pkg = batt_m_batt_lang__manifest_empty_manifest(arena), .pkgs = pkgs }) } };
        }
        }
    }
}

batt_m_batt_lang__manifest_BuildConfig batt_m_batt_lang__manifest_effective_build(batt_arena *arena, batt_m_batt_lang__manifest_Manifest m, batt_text os_name) {
    batt_text os_key = os_name;
    if (batt_text_eq(os_name, BATT_TEXT("darwin"))) {
        os_key = BATT_TEXT("macos");
    }
    batt_slice_text pkg = m.build.pkg_config;
    batt_slice_text cflags = m.build.cflags;
    batt_slice_text ldflags = m.build.ldflags;
    {
        batt_slice_m_batt_lang__manifest_OsBuildEntry _batt_it_0 = m.build_os;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__manifest_OsBuildEntry os_entry = _batt_it_0->ptr[_batt_i_0];
            if (batt_text_eq(os_entry.os_name, os_key)) {
                pkg = batt_m_batt_lang__manifest_concat_text_slices(arena, pkg, os_entry.config.pkg_config);
                cflags = batt_m_batt_lang__manifest_concat_text_slices(arena, cflags, os_entry.config.cflags);
                ldflags = batt_m_batt_lang__manifest_concat_text_slices(arena, ldflags, os_entry.config.ldflags);
            }
        }
    }
    return (batt_m_batt_lang__manifest_BuildConfig){ .pkg_config = pkg, .cflags = cflags, .ldflags = ldflags };
}

batt_slice_text batt_m_batt_lang__manifest_split_fields(batt_arena *arena, batt_text s) {
    int64_t n = batt_text_len(s);
    batt_m_util__list__T_text_List items = batt_m_util__list__T_text_make(arena);
    int64_t i = INT64_C(0);
    while (i < n) {
        while ((i < n) && ((((batt_text_byte(s, i) == (uint8_t)32) || (batt_text_byte(s, i) == (uint8_t)9)) || (batt_text_byte(s, i) == (uint8_t)13)) || (batt_text_byte(s, i) == (uint8_t)10))) {
            i = batt_add_i64(i, INT64_C(1));
        }
        if (i >= n) {
            break;
        }
        int64_t start = i;
        while (((((i < n) && (batt_text_byte(s, i) != (uint8_t)32)) && (batt_text_byte(s, i) != (uint8_t)9)) && (batt_text_byte(s, i) != (uint8_t)13)) && (batt_text_byte(s, i) != (uint8_t)10)) {
            i = batt_add_i64(i, INT64_C(1));
        }
        batt_m_util__list__T_text_List_push(arena, &items, batt_text_sub(s, start, true, i));
    }
    return batt_m_util__list__T_text_List_slice(arena, &items);
}

batt_slice_text batt_m_batt_lang__manifest_concat_text_slices(batt_arena *arena, batt_slice_text a, batt_slice_text b) {
    int64_t total = batt_add_i64((int64_t)a->len, (int64_t)b->len);
    if (total == INT64_C(0)) {
        batt_slice_text empty = _batt_as_ro_slice_text(_batt_new_slice_empty_text(arena));
        return empty;
    }
    batt_mut_slice_text out = _batt_new_slice_fill_text(arena, BATT_TEXT(""), total, __FILE__, __LINE__);
    {
        batt_slice_text _batt_it_0 = a;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            int64_t i = (int64_t)_batt_i_0;
            batt_text s = _batt_it_0->ptr[_batt_i_0];
            _batt_mut_slice_set_text(out, i, s, __FILE__, __LINE__);
        }
    }
    {
        batt_slice_text _batt_it_1 = b;
        for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
            int64_t j = (int64_t)_batt_i_1;
            batt_text s = _batt_it_1->ptr[_batt_i_1];
            _batt_mut_slice_set_text(out, batt_add_i64((int64_t)a->len, j), s, __FILE__, __LINE__);
        }
    }
    return _batt_as_ro_slice_text(_batt_mut_slice_sub_text(arena, out, INT64_C(0), true, total, __FILE__, __LINE__));
}

batt_text batt_m_batt_lang__manifest_entry_path(batt_arena *arena, batt_m_batt_lang__manifest_Manifest m) {
    return batt_m_util__strbuf_path_join(arena, m.dir, m.entry_file);
}

batt_text batt_m_batt_lang__manifest_def_path(batt_arena *arena, batt_m_batt_lang__manifest_Manifest m) {
    return batt_m_util__strbuf_path_join(arena, m.dir, m.def_file);
}

batt_slice_text batt_m_batt_lang__manifest_impl_paths(batt_arena *arena, batt_m_batt_lang__manifest_Manifest m) {
    int64_t n = (int64_t)m.impl_files->len;
    if (n == INT64_C(0)) {
        batt_slice_text empty = _batt_as_ro_slice_text(_batt_new_slice_empty_text(arena));
        return empty;
    }
    batt_mut_slice_text out = _batt_new_slice_fill_text(arena, BATT_TEXT(""), n, __FILE__, __LINE__);
    {
        batt_slice_text _batt_it_0 = m.impl_files;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            int64_t i = (int64_t)_batt_i_0;
            batt_text f = _batt_it_0->ptr[_batt_i_0];
            _batt_mut_slice_set_text(out, i, batt_m_util__strbuf_path_join(arena, m.dir, f), __FILE__, __LINE__);
        }
    }
    return _batt_as_ro_slice_text(_batt_mut_slice_sub_text(arena, out, INT64_C(0), true, n, __FILE__, __LINE__));
}

batt_text batt_m_batt_lang__manifest_modules_dir(batt_arena *arena, batt_m_batt_lang__manifest_Manifest m) {
    return batt_m_util__strbuf_path_join(arena, m.dir, BATT_TEXT("modules"));
}

static batt_m_batt_lang__manifest_BuildConfig batt_m_batt_lang__manifest_fn_empty_build_config(batt_arena *arena) {
    batt_slice_text empty = _batt_as_ro_slice_text(_batt_new_slice_empty_text(arena));
    return (batt_m_batt_lang__manifest_BuildConfig){ .pkg_config = empty, .cflags = empty, .ldflags = empty };
}

static batt_m_util__diag_Diag batt_m_batt_lang__manifest_BuildConfig_apply_key(batt_arena *arena, batt_m_batt_lang__manifest_BuildConfig *self, batt_text filename, int64_t line, batt_text key, batt_m_util__toml_Value val) {
    batt_m_util__toml_Value _batt_m_0 = val;
    if (_batt_m_0.tag != batt_m_util__toml_Value_tag_StrList) {
        return batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, filename, line, INT64_C(0), __FILE__, __LINE__), batt_text_join(arena, (const batt_text[]){ key, BATT_TEXT(": expected string array") }, 2));
    }
    batt_slice_text arr = _batt_m_0.data.StrList;
    if (batt_text_eq(key, BATT_TEXT("pkg_config"))) {
        self->pkg_config = arr;
        return batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, BATT_TEXT(""), INT64_C(0), INT64_C(0), __FILE__, __LINE__), BATT_TEXT(""));
    }
    if (batt_text_eq(key, BATT_TEXT("cflags"))) {
        self->cflags = arr;
        return batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, BATT_TEXT(""), INT64_C(0), INT64_C(0), __FILE__, __LINE__), BATT_TEXT(""));
    }
    if (batt_text_eq(key, BATT_TEXT("ldflags"))) {
        self->ldflags = arr;
        return batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, BATT_TEXT(""), INT64_C(0), INT64_C(0), __FILE__, __LINE__), BATT_TEXT(""));
    }
    return batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, filename, line, INT64_C(0), __FILE__, __LINE__), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("unknown key '"), key, BATT_TEXT("'") }, 3));
}

static batt_opt_i64 batt_m_batt_lang__manifest_fn_find_pkg_idx(batt_arena *arena, batt_slice_m_batt_lang__manifest_Manifest pkgs, int64_t cnt, batt_text name) {
    {
        batt_slice_m_batt_lang__manifest_Manifest _batt_it_0 = _batt_slice_sub_m_batt_lang__manifest_Manifest(arena, pkgs, INT64_C(0), true, cnt, __FILE__, __LINE__);
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            int64_t i = (int64_t)_batt_i_0;
            batt_m_batt_lang__manifest_Manifest p = _batt_it_0->ptr[_batt_i_0];
            if (batt_text_eq(p.name, name)) {
                return (batt_opt_i64){ .ok = true, .value = i };
            }
        }
    }
    return (batt_opt_i64){ .ok = false };
}

const batt_m_batt_lang__manifest_PackageGraph *batt_keep_ro_batt_m_batt_lang__manifest_PackageGraph(batt_arena *arena, batt_keep_map *map, const batt_m_batt_lang__manifest_PackageGraph *val) {
    if (!batt_arena_in_active_lane(arena, val)) { return val; }
    const void *existing = batt_keep_map_get(map, val, 0);
    if (existing != nullptr) { return (const batt_m_batt_lang__manifest_PackageGraph *)existing; }
    batt_m_batt_lang__manifest_PackageGraph *p = BATT_ARENA_KEEP_NEW(arena, batt_m_batt_lang__manifest_PackageGraph);
    batt_keep_map_put(arena, map, val, 0, p);
    *p = _batt_keep_m_batt_lang__manifest_PackageGraph(arena, map, *val);
    return p;
}

batt_m_batt_lang__manifest_PackageGraph *batt_keep_mut_batt_m_batt_lang__manifest_PackageGraph(batt_arena *arena, batt_keep_map *map, batt_m_batt_lang__manifest_PackageGraph *val) {
    if (!batt_arena_in_active_lane(arena, val)) { return val; }
    void *existing = batt_keep_map_get(map, val, 0);
    if (existing != nullptr) { return (batt_m_batt_lang__manifest_PackageGraph *)existing; }
    batt_m_batt_lang__manifest_PackageGraph *p = BATT_ARENA_KEEP_NEW(arena, batt_m_batt_lang__manifest_PackageGraph);
    batt_keep_map_put(arena, map, val, 0, p);
    *p = _batt_keep_m_batt_lang__manifest_PackageGraph(arena, map, *val);
    return p;
}
