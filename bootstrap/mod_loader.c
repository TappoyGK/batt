#include "_batt_plat.h"
#include "mod_loader.h"
#include "mod_ast.h"
#include "mod_diag.h"
#include "mod_manifest.h"
#include "mod_parser.h"
#include "mod_strbuf.h"

typedef struct batt_m_loader_LoaderState batt_m_loader_LoaderState;
BATT_DECLARE_SLICE(m_loader_LoaderState, batt_m_loader_LoaderState)
struct batt_m_loader_LoaderState {
    batt_text platform_name;
    batt_m_manifest_PackageGraph graph;
    batt_mut_slice_text visiting;
    int64_t visiting_cnt;
    batt_mut_slice_text visited;
    int64_t visited_cnt;
    batt_mut_slice_m_loader_Module order;
    int64_t order_cnt;
    bool has_err;
    batt_m_diag_Diag err;
};

static batt_m_loader_Module batt_m_loader_fn_dummy_module(batt_arena *arena);
static batt_m_loader_LoaderState batt_m_loader_fn_make_loader(batt_arena *arena, batt_text platform_name, batt_m_manifest_PackageGraph graph);
static bool batt_m_loader_fn_contains_name(batt_arena *arena, batt_slice_text arr, int64_t cnt, batt_text name);
static void batt_m_loader_LoaderState_push_visiting(batt_arena *arena, batt_m_loader_LoaderState *self, batt_text name);
static void batt_m_loader_LoaderState_pop_visiting(batt_arena *arena, batt_m_loader_LoaderState *self);
static void batt_m_loader_LoaderState_push_visited(batt_arena *arena, batt_m_loader_LoaderState *self, batt_text name);
static void batt_m_loader_LoaderState_push_order(batt_arena *arena, batt_m_loader_LoaderState *self, batt_m_loader_Module m);
static void batt_m_loader_LoaderState_fail(batt_arena *arena, batt_m_loader_LoaderState *self, batt_m_diag_Pos pos, batt_text msg);
static int64_t batt_m_loader_fn_find_pkg_manifest(batt_arena *arena, batt_m_manifest_PackageGraph g, batt_text pkg_name);
static bool batt_m_loader_fn_has_dep(batt_arena *arena, batt_m_manifest_Manifest m, batt_text dep_name);
static batt_text batt_m_loader_fn_find_header_in_pkg(batt_arena *arena, batt_Fs *fs, batt_m_manifest_Manifest pkg, batt_text mod_name);
static batt_text batt_m_loader_fn_canon_mod_name(batt_arena *arena, batt_text pkg_name, batt_text mod_name);
static void batt_m_loader_fn_load_use(batt_arena *arena, batt_Fs *fs, batt_m_loader_LoaderState *st, batt_text owner_pkg_key, batt_m_manifest_Manifest owner_m, batt_m_ast_UseDecl u);

