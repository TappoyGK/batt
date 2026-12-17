#include "_batt_plat.h"
#include "mod_loader.h"
#include "mod_ast.h"
#include "mod_diag.h"
#include "mod_manifest.h"
#include "mod_lexer.h"
#include "mod_parser.h"
#include "mod_strbuf.h"
#include "mod_list__T_text.h"
#include "mod_list__T_ast_SourceFile.h"

typedef struct batt_m_loader_LoaderState batt_m_loader_LoaderState;
typedef struct batt_m_loader_EmbedCollector batt_m_loader_EmbedCollector;
BATT_DECLARE_SLICE(m_loader_LoaderState, batt_m_loader_LoaderState)
BATT_DECLARE_SLICE(m_loader_EmbedCollector, batt_m_loader_EmbedCollector)
struct batt_m_loader_LoaderState {
    batt_text platform_name;
    batt_m_manifest_PackageGraph graph;
    batt_m_list__T_text_List visiting;
    batt_m_list__T_text_List visited;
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
static bool batt_m_loader_fn_contains_name(batt_arena *arena, batt_slice_text arr, batt_text name);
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
#ifndef _BATT_OP_get_m_loader_TypeParamBind
#define _BATT_OP_get_m_loader_TypeParamBind
BATT_DEFINE_SLICE_GET(m_loader_TypeParamBind, batt_m_loader_TypeParamBind)
#endif
#ifndef _BATT_OP_get_m_manifest_Manifest
#define _BATT_OP_get_m_manifest_Manifest
BATT_DEFINE_SLICE_GET(m_manifest_Manifest, batt_m_manifest_Manifest)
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
#ifndef _BATT_OP_mut_get_m_loader_EmbedAsset
#define _BATT_OP_mut_get_m_loader_EmbedAsset
BATT_DEFINE_MUT_SLICE_GET(m_loader_EmbedAsset, batt_m_loader_EmbedAsset)
#endif
#ifndef _BATT_OP_mut_set_m_loader_EmbedAsset
#define _BATT_OP_mut_set_m_loader_EmbedAsset
BATT_DEFINE_MUT_SLICE_SET(m_loader_EmbedAsset, batt_m_loader_EmbedAsset)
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

batt_m_loader_LoadResult batt_m_loader_load([[maybe_unused]] batt_arena *arena, batt_Fs *fs, batt_m_ast_SourceFile main_sf, batt_m_manifest_PackageGraph graph) {
    batt_m_loader_LoaderState *st = _batt_new_m_loader_LoaderState(arena, batt_m_loader_fn_make_loader(arena, ((graph.plat).name), graph));
    batt_slice_m_loader_TypeParamBind empty_binds = ((batt_slice_m_loader_TypeParamBind){ .ptr = nullptr, .len = 0 });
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

batt_m_loader_EmbedResult batt_m_loader_collect_embeds([[maybe_unused]] batt_arena *arena, batt_Fs *fs, batt_m_ast_SourceFile main_sf, batt_slice_m_loader_Module mods, batt_text root_dir) {
    batt_m_loader_EmbedCollector *ec = _batt_new_m_loader_EmbedCollector(arena, ((batt_m_loader_EmbedCollector){ .assets = _batt_new_slice_fill_m_loader_EmbedAsset(arena, batt_m_loader_fn_dummy_embed_asset(arena), INT64_C(8), __FILE__, __LINE__), .cnt = INT64_C(0), .has_err = false, .err = batt_m_diag_make(arena, batt_m_diag_make_pos(arena, BATT_TEXT(""), INT64_C(0), INT64_C(0)), BATT_TEXT("")) }));
    {
        batt_slice_m_loader_Module _batt_it_1 = mods;
        for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1.len; _batt_i_1++) {
            batt_m_loader_Module m = _batt_it_1.ptr[_batt_i_1];
            {
                batt_slice_m_ast_RefinedTypeDecl _batt_it_2 = ((m.header).types);
                for (size_t _batt_i_2 = 0; _batt_i_2 < _batt_it_2.len; _batt_i_2++) {
                    batt_m_ast_RefinedTypeDecl ht = _batt_it_2.ptr[_batt_i_2];
                    batt_m_loader_fn_collect_embed_expr(arena, fs, ec, (m.pkg_name), (m.pkg_dir), (ht.cond));
                }
            }
            {
                batt_slice_m_ast_FuncSigDecl _batt_it_3 = ((m.header).func_sigs);
                for (size_t _batt_i_3 = 0; _batt_i_3 < _batt_it_3.len; _batt_i_3++) {
                    batt_m_ast_FuncSigDecl hf = _batt_it_3.ptr[_batt_i_3];
                    batt_m_loader_fn_collect_embed_contracts(arena, fs, ec, (m.pkg_name), (m.pkg_dir), (hf.contracts));
                }
            }
            {
                batt_slice_m_ast_SourceFile _batt_it_4 = (m.files);
                for (size_t _batt_i_4 = 0; _batt_i_4 < _batt_it_4.len; _batt_i_4++) {
                    batt_m_ast_SourceFile sf = _batt_it_4.ptr[_batt_i_4];
                    batt_m_loader_fn_collect_embed_sf(arena, fs, ec, (m.pkg_name), (m.pkg_dir), sf);
                }
            }
            if (ec->has_err) {
                return ((batt_m_loader_EmbedResult){ .tag = batt_m_loader_EmbedResult_tag_Err, .data = { .Err = (ec->err) } });
            }
        }
    }
    batt_m_loader_fn_collect_embed_sf(arena, fs, ec, BATT_TEXT(""), root_dir, main_sf);
    if (ec->has_err) {
        return ((batt_m_loader_EmbedResult){ .tag = batt_m_loader_EmbedResult_tag_Err, .data = { .Err = (ec->err) } });
    }
    return ((batt_m_loader_EmbedResult){ .tag = batt_m_loader_EmbedResult_tag_Ok, .data = { .Ok = _batt_as_ro_slice_m_loader_EmbedAsset(_batt_mut_slice_sub_m_loader_EmbedAsset((ec->assets), INT64_C(0), true, (ec->cnt), __FILE__, __LINE__)) } });
}

batt_text batt_m_loader_resolve_use_canon([[maybe_unused]] batt_arena *arena, batt_slice_m_loader_Module mods, batt_text owner_pkg, batt_slice_m_ast_UseDecl owner_uses, batt_slice_m_loader_TypeParamBind owner_binds, batt_m_ast_UseDecl u) {
    batt_text tpkg = (u.pkg_name);
    if (batt_text_len(tpkg) == INT64_C(0)) {
        tpkg = owner_pkg;
    }
    if (((int64_t)((u.args)).len) == INT64_C(0)) {
        return batt_m_loader_fn_canon_mod_name(arena, tpkg, (u.name));
    }
    {
        batt_slice_m_loader_Module _batt_it_5 = mods;
        for (size_t _batt_i_5 = 0; _batt_i_5 < _batt_it_5.len; _batt_i_5++) {
            batt_m_loader_Module m = _batt_it_5.ptr[_batt_i_5];
            if ((batt_text_eq((m.pkg_name), tpkg) && batt_text_eq((m.mod_name), (u.name))) && (((int64_t)((m.type_binds)).len) == ((int64_t)((u.args)).len))) {
                bool all_ok = true;
                {
                    batt_slice_m_loader_TypeParamBind _batt_it_6 = (m.type_binds);
                    for (size_t _batt_i_6 = 0; _batt_i_6 < _batt_it_6.len; _batt_i_6++) {
                        batt_m_loader_TypeParamBind mb = _batt_it_6.ptr[_batt_i_6];
                        bool found = false;
                        {
                            batt_slice_m_ast_UseTypeArg _batt_it_7 = (u.args);
                            for (size_t _batt_i_7 = 0; _batt_i_7 < _batt_it_7.len; _batt_i_7++) {
                                batt_m_ast_UseTypeArg ua = _batt_it_7.ptr[_batt_i_7];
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

static batt_m_loader_Module batt_m_loader_fn_dummy_module([[maybe_unused]] batt_arena *arena) {
    batt_m_diag_Pos zpos = batt_m_diag_make_pos(arena, BATT_TEXT(""), INT64_C(0), INT64_C(0));
    batt_slice_m_ast_TypeParamDecl empty_tp = ((batt_slice_m_ast_TypeParamDecl){ .ptr = nullptr, .len = 0 });
    batt_slice_m_loader_TypeParamBind empty_tb = ((batt_slice_m_loader_TypeParamBind){ .ptr = nullptr, .len = 0 });
    batt_slice_m_ast_UseDecl empty_u = ((batt_slice_m_ast_UseDecl){ .ptr = nullptr, .len = 0 });
    batt_slice_m_ast_RefinedTypeDecl empty_t = ((batt_slice_m_ast_RefinedTypeDecl){ .ptr = nullptr, .len = 0 });
    batt_slice_m_ast_StructDecl empty_s = ((batt_slice_m_ast_StructDecl){ .ptr = nullptr, .len = 0 });
    batt_slice_m_ast_EnumDecl empty_e = ((batt_slice_m_ast_EnumDecl){ .ptr = nullptr, .len = 0 });
    batt_slice_m_ast_FuncSigDecl empty_f = ((batt_slice_m_ast_FuncSigDecl){ .ptr = nullptr, .len = 0 });
    batt_slice_m_ast_SourceFile empty_sf = ((batt_slice_m_ast_SourceFile){ .ptr = nullptr, .len = 0 });
    return ((batt_m_loader_Module){ .name = BATT_TEXT(""), .pkg_name = BATT_TEXT(""), .mod_name = BATT_TEXT(""), .pkg_dir = BATT_TEXT(""), .type_binds = empty_tb, .header = ((batt_m_ast_HeaderFile){ .filename = BATT_TEXT(""), .platform_pos = zpos, .platform_name = BATT_TEXT(""), .type_params = empty_tp, .uses = empty_u, .types = empty_t, .structs = empty_s, .enums = empty_e, .func_sigs = empty_f }), .files = empty_sf });
}

static batt_m_loader_LoaderState batt_m_loader_fn_make_loader([[maybe_unused]] batt_arena *arena, batt_text platform_name, batt_m_manifest_PackageGraph graph) {
    return ((batt_m_loader_LoaderState){ .platform_name = platform_name, .graph = graph, .visiting = batt_m_list__T_text_make(arena, INT64_C(16), BATT_TEXT("")), .visited = batt_m_list__T_text_make(arena, INT64_C(32), BATT_TEXT("")), .order = _batt_new_slice_fill_m_loader_Module(arena, batt_m_loader_fn_dummy_module(arena), INT64_C(32), __FILE__, __LINE__), .order_cnt = INT64_C(0), .has_err = false, .err = batt_m_diag_make(arena, batt_m_diag_make_pos(arena, BATT_TEXT(""), INT64_C(0), INT64_C(0)), BATT_TEXT("")) });
}

static bool batt_m_loader_fn_contains_name([[maybe_unused]] batt_arena *arena, batt_slice_text arr, batt_text name) {
    {
        batt_slice_text _batt_it_8 = arr;
        for (size_t _batt_i_8 = 0; _batt_i_8 < _batt_it_8.len; _batt_i_8++) {
            batt_text x = _batt_it_8.ptr[_batt_i_8];
            if (batt_text_eq(x, name)) {
                return true;
            }
        }
    }
    return false;
}

static void batt_m_loader_LoaderState_push_order([[maybe_unused]] batt_arena *arena, [[maybe_unused]] batt_m_loader_LoaderState *self, batt_m_loader_Module m) {
    if ((self->order_cnt) == ((int64_t)((self->order)).len)) {
        int64_t nc = batt_mul_i64(((int64_t)((self->order)).len), INT64_C(2));
        batt_mut_slice_m_loader_Module next = _batt_new_slice_fill_m_loader_Module(arena, batt_m_loader_fn_dummy_module(arena), nc, __FILE__, __LINE__);
        {
            int64_t _batt_e_9 = (self->order_cnt);
            for (int64_t i = INT64_C(0); i < _batt_e_9; i++) {
                _batt_mut_slice_set_m_loader_Module(next, i, _batt_mut_slice_get_m_loader_Module((self->order), i, __FILE__, __LINE__), __FILE__, __LINE__);
            }
        }
        self->order = next;
    }
    _batt_mut_slice_set_m_loader_Module(self->order, (self->order_cnt), m, __FILE__, __LINE__);
    self->order_cnt = batt_add_i64((self->order_cnt), INT64_C(1));
}

static void batt_m_loader_LoaderState_fail([[maybe_unused]] batt_arena *arena, [[maybe_unused]] batt_m_loader_LoaderState *self, batt_m_diag_Pos pos, batt_text msg) {
    if (!((self->has_err))) {
        self->has_err = true;
        self->err = batt_m_diag_make(arena, pos, msg);
    }
}

static int64_t batt_m_loader_fn_find_pkg_manifest([[maybe_unused]] batt_arena *arena, batt_m_manifest_PackageGraph g, batt_text pkg_name) {
    {
        batt_slice_m_manifest_Manifest _batt_it_10 = (g.packages);
        for (size_t _batt_i_10 = 0; _batt_i_10 < _batt_it_10.len; _batt_i_10++) {
            int64_t i = (int64_t)_batt_i_10;
            batt_m_manifest_Manifest p = _batt_it_10.ptr[_batt_i_10];
            if (batt_text_eq((p.name), pkg_name)) {
                return i;
            }
        }
    }
    return batt_neg_i64(INT64_C(1));
}

static bool batt_m_loader_fn_has_dep([[maybe_unused]] batt_arena *arena, batt_m_manifest_Manifest m, batt_text dep_name) {
    {
        batt_slice_m_manifest_DepEntry _batt_it_11 = (m.deps);
        for (size_t _batt_i_11 = 0; _batt_i_11 < _batt_it_11.len; _batt_i_11++) {
            batt_m_manifest_DepEntry d = _batt_it_11.ptr[_batt_i_11];
            if (batt_text_eq((d.name), dep_name)) {
                return true;
            }
        }
    }
    return false;
}

static batt_text batt_m_loader_fn_find_header_in_pkg([[maybe_unused]] batt_arena *arena, batt_Fs *fs, batt_m_manifest_Manifest pkg, batt_text mod_name) {
    batt_text bh_name = batt_text_join(arena, (const batt_text[]){ mod_name, BATT_TEXT(".bh") }, 2);
    batt_text direct_path = batt_m_strbuf_path_join(arena, (pkg.dir), bh_name);
    {
        batt_PathKind _batt_m_12 = batt_Fs_stat(arena, fs, direct_path);
        if (_batt_m_12 == batt_PathKind_File) {
            return direct_path;
        }
    }
    {
        batt_m_manifest_PackageKind _batt_m_13 = (pkg.kind);
        if (_batt_m_13.tag == batt_m_manifest_PackageKind_tag_Platform) {
            batt_text mod_path = batt_m_strbuf_path_join(arena, batt_m_manifest_modules_dir(arena, pkg), bh_name);
            {
                batt_PathKind _batt_m_14 = batt_Fs_stat(arena, fs, mod_path);
                if (_batt_m_14 == batt_PathKind_File) {
                    return mod_path;
                }
            }
        }
    }
    return BATT_TEXT("");
}

static batt_text batt_m_loader_fn_canon_mod_name([[maybe_unused]] batt_arena *arena, batt_text pkg_name, batt_text mod_name) {
    if (batt_text_len(pkg_name) == INT64_C(0)) {
        return mod_name;
    }
    return batt_text_join(arena, (const batt_text[]){ pkg_name, BATT_TEXT("__"), mod_name }, 3);
}

static batt_text batt_m_loader_fn_mangle_type_bind([[maybe_unused]] batt_arena *arena, batt_m_loader_TypeParamBind b) {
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

static int64_t batt_m_loader_fn_find_bind_by_name([[maybe_unused]] batt_arena *arena, batt_slice_m_loader_TypeParamBind binds, batt_text name) {
    {
        batt_slice_m_loader_TypeParamBind _batt_it_15 = binds;
        for (size_t _batt_i_15 = 0; _batt_i_15 < _batt_it_15.len; _batt_i_15++) {
            int64_t i = (int64_t)_batt_i_15;
            batt_m_loader_TypeParamBind b = _batt_it_15.ptr[_batt_i_15];
            if (batt_text_eq((b.param_name), name)) {
                return i;
            }
        }
    }
    return batt_neg_i64(INT64_C(1));
}

static bool batt_m_loader_fn_type_bind_eq([[maybe_unused]] batt_arena *arena, batt_m_loader_TypeParamBind a, batt_m_loader_TypeParamBind b) {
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

static batt_m_loader_TypeParamBind batt_m_loader_fn_resolve_arg_bind([[maybe_unused]] batt_arena *arena, batt_slice_m_loader_Module mods, batt_text owner_pkg, batt_slice_m_ast_UseDecl owner_uses, batt_slice_m_loader_TypeParamBind owner_binds, batt_m_ast_UseTypeArg arg) {
    batt_m_ast_TypeExpr te = (arg.typ);
    if (batt_text_len((te.module_name)) > INT64_C(0)) {
        batt_text ref_canon = BATT_TEXT("");
        {
            batt_slice_m_ast_UseDecl _batt_it_16 = owner_uses;
            for (size_t _batt_i_16 = 0; _batt_i_16 < _batt_it_16.len; _batt_i_16++) {
                batt_m_ast_UseDecl ou = _batt_it_16.ptr[_batt_i_16];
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

static void batt_m_loader_fn_load_use([[maybe_unused]] batt_arena *arena, batt_Fs *fs, batt_m_loader_LoaderState *st, batt_text owner_pkg_key, batt_m_manifest_Manifest owner_m, batt_slice_m_ast_UseDecl owner_uses, batt_slice_m_loader_TypeParamBind owner_binds, batt_m_ast_UseDecl u) {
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
    batt_ReadResult _batt_m_17 = batt_Fs_read_file(arena, fs, bh_path);
    switch (_batt_m_17.tag) {
    case batt_ReadResult_tag_Ok: break;
    default: {
        batt_m_loader_LoaderState_fail(arena, st, (u.pos), BATT_TEXT("failed to read module header"));
        return;
    }
    }
    batt_text bh_src = _batt_m_17.data.Ok;
    batt_m_parser_ParseHeaderResult _batt_m_18 = batt_m_parser_parse_header(arena, bh_path, bh_src);
    switch (_batt_m_18.tag) {
    case batt_m_parser_ParseHeaderResult_tag_Ok: break;
    case batt_m_parser_ParseHeaderResult_tag_Err: {
        batt_m_diag_Diag d = _batt_m_18.data.Err;
        batt_m_loader_LoaderState_fail(arena, st, (d.pos), (d.message));
        return;
    }
    }
    batt_m_ast_HeaderFile hf = _batt_m_18.data.Ok;
    if ((batt_text_len((hf.platform_name)) > INT64_C(0)) && (!(batt_text_eq((hf.platform_name), (st->platform_name))))) {
        batt_m_loader_LoaderState_fail(arena, st, (hf.platform_pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("module '"), (u.name), BATT_TEXT("' declares platform '"), (hf.platform_name), BATT_TEXT("', expected '"), (st->platform_name), BATT_TEXT("'") }, 7));
        return;
    }
    batt_m_diag_Pos zpos = batt_m_diag_make_pos(arena, BATT_TEXT(""), INT64_C(0), INT64_C(0));
    batt_m_ast_TypeExpr dummy_te = ((batt_m_ast_TypeExpr){ .pos = zpos, .is_mut = false, .is_ptr = false, .is_slice = false, .module_name = BATT_TEXT(""), .name = BATT_TEXT("") });
    batt_m_loader_TypeParamBind dummy_bind = ((batt_m_loader_TypeParamBind){ .param_name = BATT_TEXT(""), .target_mod = BATT_TEXT(""), .target_type = dummy_te });
    batt_slice_m_loader_TypeParamBind binds = ((batt_slice_m_loader_TypeParamBind){ .ptr = nullptr, .len = 0 });
    batt_text canon = batt_m_loader_fn_canon_mod_name(arena, target_pkg_key, (u.name));
    if (((int64_t)((hf.type_params)).len) == INT64_C(0)) {
        if (((int64_t)((u.args)).len) > INT64_C(0)) {
            batt_m_loader_LoaderState_fail(arena, st, (_batt_slice_get_m_ast_UseTypeArg((u.args), INT64_C(0), __FILE__, __LINE__).pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("module '"), (u.name), BATT_TEXT("' does not take type parameters") }, 3));
            return;
        }
    } else {
        {
            batt_slice_m_ast_TypeParamDecl _batt_it_19 = (hf.type_params);
            for (size_t _batt_i_19 = 0; _batt_i_19 < _batt_it_19.len; _batt_i_19++) {
                int64_t pi = (int64_t)_batt_i_19;
                batt_m_ast_TypeParamDecl tp = _batt_it_19.ptr[_batt_i_19];
                {
                    int64_t _batt_e_20 = pi;
                    for (int64_t pj = INT64_C(0); pj < _batt_e_20; pj++) {
                        if (batt_text_eq((_batt_slice_get_m_ast_TypeParamDecl((hf.type_params), pj, __FILE__, __LINE__).name), (tp.name))) {
                            batt_m_loader_LoaderState_fail(arena, st, (tp.pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("duplicate type parameter '"), (tp.name), BATT_TEXT("'") }, 3));
                            return;
                        }
                    }
                }
            }
        }
        {
            batt_slice_m_ast_UseTypeArg _batt_it_21 = (u.args);
            for (size_t _batt_i_21 = 0; _batt_i_21 < _batt_it_21.len; _batt_i_21++) {
                int64_t ai = (int64_t)_batt_i_21;
                batt_m_ast_UseTypeArg ua = _batt_it_21.ptr[_batt_i_21];
                bool valid_p = false;
                {
                    batt_slice_m_ast_TypeParamDecl _batt_it_22 = (hf.type_params);
                    for (size_t _batt_i_22 = 0; _batt_i_22 < _batt_it_22.len; _batt_i_22++) {
                        batt_m_ast_TypeParamDecl tp = _batt_it_22.ptr[_batt_i_22];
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
                    int64_t _batt_e_23 = ai;
                    for (int64_t aj = INT64_C(0); aj < _batt_e_23; aj++) {
                        if (batt_text_eq((_batt_slice_get_m_ast_UseTypeArg((u.args), aj, __FILE__, __LINE__).param_name), (ua.param_name))) {
                            batt_m_loader_LoaderState_fail(arena, st, (ua.pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("duplicate type argument '"), (ua.param_name), BATT_TEXT("'") }, 3));
                            return;
                        }
                    }
                }
            }
        }
        {
            batt_slice_m_ast_UseTypeArg _batt_it_24 = (u.args);
            for (size_t _batt_i_24 = 0; _batt_i_24 < _batt_it_24.len; _batt_i_24++) {
                batt_m_ast_UseTypeArg ua = _batt_it_24.ptr[_batt_i_24];
                if (batt_text_len(((ua.typ).module_name)) > INT64_C(0)) {
                    bool found_u = false;
                    {
                        batt_slice_m_ast_UseDecl _batt_it_25 = owner_uses;
                        for (size_t _batt_i_25 = 0; _batt_i_25 < _batt_it_25.len; _batt_i_25++) {
                            batt_m_ast_UseDecl ou = _batt_it_25.ptr[_batt_i_25];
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
            batt_slice_m_ast_TypeParamDecl _batt_it_26 = (hf.type_params);
            for (size_t _batt_i_26 = 0; _batt_i_26 < _batt_it_26.len; _batt_i_26++) {
                int64_t pi = (int64_t)_batt_i_26;
                batt_m_ast_TypeParamDecl tp = _batt_it_26.ptr[_batt_i_26];
                bool found_a = false;
                {
                    batt_slice_m_ast_UseTypeArg _batt_it_27 = (u.args);
                    for (size_t _batt_i_27 = 0; _batt_i_27 < _batt_it_27.len; _batt_i_27++) {
                        batt_m_ast_UseTypeArg ua = _batt_it_27.ptr[_batt_i_27];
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
    if (batt_m_loader_fn_contains_name(arena, batt_m_list__T_text_List_slice(arena, &((st->visiting))), canon)) {
        batt_m_loader_LoaderState_fail(arena, st, (u.pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("cyclic module dependency involving '"), (u.name), BATT_TEXT("'") }, 3));
        return;
    }
    if (batt_m_loader_fn_contains_name(arena, batt_m_list__T_text_List_slice(arena, &((st->visited))), canon)) {
        return;
    }
    batt_text bh_dir = batt_m_strbuf_path_dir(arena, bh_path);
    batt_text impl_path = batt_m_strbuf_path_join(arena, bh_dir, batt_text_join(arena, (const batt_text[]){ (u.name), BATT_TEXT(".bt") }, 2));
    batt_slice_m_ast_UseDecl empty_u = ((batt_slice_m_ast_UseDecl){ .ptr = nullptr, .len = 0 });
    batt_slice_m_ast_RefinedTypeDecl empty_t = ((batt_slice_m_ast_RefinedTypeDecl){ .ptr = nullptr, .len = 0 });
    batt_slice_m_ast_StructDecl empty_s = ((batt_slice_m_ast_StructDecl){ .ptr = nullptr, .len = 0 });
    batt_slice_m_ast_EnumDecl empty_e = ((batt_slice_m_ast_EnumDecl){ .ptr = nullptr, .len = 0 });
    batt_slice_m_ast_FuncDecl empty_fn = ((batt_slice_m_ast_FuncDecl){ .ptr = nullptr, .len = 0 });
    batt_m_ast_SourceFile dummy_sf = ((batt_m_ast_SourceFile){ .filename = BATT_TEXT(""), .platform_pos = zpos, .platform_name = BATT_TEXT(""), .uses = empty_u, .types = empty_t, .structs = empty_s, .enums = empty_e, .funcs = empty_fn });
    batt_m_list__T_ast_SourceFile_List files = batt_m_list__T_ast_SourceFile_make(arena, INT64_C(8), dummy_sf);
    {
        batt_PathKind _batt_m_28 = batt_Fs_stat(arena, fs, impl_path);
        switch (_batt_m_28) {
        case batt_PathKind_Dir: {
            batt_DirListResult _batt_m_29 = batt_Fs_list_dir(arena, fs, impl_path);
            switch (_batt_m_29.tag) {
            case batt_DirListResult_tag_Ok: break;
            default: {
                batt_m_loader_LoaderState_fail(arena, st, (u.pos), BATT_TEXT("failed to list module directory"));
                return;
            }
            }
            batt_slice_text entries = _batt_m_29.data.Ok;
            {
                batt_slice_text _batt_it_30 = entries;
                for (size_t _batt_i_30 = 0; _batt_i_30 < _batt_it_30.len; _batt_i_30++) {
                    batt_text ent_name = _batt_it_30.ptr[_batt_i_30];
                    if (batt_text_ends_with(ent_name, BATT_TEXT(".bt"))) {
                        batt_text fp = batt_m_strbuf_path_join(arena, impl_path, ent_name);
                        {
                            batt_PathKind _batt_m_31 = batt_Fs_stat(arena, fs, fp);
                            if (_batt_m_31 == batt_PathKind_File) {
                                batt_ReadResult _batt_m_32 = batt_Fs_read_file(arena, fs, fp);
                                switch (_batt_m_32.tag) {
                                case batt_ReadResult_tag_Ok: break;
                                default: {
                                    batt_m_loader_LoaderState_fail(arena, st, batt_m_diag_make_pos(arena, fp, INT64_C(0), INT64_C(0)), BATT_TEXT("failed to read module file"));
                                    return;
                                }
                                }
                                batt_text src = _batt_m_32.data.Ok;
                                batt_m_parser_ParseSourceResult _batt_m_33 = batt_m_parser_parse_source(arena, fp, src);
                                switch (_batt_m_33.tag) {
                                case batt_m_parser_ParseSourceResult_tag_Ok: break;
                                case batt_m_parser_ParseSourceResult_tag_Err: {
                                    batt_m_diag_Diag d = _batt_m_33.data.Err;
                                    batt_m_loader_LoaderState_fail(arena, st, (d.pos), (d.message));
                                    return;
                                }
                                }
                                batt_m_ast_SourceFile sf = _batt_m_33.data.Ok;
                                if ((batt_text_len((sf.platform_name)) > INT64_C(0)) && (!(batt_text_eq((sf.platform_name), (st->platform_name))))) {
                                    batt_m_loader_LoaderState_fail(arena, st, (sf.platform_pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("module '"), (u.name), BATT_TEXT("' file declares platform '"), (sf.platform_name), BATT_TEXT("', expected '"), (st->platform_name), BATT_TEXT("'") }, 7));
                                    return;
                                }
                                batt_m_list__T_ast_SourceFile_List_push(arena, &(files), sf);
                            }
                        }
                    }
                }
            }
            if ((batt_m_list__T_ast_SourceFile_List_len(arena, &(files)) == INT64_C(0)) && (((int64_t)((hf.func_sigs)).len) > INT64_C(0))) {
                batt_m_loader_LoaderState_fail(arena, st, (u.pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("module directory "), impl_path, BATT_TEXT(" contains no .bt files") }, 3));
                return;
            }
            break;
        }
        case batt_PathKind_File: {
            batt_ReadResult _batt_m_34 = batt_Fs_read_file(arena, fs, impl_path);
            switch (_batt_m_34.tag) {
            case batt_ReadResult_tag_Ok: break;
            default: {
                batt_m_loader_LoaderState_fail(arena, st, batt_m_diag_make_pos(arena, impl_path, INT64_C(0), INT64_C(0)), BATT_TEXT("failed to read module file"));
                return;
            }
            }
            batt_text src = _batt_m_34.data.Ok;
            batt_m_parser_ParseSourceResult _batt_m_35 = batt_m_parser_parse_source(arena, impl_path, src);
            switch (_batt_m_35.tag) {
            case batt_m_parser_ParseSourceResult_tag_Ok: break;
            case batt_m_parser_ParseSourceResult_tag_Err: {
                batt_m_diag_Diag d = _batt_m_35.data.Err;
                batt_m_loader_LoaderState_fail(arena, st, (d.pos), (d.message));
                return;
            }
            }
            batt_m_ast_SourceFile sf = _batt_m_35.data.Ok;
            if ((batt_text_len((sf.platform_name)) > INT64_C(0)) && (!(batt_text_eq((sf.platform_name), (st->platform_name))))) {
                batt_m_loader_LoaderState_fail(arena, st, (sf.platform_pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("module '"), (u.name), BATT_TEXT("' file declares platform '"), (sf.platform_name), BATT_TEXT("', expected '"), (st->platform_name), BATT_TEXT("'") }, 7));
                return;
            }
            batt_m_list__T_ast_SourceFile_List_push(arena, &(files), sf);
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
    batt_m_list__T_text_List_push(arena, &((st->visiting)), canon);
    {
        batt_slice_m_ast_UseDecl _batt_it_36 = (hf.uses);
        for (size_t _batt_i_36 = 0; _batt_i_36 < _batt_it_36.len; _batt_i_36++) {
            batt_m_ast_UseDecl hu = _batt_it_36.ptr[_batt_i_36];
            batt_m_loader_fn_load_use(arena, fs, st, target_pkg_key, target_m, (hf.uses), binds, hu);
            if (st->has_err) {
                return;
            }
        }
    }
    batt_slice_m_ast_SourceFile file_slice = batt_m_list__T_ast_SourceFile_List_slice(arena, &(files));
    {
        batt_slice_m_ast_SourceFile _batt_it_37 = file_slice;
        for (size_t _batt_i_37 = 0; _batt_i_37 < _batt_it_37.len; _batt_i_37++) {
            batt_m_ast_SourceFile sf = _batt_it_37.ptr[_batt_i_37];
            {
                batt_slice_m_ast_UseDecl _batt_it_38 = (sf.uses);
                for (size_t _batt_i_38 = 0; _batt_i_38 < _batt_it_38.len; _batt_i_38++) {
                    batt_m_ast_UseDecl su = _batt_it_38.ptr[_batt_i_38];
                    batt_m_loader_fn_load_use(arena, fs, st, target_pkg_key, target_m, (sf.uses), binds, su);
                    if (st->has_err) {
                        return;
                    }
                }
            }
        }
    }
    batt_m_list__T_text_List_pop(arena, &((st->visiting)));
    batt_m_list__T_text_List_push(arena, &((st->visited)), canon);
    batt_m_loader_LoaderState_push_order(arena, st, ((batt_m_loader_Module){ .name = canon, .pkg_name = target_pkg_key, .mod_name = (u.name), .pkg_dir = (target_m.dir), .type_binds = binds, .header = hf, .files = file_slice }));
}

static batt_m_loader_EmbedAsset batt_m_loader_fn_dummy_embed_asset([[maybe_unused]] batt_arena *arena) {
    return ((batt_m_loader_EmbedAsset){ .pkg_name = BATT_TEXT(""), .rel_path = BATT_TEXT(""), .bundle_name = BATT_TEXT(""), .is_empty = true, .is_valid_utf8 = true, .content = BATT_TEXT("") });
}

static void batt_m_loader_EmbedCollector_fail([[maybe_unused]] batt_arena *arena, [[maybe_unused]] batt_m_loader_EmbedCollector *self, batt_m_diag_Pos pos, batt_text msg) {
    if (!((self->has_err))) {
        self->has_err = true;
        self->err = batt_m_diag_make(arena, pos, msg);
    }
}

static bool batt_m_loader_fn_is_safe_embed_path([[maybe_unused]] batt_arena *arena, batt_text p) {
    int64_t n = batt_text_len(p);
    if (n == INT64_C(0)) {
        return false;
    }
    if ((batt_text_byte(p, INT64_C(0)) == ((uint8_t)47)) || (batt_text_byte(p, INT64_C(0)) == ((uint8_t)92))) {
        return false;
    }
    int64_t start = INT64_C(0);
    {
        int64_t _batt_s_39 = INT64_C(0);
        int64_t _batt_e_39 = n;
        bool _batt_go_39 = (_batt_s_39 <= _batt_e_39);
        for (int64_t i = _batt_s_39; _batt_go_39; _batt_go_39 = (i < _batt_e_39), i = _batt_go_39 ? (i + 1) : i) {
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
        }
    }
    return true;
}

static batt_text batt_m_loader_fn_sanitize_embed_base([[maybe_unused]] batt_arena *arena, batt_text p) {
    batt_text base = batt_m_strbuf_path_base(arena, p);
    batt_m_strbuf_StrBuf b = _batt_call_fn_batt_m_strbuf_with_cap(arena, batt_text_len(base), __FILE__, __LINE__);
    {
        batt_text _batt_it_40 = base;
        for (size_t _batt_i_40 = 0; _batt_i_40 < _batt_it_40.len; _batt_i_40++) {
            uint8_t ch = _batt_it_40.ptr[_batt_i_40];
            int64_t v = batt_u8_to_i64(ch);
            if ((((((((v >= INT64_C(65)) && (v <= INT64_C(90)))) || (((v >= INT64_C(97)) && (v <= INT64_C(122))))) || (((v >= INT64_C(48)) && (v <= INT64_C(57))))) || (ch == ((uint8_t)46))) || (ch == ((uint8_t)95))) || (ch == ((uint8_t)45))) {
                batt_m_strbuf_StrBuf_push_byte(arena, &(b), ch);
            } else {
                batt_m_strbuf_StrBuf_push_byte(arena, &(b), ((uint8_t)95));
            }
        }
    }
    if (batt_m_strbuf_StrBuf_len(arena, &(b)) == INT64_C(0)) {
        return BATT_TEXT("asset");
    }
    return batt_m_strbuf_StrBuf_to_text(arena, &(b));
}

static void batt_m_loader_fn_collect_embed_expr([[maybe_unused]] batt_arena *arena, batt_Fs *fs, batt_m_loader_EmbedCollector *ec, batt_text pkg_name, batt_text pkg_dir, const batt_m_ast_Expr *expr) {
    if (ec->has_err) {
        return;
    }
    {
        batt_m_ast_Expr _batt_m_41 = (*(expr));
        switch (_batt_m_41.tag) {
        case batt_m_ast_Expr_tag_Embed: {
            batt_m_ast_EmbedExpr e = _batt_m_41.data.Embed;
            if (!(batt_m_loader_fn_is_safe_embed_path(arena, (e.path)))) {
                batt_m_loader_EmbedCollector_fail(arena, ec, (e.pos), BATT_TEXT("embed path must be a relative path within the package (no leading '/' or '..')"));
                return;
            }
            {
                int64_t _batt_e_42 = (ec->cnt);
                for (int64_t i = INT64_C(0); i < _batt_e_42; i++) {
                    if (batt_text_eq((_batt_mut_slice_get_m_loader_EmbedAsset((ec->assets), i, __FILE__, __LINE__).pkg_name), pkg_name) && batt_text_eq((_batt_mut_slice_get_m_loader_EmbedAsset((ec->assets), i, __FILE__, __LINE__).rel_path), (e.path))) {
                        if ((!((e.is_bytes))) && (!((_batt_mut_slice_get_m_loader_EmbedAsset((ec->assets), i, __FILE__, __LINE__).is_valid_utf8)))) {
                            batt_m_loader_EmbedCollector_fail(arena, ec, (e.pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("embedded file '"), (e.path), BATT_TEXT("' is not valid UTF-8") }, 3));
                        }
                        return;
                    }
                }
            }
            batt_text full_path = batt_m_strbuf_path_join(arena, pkg_dir, (e.path));
            batt_ReadResult _batt_m_43 = batt_Fs_read_file(arena, fs, full_path);
            switch (_batt_m_43.tag) {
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
            batt_text content = _batt_m_43.data.Ok;
            bool valid_utf8 = batt_m_lexer_is_valid_utf8(arena, content);
            if ((!((e.is_bytes))) && (!(valid_utf8))) {
                batt_m_loader_EmbedCollector_fail(arena, ec, (e.pos), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("embedded file '"), (e.path), BATT_TEXT("' is not valid UTF-8") }, 3));
                return;
            }
            if ((ec->cnt) == ((int64_t)((ec->assets)).len)) {
                int64_t nc = batt_mul_i64(((int64_t)((ec->assets)).len), INT64_C(2));
                batt_mut_slice_m_loader_EmbedAsset na = _batt_new_slice_fill_m_loader_EmbedAsset(arena, batt_m_loader_fn_dummy_embed_asset(arena), nc, __FILE__, __LINE__);
                {
                    int64_t _batt_e_44 = (ec->cnt);
                    for (int64_t k = INT64_C(0); k < _batt_e_44; k++) {
                        _batt_mut_slice_set_m_loader_EmbedAsset(na, k, _batt_mut_slice_get_m_loader_EmbedAsset((ec->assets), k, __FILE__, __LINE__), __FILE__, __LINE__);
                    }
                }
                ec->assets = na;
            }
            _batt_mut_slice_set_m_loader_EmbedAsset(ec->assets, (ec->cnt), ((batt_m_loader_EmbedAsset){ .pkg_name = pkg_name, .rel_path = (e.path), .bundle_name = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("e"), batt_i64_to_text(arena, (ec->cnt)), BATT_TEXT("_"), batt_m_loader_fn_sanitize_embed_base(arena, (e.path)) }, 4), .is_empty = (batt_text_len(content) == INT64_C(0)), .is_valid_utf8 = valid_utf8, .content = content }), __FILE__, __LINE__);
            ec->cnt = batt_add_i64((ec->cnt), INT64_C(1));
            break;
        }
        case batt_m_ast_Expr_tag_Interp: {
            batt_m_ast_InterpExpr e = _batt_m_41.data.Interp;
            {
                batt_slice_m_ast_Expr _batt_it_45 = (e.exprs);
                for (size_t _batt_i_45 = 0; _batt_i_45 < _batt_it_45.len; _batt_i_45++) {
                    batt_m_ast_Expr ex = _batt_it_45.ptr[_batt_i_45];
                    batt_m_loader_fn_collect_embed_expr(arena, fs, ec, pkg_name, pkg_dir, _batt_new_m_ast_Expr(arena, ex));
                }
            }
            break;
        }
        case batt_m_ast_Expr_tag_StructLit: {
            batt_m_ast_StructLit e = _batt_m_41.data.StructLit;
            {
                batt_slice_m_ast_FieldInit _batt_it_46 = (e.fields);
                for (size_t _batt_i_46 = 0; _batt_i_46 < _batt_it_46.len; _batt_i_46++) {
                    batt_m_ast_FieldInit f = _batt_it_46.ptr[_batt_i_46];
                    batt_m_loader_fn_collect_embed_expr(arena, fs, ec, pkg_name, pkg_dir, (f.value));
                }
            }
            break;
        }
        case batt_m_ast_Expr_tag_Paren: {
            batt_m_ast_ParenExpr e = _batt_m_41.data.Paren;
            batt_m_loader_fn_collect_embed_expr(arena, fs, ec, pkg_name, pkg_dir, (e.expr));
            break;
        }
        case batt_m_ast_Expr_tag_Deref: {
            batt_m_ast_DerefExpr e = _batt_m_41.data.Deref;
            batt_m_loader_fn_collect_embed_expr(arena, fs, ec, pkg_name, pkg_dir, (e.expr));
            break;
        }
        case batt_m_ast_Expr_tag_Unary: {
            batt_m_ast_UnaryExpr e = _batt_m_41.data.Unary;
            batt_m_loader_fn_collect_embed_expr(arena, fs, ec, pkg_name, pkg_dir, (e.expr));
            break;
        }
        case batt_m_ast_Expr_tag_New: {
            batt_m_ast_NewExpr e = _batt_m_41.data.New;
            batt_m_loader_fn_collect_embed_expr(arena, fs, ec, pkg_name, pkg_dir, (e.expr));
            break;
        }
        case batt_m_ast_Expr_tag_NewSlice: {
            batt_m_ast_NewSliceExpr e = _batt_m_41.data.NewSlice;
            {
                batt_m_ast_OptExpr _batt_m_47 = (e.init);
                if (_batt_m_47.tag == batt_m_ast_OptExpr_tag_Some) {
                    const batt_m_ast_Expr *iv = _batt_m_47.data.Some;
                    batt_m_loader_fn_collect_embed_expr(arena, fs, ec, pkg_name, pkg_dir, iv);
                }
            }
            {
                batt_m_ast_OptExpr _batt_m_48 = (e.len_expr);
                if (_batt_m_48.tag == batt_m_ast_OptExpr_tag_Some) {
                    const batt_m_ast_Expr *lv = _batt_m_48.data.Some;
                    batt_m_loader_fn_collect_embed_expr(arena, fs, ec, pkg_name, pkg_dir, lv);
                }
            }
            {
                batt_slice_m_ast_Expr _batt_it_49 = (e.elems);
                for (size_t _batt_i_49 = 0; _batt_i_49 < _batt_it_49.len; _batt_i_49++) {
                    batt_m_ast_Expr el = _batt_it_49.ptr[_batt_i_49];
                    batt_m_loader_fn_collect_embed_expr(arena, fs, ec, pkg_name, pkg_dir, _batt_new_m_ast_Expr(arena, el));
                }
            }
            break;
        }
        case batt_m_ast_Expr_tag_Index: {
            batt_m_ast_IndexExpr e = _batt_m_41.data.Index;
            batt_m_loader_fn_collect_embed_expr(arena, fs, ec, pkg_name, pkg_dir, (e.x));
            batt_m_loader_fn_collect_embed_expr(arena, fs, ec, pkg_name, pkg_dir, (e.index));
            break;
        }
        case batt_m_ast_Expr_tag_Slice: {
            batt_m_ast_SliceExpr e = _batt_m_41.data.Slice;
            batt_m_loader_fn_collect_embed_expr(arena, fs, ec, pkg_name, pkg_dir, (e.x));
            {
                batt_m_ast_OptExpr _batt_m_50 = (e.low);
                if (_batt_m_50.tag == batt_m_ast_OptExpr_tag_Some) {
                    const batt_m_ast_Expr *lo = _batt_m_50.data.Some;
                    batt_m_loader_fn_collect_embed_expr(arena, fs, ec, pkg_name, pkg_dir, lo);
                }
            }
            {
                batt_m_ast_OptExpr _batt_m_51 = (e.high);
                if (_batt_m_51.tag == batt_m_ast_OptExpr_tag_Some) {
                    const batt_m_ast_Expr *hi = _batt_m_51.data.Some;
                    batt_m_loader_fn_collect_embed_expr(arena, fs, ec, pkg_name, pkg_dir, hi);
                }
            }
            break;
        }
        case batt_m_ast_Expr_tag_Keep: {
            batt_m_ast_KeepExpr e = _batt_m_41.data.Keep;
            batt_m_loader_fn_collect_embed_expr(arena, fs, ec, pkg_name, pkg_dir, (e.expr));
            break;
        }
        case batt_m_ast_Expr_tag_Binary: {
            batt_m_ast_BinaryExpr e = _batt_m_41.data.Binary;
            batt_m_loader_fn_collect_embed_expr(arena, fs, ec, pkg_name, pkg_dir, (e.left));
            batt_m_loader_fn_collect_embed_expr(arena, fs, ec, pkg_name, pkg_dir, (e.right));
            break;
        }
        case batt_m_ast_Expr_tag_Selector: {
            batt_m_ast_SelectorExpr e = _batt_m_41.data.Selector;
            batt_m_loader_fn_collect_embed_expr(arena, fs, ec, pkg_name, pkg_dir, (e.x));
            break;
        }
        case batt_m_ast_Expr_tag_Call: {
            batt_m_ast_CallExpr e = _batt_m_41.data.Call;
            batt_m_loader_fn_collect_embed_expr(arena, fs, ec, pkg_name, pkg_dir, (e.callee));
            {
                batt_slice_m_ast_CallArg _batt_it_52 = (e.effect_args);
                for (size_t _batt_i_52 = 0; _batt_i_52 < _batt_it_52.len; _batt_i_52++) {
                    batt_m_ast_CallArg ea = _batt_it_52.ptr[_batt_i_52];
                    batt_m_loader_fn_collect_embed_expr(arena, fs, ec, pkg_name, pkg_dir, (ea.expr));
                }
            }
            {
                batt_slice_m_ast_CallArg _batt_it_53 = (e.pure_args);
                for (size_t _batt_i_53 = 0; _batt_i_53 < _batt_it_53.len; _batt_i_53++) {
                    batt_m_ast_CallArg pa = _batt_it_53.ptr[_batt_i_53];
                    batt_m_loader_fn_collect_embed_expr(arena, fs, ec, pkg_name, pkg_dir, (pa.expr));
                }
            }
            break;
        }
        default: {
            break;
        }
        }
    }
}

static void batt_m_loader_fn_collect_embed_block([[maybe_unused]] batt_arena *arena, batt_Fs *fs, batt_m_loader_EmbedCollector *ec, batt_text pkg_name, batt_text pkg_dir, const batt_m_ast_Block *blk) {
    {
        batt_slice_m_ast_Stmt _batt_it_54 = (blk->stmts);
        for (size_t _batt_i_54 = 0; _batt_i_54 < _batt_it_54.len; _batt_i_54++) {
            batt_m_ast_Stmt stmt = _batt_it_54.ptr[_batt_i_54];
            batt_m_loader_fn_collect_embed_stmt(arena, fs, ec, pkg_name, pkg_dir, stmt);
            if (ec->has_err) {
                return;
            }
        }
    }
}

static void batt_m_loader_fn_collect_embed_else([[maybe_unused]] batt_arena *arena, batt_Fs *fs, batt_m_loader_EmbedCollector *ec, batt_text pkg_name, batt_text pkg_dir, batt_m_ast_ElseBranch eb) {
    {
        batt_m_ast_ElseBranch _batt_m_55 = eb;
        switch (_batt_m_55.tag) {
        case batt_m_ast_ElseBranch_tag_None: {
            break;
        }
        case batt_m_ast_ElseBranch_tag_ElseIf: {
            const batt_m_ast_IfStmt *ei = _batt_m_55.data.ElseIf;
            batt_m_loader_fn_collect_embed_expr(arena, fs, ec, pkg_name, pkg_dir, (ei->cond));
            batt_m_loader_fn_collect_embed_block(arena, fs, ec, pkg_name, pkg_dir, (ei->then_block));
            batt_m_loader_fn_collect_embed_else(arena, fs, ec, pkg_name, pkg_dir, (ei->else_branch));
            break;
        }
        case batt_m_ast_ElseBranch_tag_ElseIfLet: {
            const batt_m_ast_IfLetStmt *eil = _batt_m_55.data.ElseIfLet;
            batt_m_loader_fn_collect_embed_expr(arena, fs, ec, pkg_name, pkg_dir, (eil->value));
            batt_m_loader_fn_collect_embed_block(arena, fs, ec, pkg_name, pkg_dir, (eil->then_block));
            batt_m_loader_fn_collect_embed_else(arena, fs, ec, pkg_name, pkg_dir, (eil->else_branch));
            break;
        }
        case batt_m_ast_ElseBranch_tag_ElseBlock: {
            const batt_m_ast_Block *b = _batt_m_55.data.ElseBlock;
            batt_m_loader_fn_collect_embed_block(arena, fs, ec, pkg_name, pkg_dir, b);
            break;
        }
        }
    }
}

static void batt_m_loader_fn_collect_embed_stmt([[maybe_unused]] batt_arena *arena, batt_Fs *fs, batt_m_loader_EmbedCollector *ec, batt_text pkg_name, batt_text pkg_dir, batt_m_ast_Stmt stmt) {
    if (ec->has_err) {
        return;
    }
    {
        batt_m_ast_Stmt _batt_m_56 = stmt;
        switch (_batt_m_56.tag) {
        case batt_m_ast_Stmt_tag_Let: {
            batt_m_ast_LetStmt s = _batt_m_56.data.Let;
            batt_m_loader_fn_collect_embed_expr(arena, fs, ec, pkg_name, pkg_dir, (s.value));
            break;
        }
        case batt_m_ast_Stmt_tag_LetElse: {
            batt_m_ast_LetElseStmt s = _batt_m_56.data.LetElse;
            batt_m_loader_fn_collect_embed_expr(arena, fs, ec, pkg_name, pkg_dir, (s.value));
            if (s.has_arms) {
                {
                    batt_slice_m_ast_MatchArm _batt_it_57 = (s.else_arms);
                    for (size_t _batt_i_57 = 0; _batt_i_57 < _batt_it_57.len; _batt_i_57++) {
                        batt_m_ast_MatchArm arm = _batt_it_57.ptr[_batt_i_57];
                        batt_m_loader_fn_collect_embed_block(arena, fs, ec, pkg_name, pkg_dir, (arm.body));
                    }
                }
            } else {
                batt_m_loader_fn_collect_embed_block(arena, fs, ec, pkg_name, pkg_dir, (s.else_block));
            }
            break;
        }
        case batt_m_ast_Stmt_tag_Assign: {
            batt_m_ast_AssignStmt s = _batt_m_56.data.Assign;
            {
                batt_m_ast_AssignTarget _batt_m_58 = (s.target);
                switch (_batt_m_58.tag) {
                case batt_m_ast_AssignTarget_tag_Deref: {
                    const batt_m_ast_Expr *p = _batt_m_58.data.Deref;
                    batt_m_loader_fn_collect_embed_expr(arena, fs, ec, pkg_name, pkg_dir, p);
                    break;
                }
                case batt_m_ast_AssignTarget_tag_Index: {
                    batt_m_ast_IndexTarget idx = _batt_m_58.data.Index;
                    batt_m_loader_fn_collect_embed_expr(arena, fs, ec, pkg_name, pkg_dir, (idx.index));
                    break;
                }
                case batt_m_ast_AssignTarget_tag_PtrField: {
                    batt_m_ast_PtrFieldTarget pf = _batt_m_58.data.PtrField;
                    {
                        batt_m_ast_OptExpr _batt_m_59 = (pf.index);
                        if (_batt_m_59.tag == batt_m_ast_OptExpr_tag_Some) {
                            const batt_m_ast_Expr *idx = _batt_m_59.data.Some;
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
            batt_m_ast_IfStmt s = _batt_m_56.data.If;
            batt_m_loader_fn_collect_embed_expr(arena, fs, ec, pkg_name, pkg_dir, (s.cond));
            batt_m_loader_fn_collect_embed_block(arena, fs, ec, pkg_name, pkg_dir, (s.then_block));
            batt_m_loader_fn_collect_embed_else(arena, fs, ec, pkg_name, pkg_dir, (s.else_branch));
            break;
        }
        case batt_m_ast_Stmt_tag_IfLet: {
            batt_m_ast_IfLetStmt s = _batt_m_56.data.IfLet;
            batt_m_loader_fn_collect_embed_expr(arena, fs, ec, pkg_name, pkg_dir, (s.value));
            batt_m_loader_fn_collect_embed_block(arena, fs, ec, pkg_name, pkg_dir, (s.then_block));
            batt_m_loader_fn_collect_embed_else(arena, fs, ec, pkg_name, pkg_dir, (s.else_branch));
            break;
        }
        case batt_m_ast_Stmt_tag_While: {
            batt_m_ast_WhileStmt s = _batt_m_56.data.While;
            batt_m_loader_fn_collect_embed_expr(arena, fs, ec, pkg_name, pkg_dir, (s.cond));
            batt_m_loader_fn_collect_embed_block(arena, fs, ec, pkg_name, pkg_dir, (s.body));
            break;
        }
        case batt_m_ast_Stmt_tag_For: {
            batt_m_ast_ForStmt s = _batt_m_56.data.For;
            batt_m_loader_fn_collect_embed_expr(arena, fs, ec, pkg_name, pkg_dir, (s.iter_expr));
            if (s.is_range) {
                batt_m_loader_fn_collect_embed_expr(arena, fs, ec, pkg_name, pkg_dir, (s.end_expr));
            }
            batt_m_loader_fn_collect_embed_block(arena, fs, ec, pkg_name, pkg_dir, (s.body));
            break;
        }
        case batt_m_ast_Stmt_tag_Match: {
            batt_m_ast_MatchStmt s = _batt_m_56.data.Match;
            batt_m_loader_fn_collect_embed_expr(arena, fs, ec, pkg_name, pkg_dir, (s.target));
            {
                batt_slice_m_ast_MatchArm _batt_it_60 = (s.arms);
                for (size_t _batt_i_60 = 0; _batt_i_60 < _batt_it_60.len; _batt_i_60++) {
                    batt_m_ast_MatchArm arm = _batt_it_60.ptr[_batt_i_60];
                    batt_m_loader_fn_collect_embed_block(arena, fs, ec, pkg_name, pkg_dir, (arm.body));
                }
            }
            break;
        }
        case batt_m_ast_Stmt_tag_Arena: {
            batt_m_ast_ArenaStmt s = _batt_m_56.data.Arena;
            batt_m_loader_fn_collect_embed_block(arena, fs, ec, pkg_name, pkg_dir, (s.body));
            break;
        }
        case batt_m_ast_Stmt_tag_Call: {
            batt_m_ast_CallStmt s = _batt_m_56.data.Call;
            batt_m_loader_fn_collect_embed_expr(arena, fs, ec, pkg_name, pkg_dir, (s.expr));
            break;
        }
        case batt_m_ast_Stmt_tag_Return: {
            batt_m_ast_ReturnStmt s = _batt_m_56.data.Return;
            {
                batt_m_ast_OptExpr _batt_m_61 = (s.value);
                if (_batt_m_61.tag == batt_m_ast_OptExpr_tag_Some) {
                    const batt_m_ast_Expr *v = _batt_m_61.data.Some;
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

static void batt_m_loader_fn_collect_embed_contracts([[maybe_unused]] batt_arena *arena, batt_Fs *fs, batt_m_loader_EmbedCollector *ec, batt_text pkg_name, batt_text pkg_dir, batt_slice_m_ast_ContractClause cs) {
    {
        batt_slice_m_ast_ContractClause _batt_it_62 = cs;
        for (size_t _batt_i_62 = 0; _batt_i_62 < _batt_it_62.len; _batt_i_62++) {
            batt_m_ast_ContractClause c = _batt_it_62.ptr[_batt_i_62];
            batt_m_loader_fn_collect_embed_expr(arena, fs, ec, pkg_name, pkg_dir, (c.cond));
        }
    }
}

static void batt_m_loader_fn_collect_embed_sf([[maybe_unused]] batt_arena *arena, batt_Fs *fs, batt_m_loader_EmbedCollector *ec, batt_text pkg_name, batt_text pkg_dir, batt_m_ast_SourceFile sf) {
    {
        batt_slice_m_ast_RefinedTypeDecl _batt_it_63 = (sf.types);
        for (size_t _batt_i_63 = 0; _batt_i_63 < _batt_it_63.len; _batt_i_63++) {
            batt_m_ast_RefinedTypeDecl t = _batt_it_63.ptr[_batt_i_63];
            batt_m_loader_fn_collect_embed_expr(arena, fs, ec, pkg_name, pkg_dir, (t.cond));
        }
    }
    {
        batt_slice_m_ast_FuncDecl _batt_it_64 = (sf.funcs);
        for (size_t _batt_i_64 = 0; _batt_i_64 < _batt_it_64.len; _batt_i_64++) {
            batt_m_ast_FuncDecl f = _batt_it_64.ptr[_batt_i_64];
            batt_m_loader_fn_collect_embed_contracts(arena, fs, ec, pkg_name, pkg_dir, (f.contracts));
            batt_m_loader_fn_collect_embed_block(arena, fs, ec, pkg_name, pkg_dir, (f.body));
        }
    }
}
