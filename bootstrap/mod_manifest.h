#pragma once
#include "_batt_plat.h"
#include "mod_diag.h"

typedef struct batt_m_manifest_BuildConfig batt_m_manifest_BuildConfig;
typedef struct batt_m_manifest_OsBuildEntry batt_m_manifest_OsBuildEntry;
typedef struct batt_m_manifest_Manifest batt_m_manifest_Manifest;
typedef struct batt_m_manifest_ResolvedFlags batt_m_manifest_ResolvedFlags;
typedef struct batt_m_manifest_ResolveResult batt_m_manifest_ResolveResult;
typedef struct batt_m_manifest_FlagsResult batt_m_manifest_FlagsResult;
BATT_DECLARE_SLICE(m_manifest_BuildConfig, batt_m_manifest_BuildConfig)
BATT_DECLARE_SLICE(m_manifest_OsBuildEntry, batt_m_manifest_OsBuildEntry)
BATT_DECLARE_SLICE(m_manifest_Manifest, batt_m_manifest_Manifest)
BATT_DECLARE_SLICE(m_manifest_ResolvedFlags, batt_m_manifest_ResolvedFlags)
BATT_DECLARE_SLICE(m_manifest_ResolveResult, batt_m_manifest_ResolveResult)
BATT_DECLARE_SLICE(m_manifest_FlagsResult, batt_m_manifest_FlagsResult)
struct batt_m_manifest_BuildConfig {
    batt_slice_text pkg_config;
    batt_slice_text cflags;
    batt_slice_text ldflags;
};
struct batt_m_manifest_OsBuildEntry {
    batt_text os_name;
    batt_m_manifest_BuildConfig config;
};
struct batt_m_manifest_Manifest {
    batt_text dir;
    batt_text name;
    batt_text version;
    batt_text bp;
    batt_slice_text impl_files;
    batt_slice_text mock_files;
    batt_m_manifest_BuildConfig build;
    batt_slice_m_manifest_OsBuildEntry build_os;
};
struct batt_m_manifest_ResolvedFlags {
    batt_slice_text cflags;
    batt_slice_text ldflags;
};
typedef enum batt_m_manifest_ResolveResult_tag : int32_t {
    batt_m_manifest_ResolveResult_tag_Ok = 0,
    batt_m_manifest_ResolveResult_tag_Err = 1,
} batt_m_manifest_ResolveResult_tag;
struct batt_m_manifest_ResolveResult {
    batt_m_manifest_ResolveResult_tag tag;
    union {
        batt_m_manifest_Manifest Ok;
        batt_m_diag_Diag Err;
    } data;
};
typedef enum batt_m_manifest_FlagsResult_tag : int32_t {
    batt_m_manifest_FlagsResult_tag_Ok = 0,
    batt_m_manifest_FlagsResult_tag_Err = 1,
} batt_m_manifest_FlagsResult_tag;
struct batt_m_manifest_FlagsResult {
    batt_m_manifest_FlagsResult_tag tag;
    union {
        batt_m_manifest_ResolvedFlags Ok;
        batt_m_diag_Diag Err;
    } data;
};
BATT_DEFINE_SLICE_OPS(m_manifest_BuildConfig, batt_m_manifest_BuildConfig)
BATT_DEFINE_SLICE_OPS(m_manifest_OsBuildEntry, batt_m_manifest_OsBuildEntry)
BATT_DEFINE_SLICE_OPS(m_manifest_Manifest, batt_m_manifest_Manifest)
BATT_DEFINE_SLICE_OPS(m_manifest_ResolvedFlags, batt_m_manifest_ResolvedFlags)
BATT_DEFINE_SLICE_OPS(m_manifest_ResolveResult, batt_m_manifest_ResolveResult)
BATT_DEFINE_SLICE_OPS(m_manifest_FlagsResult, batt_m_manifest_FlagsResult)

extern batt_m_manifest_ResolveResult batt_m_manifest_parse_manifest(batt_arena *arena, batt_text filename, batt_text content);
extern batt_m_manifest_ResolveResult batt_m_manifest_resolve(batt_arena *arena, batt_Fs *fs, batt_Env *env, batt_text platform_name, batt_slice_text cli_paths);
extern batt_m_manifest_BuildConfig batt_m_manifest_effective_build(batt_arena *arena, batt_m_manifest_Manifest m, batt_text os_name);
extern batt_m_manifest_FlagsResult batt_m_manifest_resolve_build_flags(batt_arena *arena, batt_Proc *proc, batt_m_manifest_Manifest m, batt_text os_name);
extern batt_text batt_m_manifest_bp_path(batt_arena *arena, batt_m_manifest_Manifest m);
extern batt_slice_text batt_m_manifest_impl_paths(batt_arena *arena, batt_m_manifest_Manifest m);
extern batt_text batt_m_manifest_modules_dir(batt_arena *arena, batt_m_manifest_Manifest m);

