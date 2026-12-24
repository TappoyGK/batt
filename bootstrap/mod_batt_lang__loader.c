#include "_batt_plat.h"
#include "mod_batt_lang__loader.h"
#include "mod_batt_lang__ast.h"
#include "mod_util__diag.h"
#include "mod_batt_lang__manifest.h"
#include "mod_batt_lang__lexer.h"
#include "mod_batt_lang__parser.h"
#include "mod_util__strbuf.h"
#include "mod_util__chunk_chain__T_text.h"
#include "mod_util__chunk_chain__T_batt_lang__ast_SourceFile.h"

typedef struct batt_m_batt_lang__loader_Visit batt_m_batt_lang__loader_Visit;
typedef struct batt_m_batt_lang__loader_LoaderState batt_m_batt_lang__loader_LoaderState;
typedef struct batt_m_batt_lang__loader_EmbedCollector batt_m_batt_lang__loader_EmbedCollector;
BATT_DECLARE_SLICE(m_batt_lang__loader_Visit, batt_m_batt_lang__loader_Visit)
BATT_DECLARE_SLICE(m_batt_lang__loader_LoaderState, batt_m_batt_lang__loader_LoaderState)
BATT_DECLARE_SLICE(m_batt_lang__loader_EmbedCollector, batt_m_batt_lang__loader_EmbedCollector)
struct batt_m_batt_lang__loader_Visit {
    batt_text canon;
    batt_text pkg_name;
    batt_text mod_name;
    batt_m_batt_lang__loader_Home home;
};
struct batt_m_batt_lang__loader_LoaderState {
    batt_text platform_name;
    const batt_m_batt_lang__manifest_PackageGraph *graph;
    batt_slice_m_batt_lang__loader_ModuleSource sources;
    batt_mut_slice_m_batt_lang__loader_Visit visits;
    int64_t visit_cnt;
    batt_m_util__chunk_chain__T_text_ChunkChain arg_uses;
    batt_mut_slice_m_batt_lang__loader_Module order;
    bool has_err;
    batt_m_util__diag_Diag err;
};
struct batt_m_batt_lang__loader_EmbedCollector {
    batt_mut_slice_m_batt_lang__loader_EmbedSpec specs;
    bool has_err;
    batt_m_util__diag_Diag err;
};
BATT_DEFINE_OPT(m_batt_lang__loader_Visit, batt_m_batt_lang__loader_Visit)
BATT_DEFINE_OPT(m_batt_lang__loader_LoaderState, batt_m_batt_lang__loader_LoaderState)
BATT_DEFINE_OPT(m_batt_lang__loader_EmbedCollector, batt_m_batt_lang__loader_EmbedCollector)

#ifndef _BATT_OPT_ptr_m_util__chunk_chain__T_text_Chunk
#define _BATT_OPT_ptr_m_util__chunk_chain__T_text_Chunk
typedef struct batt_opt_ptr_m_util__chunk_chain__T_text_Chunk { bool ok; const batt_m_util__chunk_chain__T_text_Chunk *value; } batt_opt_ptr_m_util__chunk_chain__T_text_Chunk;
#endif

BATT_DEFINE_NEW_SLICE_CAP(m_batt_lang__loader_Visit, batt_m_batt_lang__loader_Visit)
BATT_DEFINE_MUT_SLICE_SET(m_batt_lang__loader_Visit, batt_m_batt_lang__loader_Visit)
BATT_DEFINE_MUT_SLICE_PUSH(m_batt_lang__loader_Visit, batt_m_batt_lang__loader_Visit)
BATT_DEFINE_SLICE_SUB(m_batt_lang__loader_Visit, batt_m_batt_lang__loader_Visit)
BATT_DEFINE_MUT_SLICE_SUB(m_batt_lang__loader_Visit, batt_m_batt_lang__loader_Visit)

static batt_m_batt_lang__loader_LoaderState batt_m_batt_lang__loader_fn_make_loader(batt_arena *arena, batt_text platform_name, const batt_m_batt_lang__manifest_PackageGraph *graph, batt_slice_m_batt_lang__loader_ModuleSource sources);
static bool batt_m_batt_lang__loader_fn_contains_name(batt_arena *arena, batt_slice_text arr, batt_text name);
static void batt_m_batt_lang__loader_LoaderState_push_order(batt_arena *arena, batt_m_batt_lang__loader_LoaderState *self, batt_m_batt_lang__loader_Module m);
static void batt_m_batt_lang__loader_LoaderState_push_visit(batt_arena *arena, batt_m_batt_lang__loader_LoaderState *self, batt_m_batt_lang__loader_Visit v);
static batt_m_batt_lang__loader_Home batt_m_batt_lang__loader_LoaderState_home_of(batt_arena *arena, const batt_m_batt_lang__loader_LoaderState *self, batt_slice_m_batt_lang__loader_TypeParamBind binds);
static void batt_m_batt_lang__loader_LoaderState_fail(batt_arena *arena, batt_m_batt_lang__loader_LoaderState *self, batt_m_util__diag_Pos pos, batt_text msg);
static bool batt_m_batt_lang__loader_fn_has_dep(batt_arena *arena, batt_m_batt_lang__manifest_Manifest m, batt_text dep_name);
static int64_t batt_m_batt_lang__loader_fn_count_module_sources(batt_arena *arena, batt_slice_m_batt_lang__loader_ModuleSource sources, batt_m_batt_lang__manifest_Manifest pkg, batt_text mod_name);
static batt_opt_i64 batt_m_batt_lang__loader_fn_find_module_source(batt_arena *arena, batt_slice_m_batt_lang__loader_ModuleSource sources, batt_m_batt_lang__manifest_Manifest pkg, batt_text mod_name);
static batt_text batt_m_batt_lang__loader_fn_canon_mod_name(batt_arena *arena, batt_text pkg_name, batt_text mod_name);
static batt_text batt_m_batt_lang__loader_fn_mangle_type_bind(batt_arena *arena, batt_m_batt_lang__loader_TypeParamBind b);
static bool batt_m_batt_lang__loader_fn_list_contains_name(batt_arena *arena, const batt_m_util__chunk_chain__T_text_ChunkChain *xs, batt_text name);
static batt_opt_i64 batt_m_batt_lang__loader_fn_find_bind_by_name(batt_arena *arena, batt_slice_m_batt_lang__loader_TypeParamBind binds, batt_text name);
static bool batt_m_batt_lang__loader_fn_type_bind_eq(batt_arena *arena, batt_m_batt_lang__loader_TypeParamBind a, batt_m_batt_lang__loader_TypeParamBind b);
static batt_opt_text batt_m_batt_lang__loader_fn_find_instance(batt_arena *arena, batt_slice_m_batt_lang__loader_Module mods, batt_text pkg_name, batt_text mod_name, batt_slice_m_batt_lang__loader_TypeParamBind binds);
static batt_text batt_m_batt_lang__loader_LoaderState_unused_name(batt_arena *arena, const batt_m_batt_lang__loader_LoaderState *self, batt_text name);
static bool batt_m_batt_lang__loader_LoaderState_is_name_used(batt_arena *arena, const batt_m_batt_lang__loader_LoaderState *self, batt_text name);
static bool batt_m_batt_lang__loader_fn_is_builtin_type(batt_arena *arena, batt_text name);
static batt_slice_text batt_m_batt_lang__loader_fn_header_type_names(batt_arena *arena, batt_m_batt_lang__ast_HeaderFile hf);
static batt_slice_text batt_m_batt_lang__loader_fn_source_type_names(batt_arena *arena, batt_slice_m_batt_lang__ast_SourceFile files);
static batt_m_batt_lang__loader_UseSite batt_m_batt_lang__loader_fn_header_site(batt_arena *arena, batt_text pkg_name, batt_text canon, batt_slice_m_batt_lang__loader_TypeParamBind binds, batt_m_batt_lang__ast_HeaderFile hf, batt_slice_m_batt_lang__ast_SourceFile files);
static batt_m_batt_lang__loader_UseSite batt_m_batt_lang__loader_fn_source_site(batt_arena *arena, batt_text pkg_name, batt_text canon, batt_slice_m_batt_lang__loader_TypeParamBind binds, batt_m_batt_lang__ast_HeaderFile hf, batt_slice_m_batt_lang__ast_SourceFile files);
static batt_m_batt_lang__loader_TypeParamBind batt_m_batt_lang__loader_fn_resolve_arg_bind(batt_arena *arena, batt_slice_m_batt_lang__loader_Module mods, batt_m_batt_lang__loader_UseSite site, batt_slice_m_batt_lang__ast_UseDecl uses, batt_m_batt_lang__ast_UseTypeArg arg);
static void batt_m_batt_lang__loader_fn_load_use(batt_arena *arena, batt_m_batt_lang__loader_LoaderState *st, batt_m_batt_lang__loader_UseSite site, batt_m_batt_lang__manifest_Manifest owner_m, batt_slice_m_batt_lang__ast_UseDecl owner_uses, bool owner_pure, batt_m_batt_lang__ast_UseDecl u);
static batt_m_batt_lang__loader_TypeParamBind batt_m_batt_lang__loader_fn_check_bind(batt_arena *arena, batt_m_batt_lang__loader_TypeParamBind real, batt_m_batt_lang__ast_TypeParamDecl tp, bool holds_mut);
static void batt_m_batt_lang__loader_fn_load_check_instances(batt_arena *arena, batt_m_batt_lang__loader_LoaderState *st);
static void batt_m_batt_lang__loader_fn_load_check_instance(batt_arena *arena, batt_m_batt_lang__loader_LoaderState *st, batt_m_batt_lang__loader_Module m, batt_slice_m_batt_lang__loader_TypeParamBind binds, batt_text joined_name);
static void batt_m_batt_lang__loader_EmbedCollector_fail(batt_arena *arena, batt_m_batt_lang__loader_EmbedCollector *self, batt_m_util__diag_Pos pos, batt_text msg);
static bool batt_m_batt_lang__loader_fn_is_safe_embed_path(batt_arena *arena, batt_text p);
static batt_text batt_m_batt_lang__loader_fn_sanitize_embed_base(batt_arena *arena, batt_text p);
static void batt_m_batt_lang__loader_fn_collect_embed_expr(batt_arena *arena, batt_m_batt_lang__loader_EmbedCollector *ec, batt_text pkg_name, batt_text pkg_dir, const batt_m_batt_lang__ast_Expr *expr);
static void batt_m_batt_lang__loader_fn_collect_embed_node(batt_arena *arena, batt_m_batt_lang__loader_EmbedCollector *ec, batt_text pkg_name, batt_text pkg_dir, const batt_m_batt_lang__ast_Expr *expr, bool done);
static void batt_m_batt_lang__loader_fn_collect_embed_block(batt_arena *arena, batt_m_batt_lang__loader_EmbedCollector *ec, batt_text pkg_name, batt_text pkg_dir, const batt_m_batt_lang__ast_Block *blk);
static void batt_m_batt_lang__loader_fn_collect_embed_else(batt_arena *arena, batt_m_batt_lang__loader_EmbedCollector *ec, batt_text pkg_name, batt_text pkg_dir, batt_m_batt_lang__ast_ElseBranch eb);
static void batt_m_batt_lang__loader_fn_collect_embed_stmt(batt_arena *arena, batt_m_batt_lang__loader_EmbedCollector *ec, batt_text pkg_name, batt_text pkg_dir, batt_m_batt_lang__ast_Stmt stmt);
static void batt_m_batt_lang__loader_fn_collect_embed_contracts(batt_arena *arena, batt_m_batt_lang__loader_EmbedCollector *ec, batt_text pkg_name, batt_text pkg_dir, batt_slice_m_batt_lang__ast_ContractClause cs);
static void batt_m_batt_lang__loader_fn_collect_embed_sf(batt_arena *arena, batt_m_batt_lang__loader_EmbedCollector *ec, batt_text pkg_name, batt_text pkg_dir, batt_m_batt_lang__ast_SourceFile sf);

static inline batt_m_batt_lang__loader_LoaderState *_batt_new_m_batt_lang__loader_LoaderState(batt_arena *arena, batt_m_batt_lang__loader_LoaderState val) {
    batt_m_batt_lang__loader_LoaderState *p = BATT_ARENA_NEW(arena, batt_m_batt_lang__loader_LoaderState);
    *p = val;
    return p;
}

static inline batt_m_batt_lang__loader_EmbedCollector *_batt_new_m_batt_lang__loader_EmbedCollector(batt_arena *arena, batt_m_batt_lang__loader_EmbedCollector val) {
    batt_m_batt_lang__loader_EmbedCollector *p = BATT_ARENA_NEW(arena, batt_m_batt_lang__loader_EmbedCollector);
    *p = val;
    return p;
}

static inline batt_m_util__chunk_chain__T_text_ChunkChain *_batt_new_m_util__chunk_chain__T_text_ChunkChain(batt_arena *arena, batt_m_util__chunk_chain__T_text_ChunkChain val) {
    batt_m_util__chunk_chain__T_text_ChunkChain *p = BATT_ARENA_NEW(arena, batt_m_util__chunk_chain__T_text_ChunkChain);
    *p = val;
    return p;
}

static inline batt_m_batt_lang__ast_Expr *_batt_new_m_batt_lang__ast_Expr(batt_arena *arena, batt_m_batt_lang__ast_Expr val) {
    batt_m_batt_lang__ast_Expr *p = BATT_ARENA_NEW(arena, batt_m_batt_lang__ast_Expr);
    *p = val;
    return p;
}