#ifndef _BATT_OP_get_m_ast_UseDecl
#define _BATT_OP_get_m_ast_UseDecl
BATT_DEFINE_SLICE_GET(m_ast_UseDecl, batt_m_ast_UseDecl)
#endif
#ifndef _BATT_OP_mut_sub_m_loader_Module
#define _BATT_OP_mut_sub_m_loader_Module
BATT_DEFINE_MUT_SLICE_SUB(m_loader_Module, batt_m_loader_Module)
#endif
#ifndef _BATT_OP_as_ro_m_loader_Module
#define _BATT_OP_as_ro_m_loader_Module
BATT_DEFINE_SLICE_AS_RO(m_loader_Module, batt_m_loader_Module)
#endif
#ifndef _BATT_OP_new_fill_m_loader_Module
#define _BATT_OP_new_fill_m_loader_Module
BATT_DEFINE_NEW_SLICE_FILL(m_loader_Module, batt_m_loader_Module)
#endif
#ifndef _BATT_OP_mut_get_m_loader_Module
#define _BATT_OP_mut_get_m_loader_Module
BATT_DEFINE_MUT_SLICE_GET(m_loader_Module, batt_m_loader_Module)
#endif
#ifndef _BATT_OP_mut_set_m_loader_Module
#define _BATT_OP_mut_set_m_loader_Module
BATT_DEFINE_MUT_SLICE_SET(m_loader_Module, batt_m_loader_Module)
#endif
#ifndef _BATT_OP_get_m_manifest_Manifest
#define _BATT_OP_get_m_manifest_Manifest
BATT_DEFINE_SLICE_GET(m_manifest_Manifest, batt_m_manifest_Manifest)
#endif
#ifndef _BATT_OP_get_m_manifest_DepEntry
#define _BATT_OP_get_m_manifest_DepEntry
BATT_DEFINE_SLICE_GET(m_manifest_DepEntry, batt_m_manifest_DepEntry)
#endif
#ifndef _BATT_OP_new_fill_m_ast_SourceFile
#define _BATT_OP_new_fill_m_ast_SourceFile
BATT_DEFINE_NEW_SLICE_FILL(m_ast_SourceFile, batt_m_ast_SourceFile)
#endif
#ifndef _BATT_OP_mut_get_m_ast_SourceFile
#define _BATT_OP_mut_get_m_ast_SourceFile
BATT_DEFINE_MUT_SLICE_GET(m_ast_SourceFile, batt_m_ast_SourceFile)
#endif
#ifndef _BATT_OP_mut_set_m_ast_SourceFile
#define _BATT_OP_mut_set_m_ast_SourceFile
BATT_DEFINE_MUT_SLICE_SET(m_ast_SourceFile, batt_m_ast_SourceFile)
#endif
#ifndef _BATT_OP_mut_sub_m_ast_SourceFile
#define _BATT_OP_mut_sub_m_ast_SourceFile
BATT_DEFINE_MUT_SLICE_SUB(m_ast_SourceFile, batt_m_ast_SourceFile)
#endif
#ifndef _BATT_OP_as_ro_m_ast_SourceFile
#define _BATT_OP_as_ro_m_ast_SourceFile
BATT_DEFINE_SLICE_AS_RO(m_ast_SourceFile, batt_m_ast_SourceFile)
#endif

static inline batt_m_loader_LoaderState *_batt_new_m_loader_LoaderState(batt_arena *arena, batt_m_loader_LoaderState val) {
    batt_m_loader_LoaderState *p = BATT_ARENA_NEW(arena, batt_m_loader_LoaderState);
    *p = val;
    return p;
}

batt_m_loader_LoadResult batt_m_loader_load(batt_arena *arena, batt_Fs *fs, batt_m_ast_SourceFile main_sf, batt_m_manifest_PackageGraph graph) {
    (void)arena;
    batt_m_loader_LoaderState *st = _batt_new_m_loader_LoaderState(arena, batt_m_loader_fn_make_loader(arena, ((graph.plat).name), graph));
    int64_t i = INT64_C(0);
    while (i < ((int64_t)((main_sf.uses)).len)) {
        batt_m_loader_fn_load_use(arena, fs, st, BATT_TEXT(""), (graph.root), _batt_slice_get_m_ast_UseDecl((main_sf.uses), i, __FILE__, __LINE__));
        if (st->has_err) {
            return ((batt_m_loader_LoadResult){ .tag = batt_m_loader_LoadResult_tag_Err, .data = { .Err = (st->err) } });
        }
        i = batt_add_i64(i, INT64_C(1));
    }
    return ((batt_m_loader_LoadResult){ .tag = batt_m_loader_LoadResult_tag_Ok, .data = { .Ok = _batt_as_ro_slice_m_loader_Module(_batt_mut_slice_sub_m_loader_Module((st->order), INT64_C(0), true, (st->order_cnt), __FILE__, __LINE__)) } });
}

