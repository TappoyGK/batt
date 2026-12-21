#pragma once
#include "_batt_plat.h"
#include "mod_batt_lang__ast.h"
#include "mod_batt_lang__manifest.h"
#include "mod_batt_lang__loader.h"

typedef struct batt_m_project_LoadedApp batt_m_project_LoadedApp;
typedef struct batt_m_project_LoadEffectsResult batt_m_project_LoadEffectsResult;
typedef struct batt_m_project_LoadAppResult batt_m_project_LoadAppResult;
typedef struct batt_m_project_LoadTestAppResult batt_m_project_LoadTestAppResult;
BATT_DECLARE_SLICE(m_project_LoadedApp, batt_m_project_LoadedApp)
BATT_DECLARE_SLICE(m_project_LoadEffectsResult, batt_m_project_LoadEffectsResult)
BATT_DECLARE_SLICE(m_project_LoadAppResult, batt_m_project_LoadAppResult)
BATT_DECLARE_SLICE(m_project_LoadTestAppResult, batt_m_project_LoadTestAppResult)
struct batt_m_project_LoadedApp {
    const batt_m_batt_lang__manifest_PackageGraph *graph;
    batt_m_batt_lang__ast_SourceFile sf;
    batt_m_batt_lang__ast_PlatformFile pf;
    batt_slice_m_batt_lang__loader_LoadedEffect effects;
    batt_slice_m_batt_lang__loader_Module mods;
    batt_slice_m_batt_lang__loader_EmbedAsset embeds;
};
typedef enum batt_m_project_LoadEffectsResult_tag : int32_t {
    batt_m_project_LoadEffectsResult_tag_Ok = 0,
    batt_m_project_LoadEffectsResult_tag_Err = 1,
} batt_m_project_LoadEffectsResult_tag;
struct batt_m_project_LoadEffectsResult {
    batt_m_project_LoadEffectsResult_tag tag;
    union {
        batt_slice_m_batt_lang__loader_LoadedEffect Ok;
    } data;
};
typedef enum batt_m_project_LoadAppResult_tag : int32_t {
    batt_m_project_LoadAppResult_tag_Ok = 0,
    batt_m_project_LoadAppResult_tag_Err = 1,
} batt_m_project_LoadAppResult_tag;
struct batt_m_project_LoadAppResult {
    batt_m_project_LoadAppResult_tag tag;
    union {
        batt_m_project_LoadedApp Ok;
    } data;
};
typedef enum batt_m_project_LoadTestAppResult_tag : int32_t {
    batt_m_project_LoadTestAppResult_tag_Ok = 0,
    batt_m_project_LoadTestAppResult_tag_Empty = 1,
    batt_m_project_LoadTestAppResult_tag_Err = 2,
} batt_m_project_LoadTestAppResult_tag;
struct batt_m_project_LoadTestAppResult {
    batt_m_project_LoadTestAppResult_tag tag;
    union {
        batt_m_project_LoadedApp Ok;
    } data;
};
BATT_DEFINE_SLICE_OPS(m_project_LoadedApp, batt_m_project_LoadedApp)
BATT_DEFINE_SLICE_OPS(m_project_LoadEffectsResult, batt_m_project_LoadEffectsResult)
BATT_DEFINE_SLICE_OPS(m_project_LoadAppResult, batt_m_project_LoadAppResult)
BATT_DEFINE_SLICE_OPS(m_project_LoadTestAppResult, batt_m_project_LoadTestAppResult)

extern batt_m_batt_lang__manifest_GraphResult batt_m_project_load_graph_io(batt_arena *arena, batt_fs_Fs *fs, batt_text target);
extern batt_m_batt_lang__manifest_FlagsResult batt_m_project_resolve_graph_build_flags_io(batt_arena *arena, batt_proc_Proc *proc, const batt_m_batt_lang__manifest_PackageGraph *g, batt_text os_name);
extern batt_m_project_LoadEffectsResult batt_m_project_load_platform_effects(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, const batt_m_batt_lang__manifest_PackageGraph *graph, batt_m_batt_lang__ast_PlatformFile pf);
extern batt_m_project_LoadAppResult batt_m_project_load_app_from_graph(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, const batt_m_batt_lang__manifest_PackageGraph *graph);
extern batt_m_project_LoadTestAppResult batt_m_project_load_tests_from_graph(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, const batt_m_batt_lang__manifest_PackageGraph *graph);
extern int64_t batt_m_project_write_embed_assets(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, batt_text out_dir, batt_slice_m_batt_lang__loader_EmbedAsset embeds);