batt_m_batt_lang__loader_LoadResult batt_m_batt_lang__loader_load(batt_arena *arena, batt_m_batt_lang__ast_SourceFile main_sf, const batt_m_batt_lang__manifest_PackageGraph *graph, batt_slice_m_batt_lang__loader_ModuleSource sources) {
    batt_text plat_name = BATT_TEXT("");
    if (batt_m_batt_lang__manifest_PackageGraph_has_platform(arena, graph)) {
        plat_name = _batt_call_fn_batt_m_batt_lang__manifest_PackageGraph_plat(arena, graph, __FILE__, __LINE__).name;
    }
    batt_m_batt_lang__manifest_Manifest root_m = batt_m_batt_lang__manifest_PackageGraph_root(arena, graph);
    batt_m_batt_lang__loader_LoaderState *st = _batt_new_m_batt_lang__loader_LoaderState(arena, batt_m_batt_lang__loader_fn_make_loader(arena, plat_name, graph, sources));
    batt_m_batt_lang__loader_UseSite site = batt_m_batt_lang__loader_main_site(arena, main_sf);
    {
        batt_slice_m_batt_lang__ast_UseDecl _batt_it_0 = main_sf.uses;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__ast_UseDecl u = _batt_it_0->ptr[_batt_i_0];
            batt_m_batt_lang__loader_fn_load_use(arena, st, site, root_m, main_sf.uses, false, u);
            if (st->has_err) {
                return (batt_m_batt_lang__loader_LoadResult){ .tag = batt_m_batt_lang__loader_LoadResult_tag_Err, .data = { .Err = st->err } };
            }
        }
    }
    int64_t real_cnt = (int64_t)(*(&st->order))->len;
    batt_m_batt_lang__loader_fn_load_check_instances(arena, st);
    if (st->has_err) {
        return (batt_m_batt_lang__loader_LoadResult){ .tag = batt_m_batt_lang__loader_LoadResult_tag_Err, .data = { .Err = st->err } };
    }
    {
        int64_t _batt_e_1 = (int64_t)(*(&st->order))->len;
        for (int64_t i = real_cnt; i < _batt_e_1; i++) {
            batt_m_batt_lang__loader_Module m = _batt_mut_slice_get_m_batt_lang__loader_Module(st->order, i, __FILE__, __LINE__);
            _batt_mut_slice_set_m_batt_lang__loader_Module(st->order, i, (batt_m_batt_lang__loader_Module){
                .name = m.name,
                .pkg_name = m.pkg_name,
                .mod_name = m.mod_name,
                .pkg_dir = m.pkg_dir,
                .type_binds = m.type_binds,
                .header = m.header,
                .files = m.files,
                .check_only = true,
                .home = m.home,
            }, __FILE__, __LINE__);
        }
    }
    return (batt_m_batt_lang__loader_LoadResult){ .tag = batt_m_batt_lang__loader_LoadResult_tag_Ok, .data = { .Ok = _batt_as_ro_slice_m_batt_lang__loader_Module(st->order) } };
}

batt_m_batt_lang__loader_EmbedSpecResult batt_m_batt_lang__loader_collect_embed_specs(batt_arena *arena, batt_m_batt_lang__ast_SourceFile main_sf, batt_slice_m_batt_lang__loader_Module mods, batt_text root_dir) {
    batt_m_batt_lang__loader_EmbedCollector *ec = _batt_new_m_batt_lang__loader_EmbedCollector(arena, (batt_m_batt_lang__loader_EmbedCollector){
        .specs = _batt_new_slice_cap_m_batt_lang__loader_EmbedSpec(arena, INT64_C(8), __FILE__, __LINE__),
        .has_err = false,
        .err = batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, BATT_TEXT(""), INT64_C(0), INT64_C(0), __FILE__, __LINE__), BATT_TEXT("")),
    });
    {
        batt_slice_m_batt_lang__loader_Module _batt_it_0 = mods;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__loader_Module m = _batt_it_0->ptr[_batt_i_0];
            {
                batt_slice_m_batt_lang__ast_RefinedTypeDecl _batt_it_1 = m.header.types;
                for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
                    batt_m_batt_lang__ast_RefinedTypeDecl ht = _batt_it_1->ptr[_batt_i_1];
                    batt_m_batt_lang__loader_fn_collect_embed_expr(arena, ec, m.pkg_name, m.pkg_dir, ht.cond);
                }
            }
            {
                batt_slice_m_batt_lang__ast_FuncSigDecl _batt_it_2 = m.header.func_sigs;
                for (size_t _batt_i_2 = 0; _batt_i_2 < _batt_it_2->len; _batt_i_2++) {
                    batt_m_batt_lang__ast_FuncSigDecl hf = _batt_it_2->ptr[_batt_i_2];
                    batt_m_batt_lang__loader_fn_collect_embed_contracts(arena, ec, m.pkg_name, m.pkg_dir, hf.contracts);
                }
            }
            {
                batt_slice_m_batt_lang__ast_SourceFile _batt_it_3 = m.files;
                for (size_t _batt_i_3 = 0; _batt_i_3 < _batt_it_3->len; _batt_i_3++) {
                    batt_m_batt_lang__ast_SourceFile sf = _batt_it_3->ptr[_batt_i_3];
                    batt_m_batt_lang__loader_fn_collect_embed_sf(arena, ec, m.pkg_name, m.pkg_dir, sf);
                }
            }
            if (ec->has_err) {
                return (batt_m_batt_lang__loader_EmbedSpecResult){ .tag = batt_m_batt_lang__loader_EmbedSpecResult_tag_Err, .data = { .Err = ec->err } };
            }
        }
    }
    batt_m_batt_lang__loader_fn_collect_embed_sf(arena, ec, BATT_TEXT(""), root_dir, main_sf);
    if (ec->has_err) {
        return (batt_m_batt_lang__loader_EmbedSpecResult){ .tag = batt_m_batt_lang__loader_EmbedSpecResult_tag_Err, .data = { .Err = ec->err } };
    }
    return (batt_m_batt_lang__loader_EmbedSpecResult){ .tag = batt_m_batt_lang__loader_EmbedSpecResult_tag_Ok, .data = { .Ok = _batt_as_ro_slice_m_batt_lang__loader_EmbedSpec(ec->specs) } };
}

batt_m_batt_lang__loader_EmbedAssetResult batt_m_batt_lang__loader_build_embed_asset(batt_arena *arena, int64_t idx, batt_m_batt_lang__loader_EmbedSpec spec, batt_text content) {
    bool valid_utf8 = batt_m_batt_lang__lexer_is_valid_utf8(arena, content);
    if (spec.need_utf8 && !valid_utf8) {
        return (batt_m_batt_lang__loader_EmbedAssetResult){ .tag = batt_m_batt_lang__loader_EmbedAssetResult_tag_Err, .data = { .Err = batt_m_util__diag_make(arena, spec.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("embedded file '"), spec.rel_path, BATT_TEXT("' is not valid UTF-8") }, 3)) } };
    }
    return (batt_m_batt_lang__loader_EmbedAssetResult){
        .tag = batt_m_batt_lang__loader_EmbedAssetResult_tag_Ok,
        .data = {
            .Ok = (batt_m_batt_lang__loader_EmbedAsset){
                .pkg_name = spec.pkg_name,
                .rel_path = spec.rel_path,
                .bundle_name = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("e"), batt_i64_to_text(arena, idx), BATT_TEXT("_"), batt_m_batt_lang__loader_fn_sanitize_embed_base(arena, spec.rel_path) }, 4),
                .is_empty = batt_text_is_empty(content),
                .is_valid_utf8 = valid_utf8,
                .content = content,
            },
        },
    };
}

batt_m_batt_lang__loader_UseSite batt_m_batt_lang__loader_main_site(batt_arena *arena, batt_m_batt_lang__ast_SourceFile sf) {
    return (batt_m_batt_lang__loader_UseSite){
        .pkg_name = BATT_TEXT(""),
        .canon = BATT_TEXT(""),
        .binds = _batt_as_ro_slice_m_batt_lang__loader_TypeParamBind(_batt_new_slice_empty_m_batt_lang__loader_TypeParamBind(arena)),
        .own_types = batt_m_batt_lang__loader_fn_source_type_names(arena, _batt_as_ro_slice_m_batt_lang__ast_SourceFile(_batt_new_slice_copy_m_batt_lang__ast_SourceFile(arena, (const batt_m_batt_lang__ast_SourceFile[]){ sf }, 1))),
        .hidden_types = _batt_as_ro_slice_text(_batt_new_slice_empty_text(arena)),
    };
}

batt_m_batt_lang__loader_UseSite batt_m_batt_lang__loader_module_site(batt_arena *arena, batt_m_batt_lang__loader_Module m) {
    return batt_m_batt_lang__loader_fn_source_site(arena, m.pkg_name, m.name, m.type_binds, m.header, m.files);
}

batt_opt_text batt_m_batt_lang__loader_resolve_use_canon(batt_arena *arena, batt_slice_m_batt_lang__loader_Module mods, batt_m_batt_lang__loader_UseSite site, batt_slice_m_batt_lang__ast_UseDecl uses, batt_m_batt_lang__ast_UseDecl u) {
    batt_text tpkg = u.pkg_name;
    if (batt_text_is_empty(tpkg)) {
        tpkg = site.pkg_name;
    }
    if (u.args->len == 0) {
        batt_opt_text _batt_or_0 = batt_m_batt_lang__loader_fn_find_instance(arena, mods, tpkg, u.name, _batt_as_ro_slice_m_batt_lang__loader_TypeParamBind(_batt_new_slice_empty_m_batt_lang__loader_TypeParamBind(arena)));
        batt_text _batt_orv_0 = _batt_or_0.ok ? _batt_or_0.value : batt_m_batt_lang__loader_fn_canon_mod_name(arena, tpkg, u.name);
        return (batt_opt_text){ .ok = true, .value = _batt_orv_0 };
    }
    {
        batt_slice_m_batt_lang__loader_Module _batt_it_1 = mods;
        for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
            batt_m_batt_lang__loader_Module m = _batt_it_1->ptr[_batt_i_1];
            if ((batt_text_eq(m.pkg_name, tpkg) && batt_text_eq(m.mod_name, u.name)) && ((int64_t)m.type_binds->len == (int64_t)u.args->len)) {
                bool all_ok = true;
                {
                    batt_slice_m_batt_lang__loader_TypeParamBind _batt_it_2 = m.type_binds;
                    for (size_t _batt_i_2 = 0; _batt_i_2 < _batt_it_2->len; _batt_i_2++) {
                        batt_m_batt_lang__loader_TypeParamBind mb = _batt_it_2->ptr[_batt_i_2];
                        bool found = false;
                        {
                            batt_slice_m_batt_lang__ast_UseTypeArg _batt_it_3 = u.args;
                            for (size_t _batt_i_3 = 0; _batt_i_3 < _batt_it_3->len; _batt_i_3++) {
                                batt_m_batt_lang__ast_UseTypeArg ua = _batt_it_3->ptr[_batt_i_3];
                                if (batt_text_eq(ua.param_name, mb.param_name)) {
                                    batt_m_batt_lang__loader_TypeParamBind rb = batt_m_batt_lang__loader_fn_resolve_arg_bind(arena, mods, site, uses, ua);
                                    if (batt_m_batt_lang__loader_fn_type_bind_eq(arena, mb, rb)) {
                                        found = true;
                                    }
                                    break;
                                }
                            }
                        }
                        if (!found) {
                            all_ok = false;
                            break;
                        }
                    }
                }
                if (all_ok) {
                    return (batt_opt_text){ .ok = true, .value = m.name };
                }
            }
        }
    }
    return (batt_opt_text){ .ok = false };
}

batt_text batt_m_batt_lang__loader_mangle_type_name(batt_arena *arena, batt_m_batt_lang__loader_TypeParamBind b) {
    batt_m_util__strbuf_StrBuf *s = batt_m_util__strbuf_make(arena);
    if (b.target_type.is_mut) {
        batt_m_util__strbuf_StrBuf_push_text(arena, s, BATT_TEXT("mut "));
    }
    if (!batt_text_is_empty(b.target_type.module_name)) {
        batt_m_util__strbuf_StrBuf_push_text(arena, s, batt_text_join(arena, (const batt_text[]){ b.target_type.module_name, BATT_TEXT(".") }, 2));
    }
    batt_m_util__strbuf_StrBuf_push_text(arena, s, b.target_type.name);
    if (b.target_type.is_ptr) {
        batt_m_util__strbuf_StrBuf_push_text(arena, s, BATT_TEXT("*"));
    }
    if (b.target_type.is_slice) {
        batt_m_util__strbuf_StrBuf_push_text(arena, s, BATT_TEXT("[]"));
    }
    return batt_m_util__strbuf_StrBuf_to_text(arena, s);
}

static batt_m_batt_lang__loader_LoaderState batt_m_batt_lang__loader_fn_make_loader(batt_arena *arena, batt_text platform_name, const batt_m_batt_lang__manifest_PackageGraph *graph, batt_slice_m_batt_lang__loader_ModuleSource sources) {
    return (batt_m_batt_lang__loader_LoaderState){
        .platform_name = platform_name,
        .graph = graph,
        .sources = sources,
        .visits = _batt_new_slice_cap_m_batt_lang__loader_Visit(arena, INT64_C(16), __FILE__, __LINE__),
        .visit_cnt = INT64_C(0),
        .arg_uses = batt_m_util__chunk_chain__T_text_make(arena),
        .order = _batt_new_slice_cap_m_batt_lang__loader_Module(arena, INT64_C(32), __FILE__, __LINE__),
        .has_err = false,
        .err = batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, BATT_TEXT(""), INT64_C(0), INT64_C(0), __FILE__, __LINE__), BATT_TEXT("")),
    };
}

static bool batt_m_batt_lang__loader_fn_contains_name(batt_arena *, batt_slice_text arr, batt_text name) {
    {
        batt_slice_text _batt_it_0 = arr;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_text x = _batt_it_0->ptr[_batt_i_0];
            if (batt_text_eq(x, name)) {
                return true;
            }
        }
    }
    return false;
}

static void batt_m_batt_lang__loader_LoaderState_push_order(batt_arena *arena, batt_m_batt_lang__loader_LoaderState *self, batt_m_batt_lang__loader_Module m) {
    if ((int64_t)(*(&self->order))->len == (int64_t)(*(&self->order))->cap) {
        batt_mut_slice_m_batt_lang__loader_Module next = _batt_new_slice_cap_m_batt_lang__loader_Module(arena, batt_mul_i64((int64_t)(*(&self->order))->cap, INT64_C(2)), __FILE__, __LINE__);
        {
            batt_mut_slice_m_batt_lang__loader_Module _batt_it_0 = self->order;
            for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
                batt_m_batt_lang__loader_Module prev = _batt_it_0->ptr[_batt_i_0];
                _batt_mut_slice_push_m_batt_lang__loader_Module(next, prev, __FILE__, __LINE__);
            }
        }
        self->order = next;
    }
    _batt_mut_slice_push_m_batt_lang__loader_Module(*(&self->order), m, __FILE__, __LINE__);
}