static batt_m_loader_Module batt_m_loader_fn_dummy_module(batt_arena *arena) {
    (void)arena;
    batt_m_diag_Pos zpos = batt_m_diag_make_pos(arena, BATT_TEXT(""), INT64_C(0), INT64_C(0));
    batt_slice_m_ast_UseDecl empty_u = ((batt_slice_m_ast_UseDecl){ .ptr = NULL, .len = 0 });
    batt_slice_m_ast_RefinedTypeDecl empty_t = ((batt_slice_m_ast_RefinedTypeDecl){ .ptr = NULL, .len = 0 });
    batt_slice_m_ast_StructDecl empty_s = ((batt_slice_m_ast_StructDecl){ .ptr = NULL, .len = 0 });
    batt_slice_m_ast_EnumDecl empty_e = ((batt_slice_m_ast_EnumDecl){ .ptr = NULL, .len = 0 });
    batt_slice_m_ast_FuncSigDecl empty_f = ((batt_slice_m_ast_FuncSigDecl){ .ptr = NULL, .len = 0 });
    batt_slice_m_ast_SourceFile empty_sf = ((batt_slice_m_ast_SourceFile){ .ptr = NULL, .len = 0 });
    return ((batt_m_loader_Module){ .name = BATT_TEXT(""), .pkg_name = BATT_TEXT(""), .mod_name = BATT_TEXT(""), .pkg_dir = BATT_TEXT(""), .header = ((batt_m_ast_HeaderFile){ .filename = BATT_TEXT(""), .platform_pos = zpos, .platform_name = BATT_TEXT(""), .uses = empty_u, .types = empty_t, .structs = empty_s, .enums = empty_e, .func_sigs = empty_f }), .files = empty_sf });
}

static batt_m_loader_LoaderState batt_m_loader_fn_make_loader(batt_arena *arena, batt_text platform_name, batt_m_manifest_PackageGraph graph) {
    (void)arena;
    return ((batt_m_loader_LoaderState){ .platform_name = platform_name, .graph = graph, .visiting = _batt_new_slice_fill_text(arena, BATT_TEXT(""), INT64_C(16), __FILE__, __LINE__), .visiting_cnt = INT64_C(0), .visited = _batt_new_slice_fill_text(arena, BATT_TEXT(""), INT64_C(32), __FILE__, __LINE__), .visited_cnt = INT64_C(0), .order = _batt_new_slice_fill_m_loader_Module(arena, batt_m_loader_fn_dummy_module(arena), INT64_C(32), __FILE__, __LINE__), .order_cnt = INT64_C(0), .has_err = false, .err = batt_m_diag_make(arena, batt_m_diag_make_pos(arena, BATT_TEXT(""), INT64_C(0), INT64_C(0)), BATT_TEXT("")) });
}

static bool batt_m_loader_fn_contains_name(batt_arena *arena, batt_slice_text arr, int64_t cnt, batt_text name) {
    (void)arena;
    int64_t i = INT64_C(0);
    while (i < cnt) {
        if (batt_text_eq(_batt_slice_get_text(arr, i, __FILE__, __LINE__), name)) {
            return true;
        }
        i = batt_add_i64(i, INT64_C(1));
    }
    return false;
}

static void batt_m_loader_LoaderState_push_visiting(batt_arena *arena, batt_m_loader_LoaderState *self, batt_text name) {
    (void)arena;
    (void)self;
    if ((self->visiting_cnt) == ((int64_t)((self->visiting)).len)) {
        int64_t nc = batt_mul_i64(((int64_t)((self->visiting)).len), INT64_C(2));
        batt_mut_slice_text next = _batt_new_slice_fill_text(arena, BATT_TEXT(""), nc, __FILE__, __LINE__);
        int64_t i = INT64_C(0);
        while (i < (self->visiting_cnt)) {
            _batt_mut_slice_set_text(next, i, _batt_mut_slice_get_text((self->visiting), i, __FILE__, __LINE__), __FILE__, __LINE__);
            i = batt_add_i64(i, INT64_C(1));
        }
        self->visiting = next;
    }
    _batt_mut_slice_set_text(self->visiting, (self->visiting_cnt), name, __FILE__, __LINE__);
    self->visiting_cnt = batt_add_i64((self->visiting_cnt), INT64_C(1));
}

static void batt_m_loader_LoaderState_pop_visiting(batt_arena *arena, batt_m_loader_LoaderState *self) {
    (void)arena;
    (void)self;
    if ((self->visiting_cnt) > INT64_C(0)) {
        self->visiting_cnt = batt_sub_i64((self->visiting_cnt), INT64_C(1));
    }
}

