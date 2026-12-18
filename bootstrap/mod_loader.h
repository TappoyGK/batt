#pragma once
#include "_batt_plat.h"
#include "mod_ast.h"
#include "mod_diag.h"
#include "mod_manifest.h"

typedef struct batt_m_loader_TypeParamBind batt_m_loader_TypeParamBind;
typedef struct batt_m_loader_LoadedEffect batt_m_loader_LoadedEffect;
typedef struct batt_m_loader_Module batt_m_loader_Module;
typedef struct batt_m_loader_EmbedAsset batt_m_loader_EmbedAsset;
typedef struct batt_m_loader_SourceEntry batt_m_loader_SourceEntry;
typedef struct batt_m_loader_ModuleSource batt_m_loader_ModuleSource;
typedef struct batt_m_loader_EmbedSpec batt_m_loader_EmbedSpec;
typedef struct batt_m_loader_EmbedSpecResult batt_m_loader_EmbedSpecResult;
typedef struct batt_m_loader_EmbedAssetResult batt_m_loader_EmbedAssetResult;
typedef struct batt_m_loader_LoadResult batt_m_loader_LoadResult;
BATT_DECLARE_SLICE(m_loader_TypeParamBind, batt_m_loader_TypeParamBind)
BATT_DECLARE_SLICE(m_loader_LoadedEffect, batt_m_loader_LoadedEffect)
BATT_DECLARE_SLICE(m_loader_Module, batt_m_loader_Module)
BATT_DECLARE_SLICE(m_loader_EmbedAsset, batt_m_loader_EmbedAsset)
BATT_DECLARE_SLICE(m_loader_SourceEntry, batt_m_loader_SourceEntry)
BATT_DECLARE_SLICE(m_loader_ModuleSource, batt_m_loader_ModuleSource)
BATT_DECLARE_SLICE(m_loader_EmbedSpec, batt_m_loader_EmbedSpec)
BATT_DECLARE_SLICE(m_loader_EmbedSpecResult, batt_m_loader_EmbedSpecResult)
BATT_DECLARE_SLICE(m_loader_EmbedAssetResult, batt_m_loader_EmbedAssetResult)
BATT_DECLARE_SLICE(m_loader_LoadResult, batt_m_loader_LoadResult)
struct batt_m_loader_TypeParamBind {
    batt_text param_name;
    batt_text target_mod;
    batt_m_ast_TypeExpr target_type;
};
struct batt_m_loader_LoadedEffect {
    batt_text pkg_name;
    batt_text alias;
    batt_m_ast_EffectFile file;
};
struct batt_m_loader_Module {
    batt_text name;
    batt_text pkg_name;
    batt_text mod_name;
    batt_text pkg_dir;
    batt_slice_m_loader_TypeParamBind type_binds;
    batt_m_ast_HeaderFile header;
    batt_slice_m_ast_SourceFile files;
};
struct batt_m_loader_EmbedAsset {
    batt_text pkg_name;
    batt_text rel_path;
    batt_text bundle_name;
    bool is_empty;
    bool is_valid_utf8;
    batt_text content;
};
struct batt_m_loader_SourceEntry {
    batt_text path;
    batt_text content;
};
struct batt_m_loader_ModuleSource {
    batt_text pkg_dir;
    batt_text mod_name;
    batt_text bh_path;
    batt_text bh_src;
    bool has_impl;
    bool impl_is_dir;
    batt_text impl_path;
    batt_slice_m_loader_SourceEntry impl_files;
};
struct batt_m_loader_EmbedSpec {
    batt_m_diag_Pos pos;
    batt_text pkg_name;
    batt_text pkg_dir;
    batt_text rel_path;
    bool need_utf8;
};
typedef enum batt_m_loader_EmbedSpecResult_tag : int32_t {
    batt_m_loader_EmbedSpecResult_tag_Ok = 0,
    batt_m_loader_EmbedSpecResult_tag_Err = 1,
} batt_m_loader_EmbedSpecResult_tag;
struct batt_m_loader_EmbedSpecResult {
    batt_m_loader_EmbedSpecResult_tag tag;
    union {
        batt_slice_m_loader_EmbedSpec Ok;
        batt_m_diag_Diag Err;
    } data;
};
typedef enum batt_m_loader_EmbedAssetResult_tag : int32_t {
    batt_m_loader_EmbedAssetResult_tag_Ok = 0,
    batt_m_loader_EmbedAssetResult_tag_Err = 1,
} batt_m_loader_EmbedAssetResult_tag;
struct batt_m_loader_EmbedAssetResult {
    batt_m_loader_EmbedAssetResult_tag tag;
    union {
        batt_m_loader_EmbedAsset Ok;
        batt_m_diag_Diag Err;
    } data;
};
typedef enum batt_m_loader_LoadResult_tag : int32_t {
    batt_m_loader_LoadResult_tag_Ok = 0,
    batt_m_loader_LoadResult_tag_Err = 1,
} batt_m_loader_LoadResult_tag;
struct batt_m_loader_LoadResult {
    batt_m_loader_LoadResult_tag tag;
    union {
        batt_slice_m_loader_Module Ok;
        batt_m_diag_Diag Err;
    } data;
};

extern batt_m_loader_LoadResult batt_m_loader_load(batt_arena *arena, batt_m_ast_SourceFile main_sf, batt_m_manifest_PackageGraph graph, batt_slice_m_loader_ModuleSource sources);
extern batt_m_loader_EmbedSpecResult batt_m_loader_collect_embed_specs(batt_arena *arena, batt_m_ast_SourceFile main_sf, batt_slice_m_loader_Module mods, batt_text root_dir);
extern batt_m_loader_EmbedAssetResult batt_m_loader_build_embed_asset(batt_arena *arena, int64_t idx, batt_m_loader_EmbedSpec spec, batt_text content);
extern batt_text batt_m_loader_resolve_use_canon(batt_arena *arena, batt_slice_m_loader_Module mods, batt_text owner_pkg, batt_slice_m_ast_UseDecl owner_uses, batt_slice_m_loader_TypeParamBind owner_binds, batt_m_ast_UseDecl u);