static void batt_m_batt_lang__loader_LoaderState_push_visit(batt_arena *arena, batt_m_batt_lang__loader_LoaderState *self, batt_m_batt_lang__loader_Visit v) {
    if (self->visit_cnt < (int64_t)(*(&self->visits))->len) {
        _batt_mut_slice_set_m_batt_lang__loader_Visit(self->visits, self->visit_cnt, v, __FILE__, __LINE__);
    } else {
        if ((int64_t)(*(&self->visits))->len == (int64_t)(*(&self->visits))->cap) {
            batt_mut_slice_m_batt_lang__loader_Visit next = _batt_new_slice_cap_m_batt_lang__loader_Visit(arena, batt_mul_i64((int64_t)(*(&self->visits))->cap, INT64_C(2)), __FILE__, __LINE__);
            {
                batt_mut_slice_m_batt_lang__loader_Visit _batt_it_0 = self->visits;
                for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
                    batt_m_batt_lang__loader_Visit prev = _batt_it_0->ptr[_batt_i_0];
                    _batt_mut_slice_push_m_batt_lang__loader_Visit(next, prev, __FILE__, __LINE__);
                }
            }
            self->visits = next;
        }
        _batt_mut_slice_push_m_batt_lang__loader_Visit(*(&self->visits), v, __FILE__, __LINE__);
    }
    self->visit_cnt = batt_add_i64(self->visit_cnt, INT64_C(1));
}

static batt_m_batt_lang__loader_Home batt_m_batt_lang__loader_LoaderState_home_of(batt_arena *arena, const batt_m_batt_lang__loader_LoaderState *self, batt_slice_m_batt_lang__loader_TypeParamBind binds) {
    {
        batt_slice_m_batt_lang__loader_TypeParamBind _batt_it_0 = binds;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__loader_TypeParamBind b = _batt_it_0->ptr[_batt_i_0];
            if (batt_text_is_empty(b.target_mod)) {
                if (b.is_own) {
                    return ((batt_m_batt_lang__loader_Home){ .tag = batt_m_batt_lang__loader_Home_tag_Main });
                }
                continue;
            }
            {
                batt_slice_m_batt_lang__loader_Visit _batt_it_1 = _batt_slice_sub_m_batt_lang__loader_Visit(arena, self->visits, INT64_C(0), true, self->visit_cnt, __FILE__, __LINE__);
                for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
                    batt_m_batt_lang__loader_Visit v = _batt_it_1->ptr[_batt_i_1];
                    if (batt_text_eq(v.canon, b.target_mod)) {
                        {
                            batt_m_batt_lang__loader_Home _batt_m_2 = v.home;
                            if (_batt_m_2.tag == batt_m_batt_lang__loader_Home_tag_Own) {
                                return (batt_m_batt_lang__loader_Home){ .tag = batt_m_batt_lang__loader_Home_tag_Module, .data = { .Module = v.canon } };
                            }
                        }
                        return v.home;
                    }
                }
            }
            {
                batt_slice_m_batt_lang__loader_Module _batt_it_3 = self->order;
                for (size_t _batt_i_3 = 0; _batt_i_3 < _batt_it_3->len; _batt_i_3++) {
                    batt_m_batt_lang__loader_Module m = _batt_it_3->ptr[_batt_i_3];
                    if (batt_text_eq(m.name, b.target_mod)) {
                        {
                            batt_m_batt_lang__loader_Home _batt_m_4 = m.home;
                            switch (_batt_m_4.tag) {
                            case batt_m_batt_lang__loader_Home_tag_Main: {
                                return ((batt_m_batt_lang__loader_Home){ .tag = batt_m_batt_lang__loader_Home_tag_Main });
                            }
                            case batt_m_batt_lang__loader_Home_tag_Module: {
                                batt_text h = _batt_m_4.data.Module;
                                {
                                    batt_slice_m_batt_lang__loader_Visit _batt_it_5 = _batt_slice_sub_m_batt_lang__loader_Visit(arena, self->visits, INT64_C(0), true, self->visit_cnt, __FILE__, __LINE__);
                                    for (size_t _batt_i_5 = 0; _batt_i_5 < _batt_it_5->len; _batt_i_5++) {
                                        batt_m_batt_lang__loader_Visit v = _batt_it_5->ptr[_batt_i_5];
                                        if (batt_text_eq(v.canon, h)) {
                                            return m.home;
                                        }
                                    }
                                }
                                break;
                            }
                            case batt_m_batt_lang__loader_Home_tag_Own: {
                                break;
                            }
                            }
                        }
                        break;
                    }
                }
            }
        }
    }
    return ((batt_m_batt_lang__loader_Home){ .tag = batt_m_batt_lang__loader_Home_tag_Own });
}

static void batt_m_batt_lang__loader_LoaderState_fail(batt_arena *arena, batt_m_batt_lang__loader_LoaderState *self, batt_m_util__diag_Pos pos, batt_text msg) {
    if (!self->has_err) {
        self->has_err = true;
        self->err = batt_m_util__diag_make(arena, pos, msg);
    }
}

static bool batt_m_batt_lang__loader_fn_has_dep(batt_arena *, batt_m_batt_lang__manifest_Manifest m, batt_text dep_name) {
    {
        batt_slice_m_batt_lang__manifest_DepEntry _batt_it_0 = m.deps;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__manifest_DepEntry d = _batt_it_0->ptr[_batt_i_0];
            if (batt_text_eq(d.name, dep_name)) {
                return true;
            }
        }
    }
    return false;
}

static int64_t batt_m_batt_lang__loader_fn_count_module_sources(batt_arena *arena, batt_slice_m_batt_lang__loader_ModuleSource sources, batt_m_batt_lang__manifest_Manifest pkg, batt_text mod_name) {
    int64_t cnt = INT64_C(0);
    {
        batt_slice_m_batt_lang__loader_ModuleSource _batt_it_0 = sources;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__loader_ModuleSource s = _batt_it_0->ptr[_batt_i_0];
            if (batt_text_eq(s.pkg_dir, pkg.dir) && batt_text_eq(s.mod_name, mod_name)) {
                cnt = batt_add_i64(cnt, INT64_C(1));
            }
        }
    }
    if (cnt > INT64_C(0)) {
        return cnt;
    }
    {
        batt_m_batt_lang__manifest_PackageKind _batt_m_1 = pkg.kind;
        if (_batt_m_1.tag == batt_m_batt_lang__manifest_PackageKind_tag_Platform) {
            batt_text mdir = batt_m_batt_lang__manifest_modules_dir(arena, pkg);
            {
                batt_slice_m_batt_lang__loader_ModuleSource _batt_it_2 = sources;
                for (size_t _batt_i_2 = 0; _batt_i_2 < _batt_it_2->len; _batt_i_2++) {
                    batt_m_batt_lang__loader_ModuleSource s = _batt_it_2->ptr[_batt_i_2];
                    if (batt_text_eq(s.pkg_dir, mdir) && batt_text_eq(s.mod_name, mod_name)) {
                        cnt = batt_add_i64(cnt, INT64_C(1));
                    }
                }
            }
        }
    }
    return cnt;
}

static batt_opt_i64 batt_m_batt_lang__loader_fn_find_module_source(batt_arena *arena, batt_slice_m_batt_lang__loader_ModuleSource sources, batt_m_batt_lang__manifest_Manifest pkg, batt_text mod_name) {
    {
        batt_slice_m_batt_lang__loader_ModuleSource _batt_it_0 = sources;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            int64_t i = (int64_t)_batt_i_0;
            batt_m_batt_lang__loader_ModuleSource s = _batt_it_0->ptr[_batt_i_0];
            if (batt_text_eq(s.pkg_dir, pkg.dir) && batt_text_eq(s.mod_name, mod_name)) {
                return (batt_opt_i64){ .ok = true, .value = i };
            }
        }
    }
    {
        batt_m_batt_lang__manifest_PackageKind _batt_m_1 = pkg.kind;
        if (_batt_m_1.tag == batt_m_batt_lang__manifest_PackageKind_tag_Platform) {
            batt_text mdir = batt_m_batt_lang__manifest_modules_dir(arena, pkg);
            {
                batt_slice_m_batt_lang__loader_ModuleSource _batt_it_2 = sources;
                for (size_t _batt_i_2 = 0; _batt_i_2 < _batt_it_2->len; _batt_i_2++) {
                    int64_t i = (int64_t)_batt_i_2;
                    batt_m_batt_lang__loader_ModuleSource s = _batt_it_2->ptr[_batt_i_2];
                    if (batt_text_eq(s.pkg_dir, mdir) && batt_text_eq(s.mod_name, mod_name)) {
                        return (batt_opt_i64){ .ok = true, .value = i };
                    }
                }
            }
        }
    }
    return (batt_opt_i64){ .ok = false };
}

static batt_text batt_m_batt_lang__loader_fn_canon_mod_name(batt_arena *arena, batt_text pkg_name, batt_text mod_name) {
    if (batt_text_is_empty(pkg_name)) {
        return mod_name;
    }
    return batt_text_join(arena, (const batt_text[]){ pkg_name, BATT_TEXT("__"), mod_name }, 3);
}

static batt_text batt_m_batt_lang__loader_fn_mangle_type_bind(batt_arena *arena, batt_m_batt_lang__loader_TypeParamBind b) {
    batt_m_util__strbuf_StrBuf *s = batt_m_util__strbuf_make(arena);
    bool of_main = (b.is_own && batt_text_is_empty(b.target_mod));
    if (of_main) {
        batt_m_util__strbuf_StrBuf_push_text(arena, s, BATT_TEXT("0"));
    }
    if (b.target_type.is_mut) {
        batt_m_util__strbuf_StrBuf_push_text(arena, s, BATT_TEXT("mut_"));
    }
    if (b.target_type.is_ptr) {
        batt_m_util__strbuf_StrBuf_push_text(arena, s, BATT_TEXT("ptr_"));
    }
    if (b.target_type.is_slice) {
        batt_m_util__strbuf_StrBuf_push_text(arena, s, BATT_TEXT("slice_"));
    }
    if (!batt_text_is_empty(b.target_mod)) {
        batt_m_util__strbuf_StrBuf_push_text(arena, s, batt_text_join(arena, (const batt_text[]){ b.target_mod, BATT_TEXT("_") }, 2));
    } else if (of_main) {
        batt_m_util__strbuf_StrBuf_push_text(arena, s, BATT_TEXT("main_"));
    }
    batt_m_util__strbuf_StrBuf_push_text(arena, s, b.target_type.name);
    if (b.assume == batt_m_batt_lang__loader_Assume_Unmut) {
        batt_m_util__strbuf_StrBuf_push_text(arena, s, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_unmut_"), b.assume_param }, 2));
    } else if (b.assume == batt_m_batt_lang__loader_Assume_Mut) {
        batt_m_util__strbuf_StrBuf_push_text(arena, s, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_holds_mut_"), b.assume_param }, 2));
    }
    return batt_m_util__strbuf_StrBuf_to_text(arena, s);
}

static bool batt_m_batt_lang__loader_fn_list_contains_name(batt_arena *arena, const batt_m_util__chunk_chain__T_text_ChunkChain *xs, batt_text name) {
    batt_opt_ptr_m_util__chunk_chain__T_text_Chunk _batt_m_0 = batt_m_util__chunk_chain__T_text_ChunkChain_first_chunk(arena, xs);
    if (!_batt_m_0.ok) {
        return false;
    }
    const batt_m_util__chunk_chain__T_text_Chunk *cur = _batt_m_0.value;
    while (true) {
        if (batt_m_batt_lang__loader_fn_contains_name(arena, batt_m_util__chunk_chain__T_text_Chunk_as_slice(arena, cur), name)) {
            return true;
        }
        batt_opt_ptr_m_util__chunk_chain__T_text_Chunk _batt_m_1 = batt_m_util__chunk_chain__T_text_Chunk_next(arena, cur);
        if (!_batt_m_1.ok) {
            return false;
        }
        const batt_m_util__chunk_chain__T_text_Chunk *nxt = _batt_m_1.value;
        cur = nxt;
    }
    return false;
}

static batt_opt_i64 batt_m_batt_lang__loader_fn_find_bind_by_name(batt_arena *, batt_slice_m_batt_lang__loader_TypeParamBind binds, batt_text name) {
    {
        batt_slice_m_batt_lang__loader_TypeParamBind _batt_it_0 = binds;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            int64_t i = (int64_t)_batt_i_0;
            batt_m_batt_lang__loader_TypeParamBind b = _batt_it_0->ptr[_batt_i_0];
            if (batt_text_eq(b.param_name, name)) {
                return (batt_opt_i64){ .ok = true, .value = i };
            }
        }
    }
    return (batt_opt_i64){ .ok = false };
}

static bool batt_m_batt_lang__loader_fn_type_bind_eq(batt_arena *, batt_m_batt_lang__loader_TypeParamBind a, batt_m_batt_lang__loader_TypeParamBind b) {
    if (!batt_text_eq(a.param_name, b.param_name)) {
        return false;
    }
    if (!batt_text_eq(a.target_mod, b.target_mod)) {
        return false;
    }
    if (batt_text_is_empty(a.target_mod) && (a.is_own != b.is_own)) {
        return false;
    }
    if (a.target_type.is_mut != b.target_type.is_mut) {
        return false;
    }
    if (a.target_type.is_ptr != b.target_type.is_ptr) {
        return false;
    }
    if (a.target_type.is_slice != b.target_type.is_slice) {
        return false;
    }
    if ((a.assume != b.assume) || !batt_text_eq(a.assume_param, b.assume_param)) {
        return false;
    }
    return batt_text_eq(a.target_type.name, b.target_type.name);
}

static batt_opt_text batt_m_batt_lang__loader_fn_find_instance(batt_arena *arena, batt_slice_m_batt_lang__loader_Module mods, batt_text pkg_name, batt_text mod_name, batt_slice_m_batt_lang__loader_TypeParamBind binds) {
    {
        batt_slice_m_batt_lang__loader_Module _batt_it_0 = mods;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__loader_Module m = _batt_it_0->ptr[_batt_i_0];
            if ((!batt_text_eq(m.mod_name, mod_name) || !batt_text_eq(m.pkg_name, pkg_name)) || ((int64_t)m.type_binds->len != (int64_t)binds->len)) {
                continue;
            }
            bool same = true;
            {
                batt_slice_m_batt_lang__loader_TypeParamBind _batt_it_1 = binds;
                for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
                    int64_t i = (int64_t)_batt_i_1;
                    batt_m_batt_lang__loader_TypeParamBind b = _batt_it_1->ptr[_batt_i_1];
                    if (!batt_m_batt_lang__loader_fn_type_bind_eq(arena, _batt_slice_get_m_batt_lang__loader_TypeParamBind(m.type_binds, i, __FILE__, __LINE__), b)) {
                        same = false;
                    }
                }
            }
            if (same) {
                return (batt_opt_text){ .ok = true, .value = m.name };
            }
        }
    }
    return (batt_opt_text){ .ok = false };
}

