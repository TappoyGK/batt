#pragma once
#include "_batt_plat.h"
#include "mod_util__diag.h"

typedef struct batt_m_batt_lang__manifest_PackageGraph batt_m_batt_lang__manifest_PackageGraph;
extern void batt_keep_scan_ro_batt_m_batt_lang__manifest_PackageGraph(batt_arena *arena, batt_keep_plan *plan, batt_keep_map *map, const batt_m_batt_lang__manifest_PackageGraph *val);
extern void batt_keep_scan_mut_batt_m_batt_lang__manifest_PackageGraph(batt_arena *arena, batt_keep_plan *plan, batt_keep_map *map, batt_m_batt_lang__manifest_PackageGraph *val);
extern const batt_m_batt_lang__manifest_PackageGraph *batt_keep_ro_batt_m_batt_lang__manifest_PackageGraph(const batt_keep_plan *plan, batt_keep_map *map, const batt_m_batt_lang__manifest_PackageGraph *val);
extern batt_m_batt_lang__manifest_PackageGraph *batt_keep_mut_batt_m_batt_lang__manifest_PackageGraph(const batt_keep_plan *plan, batt_keep_map *map, batt_m_batt_lang__manifest_PackageGraph *val);
typedef struct batt_m_batt_lang__manifest_DepEntry batt_m_batt_lang__manifest_DepEntry;
typedef struct batt_m_batt_lang__manifest_BuildConfig batt_m_batt_lang__manifest_BuildConfig;
typedef struct batt_m_batt_lang__manifest_OsBuildEntry batt_m_batt_lang__manifest_OsBuildEntry;
typedef struct batt_m_batt_lang__manifest_Manifest batt_m_batt_lang__manifest_Manifest;
typedef struct batt_m_batt_lang__manifest_ResolvedFlags batt_m_batt_lang__manifest_ResolvedFlags;
typedef struct batt_m_batt_lang__manifest_PackageKind batt_m_batt_lang__manifest_PackageKind;
typedef struct batt_m_batt_lang__manifest_ManifestResult batt_m_batt_lang__manifest_ManifestResult;
typedef struct batt_m_batt_lang__manifest_GraphResult batt_m_batt_lang__manifest_GraphResult;
typedef struct batt_m_batt_lang__manifest_FlagsResult batt_m_batt_lang__manifest_FlagsResult;
BATT_DECLARE_SLICE(m_batt_lang__manifest_DepEntry, batt_m_batt_lang__manifest_DepEntry)
BATT_DECLARE_SLICE(m_batt_lang__manifest_BuildConfig, batt_m_batt_lang__manifest_BuildConfig)
BATT_DECLARE_SLICE(m_batt_lang__manifest_OsBuildEntry, batt_m_batt_lang__manifest_OsBuildEntry)
BATT_DECLARE_SLICE(m_batt_lang__manifest_Manifest, batt_m_batt_lang__manifest_Manifest)
BATT_DECLARE_SLICE(m_batt_lang__manifest_ResolvedFlags, batt_m_batt_lang__manifest_ResolvedFlags)
BATT_DECLARE_SLICE(m_batt_lang__manifest_PackageKind, batt_m_batt_lang__manifest_PackageKind)
BATT_DECLARE_SLICE(m_batt_lang__manifest_ManifestResult, batt_m_batt_lang__manifest_ManifestResult)
BATT_DECLARE_SLICE(m_batt_lang__manifest_GraphResult, batt_m_batt_lang__manifest_GraphResult)
BATT_DECLARE_SLICE(m_batt_lang__manifest_FlagsResult, batt_m_batt_lang__manifest_FlagsResult)
struct batt_m_batt_lang__manifest_DepEntry {
    batt_text name;
    batt_text path;
};
struct batt_m_batt_lang__manifest_BuildConfig {
    batt_slice_text pkg_config;
    batt_slice_text cflags;
    batt_slice_text ldflags;
};
struct batt_m_batt_lang__manifest_OsBuildEntry {
    batt_text os_name;
    batt_m_batt_lang__manifest_BuildConfig config;
};
struct batt_m_batt_lang__manifest_ResolvedFlags {
    batt_slice_text cflags;
    batt_slice_text ldflags;
};
typedef enum batt_m_batt_lang__manifest_PackageKind_tag : int32_t {
    batt_m_batt_lang__manifest_PackageKind_tag_App = 0,
    batt_m_batt_lang__manifest_PackageKind_tag_Lib = 1,
    batt_m_batt_lang__manifest_PackageKind_tag_Platform = 2,
    batt_m_batt_lang__manifest_PackageKind_tag_Effect = 3,
} batt_m_batt_lang__manifest_PackageKind_tag;
struct batt_m_batt_lang__manifest_PackageKind {
    batt_m_batt_lang__manifest_PackageKind_tag tag;
};
typedef enum batt_m_batt_lang__manifest_GraphResult_tag : int32_t {
    batt_m_batt_lang__manifest_GraphResult_tag_Ok = 0,
    batt_m_batt_lang__manifest_GraphResult_tag_Err = 1,
} batt_m_batt_lang__manifest_GraphResult_tag;
struct batt_m_batt_lang__manifest_GraphResult {
    batt_m_batt_lang__manifest_GraphResult_tag tag;
    union {
        const batt_m_batt_lang__manifest_PackageGraph *Ok;
        batt_m_util__diag_Diag Err;
    } data;
};
typedef enum batt_m_batt_lang__manifest_FlagsResult_tag : int32_t {
    batt_m_batt_lang__manifest_FlagsResult_tag_Ok = 0,
    batt_m_batt_lang__manifest_FlagsResult_tag_Err = 1,
} batt_m_batt_lang__manifest_FlagsResult_tag;
struct batt_m_batt_lang__manifest_FlagsResult {
    batt_m_batt_lang__manifest_FlagsResult_tag tag;
    union {
        batt_m_batt_lang__manifest_ResolvedFlags Ok;
        batt_m_util__diag_Diag Err;
    } data;
};
struct batt_m_batt_lang__manifest_Manifest {
    batt_text dir;
    batt_text name;
    batt_text version;
    batt_m_batt_lang__manifest_PackageKind kind;
    batt_text entry_file;
    batt_text platform_name;
    batt_text def_file;
    batt_slice_text impl_files;
    batt_slice_text mock_files;
    batt_slice_m_batt_lang__manifest_DepEntry deps;
    batt_m_batt_lang__manifest_BuildConfig build;
    batt_slice_m_batt_lang__manifest_OsBuildEntry build_os;
};
typedef enum batt_m_batt_lang__manifest_ManifestResult_tag : int32_t {
    batt_m_batt_lang__manifest_ManifestResult_tag_Ok = 0,
    batt_m_batt_lang__manifest_ManifestResult_tag_Err = 1,
} batt_m_batt_lang__manifest_ManifestResult_tag;
struct batt_m_batt_lang__manifest_ManifestResult {
    batt_m_batt_lang__manifest_ManifestResult_tag tag;
    union {
        batt_m_batt_lang__manifest_Manifest Ok;
        batt_m_util__diag_Diag Err;
    } data;
};
BATT_DEFINE_SLICE_OPS(m_batt_lang__manifest_DepEntry, batt_m_batt_lang__manifest_DepEntry)
BATT_DEFINE_SLICE_OPS(m_batt_lang__manifest_BuildConfig, batt_m_batt_lang__manifest_BuildConfig)
BATT_DEFINE_SLICE_OPS(m_batt_lang__manifest_OsBuildEntry, batt_m_batt_lang__manifest_OsBuildEntry)
BATT_DEFINE_SLICE_OPS(m_batt_lang__manifest_Manifest, batt_m_batt_lang__manifest_Manifest)
BATT_DEFINE_SLICE_OPS(m_batt_lang__manifest_ResolvedFlags, batt_m_batt_lang__manifest_ResolvedFlags)
BATT_DEFINE_SLICE_OPS(m_batt_lang__manifest_PackageKind, batt_m_batt_lang__manifest_PackageKind)
BATT_DEFINE_SLICE_OPS(m_batt_lang__manifest_ManifestResult, batt_m_batt_lang__manifest_ManifestResult)
BATT_DEFINE_SLICE_OPS(m_batt_lang__manifest_GraphResult, batt_m_batt_lang__manifest_GraphResult)
BATT_DEFINE_SLICE_OPS(m_batt_lang__manifest_FlagsResult, batt_m_batt_lang__manifest_FlagsResult)

