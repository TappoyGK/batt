#include "_batt_plat.h"
#include "mod_loader.h"
#include "mod_ast.h"
#include "mod_diag.h"
#include "mod_manifest.h"
#include "mod_lexer.h"
#include "mod_parser.h"
#include "mod_strbuf.h"

typedef struct batt_m_loader_LoaderState batt_m_loader_LoaderState;
typedef struct batt_m_loader_EmbedCollector batt_m_loader_EmbedCollector;
BATT_DECLARE_SLICE(m_loader_LoaderState, batt_m_loader_LoaderState)
BATT_DECLARE_SLICE(m_loader_EmbedCollector, batt_m_loader_EmbedCollector)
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
struct batt_m_loader_EmbedCollector {
    batt_mut_slice_m_loader_EmbedAsset assets;
    int64_t cnt;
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
static batt_text batt_m_loader_fn_mangle_type_bind(batt_arena *arena, batt_m_loader_TypeParamBind b);
static int64_t batt_m_loader_fn_find_bind_by_name(batt_arena *arena, batt_slice_m_loader_TypeParamBind binds, batt_text name);
static bool batt_m_loader_fn_type_bind_eq(batt_arena *arena, batt_m_loader_TypeParamBind a, batt_m_loader_TypeParamBind b);
static batt_m_loader_TypeParamBind batt_m_loader_fn_resolve_arg_bind(batt_arena *arena, batt_slice_m_loader_Module mods, batt_text owner_pkg, batt_slice_m_ast_UseDecl owner_uses, batt_slice_m_loader_TypeParamBind owner_binds, batt_m_ast_UseTypeArg arg);
static void batt_m_loader_fn_load_use(batt_arena *arena, batt_Fs *fs, batt_m_loader_LoaderState *st, batt_text owner_pkg_key, batt_m_manifest_Manifest owner_m, batt_slice_m_ast_UseDecl owner_uses, batt_slice_m_loader_TypeParamBind owner_binds, batt_m_ast_UseDecl u);
static batt_m_loader_EmbedAsset batt_m_loader_fn_dummy_embed_asset(batt_arena *arena);
static void batt_m_loader_EmbedCollector_fail(batt_arena *arena, batt_m_loader_EmbedCollector *self, batt_m_diag_Pos pos, batt_text msg);
static bool batt_m_loader_fn_is_safe_embed_path(batt_arena *arena, batt_text p);
static batt_text batt_m_loader_fn_sanitize_embed_base(batt_arena *arena, batt_text p);
static void batt_m_loader_fn_collect_embed_expr(batt_arena *arena, batt_Fs *fs, batt_m_loader_EmbedCollector *ec, batt_text pkg_name, batt_text pkg_dir, const batt_m_ast_Expr *expr);
static void batt_m_loader_fn_collect_embed_block(batt_arena *arena, batt_Fs *fs, batt_m_loader_EmbedCollector *ec, batt_text pkg_name, batt_text pkg_dir, const batt_m_ast_Block *blk);
static void batt_m_loader_fn_collect_embed_else(batt_arena *arena, batt_Fs *fs, batt_m_loader_EmbedCollector *ec, batt_text pkg_name, batt_text pkg_dir, batt_m_ast_ElseBranch eb);
static void batt_m_loader_fn_collect_embed_stmt(batt_arena *arena, batt_Fs *fs, batt_m_loader_EmbedCollector *ec, batt_text pkg_name, batt_text pkg_dir, batt_m_ast_Stmt stmt);
static void batt_m_loader_fn_collect_embed_contracts(batt_arena *arena, batt_Fs *fs, batt_m_loader_EmbedCollector *ec, batt_text pkg_name, batt_text pkg_dir, batt_slice_m_ast_ContractClause cs);
static void batt_m_loader_fn_collect_embed_sf(batt_arena *arena, batt_Fs *fs, batt_m_loader_EmbedCollector *ec, batt_text pkg_name, batt_text pkg_dir, batt_m_ast_SourceFile sf);

#ifndef _BATT_OP_mut_sub_m_loader_Module
#define _BATT_OP_mut_sub_m_loader_Module
BATT_DEFINE_MUT_SLICE_SUB(m_loader_Module, batt_m_loader_Module)
#endif
#ifndef _BATT_OP_as_ro_m_loader_Module
#define _BATT_OP_as_ro_m_loader_Module
BATT_DEFINE_SLICE_AS_RO(m_loader_Module, batt_m_loader_Module)
#endif
#ifndef _BATT_OP_new_fill_m_loader_EmbedAsset
#define _BATT_OP_new_fill_m_loader_EmbedAsset
BATT_DEFINE_NEW_SLICE_FILL(m_loader_EmbedAsset, batt_m_loader_EmbedAsset)
#endif
#ifndef _BATT_OP_get_m_loader_Module
#define _BATT_OP_get_m_loader_Module
BATT_DEFINE_SLICE_GET(m_loader_Module, batt_m_loader_Module)
#endif
#ifndef _BATT_OP_get_m_ast_RefinedTypeDecl
#define _BATT_OP_get_m_ast_RefinedTypeDecl
BATT_DEFINE_SLICE_GET(m_ast_RefinedTypeDecl, batt_m_ast_RefinedTypeDecl)
#endif
#ifndef _BATT_OP_get_m_ast_FuncSigDecl
#define _BATT_OP_get_m_ast_FuncSigDecl
BATT_DEFINE_SLICE_GET(m_ast_FuncSigDecl, batt_m_ast_FuncSigDecl)
#endif
#ifndef _BATT_OP_get_m_ast_SourceFile
#define _BATT_OP_get_m_ast_SourceFile
BATT_DEFINE_SLICE_GET(m_ast_SourceFile, batt_m_ast_SourceFile)
#endif
#ifndef _BATT_OP_mut_sub_m_loader_EmbedAsset
#define _BATT_OP_mut_sub_m_loader_EmbedAsset
BATT_DEFINE_MUT_SLICE_SUB(m_loader_EmbedAsset, batt_m_loader_EmbedAsset)
#endif
#ifndef _BATT_OP_as_ro_m_loader_EmbedAsset
#define _BATT_OP_as_ro_m_loader_EmbedAsset
BATT_DEFINE_SLICE_AS_RO(m_loader_EmbedAsset, batt_m_loader_EmbedAsset)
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
#ifndef _BATT_OP_get_m_loader_TypeParamBind
#define _BATT_OP_get_m_loader_TypeParamBind
BATT_DEFINE_SLICE_GET(m_loader_TypeParamBind, batt_m_loader_TypeParamBind)
#endif
#ifndef _BATT_OP_get_m_ast_UseTypeArg
#define _BATT_OP_get_m_ast_UseTypeArg
BATT_DEFINE_SLICE_GET(m_ast_UseTypeArg, batt_m_ast_UseTypeArg)
#endif
#ifndef _BATT_OP_get_m_ast_TypeParamDecl
#define _BATT_OP_get_m_ast_TypeParamDecl
BATT_DEFINE_SLICE_GET(m_ast_TypeParamDecl, batt_m_ast_TypeParamDecl)
#endif
#ifndef _BATT_OP_new_fill_m_loader_TypeParamBind
#define _BATT_OP_new_fill_m_loader_TypeParamBind
BATT_DEFINE_NEW_SLICE_FILL(m_loader_TypeParamBind, batt_m_loader_TypeParamBind)
#endif
#ifndef _BATT_OP_mut_set_m_loader_TypeParamBind
#define _BATT_OP_mut_set_m_loader_TypeParamBind
BATT_DEFINE_MUT_SLICE_SET(m_loader_TypeParamBind, batt_m_loader_TypeParamBind)
#endif
#ifndef _BATT_OP_mut_sub_m_loader_TypeParamBind
#define _BATT_OP_mut_sub_m_loader_TypeParamBind
BATT_DEFINE_MUT_SLICE_SUB(m_loader_TypeParamBind, batt_m_loader_TypeParamBind)
#endif
#ifndef _BATT_OP_as_ro_m_loader_TypeParamBind
#define _BATT_OP_as_ro_m_loader_TypeParamBind
BATT_DEFINE_SLICE_AS_RO(m_loader_TypeParamBind, batt_m_loader_TypeParamBind)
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
#ifndef _BATT_OP_mut_get_m_loader_EmbedAsset
#define _BATT_OP_mut_get_m_loader_EmbedAsset
BATT_DEFINE_MUT_SLICE_GET(m_loader_EmbedAsset, batt_m_loader_EmbedAsset)
#endif
#ifndef _BATT_OP_mut_set_m_loader_EmbedAsset
#define _BATT_OP_mut_set_m_loader_EmbedAsset
BATT_DEFINE_MUT_SLICE_SET(m_loader_EmbedAsset, batt_m_loader_EmbedAsset)
#endif
#ifndef _BATT_OP_get_m_ast_Expr
#define _BATT_OP_get_m_ast_Expr
BATT_DEFINE_SLICE_GET(m_ast_Expr, batt_m_ast_Expr)
#endif
#ifndef _BATT_OP_get_m_ast_FieldInit
#define _BATT_OP_get_m_ast_FieldInit
BATT_DEFINE_SLICE_GET(m_ast_FieldInit, batt_m_ast_FieldInit)
#endif
#ifndef _BATT_OP_get_m_ast_CallArg
#define _BATT_OP_get_m_ast_CallArg
BATT_DEFINE_SLICE_GET(m_ast_CallArg, batt_m_ast_CallArg)
#endif
#ifndef _BATT_OP_get_m_ast_Stmt
#define _BATT_OP_get_m_ast_Stmt
BATT_DEFINE_SLICE_GET(m_ast_Stmt, batt_m_ast_Stmt)
#endif
#ifndef _BATT_OP_get_m_ast_MatchArm
#define _BATT_OP_get_m_ast_MatchArm
BATT_DEFINE_SLICE_GET(m_ast_MatchArm, batt_m_ast_MatchArm)
#endif
#ifndef _BATT_OP_get_m_ast_ContractClause
#define _BATT_OP_get_m_ast_ContractClause
BATT_DEFINE_SLICE_GET(m_ast_ContractClause, batt_m_ast_ContractClause)
#endif
#ifndef _BATT_OP_get_m_ast_FuncDecl
#define _BATT_OP_get_m_ast_FuncDecl
BATT_DEFINE_SLICE_GET(m_ast_FuncDecl, batt_m_ast_FuncDecl)
#endif

static inline batt_m_loader_LoaderState *_batt_new_m_loader_LoaderState(batt_arena *arena, batt_m_loader_LoaderState val) {
    batt_m_loader_LoaderState *p = BATT_ARENA_NEW(arena, batt_m_loader_LoaderState);
    *p = val;
    return p;
}

static inline batt_m_loader_EmbedCollector *_batt_new_m_loader_EmbedCollector(batt_arena *arena, batt_m_loader_EmbedCollector val) {
    batt_m_loader_EmbedCollector *p = BATT_ARENA_NEW(arena, batt_m_loader_EmbedCollector);
    *p = val;
    return p;
}

static inline batt_m_ast_Expr *_batt_new_m_ast_Expr(batt_arena *arena, batt_m_ast_Expr val) {
    batt_m_ast_Expr *p = BATT_ARENA_NEW(arena, batt_m_ast_Expr);
    *p = val;
    return p;
}

batt_m_loader_LoadResult batt_m_loader_load(batt_arena *arena, batt_Fs *fs, batt_m_ast_SourceFile main_sf, batt_m_manifest_PackageGraph graph) {
    (void)arena;
    batt_m_loader_LoaderState *st = _batt_new_m_loader_LoaderState(arena, batt_m_loader_fn_make_loader(arena, ((graph.plat).name), graph));
    batt_slice_m_loader_TypeParamBind empty_binds = ((batt_slice_m_loader_TypeParamBind){ .ptr = NULL, .len = 0 });
    {
        batt_slice_m_ast_UseDecl _batt_it_0 = (main_sf.uses);
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0.len; _batt_i_0++) {
            batt_m_ast_UseDecl u = _batt_it_0.ptr[_batt_i_0];
            batt_m_loader_fn_load_use(arena, fs, st, BATT_TEXT(""), (graph.root), (main_sf.uses), empty_binds, u);
            if (st->has_err) {
                return ((batt_m_loader_LoadResult){ .tag = batt_m_loader_LoadResult_tag_Err, .data = { .Err = (st->err) } });
            }
        }
    }
    return ((batt_m_loader_LoadResult){ .tag = batt_m_loader_LoadResult_tag_Ok, .data = { .Ok = _batt_as_ro_slice_m_loader_Module(_batt_mut_slice_sub_m_loader_Module((st->order), INT64_C(0), true, (st->order_cnt), __FILE__, __LINE__)) } });
}