static batt_text batt_m_batt_lang__loader_LoaderState_unused_name(batt_arena *arena, const batt_m_batt_lang__loader_LoaderState *self, batt_text name) {
    batt_text res = name;
    int64_t n = INT64_C(1);
    while (batt_m_batt_lang__loader_LoaderState_is_name_used(arena, self, res)) {
        n = batt_add_i64(n, INT64_C(1));
        res = batt_text_join(arena, (const batt_text[]){ name, BATT_TEXT("_"), batt_i64_to_text(arena, n) }, 3);
    }
    return res;
}

static bool batt_m_batt_lang__loader_LoaderState_is_name_used(batt_arena *arena, const batt_m_batt_lang__loader_LoaderState *self, batt_text name) {
    {
        batt_slice_m_batt_lang__loader_Module _batt_it_0 = self->order;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__loader_Module m = _batt_it_0->ptr[_batt_i_0];
            if (batt_text_eq(m.name, name)) {
                return true;
            }
        }
    }
    {
        batt_slice_m_batt_lang__loader_Visit _batt_it_1 = _batt_slice_sub_m_batt_lang__loader_Visit(arena, self->visits, INT64_C(0), true, self->visit_cnt, __FILE__, __LINE__);
        for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
            batt_m_batt_lang__loader_Visit v = _batt_it_1->ptr[_batt_i_1];
            if (batt_text_eq(v.canon, name)) {
                return true;
            }
        }
    }
    return false;
}

static bool batt_m_batt_lang__loader_fn_is_builtin_type(batt_arena *, batt_text name) {
    return (((batt_text_eq(name, BATT_TEXT("bool")) || batt_text_eq(name, BATT_TEXT("u8"))) || batt_text_eq(name, BATT_TEXT("i64"))) || batt_text_eq(name, BATT_TEXT("text")));
}

static batt_slice_text batt_m_batt_lang__loader_fn_header_type_names(batt_arena *arena, batt_m_batt_lang__ast_HeaderFile hf) {
    batt_mut_slice_text names = _batt_new_slice_cap_text(arena, batt_add_i64(batt_add_i64(batt_add_i64((int64_t)hf.types->len, (int64_t)hf.fn_shapes->len), (int64_t)hf.structs->len), (int64_t)hf.enums->len), __FILE__, __LINE__);
    {
        batt_slice_m_batt_lang__ast_RefinedTypeDecl _batt_it_0 = hf.types;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__ast_RefinedTypeDecl d = _batt_it_0->ptr[_batt_i_0];
            _batt_mut_slice_push_text(names, d.name, __FILE__, __LINE__);
        }
    }
    {
        batt_slice_m_batt_lang__ast_FnShapeDecl _batt_it_1 = hf.fn_shapes;
        for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
            batt_m_batt_lang__ast_FnShapeDecl d = _batt_it_1->ptr[_batt_i_1];
            _batt_mut_slice_push_text(names, d.name, __FILE__, __LINE__);
        }
    }
    {
        batt_slice_m_batt_lang__ast_StructDecl _batt_it_2 = hf.structs;
        for (size_t _batt_i_2 = 0; _batt_i_2 < _batt_it_2->len; _batt_i_2++) {
            batt_m_batt_lang__ast_StructDecl d = _batt_it_2->ptr[_batt_i_2];
            _batt_mut_slice_push_text(names, d.name, __FILE__, __LINE__);
        }
    }
    {
        batt_slice_m_batt_lang__ast_EnumDecl _batt_it_3 = hf.enums;
        for (size_t _batt_i_3 = 0; _batt_i_3 < _batt_it_3->len; _batt_i_3++) {
            batt_m_batt_lang__ast_EnumDecl d = _batt_it_3->ptr[_batt_i_3];
            _batt_mut_slice_push_text(names, d.name, __FILE__, __LINE__);
        }
    }
    return _batt_as_ro_slice_text(names);
}

static batt_slice_text batt_m_batt_lang__loader_fn_source_type_names(batt_arena *arena, batt_slice_m_batt_lang__ast_SourceFile files) {
    int64_t cnt = INT64_C(0);
    {
        batt_slice_m_batt_lang__ast_SourceFile _batt_it_0 = files;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__ast_SourceFile sf = _batt_it_0->ptr[_batt_i_0];
            cnt = batt_add_i64(batt_add_i64(batt_add_i64(batt_add_i64(cnt, (int64_t)sf.types->len), (int64_t)sf.fn_shapes->len), (int64_t)sf.structs->len), (int64_t)sf.enums->len);
        }
    }
    batt_mut_slice_text names = _batt_new_slice_cap_text(arena, cnt, __FILE__, __LINE__);
    {
        batt_slice_m_batt_lang__ast_SourceFile _batt_it_1 = files;
        for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
            batt_m_batt_lang__ast_SourceFile sf = _batt_it_1->ptr[_batt_i_1];
            {
                batt_slice_m_batt_lang__ast_RefinedTypeDecl _batt_it_2 = sf.types;
                for (size_t _batt_i_2 = 0; _batt_i_2 < _batt_it_2->len; _batt_i_2++) {
                    batt_m_batt_lang__ast_RefinedTypeDecl d = _batt_it_2->ptr[_batt_i_2];
                    _batt_mut_slice_push_text(names, d.name, __FILE__, __LINE__);
                }
            }
            {
                batt_slice_m_batt_lang__ast_FnShapeDecl _batt_it_3 = sf.fn_shapes;
                for (size_t _batt_i_3 = 0; _batt_i_3 < _batt_it_3->len; _batt_i_3++) {
                    batt_m_batt_lang__ast_FnShapeDecl d = _batt_it_3->ptr[_batt_i_3];
                    _batt_mut_slice_push_text(names, d.name, __FILE__, __LINE__);
                }
            }
            {
                batt_slice_m_batt_lang__ast_StructDecl _batt_it_4 = sf.structs;
                for (size_t _batt_i_4 = 0; _batt_i_4 < _batt_it_4->len; _batt_i_4++) {
                    batt_m_batt_lang__ast_StructDecl d = _batt_it_4->ptr[_batt_i_4];
                    _batt_mut_slice_push_text(names, d.name, __FILE__, __LINE__);
                }
            }
            {
                batt_slice_m_batt_lang__ast_EnumDecl _batt_it_5 = sf.enums;
                for (size_t _batt_i_5 = 0; _batt_i_5 < _batt_it_5->len; _batt_i_5++) {
                    batt_m_batt_lang__ast_EnumDecl d = _batt_it_5->ptr[_batt_i_5];
                    _batt_mut_slice_push_text(names, d.name, __FILE__, __LINE__);
                }
            }
        }
    }
    return _batt_as_ro_slice_text(names);
}

static batt_m_batt_lang__loader_UseSite batt_m_batt_lang__loader_fn_header_site(batt_arena *arena, batt_text pkg_name, batt_text canon, batt_slice_m_batt_lang__loader_TypeParamBind binds, batt_m_batt_lang__ast_HeaderFile hf, batt_slice_m_batt_lang__ast_SourceFile files) {
    return (batt_m_batt_lang__loader_UseSite){
        .pkg_name = pkg_name,
        .canon = canon,
        .binds = binds,
        .own_types = batt_m_batt_lang__loader_fn_header_type_names(arena, hf),
        .hidden_types = batt_m_batt_lang__loader_fn_source_type_names(arena, files),
    };
}

static batt_m_batt_lang__loader_UseSite batt_m_batt_lang__loader_fn_source_site(batt_arena *arena, batt_text pkg_name, batt_text canon, batt_slice_m_batt_lang__loader_TypeParamBind binds, batt_m_batt_lang__ast_HeaderFile hf, batt_slice_m_batt_lang__ast_SourceFile files) {
    batt_slice_text public = batt_m_batt_lang__loader_fn_header_type_names(arena, hf);
    batt_slice_text private = batt_m_batt_lang__loader_fn_source_type_names(arena, files);
    batt_mut_slice_text names = _batt_new_slice_cap_text(arena, batt_add_i64((int64_t)public->len, (int64_t)private->len), __FILE__, __LINE__);
    {
        batt_slice_text _batt_it_0 = public;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_text n = _batt_it_0->ptr[_batt_i_0];
            _batt_mut_slice_push_text(names, n, __FILE__, __LINE__);
        }
    }
    {
        batt_slice_text _batt_it_1 = private;
        for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
            batt_text n = _batt_it_1->ptr[_batt_i_1];
            _batt_mut_slice_push_text(names, n, __FILE__, __LINE__);
        }
    }
    return (batt_m_batt_lang__loader_UseSite){
        .pkg_name = pkg_name,
        .canon = canon,
        .binds = binds,
        .own_types = _batt_as_ro_slice_text(names),
        .hidden_types = _batt_as_ro_slice_text(_batt_new_slice_empty_text(arena)),
    };
}

static batt_m_batt_lang__loader_TypeParamBind batt_m_batt_lang__loader_fn_resolve_arg_bind(batt_arena *arena, batt_slice_m_batt_lang__loader_Module mods, batt_m_batt_lang__loader_UseSite site, batt_slice_m_batt_lang__ast_UseDecl uses, batt_m_batt_lang__ast_UseTypeArg arg) {
    batt_m_batt_lang__ast_TypeExpr te = arg.typ;
    int64_t bound = batt_neg_i64(INT64_C(1));
    if (batt_text_is_empty(te.module_name)) {
        batt_opt_i64 _batt_or_0 = batt_m_batt_lang__loader_fn_find_bind_by_name(arena, site.binds, te.name);
        int64_t _batt_orv_0 = _batt_or_0.ok ? _batt_or_0.value : batt_neg_i64(INT64_C(1));
        bound = _batt_orv_0;
    }
    if (bound >= INT64_C(0)) {
        batt_m_batt_lang__loader_TypeParamBind ob = _batt_slice_get_m_batt_lang__loader_TypeParamBind(site.binds, bound, __FILE__, __LINE__);
        return (batt_m_batt_lang__loader_TypeParamBind){
            .pos = arg.pos,
            .param_name = arg.param_name,
            .target_mod = ob.target_mod,
            .is_own = ob.is_own,
            .target_type = (batt_m_batt_lang__ast_TypeExpr){
                .pos = ob.target_type.pos,
                .is_mut = (te.is_mut || ob.target_type.is_mut),
                .is_ptr = (te.is_ptr || ob.target_type.is_ptr),
                .is_slice = (te.is_slice || ob.target_type.is_slice),
                .module_name = ob.target_mod,
                .name = ob.target_type.name,
            },
            .assume = ob.assume,
            .assume_param = ob.assume_param,
            .assume_ref = ob.assume_ref,
        };
    }
    batt_text target_mod = BATT_TEXT("");
    bool is_own = false;
    if (!batt_text_is_empty(te.module_name)) {
        {
            batt_slice_m_batt_lang__ast_UseDecl _batt_it_1 = uses;
            for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
                batt_m_batt_lang__ast_UseDecl ou = _batt_it_1->ptr[_batt_i_1];
                if (batt_text_eq(ou.alias, te.module_name)) {
                    batt_opt_text _batt_or_2 = batt_m_batt_lang__loader_resolve_use_canon(arena, mods, site, uses, ou);
                    batt_text _batt_orv_2 = _batt_or_2.ok ? _batt_or_2.value : BATT_TEXT("");
                    target_mod = _batt_orv_2;
                    break;
                }
            }
        }
    } else if (!batt_m_batt_lang__loader_fn_is_builtin_type(arena, te.name) && batt_m_batt_lang__loader_fn_contains_name(arena, site.own_types, te.name)) {
        target_mod = site.canon;
        is_own = true;
    }
    return (batt_m_batt_lang__loader_TypeParamBind){
        .pos = arg.pos,
        .param_name = arg.param_name,
        .target_mod = target_mod,
        .is_own = is_own,
        .target_type = (batt_m_batt_lang__ast_TypeExpr){
            .pos = te.pos,
            .is_mut = te.is_mut,
            .is_ptr = te.is_ptr,
            .is_slice = te.is_slice,
            .module_name = target_mod,
            .name = te.name,
        },
        .assume = batt_m_batt_lang__loader_Assume_None,
        .assume_param = BATT_TEXT(""),
        .assume_ref = false,
    };
}