static void batt_m_loader_LoaderState_push_visited(batt_arena *arena, batt_m_loader_LoaderState *self, batt_text name) {
    (void)arena;
    (void)self;
    if ((self->visited_cnt) == ((int64_t)((self->visited)).len)) {
        int64_t nc = batt_mul_i64(((int64_t)((self->visited)).len), INT64_C(2));
        batt_mut_slice_text next = _batt_new_slice_fill_text(arena, BATT_TEXT(""), nc, __FILE__, __LINE__);
        int64_t i = INT64_C(0);
        while (i < (self->visited_cnt)) {
            _batt_mut_slice_set_text(next, i, _batt_mut_slice_get_text((self->visited), i, __FILE__, __LINE__), __FILE__, __LINE__);
            i = batt_add_i64(i, INT64_C(1));
        }
        self->visited = next;
    }
    _batt_mut_slice_set_text(self->visited, (self->visited_cnt), name, __FILE__, __LINE__);
    self->visited_cnt = batt_add_i64((self->visited_cnt), INT64_C(1));
}

static void batt_m_loader_LoaderState_push_order(batt_arena *arena, batt_m_loader_LoaderState *self, batt_m_loader_Module m) {
    (void)arena;
    (void)self;
    if ((self->order_cnt) == ((int64_t)((self->order)).len)) {
        int64_t nc = batt_mul_i64(((int64_t)((self->order)).len), INT64_C(2));
        batt_mut_slice_m_loader_Module next = _batt_new_slice_fill_m_loader_Module(arena, batt_m_loader_fn_dummy_module(arena), nc, __FILE__, __LINE__);
        int64_t i = INT64_C(0);
        while (i < (self->order_cnt)) {
            _batt_mut_slice_set_m_loader_Module(next, i, _batt_mut_slice_get_m_loader_Module((self->order), i, __FILE__, __LINE__), __FILE__, __LINE__);
            i = batt_add_i64(i, INT64_C(1));
        }
        self->order = next;
    }
    _batt_mut_slice_set_m_loader_Module(self->order, (self->order_cnt), m, __FILE__, __LINE__);
    self->order_cnt = batt_add_i64((self->order_cnt), INT64_C(1));
}

static void batt_m_loader_LoaderState_fail(batt_arena *arena, batt_m_loader_LoaderState *self, batt_m_diag_Pos pos, batt_text msg) {
    (void)arena;
    (void)self;
    if (!((self->has_err))) {
        self->has_err = true;
        self->err = batt_m_diag_make(arena, pos, msg);
    }
}

static int64_t batt_m_loader_fn_find_pkg_manifest(batt_arena *arena, batt_m_manifest_PackageGraph g, batt_text pkg_name) {
    (void)arena;
    int64_t i = INT64_C(0);
    while (i < ((int64_t)((g.packages)).len)) {
        if (batt_text_eq((_batt_slice_get_m_manifest_Manifest((g.packages), i, __FILE__, __LINE__).name), pkg_name)) {
            return i;
        }
        i = batt_add_i64(i, INT64_C(1));
    }
    return batt_neg_i64(INT64_C(1));
}

static bool batt_m_loader_fn_has_dep(batt_arena *arena, batt_m_manifest_Manifest m, batt_text dep_name) {
    (void)arena;
    int64_t i = INT64_C(0);
    while (i < ((int64_t)((m.deps)).len)) {
        if (batt_text_eq((_batt_slice_get_m_manifest_DepEntry((m.deps), i, __FILE__, __LINE__).name), dep_name)) {
            return true;
        }
        i = batt_add_i64(i, INT64_C(1));
    }
    return false;
}