batt_m_loader_EmbedResult batt_m_loader_collect_embeds(batt_arena *arena, batt_Fs *fs, batt_m_ast_SourceFile main_sf, batt_slice_m_loader_Module mods, batt_text root_dir) {
    (void)arena;
    batt_m_loader_EmbedCollector *ec = _batt_new_m_loader_EmbedCollector(arena, ((batt_m_loader_EmbedCollector){ .assets = _batt_new_slice_fill_m_loader_EmbedAsset(arena, batt_m_loader_fn_dummy_embed_asset(arena), INT64_C(8), __FILE__, __LINE__), .cnt = INT64_C(0), .has_err = false, .err = batt_m_diag_make(arena, batt_m_diag_make_pos(arena, BATT_TEXT(""), INT64_C(0), INT64_C(0)), BATT_TEXT("")) }));
    int64_t mi = INT64_C(0);
    while (mi < ((int64_t)(mods).len)) {
        batt_m_loader_Module m = _batt_slice_get_m_loader_Module(mods, mi, __FILE__, __LINE__);
        int64_t hti = INT64_C(0);
        while (hti < ((int64_t)(((m.header).types)).len)) {
            batt_m_loader_fn_collect_embed_expr(arena, fs, ec, (m.pkg_name), (m.pkg_dir), (_batt_slice_get_m_ast_RefinedTypeDecl(((m.header).types), hti, __FILE__, __LINE__).cond));
            hti = batt_add_i64(hti, INT64_C(1));
        }
        int64_t hfi = INT64_C(0);
        while (hfi < ((int64_t)(((m.header).func_sigs)).len)) {
            batt_m_loader_fn_collect_embed_contracts(arena, fs, ec, (m.pkg_name), (m.pkg_dir), (_batt_slice_get_m_ast_FuncSigDecl(((m.header).func_sigs), hfi, __FILE__, __LINE__).contracts));
            hfi = batt_add_i64(hfi, INT64_C(1));
        }
        int64_t sfi = INT64_C(0);
        while (sfi < ((int64_t)((m.files)).len)) {
            batt_m_loader_fn_collect_embed_sf(arena, fs, ec, (m.pkg_name), (m.pkg_dir), _batt_slice_get_m_ast_SourceFile((m.files), sfi, __FILE__, __LINE__));
            sfi = batt_add_i64(sfi, INT64_C(1));
        }
        if (ec->has_err) {
            return ((batt_m_loader_EmbedResult){ .tag = batt_m_loader_EmbedResult_tag_Err, .data = { .Err = (ec->err) } });
        }
        mi = batt_add_i64(mi, INT64_C(1));
    }
    batt_m_loader_fn_collect_embed_sf(arena, fs, ec, BATT_TEXT(""), root_dir, main_sf);
    if (ec->has_err) {
        return ((batt_m_loader_EmbedResult){ .tag = batt_m_loader_EmbedResult_tag_Err, .data = { .Err = (ec->err) } });
    }
    return ((batt_m_loader_EmbedResult){ .tag = batt_m_loader_EmbedResult_tag_Ok, .data = { .Ok = _batt_as_ro_slice_m_loader_EmbedAsset(_batt_mut_slice_sub_m_loader_EmbedAsset((ec->assets), INT64_C(0), true, (ec->cnt), __FILE__, __LINE__)) } });
}