static void batt_m_batt_lang__loader_fn_load_use(batt_arena *arena, batt_m_batt_lang__loader_LoaderState *st, batt_m_batt_lang__loader_UseSite site, batt_m_batt_lang__manifest_Manifest owner_m, batt_slice_m_batt_lang__ast_UseDecl owner_uses, bool owner_pure, batt_m_batt_lang__ast_UseDecl u) {
    if (st->has_err) {
        return;
    }
    batt_text target_pkg_key = site.pkg_name;
    batt_m_batt_lang__manifest_Manifest target_m = owner_m;
    if (!batt_text_is_empty(u.pkg_name)) {
        if (!batt_m_batt_lang__loader_fn_has_dep(arena, owner_m, u.pkg_name)) {
            batt_m_batt_lang__loader_LoaderState_fail(arena, st, u.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("package '"), owner_m.name, BATT_TEXT("' does not declare dependency '"), u.pkg_name, BATT_TEXT("'") }, 5));
            return;
        }
        batt_opt_i64 _batt_m_0 = batt_m_batt_lang__manifest_PackageGraph_find_pkg(arena, st->graph, u.pkg_name);
        if (!_batt_m_0.ok) {
            batt_m_batt_lang__loader_LoaderState_fail(arena, st, u.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("dependency package '"), u.pkg_name, BATT_TEXT("' not found") }, 3));
            return;
        }
        int64_t pidx = _batt_m_0.value;
        target_pkg_key = u.pkg_name;
        batt_slice_m_batt_lang__manifest_Manifest pkgs = batt_m_batt_lang__manifest_PackageGraph_packages(arena, st->graph);
        target_m = _batt_slice_get_m_batt_lang__manifest_Manifest(pkgs, pidx, __FILE__, __LINE__);
    }
    int64_t scnt = batt_m_batt_lang__loader_fn_count_module_sources(arena, st->sources, target_m, u.name);
    if (scnt > INT64_C(1)) {
        batt_m_batt_lang__loader_LoaderState_fail(arena, st, u.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("conflicting module headers '"), u.name, BATT_TEXT(".h.bt' and '"), u.name, BATT_TEXT(".ph.bt'") }, 5));
        return;
    }
    batt_opt_i64 _batt_m_1 = batt_m_batt_lang__loader_fn_find_module_source(arena, st->sources, target_m, u.name);
    if (!_batt_m_1.ok) {
        if (!batt_text_is_empty(target_pkg_key)) {
            batt_m_batt_lang__loader_LoaderState_fail(arena, st, u.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("module '"), target_pkg_key, BATT_TEXT("."), u.name, BATT_TEXT("' not found (expected "), u.name, BATT_TEXT(".h.bt or "), u.name, BATT_TEXT(".ph.bt in "), target_m.dir, BATT_TEXT(")") }, 11));
        } else {
            batt_m_batt_lang__loader_LoaderState_fail(arena, st, u.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("module '"), u.name, BATT_TEXT("' not found (expected "), u.name, BATT_TEXT(".h.bt or "), u.name, BATT_TEXT(".ph.bt)") }, 7));
        }
        return;
    }
    int64_t sidx = _batt_m_1.value;
    batt_m_batt_lang__loader_ModuleSource msrc = _batt_slice_get_m_batt_lang__loader_ModuleSource(st->sources, sidx, __FILE__, __LINE__);
    batt_m_batt_lang__parser_ParseHeaderResult _batt_m_2 = batt_m_batt_lang__parser_parse_header(arena, msrc.bh_path, msrc.bh_src);
    if (_batt_m_2.tag != batt_m_batt_lang__parser_ParseHeaderResult_tag_Ok) {
        batt_m_util__diag_Diag d = _batt_m_2.data.Err;
        batt_m_batt_lang__loader_LoaderState_fail(arena, st, d.pos, d.message);
        return;
    }
    batt_m_batt_lang__ast_HeaderFile hf = _batt_m_2.data.Ok;
    if (!batt_text_is_empty(hf.platform_name) && !batt_text_eq(hf.platform_name, st->platform_name)) {
        batt_m_batt_lang__loader_LoaderState_fail(arena, st, hf.platform_pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("module '"), u.name, BATT_TEXT("' declares platform '"), hf.platform_name, BATT_TEXT("', expected '"), st->platform_name, BATT_TEXT("'") }, 7));
        return;
    }
    if (owner_pure && !batt_text_is_empty(hf.platform_name)) {
        batt_m_batt_lang__loader_LoaderState_fail(arena, st, u.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("pure file cannot use platform module '"), u.name, BATT_TEXT("'") }, 3));
        return;
    }
    batt_slice_m_batt_lang__loader_TypeParamBind binds = _batt_as_ro_slice_m_batt_lang__loader_TypeParamBind(_batt_new_slice_empty_m_batt_lang__loader_TypeParamBind(arena));
    batt_text canon = batt_m_batt_lang__loader_fn_canon_mod_name(arena, target_pkg_key, u.name);
    if (hf.type_params->len == 0) {
        {
            batt_opt_m_batt_lang__ast_UseTypeArg _batt_m_3 = _batt_slice_first_m_batt_lang__ast_UseTypeArg(u.args);
            if (_batt_m_3.ok) {
                batt_m_batt_lang__ast_UseTypeArg first_arg = _batt_m_3.value;
                batt_m_batt_lang__loader_LoaderState_fail(arena, st, first_arg.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("module '"), u.name, BATT_TEXT("' does not take type parameters") }, 3));
                return;
            }
        }
    } else {
        {
            batt_slice_m_batt_lang__ast_TypeParamDecl _batt_it_4 = hf.type_params;
            for (size_t _batt_i_4 = 0; _batt_i_4 < _batt_it_4->len; _batt_i_4++) {
                int64_t pi = (int64_t)_batt_i_4;
                batt_m_batt_lang__ast_TypeParamDecl tp = _batt_it_4->ptr[_batt_i_4];
                if (batt_text_eq(tp.name, BATT_TEXT("_"))) {
                    batt_m_batt_lang__loader_LoaderState_fail(arena, st, tp.pos, BATT_TEXT("type parameter name cannot be '_'"));
                    return;
                }
                {
                    int64_t _batt_e_5 = pi;
                    for (int64_t pj = INT64_C(0); pj < _batt_e_5; pj++) {
                        if (batt_text_eq(*(&_batt_slice_ptr_m_batt_lang__ast_TypeParamDecl(hf.type_params, pj, __FILE__, __LINE__)->name), tp.name)) {
                            batt_m_batt_lang__loader_LoaderState_fail(arena, st, tp.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("duplicate type parameter '"), tp.name, BATT_TEXT("'") }, 3));
                            return;
                        }
                    }
                }
            }
        }
        {
            batt_slice_m_batt_lang__ast_UseTypeArg _batt_it_6 = u.args;
            for (size_t _batt_i_6 = 0; _batt_i_6 < _batt_it_6->len; _batt_i_6++) {
                int64_t ai = (int64_t)_batt_i_6;
                batt_m_batt_lang__ast_UseTypeArg ua = _batt_it_6->ptr[_batt_i_6];
                bool valid_p = false;
                {
                    batt_slice_m_batt_lang__ast_TypeParamDecl _batt_it_7 = hf.type_params;
                    for (size_t _batt_i_7 = 0; _batt_i_7 < _batt_it_7->len; _batt_i_7++) {
                        batt_m_batt_lang__ast_TypeParamDecl tp = _batt_it_7->ptr[_batt_i_7];
                        if (batt_text_eq(tp.name, ua.param_name)) {
                            valid_p = true;
                            break;
                        }
                    }
                }
                if (!valid_p) {
                    batt_m_batt_lang__loader_LoaderState_fail(arena, st, ua.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("unknown type parameter '"), ua.param_name, BATT_TEXT("' for module '"), u.name, BATT_TEXT("'") }, 5));
                    return;
                }
                {
                    int64_t _batt_e_8 = ai;
                    for (int64_t aj = INT64_C(0); aj < _batt_e_8; aj++) {
                        if (batt_text_eq(*(&_batt_slice_ptr_m_batt_lang__ast_UseTypeArg(u.args, aj, __FILE__, __LINE__)->param_name), ua.param_name)) {
                            batt_m_batt_lang__loader_LoaderState_fail(arena, st, ua.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("duplicate type argument '"), ua.param_name, BATT_TEXT("'") }, 3));
                            return;
                        }
                    }
                }
            }
        }
        batt_text place = batt_text_join(arena, (const batt_text[]){ u.pos.file, BATT_TEXT(":"), batt_i64_to_text(arena, u.pos.line), BATT_TEXT(":"), batt_i64_to_text(arena, u.pos.col) }, 5);
        if (batt_m_batt_lang__loader_fn_list_contains_name(arena, &st->arg_uses, place)) {
            batt_m_batt_lang__loader_LoaderState_fail(arena, st, u.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("the type arguments of '"), u.alias, BATT_TEXT("' depend on '"), u.alias, BATT_TEXT("' itself") }, 5));
            return;
        }
        batt_m_util__chunk_chain__T_text_ChunkChain_push(arena, &st->arg_uses, place);
        {
            batt_slice_m_batt_lang__ast_UseTypeArg _batt_it_9 = u.args;
            for (size_t _batt_i_9 = 0; _batt_i_9 < _batt_it_9->len; _batt_i_9++) {
                batt_m_batt_lang__ast_UseTypeArg ua = _batt_it_9->ptr[_batt_i_9];
                if (!batt_text_is_empty(ua.typ.module_name)) {
                    bool found_u = false;
                    {
                        batt_slice_m_batt_lang__ast_UseDecl _batt_it_10 = owner_uses;
                        for (size_t _batt_i_10 = 0; _batt_i_10 < _batt_it_10->len; _batt_i_10++) {
                            batt_m_batt_lang__ast_UseDecl ou = _batt_it_10->ptr[_batt_i_10];
                            if (batt_text_eq(ou.alias, ua.typ.module_name)) {
                                found_u = true;
                                batt_m_batt_lang__loader_fn_load_use(arena, st, site, owner_m, owner_uses, owner_pure, ou);
                                if (st->has_err) {
                                    return;
                                }
                                break;
                            }
                        }
                    }
                    if (!found_u) {
                        batt_m_batt_lang__loader_LoaderState_fail(arena, st, ua.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("undefined module alias '"), ua.typ.module_name, BATT_TEXT("' in type argument '"), ua.param_name, BATT_TEXT("'") }, 5));
                        return;
                    }
                } else if (batt_m_batt_lang__loader_fn_contains_name(arena, site.hidden_types, ua.typ.name) && !batt_m_batt_lang__loader_fn_contains_name(arena, site.own_types, ua.typ.name)) {
                    batt_m_batt_lang__loader_LoaderState_fail(arena, st, ua.typ.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("private type '"), ua.typ.name, BATT_TEXT("' cannot be a type argument in the header") }, 3));
                    return;
                }
            }
        }
        _batt_call_fn_batt_m_util__chunk_chain__T_text_ChunkChain_drop(arena, &st->arg_uses, __FILE__, __LINE__);
        batt_mut_slice_m_batt_lang__loader_TypeParamBind b_arr = _batt_new_slice_cap_m_batt_lang__loader_TypeParamBind(arena, (int64_t)hf.type_params->len, __FILE__, __LINE__);
        batt_m_util__strbuf_StrBuf *cb = batt_m_util__strbuf_make(arena);
        batt_m_util__strbuf_StrBuf_push_text(arena, cb, canon);
        {
            batt_slice_m_batt_lang__ast_TypeParamDecl _batt_it_11 = hf.type_params;
            for (size_t _batt_i_11 = 0; _batt_i_11 < _batt_it_11->len; _batt_i_11++) {
                batt_m_batt_lang__ast_TypeParamDecl tp = _batt_it_11->ptr[_batt_i_11];
                bool found_a = false;
                {
                    batt_slice_m_batt_lang__ast_UseTypeArg _batt_it_12 = u.args;
                    for (size_t _batt_i_12 = 0; _batt_i_12 < _batt_it_12->len; _batt_i_12++) {
                        batt_m_batt_lang__ast_UseTypeArg ua = _batt_it_12->ptr[_batt_i_12];
                        if (batt_text_eq(ua.param_name, tp.name)) {
                            batt_m_batt_lang__loader_TypeParamBind rb = batt_m_batt_lang__loader_fn_resolve_arg_bind(arena, _batt_as_ro_slice_m_batt_lang__loader_Module(st->order), site, owner_uses, ua);
                            _batt_mut_slice_push_m_batt_lang__loader_TypeParamBind(b_arr, rb, __FILE__, __LINE__);
                            batt_m_util__strbuf_StrBuf_push_text(arena, cb, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("__"), tp.name, BATT_TEXT("_"), batt_m_batt_lang__loader_fn_mangle_type_bind(arena, rb) }, 4));
                            found_a = true;
                            break;
                        }
                    }
                }
                if (!found_a) {
                    batt_m_batt_lang__loader_LoaderState_fail(arena, st, u.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("missing type argument '"), tp.name, BATT_TEXT("' for module '"), u.name, BATT_TEXT("'") }, 5));
                    return;
                }
            }
        }
        binds = _batt_as_ro_slice_m_batt_lang__loader_TypeParamBind(b_arr);
        canon = batt_m_util__strbuf_StrBuf_to_text(arena, cb);
    }
    {
        batt_mut_slice_m_batt_lang__loader_Visit _batt_it_13 = _batt_mut_slice_sub_m_batt_lang__loader_Visit(arena, st->visits, INT64_C(0), true, st->visit_cnt, __FILE__, __LINE__);
        for (size_t _batt_i_13 = 0; _batt_i_13 < _batt_it_13->len; _batt_i_13++) {
            batt_m_batt_lang__loader_Visit v = _batt_it_13->ptr[_batt_i_13];
            if (batt_text_eq(v.mod_name, u.name) && batt_text_eq(v.pkg_name, target_pkg_key)) {
                batt_m_batt_lang__loader_LoaderState_fail(arena, st, u.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("cyclic module dependency involving '"), u.name, BATT_TEXT("'") }, 3));
                return;
            }
        }
    }
    {
        batt_opt_text _batt_m_14 = batt_m_batt_lang__loader_fn_find_instance(arena, _batt_as_ro_slice_m_batt_lang__loader_Module(st->order), target_pkg_key, u.name, binds);
        if (_batt_m_14.ok) {
            return;
        }
    }
    canon = batt_m_batt_lang__loader_LoaderState_unused_name(arena, st, canon);
    batt_m_util__chunk_chain__T_batt_lang__ast_SourceFile_ChunkChain files = batt_m_util__chunk_chain__T_batt_lang__ast_SourceFile_make(arena);
    if (!msrc.has_impl) {
        if (!(hf.func_sigs->len == 0)) {
            batt_m_batt_lang__loader_LoaderState_fail(arena, st, u.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("missing implementation for module '"), u.name, BATT_TEXT("' (expected "), msrc.impl_path, BATT_TEXT(")") }, 5));
            return;
        }
    } else {
        {
            batt_slice_m_batt_lang__loader_SourceEntry _batt_it_15 = msrc.impl_files;
            for (size_t _batt_i_15 = 0; _batt_i_15 < _batt_it_15->len; _batt_i_15++) {
                batt_m_batt_lang__loader_SourceEntry ent = _batt_it_15->ptr[_batt_i_15];
                batt_m_batt_lang__parser_ParseSourceResult _batt_m_16 = batt_m_batt_lang__parser_parse_source(arena, ent.path, ent.content);
                if (_batt_m_16.tag != batt_m_batt_lang__parser_ParseSourceResult_tag_Ok) {
                    batt_m_util__diag_Diag d = _batt_m_16.data.Err;
                    batt_m_batt_lang__loader_LoaderState_fail(arena, st, d.pos, d.message);
                    return;
                }
                batt_m_batt_lang__ast_SourceFile sf = _batt_m_16.data.Ok;
                if (!batt_text_is_empty(sf.platform_name) && !batt_text_eq(sf.platform_name, st->platform_name)) {
                    batt_m_batt_lang__loader_LoaderState_fail(arena, st, sf.platform_pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("module '"), u.name, BATT_TEXT("' file declares platform '"), sf.platform_name, BATT_TEXT("', expected '"), st->platform_name, BATT_TEXT("'") }, 7));
                    return;
                }
                batt_m_util__chunk_chain__T_batt_lang__ast_SourceFile_ChunkChain_push(arena, &files, sf);
            }
        }
        if ((msrc.impl_is_dir && (batt_m_util__chunk_chain__T_batt_lang__ast_SourceFile_ChunkChain_len(arena, &files) == INT64_C(0))) && !(hf.func_sigs->len == 0)) {
            batt_m_batt_lang__loader_LoaderState_fail(arena, st, u.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("module directory "), msrc.impl_path, BATT_TEXT(" contains no .bt files") }, 3));
            return;
        }
    }
    batt_slice_m_batt_lang__ast_SourceFile file_slice = batt_m_util__chunk_chain__T_batt_lang__ast_SourceFile_ChunkChain_to_slice(arena, &files);
    batt_m_batt_lang__loader_Home home = batt_m_batt_lang__loader_LoaderState_home_of(arena, st, binds);
    batt_m_batt_lang__loader_LoaderState_push_visit(arena, st, (batt_m_batt_lang__loader_Visit){ .canon = canon, .pkg_name = target_pkg_key, .mod_name = u.name, .home = home });
    batt_m_batt_lang__loader_UseSite hsite = batt_m_batt_lang__loader_fn_header_site(arena, target_pkg_key, canon, binds, hf, file_slice);
    {
        batt_slice_m_batt_lang__ast_UseDecl _batt_it_17 = hf.uses;
        for (size_t _batt_i_17 = 0; _batt_i_17 < _batt_it_17->len; _batt_i_17++) {
            batt_m_batt_lang__ast_UseDecl hu = _batt_it_17->ptr[_batt_i_17];
            batt_m_batt_lang__loader_fn_load_use(arena, st, hsite, target_m, hf.uses, batt_text_is_empty(hf.platform_name), hu);
            if (st->has_err) {
                return;
            }
        }
    }
    batt_m_batt_lang__loader_UseSite ssite = batt_m_batt_lang__loader_fn_source_site(arena, target_pkg_key, canon, binds, hf, file_slice);
    {
        batt_slice_m_batt_lang__ast_SourceFile _batt_it_18 = file_slice;
        for (size_t _batt_i_18 = 0; _batt_i_18 < _batt_it_18->len; _batt_i_18++) {
            batt_m_batt_lang__ast_SourceFile sf = _batt_it_18->ptr[_batt_i_18];
            {
                batt_slice_m_batt_lang__ast_UseDecl _batt_it_19 = sf.uses;
                for (size_t _batt_i_19 = 0; _batt_i_19 < _batt_it_19->len; _batt_i_19++) {
                    batt_m_batt_lang__ast_UseDecl su = _batt_it_19->ptr[_batt_i_19];
                    batt_m_batt_lang__loader_fn_load_use(arena, st, ssite, target_m, sf.uses, batt_text_is_empty(sf.platform_name), su);
                    if (st->has_err) {
                        return;
                    }
                }
            }
        }
    }
    st->visit_cnt = batt_sub_i64(st->visit_cnt, INT64_C(1));
    batt_m_batt_lang__loader_LoaderState_push_order(arena, st, (batt_m_batt_lang__loader_Module){
        .name = canon,
        .pkg_name = target_pkg_key,
        .mod_name = u.name,
        .pkg_dir = target_m.dir,
        .type_binds = binds,
        .header = hf,
        .files = file_slice,
        .check_only = false,
        .home = home,
    });
}