extern batt_m_batt_lang__manifest_Manifest batt_m_batt_lang__manifest_PackageGraph_root(batt_arena *arena, const batt_m_batt_lang__manifest_PackageGraph *self);
extern bool batt_m_batt_lang__manifest_PackageGraph_has_platform(batt_arena *arena, const batt_m_batt_lang__manifest_PackageGraph *self);
extern batt_m_batt_lang__manifest_Manifest batt_m_batt_lang__manifest_PackageGraph_plat(batt_arena *arena, const batt_m_batt_lang__manifest_PackageGraph *self);
extern batt_slice_m_batt_lang__manifest_Manifest batt_m_batt_lang__manifest_PackageGraph_packages(batt_arena *arena, const batt_m_batt_lang__manifest_PackageGraph *self);
extern batt_opt_i64 batt_m_batt_lang__manifest_PackageGraph_find_pkg(batt_arena *arena, const batt_m_batt_lang__manifest_PackageGraph *self, batt_text name);
extern batt_m_batt_lang__manifest_Manifest batt_m_batt_lang__manifest_empty_manifest(batt_arena *arena);
extern batt_m_batt_lang__manifest_Manifest batt_m_batt_lang__manifest_with_dir(batt_arena *arena, batt_m_batt_lang__manifest_Manifest m, batt_text dir);
extern batt_m_batt_lang__manifest_ManifestResult batt_m_batt_lang__manifest_parse_manifest(batt_arena *arena, batt_text filename, batt_text content);
extern batt_m_batt_lang__manifest_GraphResult batt_m_batt_lang__manifest_build_graph(batt_arena *arena, batt_m_batt_lang__manifest_Manifest root, batt_slice_m_batt_lang__manifest_Manifest pkgs);
extern batt_m_batt_lang__manifest_BuildConfig batt_m_batt_lang__manifest_effective_build(batt_arena *arena, batt_m_batt_lang__manifest_Manifest m, batt_text os_name);
extern batt_slice_text batt_m_batt_lang__manifest_split_fields(batt_arena *arena, batt_text s);
extern batt_slice_text batt_m_batt_lang__manifest_concat_text_slices(batt_arena *arena, batt_slice_text a, batt_slice_text b);
extern batt_text batt_m_batt_lang__manifest_entry_path(batt_arena *arena, batt_m_batt_lang__manifest_Manifest m);
extern batt_text batt_m_batt_lang__manifest_def_path(batt_arena *arena, batt_m_batt_lang__manifest_Manifest m);
extern batt_slice_text batt_m_batt_lang__manifest_impl_paths(batt_arena *arena, batt_m_batt_lang__manifest_Manifest m);
extern batt_text batt_m_batt_lang__manifest_modules_dir(batt_arena *arena, batt_m_batt_lang__manifest_Manifest m);

#ifdef BATT_NO_CONTRACTS
static inline batt_m_batt_lang__manifest_Manifest _batt_call_fn_batt_m_batt_lang__manifest_PackageGraph_plat(batt_arena *arena, const batt_m_batt_lang__manifest_PackageGraph *self, const char *, int) {
    return batt_m_batt_lang__manifest_PackageGraph_plat(arena, self);
}
#else
static inline batt_m_batt_lang__manifest_Manifest _batt_call_fn_batt_m_batt_lang__manifest_PackageGraph_plat(batt_arena *arena, const batt_m_batt_lang__manifest_PackageGraph *self, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(batt_m_batt_lang__manifest_PackageGraph_has_platform(arena, self), "requires failed: plat", _batt_file, _batt_line);
    return batt_m_batt_lang__manifest_PackageGraph_plat(arena, self);
}
#endif

