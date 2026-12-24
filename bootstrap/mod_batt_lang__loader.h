#pragma once
#include "_batt_plat.h"
#include "mod_batt_lang__ast.h"
#include "mod_util__diag.h"
#include "mod_batt_lang__manifest.h"

typedef struct batt_m_batt_lang__loader_TypeParamBind batt_m_batt_lang__loader_TypeParamBind;
typedef struct batt_m_batt_lang__loader_UseSite batt_m_batt_lang__loader_UseSite;
typedef struct batt_m_batt_lang__loader_LoadedEffect batt_m_batt_lang__loader_LoadedEffect;
typedef struct batt_m_batt_lang__loader_Module batt_m_batt_lang__loader_Module;
typedef struct batt_m_batt_lang__loader_EmbedAsset batt_m_batt_lang__loader_EmbedAsset;
typedef struct batt_m_batt_lang__loader_SourceEntry batt_m_batt_lang__loader_SourceEntry;
typedef struct batt_m_batt_lang__loader_ModuleSource batt_m_batt_lang__loader_ModuleSource;
typedef struct batt_m_batt_lang__loader_EmbedSpec batt_m_batt_lang__loader_EmbedSpec;
typedef enum batt_m_batt_lang__loader_Assume : int32_t {
    batt_m_batt_lang__loader_Assume_None = 0,
    batt_m_batt_lang__loader_Assume_Unmut = 1,
    batt_m_batt_lang__loader_Assume_Mut = 2,
} batt_m_batt_lang__loader_Assume;
typedef struct batt_m_batt_lang__loader_Home batt_m_batt_lang__loader_Home;
typedef struct batt_m_batt_lang__loader_EmbedSpecResult batt_m_batt_lang__loader_EmbedSpecResult;
typedef struct batt_m_batt_lang__loader_EmbedAssetResult batt_m_batt_lang__loader_EmbedAssetResult;
typedef struct batt_m_batt_lang__loader_LoadResult batt_m_batt_lang__loader_LoadResult;
BATT_DECLARE_SLICE(m_batt_lang__loader_TypeParamBind, batt_m_batt_lang__loader_TypeParamBind)
BATT_DECLARE_SLICE(m_batt_lang__loader_UseSite, batt_m_batt_lang__loader_UseSite)
BATT_DECLARE_SLICE(m_batt_lang__loader_LoadedEffect, batt_m_batt_lang__loader_LoadedEffect)
BATT_DECLARE_SLICE(m_batt_lang__loader_Module, batt_m_batt_lang__loader_Module)
BATT_DECLARE_SLICE(m_batt_lang__loader_EmbedAsset, batt_m_batt_lang__loader_EmbedAsset)
BATT_DECLARE_SLICE(m_batt_lang__loader_SourceEntry, batt_m_batt_lang__loader_SourceEntry)
BATT_DECLARE_SLICE(m_batt_lang__loader_ModuleSource, batt_m_batt_lang__loader_ModuleSource)
BATT_DECLARE_SLICE(m_batt_lang__loader_EmbedSpec, batt_m_batt_lang__loader_EmbedSpec)
BATT_DECLARE_SLICE(m_batt_lang__loader_Assume, batt_m_batt_lang__loader_Assume)
BATT_DECLARE_SLICE(m_batt_lang__loader_Home, batt_m_batt_lang__loader_Home)
BATT_DECLARE_SLICE(m_batt_lang__loader_EmbedSpecResult, batt_m_batt_lang__loader_EmbedSpecResult)
BATT_DECLARE_SLICE(m_batt_lang__loader_EmbedAssetResult, batt_m_batt_lang__loader_EmbedAssetResult)
BATT_DECLARE_SLICE(m_batt_lang__loader_LoadResult, batt_m_batt_lang__loader_LoadResult)
struct batt_m_batt_lang__loader_TypeParamBind {
    batt_m_util__diag_Pos pos;
    batt_text param_name;
    batt_text target_mod;
    bool is_own;
    batt_m_batt_lang__ast_TypeExpr target_type;
    batt_m_batt_lang__loader_Assume assume;
    batt_text assume_param;
    bool assume_ref;
};
struct batt_m_batt_lang__loader_UseSite {
    batt_text pkg_name;
    batt_text canon;
    batt_slice_m_batt_lang__loader_TypeParamBind binds;
    batt_slice_text own_types;
    batt_slice_text hidden_types;
};
struct batt_m_batt_lang__loader_LoadedEffect {
    batt_text pkg_name;
    batt_text alias;
    batt_m_batt_lang__ast_EffectFile file;
};
struct batt_m_batt_lang__loader_EmbedAsset {
    batt_text pkg_name;
    batt_text rel_path;
    batt_text bundle_name;
    bool is_empty;
    bool is_valid_utf8;
    batt_text content;
};
struct batt_m_batt_lang__loader_SourceEntry {
    batt_text path;
    batt_text content;
};
struct batt_m_batt_lang__loader_ModuleSource {
    batt_text pkg_dir;
    batt_text mod_name;
    batt_text bh_path;
    batt_text bh_src;
    bool has_impl;
    bool impl_is_dir;
    batt_text impl_path;
    batt_slice_m_batt_lang__loader_SourceEntry impl_files;
};
struct batt_m_batt_lang__loader_EmbedSpec {
    batt_m_util__diag_Pos pos;
    batt_text pkg_name;
    batt_text pkg_dir;
    batt_text rel_path;
    bool need_utf8;
};
typedef enum batt_m_batt_lang__loader_Home_tag : int32_t {
    batt_m_batt_lang__loader_Home_tag_Own = 0,
    batt_m_batt_lang__loader_Home_tag_Module = 1,
    batt_m_batt_lang__loader_Home_tag_Main = 2,
} batt_m_batt_lang__loader_Home_tag;
struct batt_m_batt_lang__loader_Home {
    batt_m_batt_lang__loader_Home_tag tag;
    union {
        batt_text Module;
    } data;
};
typedef enum batt_m_batt_lang__loader_EmbedSpecResult_tag : int32_t {
    batt_m_batt_lang__loader_EmbedSpecResult_tag_Ok = 0,
    batt_m_batt_lang__loader_EmbedSpecResult_tag_Err = 1,
} batt_m_batt_lang__loader_EmbedSpecResult_tag;
struct batt_m_batt_lang__loader_EmbedSpecResult {
    batt_m_batt_lang__loader_EmbedSpecResult_tag tag;
    union {
        batt_slice_m_batt_lang__loader_EmbedSpec Ok;
        batt_m_util__diag_Diag Err;
    } data;
};
typedef enum batt_m_batt_lang__loader_EmbedAssetResult_tag : int32_t {
    batt_m_batt_lang__loader_EmbedAssetResult_tag_Ok = 0,
    batt_m_batt_lang__loader_EmbedAssetResult_tag_Err = 1,
} batt_m_batt_lang__loader_EmbedAssetResult_tag;
struct batt_m_batt_lang__loader_EmbedAssetResult {
    batt_m_batt_lang__loader_EmbedAssetResult_tag tag;
    union {
        batt_m_batt_lang__loader_EmbedAsset Ok;
        batt_m_util__diag_Diag Err;
    } data;
};
typedef enum batt_m_batt_lang__loader_LoadResult_tag : int32_t {
    batt_m_batt_lang__loader_LoadResult_tag_Ok = 0,
    batt_m_batt_lang__loader_LoadResult_tag_Err = 1,
} batt_m_batt_lang__loader_LoadResult_tag;
struct batt_m_batt_lang__loader_LoadResult {
    batt_m_batt_lang__loader_LoadResult_tag tag;
    union {
        batt_slice_m_batt_lang__loader_Module Ok;
        batt_m_util__diag_Diag Err;
    } data;
};
struct batt_m_batt_lang__loader_Module {
    batt_text name;
    batt_text pkg_name;
    batt_text mod_name;
    batt_text pkg_dir;
    batt_slice_m_batt_lang__loader_TypeParamBind type_binds;
    batt_m_batt_lang__ast_HeaderFile header;
    batt_slice_m_batt_lang__ast_SourceFile files;
    bool check_only;
    batt_m_batt_lang__loader_Home home;
};
BATT_DEFINE_SLICE_OPS(m_batt_lang__loader_TypeParamBind, batt_m_batt_lang__loader_TypeParamBind)
BATT_DEFINE_SLICE_OPS(m_batt_lang__loader_UseSite, batt_m_batt_lang__loader_UseSite)
BATT_DEFINE_SLICE_OPS(m_batt_lang__loader_LoadedEffect, batt_m_batt_lang__loader_LoadedEffect)
BATT_DEFINE_SLICE_OPS(m_batt_lang__loader_Module, batt_m_batt_lang__loader_Module)
BATT_DEFINE_SLICE_OPS(m_batt_lang__loader_EmbedAsset, batt_m_batt_lang__loader_EmbedAsset)
BATT_DEFINE_SLICE_OPS(m_batt_lang__loader_SourceEntry, batt_m_batt_lang__loader_SourceEntry)
BATT_DEFINE_SLICE_OPS(m_batt_lang__loader_ModuleSource, batt_m_batt_lang__loader_ModuleSource)
BATT_DEFINE_SLICE_OPS(m_batt_lang__loader_EmbedSpec, batt_m_batt_lang__loader_EmbedSpec)
BATT_DEFINE_SLICE_OPS(m_batt_lang__loader_Assume, batt_m_batt_lang__loader_Assume)
BATT_DEFINE_SLICE_OPS(m_batt_lang__loader_Home, batt_m_batt_lang__loader_Home)
BATT_DEFINE_SLICE_OPS(m_batt_lang__loader_EmbedSpecResult, batt_m_batt_lang__loader_EmbedSpecResult)
BATT_DEFINE_SLICE_OPS(m_batt_lang__loader_EmbedAssetResult, batt_m_batt_lang__loader_EmbedAssetResult)
BATT_DEFINE_SLICE_OPS(m_batt_lang__loader_LoadResult, batt_m_batt_lang__loader_LoadResult)