static batt_m_batt_lang__loader_TypeParamBind batt_m_batt_lang__loader_fn_check_bind(batt_arena *, batt_m_batt_lang__loader_TypeParamBind real, batt_m_batt_lang__ast_TypeParamDecl tp, bool holds_mut) {
    batt_m_batt_lang__ast_TypeExpr te = real.target_type;
    bool is_ref = (te.is_ptr || te.is_slice);
    batt_m_batt_lang__loader_Assume assume = batt_m_batt_lang__loader_Assume_Unmut;
    if (holds_mut) {
        assume = batt_m_batt_lang__loader_Assume_Mut;
    }
    return (batt_m_batt_lang__loader_TypeParamBind){
        .pos = tp.pos,
        .param_name = tp.name,
        .target_mod = real.target_mod,
        .is_own = real.is_own,
        .target_type = (batt_m_batt_lang__ast_TypeExpr){
            .pos = tp.pos,
            .is_mut = (te.is_mut || (is_ref && holds_mut)),
            .is_ptr = te.is_ptr,
            .is_slice = te.is_slice,
            .module_name = te.module_name,
            .name = te.name,
        },
        .assume = assume,
        .assume_param = tp.name,
        .assume_ref = is_ref,
    };
}

static void batt_m_batt_lang__loader_fn_load_check_instances(batt_arena *arena, batt_m_batt_lang__loader_LoaderState *st) {
    batt_slice_m_batt_lang__loader_Module loaded = _batt_as_ro_slice_m_batt_lang__loader_Module(_batt_mut_slice_sub_m_batt_lang__loader_Module(arena, st->order, INT64_C(0), false, INT64_C(0), __FILE__, __LINE__));
    batt_m_util__chunk_chain__T_text_ChunkChain *seen = _batt_new_m_util__chunk_chain__T_text_ChunkChain(arena, batt_m_util__chunk_chain__T_text_make(arena));
    {
        batt_slice_m_batt_lang__loader_Module _batt_it_0 = loaded;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__loader_Module m = _batt_it_0->ptr[_batt_i_0];
            if ((m.type_binds->len == 0) || m.check_only) {
                continue;
            }
            batt_text key = batt_m_batt_lang__loader_fn_canon_mod_name(arena, m.pkg_name, m.mod_name);
            if (batt_m_batt_lang__loader_fn_list_contains_name(arena, seen, key)) {
                continue;
            }
            batt_m_util__chunk_chain__T_text_ChunkChain_push(arena, seen, key);
            batt_slice_m_batt_lang__ast_TypeParamDecl tps = m.header.type_params;
            int64_t free_ = INT64_C(0);
            {
                batt_slice_m_batt_lang__ast_TypeParamDecl _batt_it_1 = tps;
                for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
                    batt_m_batt_lang__ast_TypeParamDecl tp = _batt_it_1->ptr[_batt_i_1];
                    if (!tp.unmut) {
                        free_ = batt_add_i64(free_, INT64_C(1));
                    }
                }
            }
            int64_t combos = INT64_C(1);
            {
                int64_t _batt_e_2 = free_;
                for (int64_t _batt_i_2 = INT64_C(0); _batt_i_2 < _batt_e_2; _batt_i_2++) {
                    combos = batt_mul_i64(combos, INT64_C(2));
                }
            }
            {
                int64_t _batt_e_3 = combos;
                for (int64_t c = INT64_C(0); c < _batt_e_3; c++) {
                    int64_t rest = c;
                    batt_mut_slice_m_batt_lang__loader_TypeParamBind binds = _batt_new_slice_cap_m_batt_lang__loader_TypeParamBind(arena, (int64_t)tps->len, __FILE__, __LINE__);
                    batt_m_util__strbuf_StrBuf *cb = batt_m_util__strbuf_make(arena);
                    batt_m_util__strbuf_StrBuf_push_text(arena, cb, key);
                    {
                        batt_slice_m_batt_lang__ast_TypeParamDecl _batt_it_4 = tps;
                        for (size_t _batt_i_4 = 0; _batt_i_4 < _batt_it_4->len; _batt_i_4++) {
                            int64_t ti = (int64_t)_batt_i_4;
                            batt_m_batt_lang__ast_TypeParamDecl tp = _batt_it_4->ptr[_batt_i_4];
                            bool holds = false;
                            if (!tp.unmut) {
                                holds = (batt_mod_i64(rest, INT64_C(2)) == INT64_C(1));
                                rest = batt_div_i64(rest, INT64_C(2));
                            }
                            batt_m_batt_lang__loader_TypeParamBind b = batt_m_batt_lang__loader_fn_check_bind(arena, _batt_slice_get_m_batt_lang__loader_TypeParamBind(m.type_binds, ti, __FILE__, __LINE__), tp, holds);
                            _batt_mut_slice_push_m_batt_lang__loader_TypeParamBind(binds, b, __FILE__, __LINE__);
                            batt_m_util__strbuf_StrBuf_push_text(arena, cb, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("__"), tp.name, BATT_TEXT("_"), batt_m_batt_lang__loader_fn_mangle_type_bind(arena, b) }, 4));
                        }
                    }
                    batt_m_batt_lang__loader_fn_load_check_instance(arena, st, m, _batt_as_ro_slice_m_batt_lang__loader_TypeParamBind(binds), batt_m_util__strbuf_StrBuf_to_text(arena, cb));
                    if (st->has_err) {
                        return;
                    }
                }
            }
        }
    }
}

static void batt_m_batt_lang__loader_fn_load_check_instance(batt_arena *arena, batt_m_batt_lang__loader_LoaderState *st, batt_m_batt_lang__loader_Module m, batt_slice_m_batt_lang__loader_TypeParamBind binds, batt_text joined_name) {
    {
        batt_opt_text _batt_m_0 = batt_m_batt_lang__loader_fn_find_instance(arena, _batt_as_ro_slice_m_batt_lang__loader_Module(st->order), m.pkg_name, m.mod_name, binds);
        if (_batt_m_0.ok) {
            return;
        }
    }
    batt_text canon = batt_m_batt_lang__loader_LoaderState_unused_name(arena, st, joined_name);
    batt_m_batt_lang__manifest_Manifest root_m = batt_m_batt_lang__manifest_PackageGraph_root(arena, st->graph);
    batt_m_batt_lang__manifest_Manifest target_m = root_m;
    if (!batt_text_is_empty(m.pkg_name)) {
        {
            batt_opt_i64 _batt_m_1 = batt_m_batt_lang__manifest_PackageGraph_find_pkg(arena, st->graph, m.pkg_name);
            if (_batt_m_1.ok) {
                int64_t pidx = _batt_m_1.value;
                batt_slice_m_batt_lang__manifest_Manifest pkgs = batt_m_batt_lang__manifest_PackageGraph_packages(arena, st->graph);
                target_m = _batt_slice_get_m_batt_lang__manifest_Manifest(pkgs, pidx, __FILE__, __LINE__);
            }
        }
    }
    batt_m_batt_lang__loader_LoaderState_push_visit(arena, st, (batt_m_batt_lang__loader_Visit){
        .canon = canon,
        .pkg_name = m.pkg_name,
        .mod_name = m.mod_name,
        .home = ((batt_m_batt_lang__loader_Home){ .tag = batt_m_batt_lang__loader_Home_tag_Own }),
    });
    batt_m_batt_lang__loader_UseSite site = batt_m_batt_lang__loader_fn_source_site(arena, m.pkg_name, canon, binds, m.header, m.files);
    {
        batt_slice_m_batt_lang__ast_UseDecl _batt_it_2 = m.header.uses;
        for (size_t _batt_i_2 = 0; _batt_i_2 < _batt_it_2->len; _batt_i_2++) {
            batt_m_batt_lang__ast_UseDecl hu = _batt_it_2->ptr[_batt_i_2];
            batt_m_batt_lang__loader_fn_load_use(arena, st, site, target_m, m.header.uses, batt_text_is_empty(m.header.platform_name), hu);
            if (st->has_err) {
                return;
            }
        }
    }
    {
        batt_slice_m_batt_lang__ast_SourceFile _batt_it_3 = m.files;
        for (size_t _batt_i_3 = 0; _batt_i_3 < _batt_it_3->len; _batt_i_3++) {
            batt_m_batt_lang__ast_SourceFile sf = _batt_it_3->ptr[_batt_i_3];
            {
                batt_slice_m_batt_lang__ast_UseDecl _batt_it_4 = sf.uses;
                for (size_t _batt_i_4 = 0; _batt_i_4 < _batt_it_4->len; _batt_i_4++) {
                    batt_m_batt_lang__ast_UseDecl su = _batt_it_4->ptr[_batt_i_4];
                    batt_m_batt_lang__loader_fn_load_use(arena, st, site, target_m, sf.uses, batt_text_is_empty(sf.platform_name), su);
                    if (st->has_err) {
                        return;
                    }
                }
            }
        }
    }
    st->visit_cnt = batt_sub_i64(st->visit_cnt, INT64_C(1));
    batt_m_batt_lang__loader_LoaderState_push_order(arena, st, (batt_m_batt_lang__loader_Module){
        .name = canon,
        .pkg_name = m.pkg_name,
        .mod_name = m.mod_name,
        .pkg_dir = m.pkg_dir,
        .type_binds = binds,
        .header = m.header,
        .files = m.files,
        .check_only = true,
        .home = ((batt_m_batt_lang__loader_Home){ .tag = batt_m_batt_lang__loader_Home_tag_Own }),
    });
}

static void batt_m_batt_lang__loader_EmbedCollector_fail(batt_arena *arena, batt_m_batt_lang__loader_EmbedCollector *self, batt_m_util__diag_Pos pos, batt_text msg) {
    if (!self->has_err) {
        self->has_err = true;
        self->err = batt_m_util__diag_make(arena, pos, msg);
    }
}