batt_text batt_m_loader_resolve_use_canon(batt_arena *arena, batt_slice_m_loader_Module mods, batt_text owner_pkg, batt_slice_m_ast_UseDecl owner_uses, batt_slice_m_loader_TypeParamBind owner_binds, batt_m_ast_UseDecl u) {
    (void)arena;
    batt_text tpkg = (u.pkg_name);
    if (batt_text_len(tpkg) == INT64_C(0)) {
        tpkg = owner_pkg;
    }
    if (((int64_t)((u.args)).len) == INT64_C(0)) {
        return batt_m_loader_fn_canon_mod_name(arena, tpkg, (u.name));
    }
    {
        batt_slice_m_loader_Module _batt_it_1 = mods;
        for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1.len; _batt_i_1++) {
            batt_m_loader_Module m = _batt_it_1.ptr[_batt_i_1];
            if ((batt_text_eq((m.pkg_name), tpkg) && batt_text_eq((m.mod_name), (u.name))) && (((int64_t)((m.type_binds)).len) == ((int64_t)((u.args)).len))) {
                bool all_ok = true;
                {
                    batt_slice_m_loader_TypeParamBind _batt_it_2 = (m.type_binds);
                    for (size_t _batt_i_2 = 0; _batt_i_2 < _batt_it_2.len; _batt_i_2++) {
                        batt_m_loader_TypeParamBind mb = _batt_it_2.ptr[_batt_i_2];
                        bool found = false;
                        {
                            batt_slice_m_ast_UseTypeArg _batt_it_3 = (u.args);
                            for (size_t _batt_i_3 = 0; _batt_i_3 < _batt_it_3.len; _batt_i_3++) {
                                batt_m_ast_UseTypeArg ua = _batt_it_3.ptr[_batt_i_3];
                                if (batt_text_eq((ua.param_name), (mb.param_name))) {
                                    batt_m_loader_TypeParamBind rb = batt_m_loader_fn_resolve_arg_bind(arena, mods, owner_pkg, owner_uses, owner_binds, ua);
                                    if (batt_m_loader_fn_type_bind_eq(arena, mb, rb)) {
                                        found = true;
                                    }
                                    break;
                                }
                            }
                        }
                        if (!(found)) {
                            all_ok = false;
                            break;
                        }
                    }
                }
                if (all_ok) {
                    return (m.name);
                }
            }
        }
    }
    return BATT_TEXT("");
}