static batt_text batt_m_loader_fn_find_header_in_pkg(batt_arena *arena, batt_Fs *fs, batt_m_manifest_Manifest pkg, batt_text mod_name) {
    (void)arena;
    batt_text bh_name = batt_text_join(arena, (const batt_text[]){ mod_name, BATT_TEXT(".bh") }, 2);
    batt_text direct_path = batt_m_strbuf_path_join(arena, (pkg.dir), bh_name);
    {
        batt_PathKind _batt_m_0 = batt_Fs_stat(arena, fs, direct_path);
        if (_batt_m_0 == batt_PathKind_File) {
            return direct_path;
        }
    }
    {
        batt_m_manifest_PackageKind _batt_m_1 = (pkg.kind);
        if (_batt_m_1.tag == batt_m_manifest_PackageKind_tag_Platform) {
            batt_text mod_path = batt_m_strbuf_path_join(arena, batt_m_manifest_modules_dir(arena, pkg), bh_name);
            {
                batt_PathKind _batt_m_2 = batt_Fs_stat(arena, fs, mod_path);
                if (_batt_m_2 == batt_PathKind_File) {
                    return mod_path;
                }
            }
        }
    }
    return BATT_TEXT("");
}

static batt_text batt_m_loader_fn_canon_mod_name(batt_arena *arena, batt_text pkg_name, batt_text mod_name) {
    (void)arena;
    if (batt_text_len(pkg_name) == INT64_C(0)) {
        return mod_name;
    }
    return batt_text_join(arena, (const batt_text[]){ pkg_name, BATT_TEXT("__"), mod_name }, 3);
}