static bool batt_m_batt_lang__loader_fn_is_safe_embed_path(batt_arena *, batt_text p) {
    int64_t n = batt_text_len(p);
    if (n == INT64_C(0)) {
        return false;
    }
    if ((batt_text_byte(p, INT64_C(0)) == (uint8_t)47) || (batt_text_byte(p, INT64_C(0)) == (uint8_t)92)) {
        return false;
    }
    int64_t start = INT64_C(0);
    {
        int64_t _batt_s_0 = INT64_C(0);
        int64_t _batt_e_0 = n;
        bool _batt_go_0 = (_batt_s_0 <= _batt_e_0);
        for (int64_t i = _batt_s_0; _batt_go_0; _batt_go_0 = (i < _batt_e_0), i = _batt_go_0 ? (i + 1) : i) {
            if ((i < n) && (batt_text_byte(p, i) == (uint8_t)92)) {
                return false;
            }
            if ((i == n) || (batt_text_byte(p, i) == (uint8_t)47)) {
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

static batt_text batt_m_batt_lang__loader_fn_sanitize_embed_base(batt_arena *arena, batt_text p) {
    batt_text base = batt_m_util__strbuf_path_base(arena, p);
    batt_m_util__strbuf_StrBuf *b = _batt_call_fn_batt_m_util__strbuf_with_cap(arena, batt_text_len(base), __FILE__, __LINE__);
    {
        batt_text _batt_it_0 = base;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0.len; _batt_i_0++) {
            uint8_t ch = _batt_it_0.ptr[_batt_i_0];
            int64_t v = batt_u8_to_i64(ch);
            if (((((((v >= INT64_C(65)) && (v <= INT64_C(90))) || ((v >= INT64_C(97)) && (v <= INT64_C(122)))) || ((v >= INT64_C(48)) && (v <= INT64_C(57)))) || (ch == (uint8_t)46)) || (ch == (uint8_t)95)) || (ch == (uint8_t)45)) {
                batt_m_util__strbuf_StrBuf_push_byte(arena, b, ch);
            } else {
                batt_m_util__strbuf_StrBuf_push_byte(arena, b, (uint8_t)95);
            }
        }
    }
    if (batt_m_util__strbuf_StrBuf_len(arena, b) == INT64_C(0)) {
        return BATT_TEXT("asset");
    }
    return batt_m_util__strbuf_StrBuf_to_text(arena, b);
}

static void batt_m_batt_lang__loader_fn_collect_embed_expr(batt_arena *arena, batt_m_batt_lang__loader_EmbedCollector *ec, batt_text pkg_name, batt_text pkg_dir, const batt_m_batt_lang__ast_Expr *expr) {
    int64_t n = batt_m_batt_lang__ast_chain_len(arena, expr);
    batt_m_batt_lang__loader_fn_collect_embed_node(arena, ec, pkg_name, pkg_dir, _batt_call_fn_batt_m_batt_lang__ast_chain_at(arena, expr, n, __FILE__, __LINE__), false);
    while (n > INT64_C(0)) {
        n = batt_sub_i64(n, INT64_C(1));
        batt_m_batt_lang__loader_fn_collect_embed_node(arena, ec, pkg_name, pkg_dir, _batt_call_fn_batt_m_batt_lang__ast_chain_at(arena, expr, n, __FILE__, __LINE__), true);
    }
}

static void batt_m_batt_lang__loader_fn_collect_embed_node(batt_arena *arena, batt_m_batt_lang__loader_EmbedCollector *ec, batt_text pkg_name, batt_text pkg_dir, const batt_m_batt_lang__ast_Expr *expr, bool done) {
    if (ec->has_err) {
        return;
    }
    {
        const batt_m_batt_lang__ast_Expr *_batt_m_0 = expr;
        switch (_batt_m_0->tag) {
        case batt_m_batt_lang__ast_Expr_tag_Embed: {
            batt_m_batt_lang__ast_EmbedExpr e = _batt_m_0->data.Embed;
            if (!batt_m_batt_lang__loader_fn_is_safe_embed_path(arena, e.path)) {
                batt_m_batt_lang__loader_EmbedCollector_fail(arena, ec, e.pos, BATT_TEXT("embed path must be a relative path within the package (no leading '/' or '..')"));
                return;
            }
            {
                int64_t _batt_e_1 = (int64_t)(*(&ec->specs))->len;
                for (int64_t i = INT64_C(0); i < _batt_e_1; i++) {
                    if (batt_text_eq(*(&_batt_mut_slice_ptr_m_batt_lang__loader_EmbedSpec(ec->specs, i, __FILE__, __LINE__)->pkg_name), pkg_name) && batt_text_eq(*(&_batt_mut_slice_ptr_m_batt_lang__loader_EmbedSpec(ec->specs, i, __FILE__, __LINE__)->rel_path), e.path)) {
                        if (!e.is_bytes && !_batt_mut_slice_ptr_m_batt_lang__loader_EmbedSpec(ec->specs, i, __FILE__, __LINE__)->need_utf8) {
                            batt_m_batt_lang__loader_EmbedSpec cur = _batt_mut_slice_get_m_batt_lang__loader_EmbedSpec(ec->specs, i, __FILE__, __LINE__);
                            _batt_mut_slice_set_m_batt_lang__loader_EmbedSpec(ec->specs, i, (batt_m_batt_lang__loader_EmbedSpec){
                                .pos = e.pos,
                                .pkg_name = cur.pkg_name,
                                .pkg_dir = cur.pkg_dir,
                                .rel_path = cur.rel_path,
                                .need_utf8 = true,
                            }, __FILE__, __LINE__);
                        }
                        return;
                    }
                }
            }
            if ((int64_t)(*(&ec->specs))->len == (int64_t)(*(&ec->specs))->cap) {
                batt_mut_slice_m_batt_lang__loader_EmbedSpec ns = _batt_new_slice_cap_m_batt_lang__loader_EmbedSpec(arena, batt_mul_i64((int64_t)(*(&ec->specs))->cap, INT64_C(2)), __FILE__, __LINE__);
                {
                    batt_mut_slice_m_batt_lang__loader_EmbedSpec _batt_it_2 = ec->specs;
                    for (size_t _batt_i_2 = 0; _batt_i_2 < _batt_it_2->len; _batt_i_2++) {
                        batt_m_batt_lang__loader_EmbedSpec prev = _batt_it_2->ptr[_batt_i_2];
                        _batt_mut_slice_push_m_batt_lang__loader_EmbedSpec(ns, prev, __FILE__, __LINE__);
                    }
                }
                ec->specs = ns;
            }
            _batt_mut_slice_push_m_batt_lang__loader_EmbedSpec(*(&ec->specs), (batt_m_batt_lang__loader_EmbedSpec){
                .pos = e.pos,
                .pkg_name = pkg_name,
                .pkg_dir = pkg_dir,
                .rel_path = e.path,
                .need_utf8 = !e.is_bytes,
            }, __FILE__, __LINE__);
            break;
        }
        case batt_m_batt_lang__ast_Expr_tag_Interp: {
            batt_m_batt_lang__ast_InterpExpr e = _batt_m_0->data.Interp;
            {
                batt_slice_m_batt_lang__ast_Expr _batt_it_3 = e.exprs;
                for (size_t _batt_i_3 = 0; _batt_i_3 < _batt_it_3->len; _batt_i_3++) {
                    batt_m_batt_lang__ast_Expr ex = _batt_it_3->ptr[_batt_i_3];
                    batt_m_batt_lang__loader_fn_collect_embed_expr(arena, ec, pkg_name, pkg_dir, _batt_new_m_batt_lang__ast_Expr(arena, ex));
                }
            }
            break;
        }
        case batt_m_batt_lang__ast_Expr_tag_StructLit: {
            batt_m_batt_lang__ast_StructLit e = _batt_m_0->data.StructLit;
            {
                batt_slice_m_batt_lang__ast_FieldInit _batt_it_4 = e.fields;
                for (size_t _batt_i_4 = 0; _batt_i_4 < _batt_it_4->len; _batt_i_4++) {
                    batt_m_batt_lang__ast_FieldInit f = _batt_it_4->ptr[_batt_i_4];
                    batt_m_batt_lang__loader_fn_collect_embed_expr(arena, ec, pkg_name, pkg_dir, f.value);
                }
            }
            break;
        }
        case batt_m_batt_lang__ast_Expr_tag_Paren: {
            batt_m_batt_lang__ast_ParenExpr e = _batt_m_0->data.Paren;
            batt_m_batt_lang__loader_fn_collect_embed_expr(arena, ec, pkg_name, pkg_dir, e.expr);
            break;
        }
        case batt_m_batt_lang__ast_Expr_tag_Deref: {
            batt_m_batt_lang__ast_DerefExpr e = _batt_m_0->data.Deref;
            batt_m_batt_lang__loader_fn_collect_embed_expr(arena, ec, pkg_name, pkg_dir, e.expr);
            break;
        }
        case batt_m_batt_lang__ast_Expr_tag_Unary: {
            batt_m_batt_lang__ast_UnaryExpr e = _batt_m_0->data.Unary;
            batt_m_batt_lang__loader_fn_collect_embed_expr(arena, ec, pkg_name, pkg_dir, e.expr);
            break;
        }
        case batt_m_batt_lang__ast_Expr_tag_New: {
            batt_m_batt_lang__ast_NewExpr e = _batt_m_0->data.New;
            batt_m_batt_lang__loader_fn_collect_embed_expr(arena, ec, pkg_name, pkg_dir, e.expr);
            break;
        }
        case batt_m_batt_lang__ast_Expr_tag_NewSlice: {
            batt_m_batt_lang__ast_NewSliceExpr e = _batt_m_0->data.NewSlice;
            {
                batt_m_batt_lang__ast_OptExpr _batt_m_5 = e.init;
                if (_batt_m_5.tag == batt_m_batt_lang__ast_OptExpr_tag_Some) {
                    const batt_m_batt_lang__ast_Expr *iv = _batt_m_5.data.Some;
                    batt_m_batt_lang__loader_fn_collect_embed_expr(arena, ec, pkg_name, pkg_dir, iv);
                }
            }
            {
                batt_m_batt_lang__ast_OptExpr _batt_m_6 = e.len_expr;
                if (_batt_m_6.tag == batt_m_batt_lang__ast_OptExpr_tag_Some) {
                    const batt_m_batt_lang__ast_Expr *lv = _batt_m_6.data.Some;
                    batt_m_batt_lang__loader_fn_collect_embed_expr(arena, ec, pkg_name, pkg_dir, lv);
                }
            }
            {
                batt_slice_m_batt_lang__ast_Expr _batt_it_7 = e.elems;
                for (size_t _batt_i_7 = 0; _batt_i_7 < _batt_it_7->len; _batt_i_7++) {
                    batt_m_batt_lang__ast_Expr el = _batt_it_7->ptr[_batt_i_7];
                    batt_m_batt_lang__loader_fn_collect_embed_expr(arena, ec, pkg_name, pkg_dir, _batt_new_m_batt_lang__ast_Expr(arena, el));
                }
            }
            break;
        }
        case batt_m_batt_lang__ast_Expr_tag_Index: {
            batt_m_batt_lang__ast_IndexExpr e = _batt_m_0->data.Index;
            if (!done) {
                batt_m_batt_lang__loader_fn_collect_embed_expr(arena, ec, pkg_name, pkg_dir, e.x);
            }
            batt_m_batt_lang__loader_fn_collect_embed_expr(arena, ec, pkg_name, pkg_dir, e.index);
            break;
        }
        case batt_m_batt_lang__ast_Expr_tag_Slice: {
            batt_m_batt_lang__ast_SliceExpr e = _batt_m_0->data.Slice;
            if (!done) {
                batt_m_batt_lang__loader_fn_collect_embed_expr(arena, ec, pkg_name, pkg_dir, e.x);
            }
            {
                batt_m_batt_lang__ast_OptExpr _batt_m_8 = e.low;
                if (_batt_m_8.tag == batt_m_batt_lang__ast_OptExpr_tag_Some) {
                    const batt_m_batt_lang__ast_Expr *lo = _batt_m_8.data.Some;
                    batt_m_batt_lang__loader_fn_collect_embed_expr(arena, ec, pkg_name, pkg_dir, lo);
                }
            }
            {
                batt_m_batt_lang__ast_OptExpr _batt_m_9 = e.high;
                if (_batt_m_9.tag == batt_m_batt_lang__ast_OptExpr_tag_Some) {
                    const batt_m_batt_lang__ast_Expr *hi = _batt_m_9.data.Some;
                    batt_m_batt_lang__loader_fn_collect_embed_expr(arena, ec, pkg_name, pkg_dir, hi);
                }
            }
            break;
        }
        case batt_m_batt_lang__ast_Expr_tag_Binary: {
            batt_m_batt_lang__ast_BinaryExpr e = _batt_m_0->data.Binary;
            if (!done) {
                batt_m_batt_lang__loader_fn_collect_embed_expr(arena, ec, pkg_name, pkg_dir, e.left);
            }
            batt_m_batt_lang__loader_fn_collect_embed_expr(arena, ec, pkg_name, pkg_dir, e.right);
            break;
        }
        case batt_m_batt_lang__ast_Expr_tag_OrElse: {
            batt_m_batt_lang__ast_OrElseExpr e = _batt_m_0->data.OrElse;
            batt_slice_m_batt_lang__ast_OrElseExpr parts = batt_m_batt_lang__ast_or_chain(arena, e);
            {
                batt_slice_m_batt_lang__ast_OrElseExpr _batt_it_10 = parts;
                for (size_t _batt_i_10 = 0; _batt_i_10 < _batt_it_10->len; _batt_i_10++) {
                    batt_m_batt_lang__ast_OrElseExpr p = _batt_it_10->ptr[_batt_i_10];
                    batt_m_batt_lang__loader_fn_collect_embed_expr(arena, ec, pkg_name, pkg_dir, p.expr);
                }
            }
            batt_m_batt_lang__loader_fn_collect_embed_expr(arena, ec, pkg_name, pkg_dir, _batt_slice_ptr_m_batt_lang__ast_OrElseExpr(parts, batt_sub_i64((int64_t)parts->len, INT64_C(1)), __FILE__, __LINE__)->fallback);
            break;
        }
        case batt_m_batt_lang__ast_Expr_tag_Selector: {
            batt_m_batt_lang__ast_SelectorExpr e = _batt_m_0->data.Selector;
            if (!done) {
                batt_m_batt_lang__loader_fn_collect_embed_expr(arena, ec, pkg_name, pkg_dir, e.x);
            }
            break;
        }
        case batt_m_batt_lang__ast_Expr_tag_Call: {
            batt_m_batt_lang__ast_CallExpr e = _batt_m_0->data.Call;
            if (!done) {
                batt_m_batt_lang__loader_fn_collect_embed_expr(arena, ec, pkg_name, pkg_dir, e.callee);
            }
            {
                batt_slice_m_batt_lang__ast_CallArg _batt_it_11 = e.effect_args;
                for (size_t _batt_i_11 = 0; _batt_i_11 < _batt_it_11->len; _batt_i_11++) {
                    batt_m_batt_lang__ast_CallArg ea = _batt_it_11->ptr[_batt_i_11];
                    batt_m_batt_lang__loader_fn_collect_embed_expr(arena, ec, pkg_name, pkg_dir, ea.expr);
                }
            }
            {
                batt_slice_m_batt_lang__ast_CallArg _batt_it_12 = e.pure_args;
                for (size_t _batt_i_12 = 0; _batt_i_12 < _batt_it_12->len; _batt_i_12++) {
                    batt_m_batt_lang__ast_CallArg pa = _batt_it_12->ptr[_batt_i_12];
                    batt_m_batt_lang__loader_fn_collect_embed_expr(arena, ec, pkg_name, pkg_dir, pa.expr);
                }
            }
            break;
        }
        case batt_m_batt_lang__ast_Expr_tag_AnonFn: {
            batt_m_batt_lang__ast_AnonFnExpr e = _batt_m_0->data.AnonFn;
            batt_m_batt_lang__loader_fn_collect_embed_block(arena, ec, pkg_name, pkg_dir, e.body);
            break;
        }
        default: {
            break;
        }
        }
    }
}

static void batt_m_batt_lang__loader_fn_collect_embed_block(batt_arena *arena, batt_m_batt_lang__loader_EmbedCollector *ec, batt_text pkg_name, batt_text pkg_dir, const batt_m_batt_lang__ast_Block *blk) {
    {
        batt_slice_m_batt_lang__ast_Stmt _batt_it_0 = blk->stmts;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__ast_Stmt stmt = _batt_it_0->ptr[_batt_i_0];
            batt_m_batt_lang__loader_fn_collect_embed_stmt(arena, ec, pkg_name, pkg_dir, stmt);
            if (ec->has_err) {
                return;
            }
        }
    }
}

static void batt_m_batt_lang__loader_fn_collect_embed_else(batt_arena *arena, batt_m_batt_lang__loader_EmbedCollector *ec, batt_text pkg_name, batt_text pkg_dir, batt_m_batt_lang__ast_ElseBranch eb) {
    {
        batt_m_batt_lang__ast_ElseBranch _batt_m_0 = eb;
        switch (_batt_m_0.tag) {
        case batt_m_batt_lang__ast_ElseBranch_tag_None: {
            break;
        }
        case batt_m_batt_lang__ast_ElseBranch_tag_ElseIf: {
            const batt_m_batt_lang__ast_IfStmt *ei = _batt_m_0.data.ElseIf;
            batt_m_batt_lang__loader_fn_collect_embed_expr(arena, ec, pkg_name, pkg_dir, ei->cond);
            batt_m_batt_lang__loader_fn_collect_embed_block(arena, ec, pkg_name, pkg_dir, ei->then_block);
            batt_m_batt_lang__loader_fn_collect_embed_else(arena, ec, pkg_name, pkg_dir, ei->else_branch);
            break;
        }
        case batt_m_batt_lang__ast_ElseBranch_tag_ElseIfLet: {
            const batt_m_batt_lang__ast_IfLetStmt *eil = _batt_m_0.data.ElseIfLet;
            batt_m_batt_lang__loader_fn_collect_embed_expr(arena, ec, pkg_name, pkg_dir, eil->value);
            batt_m_batt_lang__loader_fn_collect_embed_block(arena, ec, pkg_name, pkg_dir, eil->then_block);
            batt_m_batt_lang__loader_fn_collect_embed_else(arena, ec, pkg_name, pkg_dir, eil->else_branch);
            break;
        }
        case batt_m_batt_lang__ast_ElseBranch_tag_ElseBlock: {
            const batt_m_batt_lang__ast_Block *b = _batt_m_0.data.ElseBlock;
            batt_m_batt_lang__loader_fn_collect_embed_block(arena, ec, pkg_name, pkg_dir, b);
            break;
        }
        }
    }
}

static void batt_m_batt_lang__loader_fn_collect_embed_stmt(batt_arena *arena, batt_m_batt_lang__loader_EmbedCollector *ec, batt_text pkg_name, batt_text pkg_dir, batt_m_batt_lang__ast_Stmt stmt) {
    if (ec->has_err) {
        return;
    }
    {
        batt_m_batt_lang__ast_Stmt _batt_m_0 = stmt;
        switch (_batt_m_0.tag) {
        case batt_m_batt_lang__ast_Stmt_tag_Let: {
            batt_m_batt_lang__ast_LetStmt s = _batt_m_0.data.Let;
            batt_m_batt_lang__loader_fn_collect_embed_expr(arena, ec, pkg_name, pkg_dir, s.value);
            break;
        }
        case batt_m_batt_lang__ast_Stmt_tag_LetElse: {
            batt_m_batt_lang__ast_LetElseStmt s = _batt_m_0.data.LetElse;
            batt_m_batt_lang__loader_fn_collect_embed_expr(arena, ec, pkg_name, pkg_dir, s.value);
            if (s.has_arms) {
                {
                    batt_slice_m_batt_lang__ast_MatchArm _batt_it_1 = s.else_arms;
                    for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
                        batt_m_batt_lang__ast_MatchArm arm = _batt_it_1->ptr[_batt_i_1];
                        batt_m_batt_lang__loader_fn_collect_embed_block(arena, ec, pkg_name, pkg_dir, arm.body);
                    }
                }
            } else {
                batt_m_batt_lang__loader_fn_collect_embed_block(arena, ec, pkg_name, pkg_dir, s.else_block);
            }
            break;
        }
        case batt_m_batt_lang__ast_Stmt_tag_Assign: {
            batt_m_batt_lang__ast_AssignStmt s = _batt_m_0.data.Assign;
            {
                batt_m_batt_lang__ast_AssignTarget _batt_m_2 = s.target;
                switch (_batt_m_2.tag) {
                case batt_m_batt_lang__ast_AssignTarget_tag_Deref: {
                    const batt_m_batt_lang__ast_Expr *p = _batt_m_2.data.Deref;
                    batt_m_batt_lang__loader_fn_collect_embed_expr(arena, ec, pkg_name, pkg_dir, p);
                    break;
                }
                case batt_m_batt_lang__ast_AssignTarget_tag_Index: {
                    batt_m_batt_lang__ast_IndexTarget idx = _batt_m_2.data.Index;
                    batt_m_batt_lang__loader_fn_collect_embed_expr(arena, ec, pkg_name, pkg_dir, idx.index);
                    break;
                }
                case batt_m_batt_lang__ast_AssignTarget_tag_PtrField: {
                    batt_m_batt_lang__ast_PtrFieldTarget pf = _batt_m_2.data.PtrField;
                    {
                        batt_m_batt_lang__ast_OptExpr _batt_m_3 = pf.index;
                        if (_batt_m_3.tag == batt_m_batt_lang__ast_OptExpr_tag_Some) {
                            const batt_m_batt_lang__ast_Expr *idx = _batt_m_3.data.Some;
                            batt_m_batt_lang__loader_fn_collect_embed_expr(arena, ec, pkg_name, pkg_dir, idx);
                        }
                    }
                    break;
                }
                case batt_m_batt_lang__ast_AssignTarget_tag_Var: {
                    break;
                }
                case batt_m_batt_lang__ast_AssignTarget_tag_Chain: {
                    const batt_m_batt_lang__ast_Expr *e = _batt_m_2.data.Chain;
                    batt_m_batt_lang__loader_fn_collect_embed_expr(arena, ec, pkg_name, pkg_dir, e);
                    break;
                }
                }
            }
            batt_m_batt_lang__loader_fn_collect_embed_expr(arena, ec, pkg_name, pkg_dir, s.value);
            break;
        }
        case batt_m_batt_lang__ast_Stmt_tag_If: {
            batt_m_batt_lang__ast_IfStmt s = _batt_m_0.data.If;
            batt_m_batt_lang__loader_fn_collect_embed_expr(arena, ec, pkg_name, pkg_dir, s.cond);
            batt_m_batt_lang__loader_fn_collect_embed_block(arena, ec, pkg_name, pkg_dir, s.then_block);
            batt_m_batt_lang__loader_fn_collect_embed_else(arena, ec, pkg_name, pkg_dir, s.else_branch);
            break;
        }
        case batt_m_batt_lang__ast_Stmt_tag_IfLet: {
            batt_m_batt_lang__ast_IfLetStmt s = _batt_m_0.data.IfLet;
            batt_m_batt_lang__loader_fn_collect_embed_expr(arena, ec, pkg_name, pkg_dir, s.value);
            batt_m_batt_lang__loader_fn_collect_embed_block(arena, ec, pkg_name, pkg_dir, s.then_block);
            batt_m_batt_lang__loader_fn_collect_embed_else(arena, ec, pkg_name, pkg_dir, s.else_branch);
            break;
        }
        case batt_m_batt_lang__ast_Stmt_tag_While: {
            batt_m_batt_lang__ast_WhileStmt s = _batt_m_0.data.While;
            batt_m_batt_lang__loader_fn_collect_embed_expr(arena, ec, pkg_name, pkg_dir, s.cond);
            batt_m_batt_lang__loader_fn_collect_embed_block(arena, ec, pkg_name, pkg_dir, s.body);
            break;
        }
        case batt_m_batt_lang__ast_Stmt_tag_For: {
            batt_m_batt_lang__ast_ForStmt s = _batt_m_0.data.For;
            batt_m_batt_lang__loader_fn_collect_embed_expr(arena, ec, pkg_name, pkg_dir, s.iter_expr);
            if (s.is_range) {
                batt_m_batt_lang__loader_fn_collect_embed_expr(arena, ec, pkg_name, pkg_dir, s.end_expr);
            }
            batt_m_batt_lang__loader_fn_collect_embed_block(arena, ec, pkg_name, pkg_dir, s.body);
            break;
        }
        case batt_m_batt_lang__ast_Stmt_tag_Match: {
            batt_m_batt_lang__ast_MatchStmt s = _batt_m_0.data.Match;
            batt_m_batt_lang__loader_fn_collect_embed_expr(arena, ec, pkg_name, pkg_dir, s.target);
            {
                batt_slice_m_batt_lang__ast_MatchArm _batt_it_4 = s.arms;
                for (size_t _batt_i_4 = 0; _batt_i_4 < _batt_it_4->len; _batt_i_4++) {
                    batt_m_batt_lang__ast_MatchArm arm = _batt_it_4->ptr[_batt_i_4];
                    batt_m_batt_lang__loader_fn_collect_embed_block(arena, ec, pkg_name, pkg_dir, arm.body);
                }
            }
            break;
        }
        case batt_m_batt_lang__ast_Stmt_tag_Call: {
            batt_m_batt_lang__ast_CallStmt s = _batt_m_0.data.Call;
            batt_m_batt_lang__loader_fn_collect_embed_expr(arena, ec, pkg_name, pkg_dir, s.expr);
            break;
        }
        case batt_m_batt_lang__ast_Stmt_tag_Return: {
            batt_m_batt_lang__ast_ReturnStmt s = _batt_m_0.data.Return;
            {
                batt_m_batt_lang__ast_OptExpr _batt_m_5 = s.value;
                if (_batt_m_5.tag == batt_m_batt_lang__ast_OptExpr_tag_Some) {
                    const batt_m_batt_lang__ast_Expr *v = _batt_m_5.data.Some;
                    batt_m_batt_lang__loader_fn_collect_embed_expr(arena, ec, pkg_name, pkg_dir, v);
                }
            }
            break;
        }
        case batt_m_batt_lang__ast_Stmt_tag_Assert: {
            batt_m_batt_lang__ast_AssertStmt s = _batt_m_0.data.Assert;
            batt_m_batt_lang__loader_fn_collect_embed_expr(arena, ec, pkg_name, pkg_dir, s.cond);
            if (s.has_msg) {
                batt_m_batt_lang__loader_fn_collect_embed_expr(arena, ec, pkg_name, pkg_dir, s.msg);
            }
            break;
        }
        case batt_m_batt_lang__ast_Stmt_tag_Break:
        case batt_m_batt_lang__ast_Stmt_tag_Continue: {
            break;
        }
        }
    }
}

static void batt_m_batt_lang__loader_fn_collect_embed_contracts(batt_arena *arena, batt_m_batt_lang__loader_EmbedCollector *ec, batt_text pkg_name, batt_text pkg_dir, batt_slice_m_batt_lang__ast_ContractClause cs) {
    {
        batt_slice_m_batt_lang__ast_ContractClause _batt_it_0 = cs;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__ast_ContractClause c = _batt_it_0->ptr[_batt_i_0];
            batt_m_batt_lang__loader_fn_collect_embed_expr(arena, ec, pkg_name, pkg_dir, c.cond);
        }
    }
}