static batt_m_loader_Module batt_m_loader_fn_dummy_module(batt_arena *arena) {
    (void)arena;
    batt_m_diag_Pos zpos = batt_m_diag_make_pos(arena, BATT_TEXT(""), INT64_C(0), INT64_C(0));
    batt_slice_m_ast_TypeParamDecl empty_tp = ((batt_slice_m_ast_TypeParamDecl){ .ptr = NULL, .len = 0 });
    batt_slice_m_loader_TypeParamBind empty_tb = ((batt_slice_m_loader_TypeParamBind){ .ptr = NULL, .len = 0 });
    batt_slice_m_ast_UseDecl empty_u = ((batt_slice_m_ast_UseDecl){ .ptr = NULL, .len = 0 });
    batt_slice_m_ast_RefinedTypeDecl empty_t = ((batt_slice_m_ast_RefinedTypeDecl){ .ptr = NULL, .len = 0 });
    batt_slice_m_ast_StructDecl empty_s = ((batt_slice_m_ast_StructDecl){ .ptr = NULL, .len = 0 });
    batt_slice_m_ast_EnumDecl empty_e = ((batt_slice_m_ast_EnumDecl){ .ptr = NULL, .len = 0 });
    batt_slice_m_ast_FuncSigDecl empty_f = ((batt_slice_m_ast_FuncSigDecl){ .ptr = NULL, .len = 0 });
    batt_slice_m_ast_SourceFile empty_sf = ((batt_slice_m_ast_SourceFile){ .ptr = NULL, .len = 0 });
    return ((batt_m_loader_Module){ .name = BATT_TEXT(""), .pkg_name = BATT_TEXT(""), .mod_name = BATT_TEXT(""), .pkg_dir = BATT_TEXT(""), .type_binds = empty_tb, .header = ((batt_m_ast_HeaderFile){ .filename = BATT_TEXT(""), .platform_pos = zpos, .platform_name = BATT_TEXT(""), .type_params = empty_tp, .uses = empty_u, .types = empty_t, .structs = empty_s, .enums = empty_e, .func_sigs = empty_f }), .files = empty_sf });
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
        batt_PathKind _batt_m_4 = batt_Fs_stat(arena, fs, direct_path);
        if (_batt_m_4 == batt_PathKind_File) {
            return direct_path;
        }
    }
    {
        batt_m_manifest_PackageKind _batt_m_5 = (pkg.kind);
        if (_batt_m_5.tag == batt_m_manifest_PackageKind_tag_Platform) {
            batt_text mod_path = batt_m_strbuf_path_join(arena, batt_m_manifest_modules_dir(arena, pkg), bh_name);
            {
                batt_PathKind _batt_m_6 = batt_Fs_stat(arena, fs, mod_path);
                if (_batt_m_6 == batt_PathKind_File) {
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

static batt_text batt_m_loader_fn_mangle_type_bind(batt_arena *arena, batt_m_loader_TypeParamBind b) {
    (void)arena;
    batt_m_strbuf_StrBuf s = batt_m_strbuf_make(arena);
    if ((b.target_type).is_mut) {
        batt_m_strbuf_StrBuf_push_text(arena, &(s), BATT_TEXT("mut_"));
    }
    if ((b.target_type).is_ptr) {
        batt_m_strbuf_StrBuf_push_text(arena, &(s), BATT_TEXT("ptr_"));
    }
    if ((b.target_type).is_slice) {
        batt_m_strbuf_StrBuf_push_text(arena, &(s), BATT_TEXT("slice_"));
    }
    if (batt_text_len((b.target_mod)) > INT64_C(0)) {
        batt_m_strbuf_StrBuf_push_text(arena, &(s), batt_text_join(arena, (const batt_text[]){ (b.target_mod), BATT_TEXT("_") }, 2));
    }
    batt_m_strbuf_StrBuf_push_text(arena, &(s), ((b.target_type).name));
    return batt_m_strbuf_StrBuf_to_text(arena, &(s));
}

static int64_t batt_m_loader_fn_find_bind_by_name(batt_arena *arena, batt_slice_m_loader_TypeParamBind binds, batt_text name) {
    (void)arena;
    {
        batt_slice_m_loader_TypeParamBind _batt_it_7 = binds;
        for (size_t _batt_i_7 = 0; _batt_i_7 < _batt_it_7.len; _batt_i_7++) {
            int64_t i = (int64_t)_batt_i_7;
            batt_m_loader_TypeParamBind b = _batt_it_7.ptr[_batt_i_7];
            if (batt_text_eq((b.param_name), name)) {
                return i;
            }
        }
    }
    return batt_neg_i64(INT64_C(1));
}

static bool batt_m_loader_fn_type_bind_eq(batt_arena *arena, batt_m_loader_TypeParamBind a, batt_m_loader_TypeParamBind b) {
    (void)arena;
    if (!(batt_text_eq((a.param_name), (b.param_name)))) {
        return false;
    }
    if (!(batt_text_eq((a.target_mod), (b.target_mod)))) {
        return false;
    }
    if (((a.target_type).is_mut) != ((b.target_type).is_mut)) {
        return false;
    }
    if (((a.target_type).is_ptr) != ((b.target_type).is_ptr)) {
        return false;
    }
    if (((a.target_type).is_slice) != ((b.target_type).is_slice)) {
        return false;
    }
    return batt_text_eq(((a.target_type).name), ((b.target_type).name));
}

static batt_m_loader_TypeParamBind batt_m_loader_fn_resolve_arg_bind(batt_arena *arena, batt_slice_m_loader_Module mods, batt_text owner_pkg, batt_slice_m_ast_UseDecl owner_uses, batt_slice_m_loader_TypeParamBind owner_binds, batt_m_ast_UseTypeArg arg) {
    (void)arena;
    batt_m_ast_TypeExpr te = (arg.typ);
    if (batt_text_len((te.module_name)) > INT64_C(0)) {
        batt_text ref_canon = BATT_TEXT("");
        {
            batt_slice_m_ast_UseDecl _batt_it_8 = owner_uses;
            for (size_t _batt_i_8 = 0; _batt_i_8 < _batt_it_8.len; _batt_i_8++) {
                batt_m_ast_UseDecl ou = _batt_it_8.ptr[_batt_i_8];
                if (batt_text_eq((ou.alias), (te.module_name))) {
                    ref_canon = batt_m_loader_resolve_use_canon(arena, mods, owner_pkg, owner_uses, owner_binds, ou);
                    break;
                }
            }
        }
        return ((batt_m_loader_TypeParamBind){ .param_name = (arg.param_name), .target_mod = ref_canon, .target_type = ((batt_m_ast_TypeExpr){ .pos = (te.pos), .is_mut = (te.is_mut), .is_ptr = (te.is_ptr), .is_slice = (te.is_slice), .module_name = ref_canon, .name = (te.name) }) });
    }
    int64_t bi = batt_m_loader_fn_find_bind_by_name(arena, owner_binds, (te.name));
    if (bi >= INT64_C(0)) {
        batt_m_loader_TypeParamBind ob = _batt_slice_get_m_loader_TypeParamBind(owner_binds, bi, __FILE__, __LINE__);
        return ((batt_m_loader_TypeParamBind){ .param_name = (arg.param_name), .target_mod = (ob.target_mod), .target_type = ((batt_m_ast_TypeExpr){ .pos = (te.pos), .is_mut = ((te.is_mut) || ((ob.target_type).is_mut)), .is_ptr = ((te.is_ptr) || ((ob.target_type).is_ptr)), .is_slice = ((te.is_slice) || ((ob.target_type).is_slice)), .module_name = (ob.target_mod), .name = ((ob.target_type).name) }) });
    }
    return ((batt_m_loader_TypeParamBind){ .param_name = (arg.param_name), .target_mod = BATT_TEXT(""), .target_type = te });
}

static void batt_m_loader_fn_load_use(batt_arena *arena, batt_Fs *fs, batt_m_loader_LoaderState *st, batt_text owner_pkg_key, batt_m_manifest_Manifest owner_m, batt_slice_m_ast_UseDecl owner_uses, batt_slice_m_loader_TypeParamBind owner_binds, batt_m_ast_UseDecl u) {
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
    batt_text bh_path = batt_m_loader_fn_find_header_in_pkg(arena, fs, target_m, (u.name));
    if (batt_text_len(bh_path) == INT64_C(0)) {
        if (batt_text_len(target_pkg_key) > INT64_C(0)) {
            batt_m_loader_LoaderState_fail(arena, st, (u.pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("module '"), target_pkg_key, BATT_TEXT("."), (u.name), BATT_TEXT("' not found (expected "), (u.name), BATT_TEXT(".bh in "), (target_m.dir), BATT_TEXT(")") }, 9));
        } else {
            batt_m_loader_LoaderState_fail(arena, st, (u.pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("module '"), (u.name), BATT_TEXT("' not found (expected "), (u.name), BATT_TEXT(".bh)") }, 5));
        }
        return;
    }
    batt_ReadResult _batt_m_9 = batt_Fs_read_file(arena, fs, bh_path);
    switch (_batt_m_9.tag) {
    case batt_ReadResult_tag_Ok: break;
    default: {
        batt_m_loader_LoaderState_fail(arena, st, (u.pos), BATT_TEXT("failed to read module header"));
        return;
    }
    }
    batt_text bh_src = _batt_m_9.data.Ok;
    batt_m_parser_ParseHeaderResult _batt_m_10 = batt_m_parser_parse_header(arena, bh_path, bh_src);
    switch (_batt_m_10.tag) {
    case batt_m_parser_ParseHeaderResult_tag_Ok: break;
    case batt_m_parser_ParseHeaderResult_tag_Err: {
        batt_m_diag_Diag d = _batt_m_10.data.Err;
        batt_m_loader_LoaderState_fail(arena, st, (d.pos), (d.message));
        return;
    }
    }
    batt_m_ast_HeaderFile hf = _batt_m_10.data.Ok;
    if ((batt_text_len((hf.platform_name)) > INT64_C(0)) && (!(batt_text_eq((hf.platform_name), (st->platform_name))))) {
        batt_m_loader_LoaderState_fail(arena, st, (hf.platform_pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("module '"), (u.name), BATT_TEXT("' declares platform '"), (hf.platform_name), BATT_TEXT("', expected '"), (st->platform_name), BATT_TEXT("'") }, 7));
        return;
    }
    batt_m_diag_Pos zpos = batt_m_diag_make_pos(arena, BATT_TEXT(""), INT64_C(0), INT64_C(0));
    batt_m_ast_TypeExpr dummy_te = ((batt_m_ast_TypeExpr){ .pos = zpos, .is_mut = false, .is_ptr = false, .is_slice = false, .module_name = BATT_TEXT(""), .name = BATT_TEXT("") });
    batt_m_loader_TypeParamBind dummy_bind = ((batt_m_loader_TypeParamBind){ .param_name = BATT_TEXT(""), .target_mod = BATT_TEXT(""), .target_type = dummy_te });
    batt_slice_m_loader_TypeParamBind binds = ((batt_slice_m_loader_TypeParamBind){ .ptr = NULL, .len = 0 });
    batt_text canon = batt_m_loader_fn_canon_mod_name(arena, target_pkg_key, (u.name));
    if (((int64_t)((hf.type_params)).len) == INT64_C(0)) {
        if (((int64_t)((u.args)).len) > INT64_C(0)) {
            batt_m_loader_LoaderState_fail(arena, st, (_batt_slice_get_m_ast_UseTypeArg((u.args), INT64_C(0), __FILE__, __LINE__).pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("module '"), (u.name), BATT_TEXT("' does not take type parameters") }, 3));
            return;
        }
    } else {
        {
            batt_slice_m_ast_TypeParamDecl _batt_it_11 = (hf.type_params);
            for (size_t _batt_i_11 = 0; _batt_i_11 < _batt_it_11.len; _batt_i_11++) {
                int64_t pi = (int64_t)_batt_i_11;
                batt_m_ast_TypeParamDecl tp = _batt_it_11.ptr[_batt_i_11];
                {
                    int64_t _batt_e_12 = pi;
                    for (int64_t pj = INT64_C(0); pj < _batt_e_12; pj++) {
                        if (batt_text_eq((_batt_slice_get_m_ast_TypeParamDecl((hf.type_params), pj, __FILE__, __LINE__).name), (tp.name))) {
                            batt_m_loader_LoaderState_fail(arena, st, (tp.pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("duplicate type parameter '"), (tp.name), BATT_TEXT("'") }, 3));
                            return;
                        }
                    }
                }
            }
        }
        {
            batt_slice_m_ast_UseTypeArg _batt_it_13 = (u.args);
            for (size_t _batt_i_13 = 0; _batt_i_13 < _batt_it_13.len; _batt_i_13++) {
                int64_t ai = (int64_t)_batt_i_13;
                batt_m_ast_UseTypeArg ua = _batt_it_13.ptr[_batt_i_13];
                bool valid_p = false;
                {
                    batt_slice_m_ast_TypeParamDecl _batt_it_14 = (hf.type_params);
                    for (size_t _batt_i_14 = 0; _batt_i_14 < _batt_it_14.len; _batt_i_14++) {
                        batt_m_ast_TypeParamDecl tp = _batt_it_14.ptr[_batt_i_14];
                        if (batt_text_eq((tp.name), (ua.param_name))) {
                            valid_p = true;
                            break;
                        }
                    }
                }
                if (!(valid_p)) {
                    batt_m_loader_LoaderState_fail(arena, st, (ua.pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("unknown type parameter '"), (ua.param_name), BATT_TEXT("' for module '"), (u.name), BATT_TEXT("'") }, 5));
                    return;
                }
                {
                    int64_t _batt_e_15 = ai;
                    for (int64_t aj = INT64_C(0); aj < _batt_e_15; aj++) {
                        if (batt_text_eq((_batt_slice_get_m_ast_UseTypeArg((u.args), aj, __FILE__, __LINE__).param_name), (ua.param_name))) {
                            batt_m_loader_LoaderState_fail(arena, st, (ua.pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("duplicate type argument '"), (ua.param_name), BATT_TEXT("'") }, 3));
                            return;
                        }
                    }
                }
            }
        }
        {
            batt_slice_m_ast_UseTypeArg _batt_it_16 = (u.args);
            for (size_t _batt_i_16 = 0; _batt_i_16 < _batt_it_16.len; _batt_i_16++) {
                batt_m_ast_UseTypeArg ua = _batt_it_16.ptr[_batt_i_16];
                if (batt_text_len(((ua.typ).module_name)) > INT64_C(0)) {
                    bool found_u = false;
                    {
                        batt_slice_m_ast_UseDecl _batt_it_17 = owner_uses;
                        for (size_t _batt_i_17 = 0; _batt_i_17 < _batt_it_17.len; _batt_i_17++) {
                            batt_m_ast_UseDecl ou = _batt_it_17.ptr[_batt_i_17];
                            if (batt_text_eq((ou.alias), ((ua.typ).module_name))) {
                                found_u = true;
                                batt_m_loader_fn_load_use(arena, fs, st, owner_pkg_key, owner_m, owner_uses, owner_binds, ou);
                                if (st->has_err) {
                                    return;
                                }
                                break;
                            }
                        }
                    }
                    if (!(found_u)) {
                        batt_m_loader_LoaderState_fail(arena, st, (ua.pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("undefined module alias '"), ((ua.typ).module_name), BATT_TEXT("' in type argument '"), (ua.param_name), BATT_TEXT("'") }, 5));
                        return;
                    }
                }
            }
        }
        batt_mut_slice_m_loader_TypeParamBind b_arr = _batt_new_slice_fill_m_loader_TypeParamBind(arena, dummy_bind, ((int64_t)((hf.type_params)).len), __FILE__, __LINE__);
        batt_m_strbuf_StrBuf cb = batt_m_strbuf_make(arena);
        batt_m_strbuf_StrBuf_push_text(arena, &(cb), canon);
        {
            batt_slice_m_ast_TypeParamDecl _batt_it_18 = (hf.type_params);
            for (size_t _batt_i_18 = 0; _batt_i_18 < _batt_it_18.len; _batt_i_18++) {
                int64_t pi = (int64_t)_batt_i_18;
                batt_m_ast_TypeParamDecl tp = _batt_it_18.ptr[_batt_i_18];
                bool found_a = false;
                {
                    batt_slice_m_ast_UseTypeArg _batt_it_19 = (u.args);
                    for (size_t _batt_i_19 = 0; _batt_i_19 < _batt_it_19.len; _batt_i_19++) {
                        batt_m_ast_UseTypeArg ua = _batt_it_19.ptr[_batt_i_19];
                        if (batt_text_eq((ua.param_name), (tp.name))) {
                            batt_m_loader_TypeParamBind rb = batt_m_loader_fn_resolve_arg_bind(arena, _batt_as_ro_slice_m_loader_Module(_batt_mut_slice_sub_m_loader_Module((st->order), INT64_C(0), true, (st->order_cnt), __FILE__, __LINE__)), owner_pkg_key, owner_uses, owner_binds, ua);
                            _batt_mut_slice_set_m_loader_TypeParamBind(b_arr, pi, rb, __FILE__, __LINE__);
                            batt_m_strbuf_StrBuf_push_text(arena, &(cb), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("__"), (tp.name), BATT_TEXT("_"), batt_m_loader_fn_mangle_type_bind(arena, rb) }, 4));
                            found_a = true;
                            break;
                        }
                    }
                }
                if (!(found_a)) {
                    batt_m_loader_LoaderState_fail(arena, st, (u.pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("missing type argument '"), (tp.name), BATT_TEXT("' for module '"), (u.name), BATT_TEXT("'") }, 5));
                    return;
                }
            }
        }
        binds = _batt_as_ro_slice_m_loader_TypeParamBind(_batt_mut_slice_sub_m_loader_TypeParamBind(b_arr, INT64_C(0), true, ((int64_t)((hf.type_params)).len), __FILE__, __LINE__));
        canon = batt_m_strbuf_StrBuf_to_text(arena, &(cb));
    }
    if (batt_m_loader_fn_contains_name(arena, _batt_as_ro_slice_text(_batt_mut_slice_sub_text((st->visiting), INT64_C(0), true, (st->visiting_cnt), __FILE__, __LINE__)), (st->visiting_cnt), canon)) {
        batt_m_loader_LoaderState_fail(arena, st, (u.pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("cyclic module dependency involving '"), (u.name), BATT_TEXT("'") }, 3));
        return;
    }
    if (batt_m_loader_fn_contains_name(arena, _batt_as_ro_slice_text(_batt_mut_slice_sub_text((st->visited), INT64_C(0), true, (st->visited_cnt), __FILE__, __LINE__)), (st->visited_cnt), canon)) {
        return;
    }
    batt_text bh_dir = batt_m_strbuf_path_dir(arena, bh_path);
    batt_text impl_path = batt_m_strbuf_path_join(arena, bh_dir, batt_text_join(arena, (const batt_text[]){ (u.name), BATT_TEXT(".bt") }, 2));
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
        batt_PathKind _batt_m_20 = batt_Fs_stat(arena, fs, impl_path);
        switch (_batt_m_20) {
        case batt_PathKind_Dir: {
            {
                batt_DirListResult _batt_m_21 = batt_Fs_list_dir(arena, fs, impl_path);
                switch (_batt_m_21.tag) {
                case batt_DirListResult_tag_Ok: {
                    batt_slice_text entries = _batt_m_21.data.Ok;
                    int64_t i = INT64_C(0);
                    while (i < ((int64_t)(entries).len)) {
                        batt_text ent_name = _batt_slice_get_text(entries, i, __FILE__, __LINE__);
                        if (batt_text_ends_with(ent_name, BATT_TEXT(".bt"))) {
                            batt_text fp = batt_m_strbuf_path_join(arena, impl_path, ent_name);
                            {
                                batt_PathKind _batt_m_22 = batt_Fs_stat(arena, fs, fp);
                                switch (_batt_m_22) {
                                case batt_PathKind_File: {
                                    batt_text src = BATT_TEXT("");
                                    {
                                        batt_ReadResult _batt_m_23 = batt_Fs_read_file(arena, fs, fp);
                                        switch (_batt_m_23.tag) {
                                        case batt_ReadResult_tag_Ok: {
                                            batt_text s = _batt_m_23.data.Ok;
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
                                        batt_m_parser_ParseSourceResult _batt_m_24 = batt_m_parser_parse_source(arena, fp, src);
                                        switch (_batt_m_24.tag) {
                                        case batt_m_parser_ParseSourceResult_tag_Err: {
                                            batt_m_diag_Diag d = _batt_m_24.data.Err;
                                            batt_m_loader_LoaderState_fail(arena, st, (d.pos), (d.message));
                                            return;
                                        }
                                        case batt_m_parser_ParseSourceResult_tag_Ok: {
                                            batt_m_ast_SourceFile sf = _batt_m_24.data.Ok;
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
                batt_ReadResult _batt_m_25 = batt_Fs_read_file(arena, fs, impl_path);
                switch (_batt_m_25.tag) {
                case batt_ReadResult_tag_Ok: {
                    batt_text s = _batt_m_25.data.Ok;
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
                batt_m_parser_ParseSourceResult _batt_m_26 = batt_m_parser_parse_source(arena, impl_path, src);
                switch (_batt_m_26.tag) {
                case batt_m_parser_ParseSourceResult_tag_Err: {
                    batt_m_diag_Diag d = _batt_m_26.data.Err;
                    batt_m_loader_LoaderState_fail(arena, st, (d.pos), (d.message));
                    return;
                }
                case batt_m_parser_ParseSourceResult_tag_Ok: {
                    batt_m_ast_SourceFile sf = _batt_m_26.data.Ok;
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
    {
        batt_slice_m_ast_UseDecl _batt_it_27 = (hf.uses);
        for (size_t _batt_i_27 = 0; _batt_i_27 < _batt_it_27.len; _batt_i_27++) {
            batt_m_ast_UseDecl hu = _batt_it_27.ptr[_batt_i_27];
            batt_m_loader_fn_load_use(arena, fs, st, target_pkg_key, target_m, (hf.uses), binds, hu);
            if (st->has_err) {
                return;
            }
        }
    }
    {
        int64_t _batt_e_28 = f_cnt;
        for (int64_t fi = INT64_C(0); fi < _batt_e_28; fi++) {
            batt_m_ast_SourceFile sf = _batt_mut_slice_get_m_ast_SourceFile(files, fi, __FILE__, __LINE__);
            {
                batt_slice_m_ast_UseDecl _batt_it_29 = (sf.uses);
                for (size_t _batt_i_29 = 0; _batt_i_29 < _batt_it_29.len; _batt_i_29++) {
                    batt_m_ast_UseDecl su = _batt_it_29.ptr[_batt_i_29];
                    batt_m_loader_fn_load_use(arena, fs, st, target_pkg_key, target_m, (sf.uses), binds, su);
                    if (st->has_err) {
                        return;
                    }
                }
            }
        }
    }
    batt_m_loader_LoaderState_pop_visiting(arena, st);
    batt_m_loader_LoaderState_push_visited(arena, st, canon);
    batt_m_loader_LoaderState_push_order(arena, st, ((batt_m_loader_Module){ .name = canon, .pkg_name = target_pkg_key, .mod_name = (u.name), .pkg_dir = (target_m.dir), .type_binds = binds, .header = hf, .files = _batt_as_ro_slice_m_ast_SourceFile(_batt_mut_slice_sub_m_ast_SourceFile(files, INT64_C(0), true, f_cnt, __FILE__, __LINE__)) }));
}

static batt_m_loader_EmbedAsset batt_m_loader_fn_dummy_embed_asset(batt_arena *arena) {
    (void)arena;
    return ((batt_m_loader_EmbedAsset){ .pkg_name = BATT_TEXT(""), .rel_path = BATT_TEXT(""), .bundle_name = BATT_TEXT(""), .is_empty = true, .is_valid_utf8 = true, .content = BATT_TEXT("") });
}

static void batt_m_loader_EmbedCollector_fail(batt_arena *arena, batt_m_loader_EmbedCollector *self, batt_m_diag_Pos pos, batt_text msg) {
    (void)arena;
    (void)self;
    if (!((self->has_err))) {
        self->has_err = true;
        self->err = batt_m_diag_make(arena, pos, msg);
    }
}

static bool batt_m_loader_fn_is_safe_embed_path(batt_arena *arena, batt_text p) {
    (void)arena;
    int64_t n = batt_text_len(p);
    if (n == INT64_C(0)) {
        return false;
    }
    if ((batt_text_byte(p, INT64_C(0)) == ((uint8_t)47)) || (batt_text_byte(p, INT64_C(0)) == ((uint8_t)92))) {
        return false;
    }
    int64_t start = INT64_C(0);
    int64_t i = INT64_C(0);
    while (i <= n) {
        if ((i < n) && (batt_text_byte(p, i) == ((uint8_t)92))) {
            return false;
        }
        if ((i == n) || (batt_text_byte(p, i) == ((uint8_t)47))) {
            batt_text seg = batt_text_sub(p, start, true, i);
            if (batt_text_eq(seg, BATT_TEXT(".."))) {
                return false;
            }
            start = batt_add_i64(i, INT64_C(1));
        }
        i = batt_add_i64(i, INT64_C(1));
    }
    return true;
}

static batt_text batt_m_loader_fn_sanitize_embed_base(batt_arena *arena, batt_text p) {
    (void)arena;
    batt_text base = batt_m_strbuf_path_base(arena, p);
    batt_m_strbuf_StrBuf b = _batt_call_fn_batt_m_strbuf_with_cap(arena, batt_text_len(base), __FILE__, __LINE__);
    int64_t i = INT64_C(0);
    while (i < batt_text_len(base)) {
        uint8_t ch = batt_text_byte(base, i);
        int64_t v = batt_u8_to_i64(ch);
        if ((((((((v >= INT64_C(65)) && (v <= INT64_C(90)))) || (((v >= INT64_C(97)) && (v <= INT64_C(122))))) || (((v >= INT64_C(48)) && (v <= INT64_C(57))))) || (ch == ((uint8_t)46))) || (ch == ((uint8_t)95))) || (ch == ((uint8_t)45))) {
            batt_m_strbuf_StrBuf_push_byte(arena, &(b), ch);
        } else {
            batt_m_strbuf_StrBuf_push_byte(arena, &(b), ((uint8_t)95));
        }
        i = batt_add_i64(i, INT64_C(1));
    }
    if (batt_m_strbuf_StrBuf_len(arena, &(b)) == INT64_C(0)) {
        return BATT_TEXT("asset");
    }
    return batt_m_strbuf_StrBuf_to_text(arena, &(b));
}

static void batt_m_loader_fn_collect_embed_expr(batt_arena *arena, batt_Fs *fs, batt_m_loader_EmbedCollector *ec, batt_text pkg_name, batt_text pkg_dir, const batt_m_ast_Expr *expr) {
    (void)arena;
    if (ec->has_err) {
        return;
    }
    {
        batt_m_ast_Expr _batt_m_30 = (*(expr));
        switch (_batt_m_30.tag) {
        case batt_m_ast_Expr_tag_Embed: {
            batt_m_ast_EmbedExpr e = _batt_m_30.data.Embed;
            if (!(batt_m_loader_fn_is_safe_embed_path(arena, (e.path)))) {
                batt_m_loader_EmbedCollector_fail(arena, ec, (e.pos), BATT_TEXT("embed path must be a relative path within the package (no leading '/' or '..')"));
                return;
            }
            int64_t i = INT64_C(0);
            while (i < (ec->cnt)) {
                if (batt_text_eq((_batt_mut_slice_get_m_loader_EmbedAsset((ec->assets), i, __FILE__, __LINE__).pkg_name), pkg_name) && batt_text_eq((_batt_mut_slice_get_m_loader_EmbedAsset((ec->assets), i, __FILE__, __LINE__).rel_path), (e.path))) {
                    if ((!((e.is_bytes))) && (!((_batt_mut_slice_get_m_loader_EmbedAsset((ec->assets), i, __FILE__, __LINE__).is_valid_utf8)))) {
                        batt_m_loader_EmbedCollector_fail(arena, ec, (e.pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("embedded file '"), (e.path), BATT_TEXT("' is not valid UTF-8") }, 3));
                    }
                    return;
                }
                i = batt_add_i64(i, INT64_C(1));
            }
            batt_text full_path = batt_m_strbuf_path_join(arena, pkg_dir, (e.path));
            batt_ReadResult _batt_m_31 = batt_Fs_read_file(arena, fs, full_path);
            switch (_batt_m_31.tag) {
            case batt_ReadResult_tag_Ok: break;
            case batt_ReadResult_tag_NotFound: {
                batt_m_loader_EmbedCollector_fail(arena, ec, (e.pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("embedded file not found: '"), (e.path), BATT_TEXT("'") }, 3));
                return;
            }
            case batt_ReadResult_tag_IoError: {
                batt_m_loader_EmbedCollector_fail(arena, ec, (e.pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("failed to read embedded file: '"), (e.path), BATT_TEXT("'") }, 3));
                return;
            }
            }
            batt_text content = _batt_m_31.data.Ok;
            bool valid_utf8 = batt_m_lexer_is_valid_utf8(arena, content);
            if ((!((e.is_bytes))) && (!(valid_utf8))) {
                batt_m_loader_EmbedCollector_fail(arena, ec, (e.pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("embedded file '"), (e.path), BATT_TEXT("' is not valid UTF-8") }, 3));
                return;
            }
            if ((ec->cnt) == ((int64_t)((ec->assets)).len)) {
                int64_t nc = batt_mul_i64(((int64_t)((ec->assets)).len), INT64_C(2));
                batt_mut_slice_m_loader_EmbedAsset na = _batt_new_slice_fill_m_loader_EmbedAsset(arena, batt_m_loader_fn_dummy_embed_asset(arena), nc, __FILE__, __LINE__);
                int64_t k = INT64_C(0);
                while (k < (ec->cnt)) {
                    _batt_mut_slice_set_m_loader_EmbedAsset(na, k, _batt_mut_slice_get_m_loader_EmbedAsset((ec->assets), k, __FILE__, __LINE__), __FILE__, __LINE__);
                    k = batt_add_i64(k, INT64_C(1));
                }
                ec->assets = na;
            }
            _batt_mut_slice_set_m_loader_EmbedAsset(ec->assets, (ec->cnt), ((batt_m_loader_EmbedAsset){ .pkg_name = pkg_name, .rel_path = (e.path), .bundle_name = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("e"), batt_i64_to_text(arena, (ec->cnt)), BATT_TEXT("_"), batt_m_loader_fn_sanitize_embed_base(arena, (e.path)) }, 4), .is_empty = (batt_text_len(content) == INT64_C(0)), .is_valid_utf8 = valid_utf8, .content = content }), __FILE__, __LINE__);
            ec->cnt = batt_add_i64((ec->cnt), INT64_C(1));
            break;
        }
        case batt_m_ast_Expr_tag_Interp: {
            batt_m_ast_InterpExpr e = _batt_m_30.data.Interp;
            int64_t i = INT64_C(0);
            while (i < ((int64_t)((e.exprs)).len)) {
                batt_m_loader_fn_collect_embed_expr(arena, fs, ec, pkg_name, pkg_dir, _batt_new_m_ast_Expr(arena, _batt_slice_get_m_ast_Expr((e.exprs), i, __FILE__, __LINE__)));
                i = batt_add_i64(i, INT64_C(1));
            }
            break;
        }
        case batt_m_ast_Expr_tag_StructLit: {
            batt_m_ast_StructLit e = _batt_m_30.data.StructLit;
            int64_t i = INT64_C(0);
            while (i < ((int64_t)((e.fields)).len)) {
                batt_m_loader_fn_collect_embed_expr(arena, fs, ec, pkg_name, pkg_dir, (_batt_slice_get_m_ast_FieldInit((e.fields), i, __FILE__, __LINE__).value));
                i = batt_add_i64(i, INT64_C(1));
            }
            break;
        }
        case batt_m_ast_Expr_tag_Paren: {
            batt_m_ast_ParenExpr e = _batt_m_30.data.Paren;
            batt_m_loader_fn_collect_embed_expr(arena, fs, ec, pkg_name, pkg_dir, (e.expr));
            break;
        }
        case batt_m_ast_Expr_tag_Deref: {
            batt_m_ast_DerefExpr e = _batt_m_30.data.Deref;
            batt_m_loader_fn_collect_embed_expr(arena, fs, ec, pkg_name, pkg_dir, (e.expr));
            break;
        }
        case batt_m_ast_Expr_tag_Unary: {
            batt_m_ast_UnaryExpr e = _batt_m_30.data.Unary;
            batt_m_loader_fn_collect_embed_expr(arena, fs, ec, pkg_name, pkg_dir, (e.expr));
            break;
        }
        case batt_m_ast_Expr_tag_New: {
            batt_m_ast_NewExpr e = _batt_m_30.data.New;
            batt_m_loader_fn_collect_embed_expr(arena, fs, ec, pkg_name, pkg_dir, (e.expr));
            break;
        }
        case batt_m_ast_Expr_tag_NewSlice: {
            batt_m_ast_NewSliceExpr e = _batt_m_30.data.NewSlice;
            {
                batt_m_ast_OptExpr _batt_m_32 = (e.init);
                if (_batt_m_32.tag == batt_m_ast_OptExpr_tag_Some) {
                    const batt_m_ast_Expr *iv = _batt_m_32.data.Some;
                    batt_m_loader_fn_collect_embed_expr(arena, fs, ec, pkg_name, pkg_dir, iv);
                }
            }
            {
                batt_m_ast_OptExpr _batt_m_33 = (e.len_expr);
                if (_batt_m_33.tag == batt_m_ast_OptExpr_tag_Some) {
                    const batt_m_ast_Expr *lv = _batt_m_33.data.Some;
                    batt_m_loader_fn_collect_embed_expr(arena, fs, ec, pkg_name, pkg_dir, lv);
                }
            }
            int64_t i = INT64_C(0);
            while (i < ((int64_t)((e.elems)).len)) {
                batt_m_loader_fn_collect_embed_expr(arena, fs, ec, pkg_name, pkg_dir, _batt_new_m_ast_Expr(arena, _batt_slice_get_m_ast_Expr((e.elems), i, __FILE__, __LINE__)));
                i = batt_add_i64(i, INT64_C(1));
            }
            break;
        }
        case batt_m_ast_Expr_tag_Index: {
            batt_m_ast_IndexExpr e = _batt_m_30.data.Index;
            batt_m_loader_fn_collect_embed_expr(arena, fs, ec, pkg_name, pkg_dir, (e.x));
            batt_m_loader_fn_collect_embed_expr(arena, fs, ec, pkg_name, pkg_dir, (e.index));
            break;
        }
        case batt_m_ast_Expr_tag_Slice: {
            batt_m_ast_SliceExpr e = _batt_m_30.data.Slice;
            batt_m_loader_fn_collect_embed_expr(arena, fs, ec, pkg_name, pkg_dir, (e.x));
            {
                batt_m_ast_OptExpr _batt_m_34 = (e.low);
                if (_batt_m_34.tag == batt_m_ast_OptExpr_tag_Some) {
                    const batt_m_ast_Expr *lo = _batt_m_34.data.Some;
                    batt_m_loader_fn_collect_embed_expr(arena, fs, ec, pkg_name, pkg_dir, lo);
                }
            }
            {
                batt_m_ast_OptExpr _batt_m_35 = (e.high);
                if (_batt_m_35.tag == batt_m_ast_OptExpr_tag_Some) {
                    const batt_m_ast_Expr *hi = _batt_m_35.data.Some;
                    batt_m_loader_fn_collect_embed_expr(arena, fs, ec, pkg_name, pkg_dir, hi);
                }
            }
            break;
        }
        case batt_m_ast_Expr_tag_Keep: {
            batt_m_ast_KeepExpr e = _batt_m_30.data.Keep;
            batt_m_loader_fn_collect_embed_expr(arena, fs, ec, pkg_name, pkg_dir, (e.expr));
            break;
        }
        case batt_m_ast_Expr_tag_Binary: {
            batt_m_ast_BinaryExpr e = _batt_m_30.data.Binary;
            batt_m_loader_fn_collect_embed_expr(arena, fs, ec, pkg_name, pkg_dir, (e.left));
            batt_m_loader_fn_collect_embed_expr(arena, fs, ec, pkg_name, pkg_dir, (e.right));
            break;
        }
        case batt_m_ast_Expr_tag_Selector: {
            batt_m_ast_SelectorExpr e = _batt_m_30.data.Selector;
            batt_m_loader_fn_collect_embed_expr(arena, fs, ec, pkg_name, pkg_dir, (e.x));
            break;
        }
        case batt_m_ast_Expr_tag_Call: {
            batt_m_ast_CallExpr e = _batt_m_30.data.Call;
            batt_m_loader_fn_collect_embed_expr(arena, fs, ec, pkg_name, pkg_dir, (e.callee));
            int64_t i = INT64_C(0);
            while (i < ((int64_t)((e.effect_args)).len)) {
                batt_m_loader_fn_collect_embed_expr(arena, fs, ec, pkg_name, pkg_dir, (_batt_slice_get_m_ast_CallArg((e.effect_args), i, __FILE__, __LINE__).expr));
                i = batt_add_i64(i, INT64_C(1));
            }
            int64_t j = INT64_C(0);
            while (j < ((int64_t)((e.pure_args)).len)) {
                batt_m_loader_fn_collect_embed_expr(arena, fs, ec, pkg_name, pkg_dir, (_batt_slice_get_m_ast_CallArg((e.pure_args), j, __FILE__, __LINE__).expr));
                j = batt_add_i64(j, INT64_C(1));
            }
            break;
        }
        default: {
            break;
        }
        }
    }
}

static void batt_m_loader_fn_collect_embed_block(batt_arena *arena, batt_Fs *fs, batt_m_loader_EmbedCollector *ec, batt_text pkg_name, batt_text pkg_dir, const batt_m_ast_Block *blk) {
    (void)arena;
    int64_t i = INT64_C(0);
    while (i < ((int64_t)((blk->stmts)).len)) {
        batt_m_loader_fn_collect_embed_stmt(arena, fs, ec, pkg_name, pkg_dir, _batt_slice_get_m_ast_Stmt((blk->stmts), i, __FILE__, __LINE__));
        if (ec->has_err) {
            return;
        }
        i = batt_add_i64(i, INT64_C(1));
    }
}

static void batt_m_loader_fn_collect_embed_else(batt_arena *arena, batt_Fs *fs, batt_m_loader_EmbedCollector *ec, batt_text pkg_name, batt_text pkg_dir, batt_m_ast_ElseBranch eb) {
    (void)arena;
    {
        batt_m_ast_ElseBranch _batt_m_36 = eb;
        switch (_batt_m_36.tag) {
        case batt_m_ast_ElseBranch_tag_None: {
            break;
        }
        case batt_m_ast_ElseBranch_tag_ElseIf: {
            const batt_m_ast_IfStmt *ei = _batt_m_36.data.ElseIf;
            batt_m_loader_fn_collect_embed_expr(arena, fs, ec, pkg_name, pkg_dir, (ei->cond));
            batt_m_loader_fn_collect_embed_block(arena, fs, ec, pkg_name, pkg_dir, (ei->then_block));
            batt_m_loader_fn_collect_embed_else(arena, fs, ec, pkg_name, pkg_dir, (ei->else_branch));
            break;
        }
        case batt_m_ast_ElseBranch_tag_ElseIfLet: {
            const batt_m_ast_IfLetStmt *eil = _batt_m_36.data.ElseIfLet;
            batt_m_loader_fn_collect_embed_expr(arena, fs, ec, pkg_name, pkg_dir, (eil->value));
            batt_m_loader_fn_collect_embed_block(arena, fs, ec, pkg_name, pkg_dir, (eil->then_block));
            batt_m_loader_fn_collect_embed_else(arena, fs, ec, pkg_name, pkg_dir, (eil->else_branch));
            break;
        }
        case batt_m_ast_ElseBranch_tag_ElseBlock: {
            const batt_m_ast_Block *b = _batt_m_36.data.ElseBlock;
            batt_m_loader_fn_collect_embed_block(arena, fs, ec, pkg_name, pkg_dir, b);
            break;
        }
        }
    }
}

static void batt_m_loader_fn_collect_embed_stmt(batt_arena *arena, batt_Fs *fs, batt_m_loader_EmbedCollector *ec, batt_text pkg_name, batt_text pkg_dir, batt_m_ast_Stmt stmt) {
    (void)arena;
    if (ec->has_err) {
        return;
    }
    {
        batt_m_ast_Stmt _batt_m_37 = stmt;
        switch (_batt_m_37.tag) {
        case batt_m_ast_Stmt_tag_Let: {
            batt_m_ast_LetStmt s = _batt_m_37.data.Let;
            batt_m_loader_fn_collect_embed_expr(arena, fs, ec, pkg_name, pkg_dir, (s.value));
            break;
        }
        case batt_m_ast_Stmt_tag_LetElse: {
            batt_m_ast_LetElseStmt s = _batt_m_37.data.LetElse;
            batt_m_loader_fn_collect_embed_expr(arena, fs, ec, pkg_name, pkg_dir, (s.value));
            if (s.has_arms) {
                int64_t i = INT64_C(0);
                while (i < ((int64_t)((s.else_arms)).len)) {
                    batt_m_loader_fn_collect_embed_block(arena, fs, ec, pkg_name, pkg_dir, (_batt_slice_get_m_ast_MatchArm((s.else_arms), i, __FILE__, __LINE__).body));
                    i = batt_add_i64(i, INT64_C(1));
                }
            } else {
                batt_m_loader_fn_collect_embed_block(arena, fs, ec, pkg_name, pkg_dir, (s.else_block));
            }
            break;
        }
        case batt_m_ast_Stmt_tag_Assign: {
            batt_m_ast_AssignStmt s = _batt_m_37.data.Assign;
            {
                batt_m_ast_AssignTarget _batt_m_38 = (s.target);
                switch (_batt_m_38.tag) {
                case batt_m_ast_AssignTarget_tag_Deref: {
                    const batt_m_ast_Expr *p = _batt_m_38.data.Deref;
                    batt_m_loader_fn_collect_embed_expr(arena, fs, ec, pkg_name, pkg_dir, p);
                    break;
                }
                case batt_m_ast_AssignTarget_tag_Index: {
                    batt_m_ast_IndexTarget idx = _batt_m_38.data.Index;
                    batt_m_loader_fn_collect_embed_expr(arena, fs, ec, pkg_name, pkg_dir, (idx.index));
                    break;
                }
                case batt_m_ast_AssignTarget_tag_PtrField: {
                    batt_m_ast_PtrFieldTarget pf = _batt_m_38.data.PtrField;
                    {
                        batt_m_ast_OptExpr _batt_m_39 = (pf.index);
                        if (_batt_m_39.tag == batt_m_ast_OptExpr_tag_Some) {
                            const batt_m_ast_Expr *idx = _batt_m_39.data.Some;
                            batt_m_loader_fn_collect_embed_expr(arena, fs, ec, pkg_name, pkg_dir, idx);
                        }
                    }
                    break;
                }
                case batt_m_ast_AssignTarget_tag_Var: {
                    break;
                }
                }
            }
            batt_m_loader_fn_collect_embed_expr(arena, fs, ec, pkg_name, pkg_dir, (s.value));
            break;
        }
        case batt_m_ast_Stmt_tag_If: {
            batt_m_ast_IfStmt s = _batt_m_37.data.If;
            batt_m_loader_fn_collect_embed_expr(arena, fs, ec, pkg_name, pkg_dir, (s.cond));
            batt_m_loader_fn_collect_embed_block(arena, fs, ec, pkg_name, pkg_dir, (s.then_block));
            batt_m_loader_fn_collect_embed_else(arena, fs, ec, pkg_name, pkg_dir, (s.else_branch));
            break;
        }
        case batt_m_ast_Stmt_tag_IfLet: {
            batt_m_ast_IfLetStmt s = _batt_m_37.data.IfLet;
            batt_m_loader_fn_collect_embed_expr(arena, fs, ec, pkg_name, pkg_dir, (s.value));
            batt_m_loader_fn_collect_embed_block(arena, fs, ec, pkg_name, pkg_dir, (s.then_block));
            batt_m_loader_fn_collect_embed_else(arena, fs, ec, pkg_name, pkg_dir, (s.else_branch));
            break;
        }
        case batt_m_ast_Stmt_tag_While: {
            batt_m_ast_WhileStmt s = _batt_m_37.data.While;
            batt_m_loader_fn_collect_embed_expr(arena, fs, ec, pkg_name, pkg_dir, (s.cond));
            batt_m_loader_fn_collect_embed_block(arena, fs, ec, pkg_name, pkg_dir, (s.body));
            break;
        }
        case batt_m_ast_Stmt_tag_For: {
            batt_m_ast_ForStmt s = _batt_m_37.data.For;
            batt_m_loader_fn_collect_embed_expr(arena, fs, ec, pkg_name, pkg_dir, (s.iter_expr));
            if (s.is_range) {
                batt_m_loader_fn_collect_embed_expr(arena, fs, ec, pkg_name, pkg_dir, (s.end_expr));
            }
            batt_m_loader_fn_collect_embed_block(arena, fs, ec, pkg_name, pkg_dir, (s.body));
            break;
        }
        case batt_m_ast_Stmt_tag_Match: {
            batt_m_ast_MatchStmt s = _batt_m_37.data.Match;
            batt_m_loader_fn_collect_embed_expr(arena, fs, ec, pkg_name, pkg_dir, (s.target));
            int64_t i = INT64_C(0);
            while (i < ((int64_t)((s.arms)).len)) {
                batt_m_loader_fn_collect_embed_block(arena, fs, ec, pkg_name, pkg_dir, (_batt_slice_get_m_ast_MatchArm((s.arms), i, __FILE__, __LINE__).body));
                i = batt_add_i64(i, INT64_C(1));
            }
            break;
        }
        case batt_m_ast_Stmt_tag_Arena: {
            batt_m_ast_ArenaStmt s = _batt_m_37.data.Arena;
            batt_m_loader_fn_collect_embed_block(arena, fs, ec, pkg_name, pkg_dir, (s.body));
            break;
        }
        case batt_m_ast_Stmt_tag_Call: {
            batt_m_ast_CallStmt s = _batt_m_37.data.Call;
            batt_m_loader_fn_collect_embed_expr(arena, fs, ec, pkg_name, pkg_dir, (s.expr));
            break;
        }
        case batt_m_ast_Stmt_tag_Return: {
            batt_m_ast_ReturnStmt s = _batt_m_37.data.Return;
            {
                batt_m_ast_OptExpr _batt_m_40 = (s.value);
                if (_batt_m_40.tag == batt_m_ast_OptExpr_tag_Some) {
                    const batt_m_ast_Expr *v = _batt_m_40.data.Some;
                    batt_m_loader_fn_collect_embed_expr(arena, fs, ec, pkg_name, pkg_dir, v);
                }
            }
            break;
        }
        case batt_m_ast_Stmt_tag_Break:
        case batt_m_ast_Stmt_tag_Continue: {
            break;
        }
        }
    }
}

static void batt_m_loader_fn_collect_embed_contracts(batt_arena *arena, batt_Fs *fs, batt_m_loader_EmbedCollector *ec, batt_text pkg_name, batt_text pkg_dir, batt_slice_m_ast_ContractClause cs) {
    (void)arena;
    int64_t i = INT64_C(0);
    while (i < ((int64_t)(cs).len)) {
        batt_m_loader_fn_collect_embed_expr(arena, fs, ec, pkg_name, pkg_dir, (_batt_slice_get_m_ast_ContractClause(cs, i, __FILE__, __LINE__).cond));
        i = batt_add_i64(i, INT64_C(1));
    }
}

static void batt_m_loader_fn_collect_embed_sf(batt_arena *arena, batt_Fs *fs, batt_m_loader_EmbedCollector *ec, batt_text pkg_name, batt_text pkg_dir, batt_m_ast_SourceFile sf) {
    (void)arena;
    int64_t ti = INT64_C(0);
    while (ti < ((int64_t)((sf.types)).len)) {
        batt_m_loader_fn_collect_embed_expr(arena, fs, ec, pkg_name, pkg_dir, (_batt_slice_get_m_ast_RefinedTypeDecl((sf.types), ti, __FILE__, __LINE__).cond));
        ti = batt_add_i64(ti, INT64_C(1));
    }
    int64_t fi = INT64_C(0);
    while (fi < ((int64_t)((sf.funcs)).len)) {
        batt_m_loader_fn_collect_embed_contracts(arena, fs, ec, pkg_name, pkg_dir, (_batt_slice_get_m_ast_FuncDecl((sf.funcs), fi, __FILE__, __LINE__).contracts));
        batt_m_loader_fn_collect_embed_block(arena, fs, ec, pkg_name, pkg_dir, (_batt_slice_get_m_ast_FuncDecl((sf.funcs), fi, __FILE__, __LINE__).body));
        fi = batt_add_i64(fi, INT64_C(1));
    }
}