extern batt_m_batt_lang__loader_LoadResult batt_m_batt_lang__loader_load(batt_arena *arena, batt_m_batt_lang__ast_SourceFile main_sf, const batt_m_batt_lang__manifest_PackageGraph *graph, batt_slice_m_batt_lang__loader_ModuleSource sources);
extern batt_m_batt_lang__loader_EmbedSpecResult batt_m_batt_lang__loader_collect_embed_specs(batt_arena *arena, batt_m_batt_lang__ast_SourceFile main_sf, batt_slice_m_batt_lang__loader_Module mods, batt_text root_dir);
extern batt_m_batt_lang__loader_EmbedAssetResult batt_m_batt_lang__loader_build_embed_asset(batt_arena *arena, int64_t idx, batt_m_batt_lang__loader_EmbedSpec spec, batt_text content);
extern batt_m_batt_lang__loader_UseSite batt_m_batt_lang__loader_main_site(batt_arena *arena, batt_m_batt_lang__ast_SourceFile sf);
extern batt_m_batt_lang__loader_UseSite batt_m_batt_lang__loader_module_site(batt_arena *arena, batt_m_batt_lang__loader_Module m);
extern batt_opt_text batt_m_batt_lang__loader_resolve_use_canon(batt_arena *arena, batt_slice_m_batt_lang__loader_Module mods, batt_m_batt_lang__loader_UseSite site, batt_slice_m_batt_lang__ast_UseDecl uses, batt_m_batt_lang__ast_UseDecl u);
extern batt_text batt_m_batt_lang__loader_mangle_type_name(batt_arena *arena, batt_m_batt_lang__loader_TypeParamBind b);

#ifdef BATT_NO_CONTRACTS
static inline batt_m_batt_lang__loader_EmbedAssetResult _batt_call_fn_batt_m_batt_lang__loader_build_embed_asset(batt_arena *arena, int64_t idx, batt_m_batt_lang__loader_EmbedSpec spec, batt_text content, const char *, int) {
    return batt_m_batt_lang__loader_build_embed_asset(arena, idx, spec, content);
}
#else
static inline batt_m_batt_lang__loader_EmbedAssetResult _batt_call_fn_batt_m_batt_lang__loader_build_embed_asset(batt_arena *arena, int64_t idx, batt_m_batt_lang__loader_EmbedSpec spec, batt_text content, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT((idx >= INT64_C(0)), "requires failed: build_embed_asset", _batt_file, _batt_line);
    return batt_m_batt_lang__loader_build_embed_asset(arena, idx, spec, content);
}
#endif