static void batt_m_batt_lang__loader_fn_collect_embed_sf(batt_arena *arena, batt_m_batt_lang__loader_EmbedCollector *ec, batt_text pkg_name, batt_text pkg_dir, batt_m_batt_lang__ast_SourceFile sf) {
    {
        batt_slice_m_batt_lang__ast_RefinedTypeDecl _batt_it_0 = sf.types;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__ast_RefinedTypeDecl t = _batt_it_0->ptr[_batt_i_0];
            batt_m_batt_lang__loader_fn_collect_embed_expr(arena, ec, pkg_name, pkg_dir, t.cond);
        }
    }
    {
        batt_slice_m_batt_lang__ast_FuncDecl _batt_it_1 = sf.funcs;
        for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
            batt_m_batt_lang__ast_FuncDecl f = _batt_it_1->ptr[_batt_i_1];
            batt_m_batt_lang__loader_fn_collect_embed_contracts(arena, ec, pkg_name, pkg_dir, f.contracts);
            batt_m_batt_lang__loader_fn_collect_embed_block(arena, ec, pkg_name, pkg_dir, f.body);
        }
    }
    {
        batt_slice_m_batt_lang__ast_TestDecl _batt_it_2 = sf.tests;
        for (size_t _batt_i_2 = 0; _batt_i_2 < _batt_it_2->len; _batt_i_2++) {
            batt_m_batt_lang__ast_TestDecl td = _batt_it_2->ptr[_batt_i_2];
            batt_m_batt_lang__loader_fn_collect_embed_block(arena, ec, pkg_name, pkg_dir, td.body);
        }
    }
}