static void batt_m_loader_fn_load_use(batt_arena *arena, batt_Fs *fs, batt_m_loader_LoaderState *st, batt_text owner_pkg_key, batt_m_manifest_Manifest owner_m, batt_m_ast_UseDecl u) {
    (void)arena;
    if (st->has_err) {
        return;
    }
    batt_text target_pkg_key = owner_pkg_key;
    batt_m_manifest_Manifest target_m = owner_m;
    if (batt_text_len((u.pkg_name)) > INT64_C(0)) {
        if (!(batt_m_loader_fn_has_dep(arena, owner_m, (u.pkg_name)))) {
            batt_m_loader_LoaderState_fail(arena, st, (u.pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("package '"), (owner_m.name), BATT_TEXT("' does not declare dependency '"), (u.pkg_name), BATT_TEXT("'") }, 5));
            return;
        }
        int64_t pidx = batt_m_loader_fn_find_pkg_manifest(arena, (st->graph), (u.pkg_name));
        if (pidx < INT64_C(0)) {
            batt_m_loader_LoaderState_fail(arena, st, (u.pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("dependency package '"), (u.pkg_name), BATT_TEXT("' not found") }, 3));
            return;
        }
        target_pkg_key = (u.pkg_name);
        target_m = _batt_slice_get_m_manifest_Manifest(((st->graph).packages), pidx, __FILE__, __LINE__);
    }
    batt_text canon = batt_m_loader_fn_canon_mod_name(arena, target_pkg_key, (u.name));
    if (batt_m_loader_fn_contains_name(arena, _batt_as_ro_slice_text(_batt_mut_slice_sub_text((st->visiting), INT64_C(0), true, (st->visiting_cnt), __FILE__, __LINE__)), (st->visiting_cnt), canon)) {
        batt_m_loader_LoaderState_fail(arena, st, (u.pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("cyclic module dependency involving '"), (u.name), BATT_TEXT("'") }, 3));
        return;
    }
    if (batt_m_loader_fn_contains_name(arena, _batt_as_ro_slice_text(_batt_mut_slice_sub_text((st->visited), INT64_C(0), true, (st->visited_cnt), __FILE__, __LINE__)), (st->visited_cnt), canon)) {
        return;
    }
    batt_text bh_path = batt_m_loader_fn_find_header_in_pkg(arena, fs, target_m, (u.name));
    if (batt_text_len(bh_path) == INT64_C(0)) {
        if (batt_text_len(target_pkg_key) > INT64_C(0)) {
            batt_m_loader_LoaderState_fail(arena, st, (u.pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("module '"), target_pkg_key, BATT_TEXT("."), (u.name), BATT_TEXT("' not found (expected "), (u.name), BATT_TEXT(".bh in "), (target_m.dir), BATT_TEXT(")") }, 9));
        } else {
            batt_m_loader_LoaderState_fail(arena, st, (u.pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("module '"), (u.name), BATT_TEXT("' not found (expected "), (u.name), BATT_TEXT(".bh)") }, 5));
        }
        return;
    }
    batt_ReadResult _batt_m_3 = batt_Fs_read_file(arena, fs, bh_path);
    switch (_batt_m_3.tag) {
    case batt_ReadResult_tag_Ok: break;
    default: {
        batt_m_loader_LoaderState_fail(arena, st, (u.pos), BATT_TEXT("failed to read module header"));
        return;
    }
    }
    batt_text bh_src = _batt_m_3.data.Ok;
    batt_m_parser_ParseHeaderResult _batt_m_4 = batt_m_parser_parse_header(arena, bh_path, bh_src);
    switch (_batt_m_4.tag) {
    case batt_m_parser_ParseHeaderResult_tag_Ok: break;
    case batt_m_parser_ParseHeaderResult_tag_Err: {
        batt_m_diag_Diag d = _batt_m_4.data.Err;
        batt_m_loader_LoaderState_fail(arena, st, (d.pos), (d.message));
        return;
    }
    }
    batt_m_ast_HeaderFile hf = _batt_m_4.data.Ok;
    if ((batt_text_len((hf.platform_name)) > INT64_C(0)) && (!(batt_text_eq((hf.platform_name), (st->platform_name))))) {
        batt_m_loader_LoaderState_fail(arena, st, (hf.platform_pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("module '"), (u.name), BATT_TEXT("' declares platform '"), (hf.platform_name), BATT_TEXT("', expected '"), (st->platform_name), BATT_TEXT("'") }, 7));
        return;
    }
    batt_text bh_dir = batt_m_strbuf_path_dir(arena, bh_path);
    batt_text impl_path = batt_m_strbuf_path_join(arena, bh_dir, batt_text_join(arena, (const batt_text[]){ (u.name), BATT_TEXT(".bt") }, 2));
    batt_m_diag_Pos zpos = batt_m_diag_make_pos(arena, BATT_TEXT(""), INT64_C(0), INT64_C(0));
    batt_slice_m_ast_UseDecl empty_u = ((batt_slice_m_ast_UseDecl){ .ptr = NULL, .len = 0 });
    batt_slice_m_ast_RefinedTypeDecl empty_t = ((batt_slice_m_ast_RefinedTypeDecl){ .ptr = NULL, .len = 0 });
    batt_slice_m_ast_StructDecl empty_s = ((batt_slice_m_ast_StructDecl){ .ptr = NULL, .len = 0 });
    batt_slice_m_ast_EnumDecl empty_e = ((batt_slice_m_ast_EnumDecl){ .ptr = NULL, .len = 0 });
    batt_slice_m_ast_FuncDecl empty_fn = ((batt_slice_m_ast_FuncDecl){ .ptr = NULL, .len = 0 });
    batt_m_ast_SourceFile dummy_sf = ((batt_m_ast_SourceFile){ .filename = BATT_TEXT(""), .platform_pos = zpos, .platform_name = BATT_TEXT(""), .uses = empty_u, .types = empty_t, .structs = empty_s, .enums = empty_e, .funcs = empty_fn });
    int64_t f_cap = INT64_C(8);
    batt_mut_slice_m_ast_SourceFile files = _batt_new_slice_fill_m_ast_SourceFile(arena, dummy_sf, f_cap, __FILE__, __LINE__);
    int64_t f_cnt = INT64_C(0);
    {
        batt_PathKind _batt_m_5 = batt_Fs_stat(arena, fs, impl_path);
        switch (_batt_m_5) {
        case batt_PathKind_Dir: {
            {
                batt_DirListResult _batt_m_6 = batt_Fs_list_dir(arena, fs, impl_path);
                switch (_batt_m_6.tag) {
                case batt_DirListResult_tag_Ok: {
                    batt_slice_text entries = _batt_m_6.data.Ok;
                    int64_t i = INT64_C(0);
                    while (i < ((int64_t)(entries).len)) {
                        batt_text ent_name = _batt_slice_get_text(entries, i, __FILE__, __LINE__);
                        if (batt_text_ends_with(ent_name, BATT_TEXT(".bt"))) {
                            batt_text fp = batt_m_strbuf_path_join(arena, impl_path, ent_name);
                            {
                                batt_PathKind _batt_m_7 = batt_Fs_stat(arena, fs, fp);
                                switch (_batt_m_7) {
                                case batt_PathKind_File: {
                                    batt_text src = BATT_TEXT("");
                                    {
                                        batt_ReadResult _batt_m_8 = batt_Fs_read_file(arena, fs, fp);
                                        switch (_batt_m_8.tag) {
                                        case batt_ReadResult_tag_Ok: {
                                            batt_text s = _batt_m_8.data.Ok;
                                            src = s;
                                            break;
                                        }
                                        case batt_ReadResult_tag_NotFound:
                                        case batt_ReadResult_tag_IoError: {
                                            batt_m_loader_LoaderState_fail(arena, st, batt_m_diag_make_pos(arena, fp, INT64_C(0), INT64_C(0)), BATT_TEXT("failed to read module file"));
                                            return;
                                        }
                                        }
                                    }
                                    {
                                        batt_m_parser_ParseSourceResult _batt_m_9 = batt_m_parser_parse_source(arena, fp, src);
                                        switch (_batt_m_9.tag) {
                                        case batt_m_parser_ParseSourceResult_tag_Err: {
                                            batt_m_diag_Diag d = _batt_m_9.data.Err;
                                            batt_m_loader_LoaderState_fail(arena, st, (d.pos), (d.message));
                                            return;
                                        }
                                        case batt_m_parser_ParseSourceResult_tag_Ok: {
                                            batt_m_ast_SourceFile sf = _batt_m_9.data.Ok;
                                            if ((batt_text_len((sf.platform_name)) > INT64_C(0)) && (!(batt_text_eq((sf.platform_name), (st->platform_name))))) {
                                                batt_m_loader_LoaderState_fail(arena, st, (sf.platform_pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("module '"), (u.name), BATT_TEXT("' file declares platform '"), (sf.platform_name), BATT_TEXT("', expected '"), (st->platform_name), BATT_TEXT("'") }, 7));
                                                return;
                                            }
                                            if (f_cnt == f_cap) {
                                                int64_t nc = batt_mul_i64(f_cap, INT64_C(2));
                                                batt_mut_slice_m_ast_SourceFile nf = _batt_new_slice_fill_m_ast_SourceFile(arena, dummy_sf, nc, __FILE__, __LINE__);
                                                int64_t k = INT64_C(0);
                                                while (k < f_cnt) {
                                                    _batt_mut_slice_set_m_ast_SourceFile(nf, k, _batt_mut_slice_get_m_ast_SourceFile(files, k, __FILE__, __LINE__), __FILE__, __LINE__);
                                                    k = batt_add_i64(k, INT64_C(1));
                                                }
                                                files = nf;
                                                f_cap = nc;
                                            }
                                            _batt_mut_slice_set_m_ast_SourceFile(files, f_cnt, sf, __FILE__, __LINE__);
                                            f_cnt = batt_add_i64(f_cnt, INT64_C(1));
                                            break;
                                        }
                                        }
                                    }
                                    break;
                                }
                                case batt_PathKind_Missing:
                                case batt_PathKind_Dir:
                                case batt_PathKind_Other: {
                                    break;
                                }
                                }
                            }
                        }
                        i = batt_add_i64(i, INT64_C(1));
                    }
                    if ((f_cnt == INT64_C(0)) && (((int64_t)((hf.func_sigs)).len) > INT64_C(0))) {
                        batt_m_loader_LoaderState_fail(arena, st, (u.pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("module directory "), impl_path, BATT_TEXT(" contains no .bt files") }, 3));
                        return;
                    }
                    break;
                }
                case batt_DirListResult_tag_NotFound:
                case batt_DirListResult_tag_IoError: {
                    batt_m_loader_LoaderState_fail(arena, st, (u.pos), BATT_TEXT("failed to list module directory"));
                    return;
                }
                }
            }
            break;
        }
        case batt_PathKind_File: {
            batt_text src = BATT_TEXT("");
            {
                batt_ReadResult _batt_m_10 = batt_Fs_read_file(arena, fs, impl_path);
                switch (_batt_m_10.tag) {
                case batt_ReadResult_tag_Ok: {
                    batt_text s = _batt_m_10.data.Ok;
                    src = s;
                    break;
                }
                case batt_ReadResult_tag_NotFound:
                case batt_ReadResult_tag_IoError: {
                    batt_m_loader_LoaderState_fail(arena, st, batt_m_diag_make_pos(arena, impl_path, INT64_C(0), INT64_C(0)), BATT_TEXT("failed to read module file"));
                    return;
                }
                }
            }
            {
                batt_m_parser_ParseSourceResult _batt_m_11 = batt_m_parser_parse_source(arena, impl_path, src);
                switch (_batt_m_11.tag) {
                case batt_m_parser_ParseSourceResult_tag_Err: {
                    batt_m_diag_Diag d = _batt_m_11.data.Err;
                    batt_m_loader_LoaderState_fail(arena, st, (d.pos), (d.message));
                    return;
                }
                case batt_m_parser_ParseSourceResult_tag_Ok: {
                    batt_m_ast_SourceFile sf = _batt_m_11.data.Ok;
                    if ((batt_text_len((sf.platform_name)) > INT64_C(0)) && (!(batt_text_eq((sf.platform_name), (st->platform_name))))) {
                        batt_m_loader_LoaderState_fail(arena, st, (sf.platform_pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("module '"), (u.name), BATT_TEXT("' file declares platform '"), (sf.platform_name), BATT_TEXT("', expected '"), (st->platform_name), BATT_TEXT("'") }, 7));
                        return;
                    }
                    _batt_mut_slice_set_m_ast_SourceFile(files, INT64_C(0), sf, __FILE__, __LINE__);
                    f_cnt = INT64_C(1);
                    break;
                }
                }
            }
            break;
        }
        case batt_PathKind_Missing: {
            if (((int64_t)((hf.func_sigs)).len) > INT64_C(0)) {
                batt_m_loader_LoaderState_fail(arena, st, (u.pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("missing implementation for module '"), (u.name), BATT_TEXT("' (expected "), impl_path, BATT_TEXT(")") }, 5));
                return;
            }
            break;
        }
        case batt_PathKind_Other: {
            if (((int64_t)((hf.func_sigs)).len) > INT64_C(0)) {
                batt_m_loader_LoaderState_fail(arena, st, (u.pos), BATT_TEXT("invalid module implementation path"));
                return;
            }
            break;
        }
        }
    }
    batt_m_loader_LoaderState_push_visiting(arena, st, canon);
    int64_t ui = INT64_C(0);
    while (ui < ((int64_t)((hf.uses)).len)) {
        batt_m_loader_fn_load_use(arena, fs, st, target_pkg_key, target_m, _batt_slice_get_m_ast_UseDecl((hf.uses), ui, __FILE__, __LINE__));
        if (st->has_err) {
            return;
        }
        ui = batt_add_i64(ui, INT64_C(1));
    }
    int64_t fi = INT64_C(0);
    while (fi < f_cnt) {
        batt_m_ast_SourceFile sf = _batt_mut_slice_get_m_ast_SourceFile(files, fi, __FILE__, __LINE__);
        int64_t su = INT64_C(0);
        while (su < ((int64_t)((sf.uses)).len)) {
            batt_m_loader_fn_load_use(arena, fs, st, target_pkg_key, target_m, _batt_slice_get_m_ast_UseDecl((sf.uses), su, __FILE__, __LINE__));
            if (st->has_err) {
                return;
            }
            su = batt_add_i64(su, INT64_C(1));
        }
        fi = batt_add_i64(fi, INT64_C(1));
    }
    batt_m_loader_LoaderState_pop_visiting(arena, st);
    batt_m_loader_LoaderState_push_visited(arena, st, canon);
    batt_m_loader_LoaderState_push_order(arena, st, ((batt_m_loader_Module){ .name = canon, .pkg_name = target_pkg_key, .mod_name = (u.name), .pkg_dir = (target_m.dir), .header = hf, .files = _batt_as_ro_slice_m_ast_SourceFile(_batt_mut_slice_sub_m_ast_SourceFile(files, INT64_C(0), true, f_cnt, __FILE__, __LINE__)) }));
}
