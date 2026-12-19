#include "_batt_plat.h"
#include "mod_project.h"
#include "mod_batt_lang__ast.h"
#include "mod_batt_lang__manifest.h"
#include "mod_batt_lang__loader.h"
#include "mod_util__strbuf.h"
#include "mod_util__diag.h"
#include "mod_batt_lang__parser.h"
#include "mod_util__list__T_text.h"
#include "mod_util__list__T_batt_lang__manifest_Manifest.h"
#include "mod_util__list__T_batt_lang__loader_SourceEntry.h"
#include "mod_util__list__T_batt_lang__loader_ModuleSource.h"
#include "mod_util__list__T_batt_lang__loader_EmbedAsset.h"
#include "mod_util__list__T_batt_lang__loader_LoadedEffect.h"
#include "mod_util__list__T_batt_lang__ast_UseDecl.h"

typedef struct batt_m_project_GraphBuilder batt_m_project_GraphBuilder;
typedef struct batt_m_project_DiscoveredTest batt_m_project_DiscoveredTest;
BATT_DECLARE_SLICE(m_project_GraphBuilder, batt_m_project_GraphBuilder)
BATT_DECLARE_SLICE(m_project_DiscoveredTest, batt_m_project_DiscoveredTest)
struct batt_m_project_GraphBuilder {
    batt_m_util__list__T_text_List visiting;
    batt_m_util__list__T_batt_lang__manifest_Manifest_List pkgs;
    bool has_err;
    batt_m_util__diag_Diag err;
};
struct batt_m_project_DiscoveredTest {
    batt_text path;
    batt_text name;
    bool in_root;
};

static bool batt_m_project_fn_contains_str(batt_arena *arena, batt_slice_text arr, batt_text s);
static int64_t batt_m_project_fn_find_manifest_idx(batt_arena *arena, batt_slice_m_batt_lang__manifest_Manifest pkgs, batt_text name);
static batt_m_batt_lang__manifest_ManifestResult batt_m_project_fn_load_manifest_io(batt_arena *arena, batt_fs_Fs *fs, batt_text target);
static void batt_m_project_fn_load_dep_rec(batt_arena *arena, batt_fs_Fs *fs, batt_m_project_GraphBuilder *gb, batt_text dep_name, batt_text dep_dir);
static batt_m_batt_lang__manifest_FlagsResult batt_m_project_fn_resolve_build_flags_io(batt_arena *arena, batt_proc_Proc *proc, batt_m_batt_lang__manifest_Manifest m, batt_text os_name);
static bool batt_m_project_fn_is_pure_source_name(batt_arena *arena, batt_text name);
static void batt_m_project_fn_scan_dir_modules(batt_arena *arena, batt_fs_Fs *fs, batt_text dir, batt_m_util__list__T_batt_lang__loader_ModuleSource_List *out);
static batt_slice_m_batt_lang__loader_ModuleSource batt_m_project_fn_collect_graph_module_sources(batt_arena *arena, batt_fs_Fs *fs, const batt_m_batt_lang__manifest_PackageGraph *graph);
static void batt_m_project_fn_collect_test_files_in_dir(batt_arena *arena, batt_fs_Fs *fs, batt_text dir, bool in_root, batt_m_util__list__T_text_List *out_paths, batt_m_util__list__T_text_List *out_names, batt_m_util__list__T_text_List *out_in_root);
static batt_slice_m_batt_lang__loader_SourceEntry batt_m_project_fn_append_source_entry(batt_arena *arena, batt_slice_m_batt_lang__loader_SourceEntry entries, batt_m_batt_lang__loader_SourceEntry extra);

#ifndef _BATT_OP_get_m_batt_lang__manifest_Manifest
#define _BATT_OP_get_m_batt_lang__manifest_Manifest
BATT_DEFINE_SLICE_GET(m_batt_lang__manifest_Manifest, batt_m_batt_lang__manifest_Manifest)
#endif
#ifndef _BATT_OP_new_fill_m_batt_lang__loader_ModuleSource
#define _BATT_OP_new_fill_m_batt_lang__loader_ModuleSource
BATT_DEFINE_NEW_SLICE_FILL(m_batt_lang__loader_ModuleSource, batt_m_batt_lang__loader_ModuleSource)
#endif
#ifndef _BATT_OP_mut_set_m_batt_lang__loader_ModuleSource
#define _BATT_OP_mut_set_m_batt_lang__loader_ModuleSource
BATT_DEFINE_MUT_SLICE_SET(m_batt_lang__loader_ModuleSource, batt_m_batt_lang__loader_ModuleSource)
#endif
#ifndef _BATT_OP_mut_get_m_batt_lang__loader_ModuleSource
#define _BATT_OP_mut_get_m_batt_lang__loader_ModuleSource
BATT_DEFINE_MUT_SLICE_GET(m_batt_lang__loader_ModuleSource, batt_m_batt_lang__loader_ModuleSource)
#endif
#ifndef _BATT_OP_new_copy_m_batt_lang__loader_SourceEntry
#define _BATT_OP_new_copy_m_batt_lang__loader_SourceEntry
BATT_DEFINE_NEW_SLICE_COPY(m_batt_lang__loader_SourceEntry, batt_m_batt_lang__loader_SourceEntry)
#endif
#ifndef _BATT_OP_as_ro_m_batt_lang__loader_SourceEntry
#define _BATT_OP_as_ro_m_batt_lang__loader_SourceEntry
BATT_DEFINE_SLICE_AS_RO(m_batt_lang__loader_SourceEntry, batt_m_batt_lang__loader_SourceEntry)
#endif
#ifndef _BATT_OP_mut_sub_m_batt_lang__loader_ModuleSource
#define _BATT_OP_mut_sub_m_batt_lang__loader_ModuleSource
BATT_DEFINE_MUT_SLICE_SUB(m_batt_lang__loader_ModuleSource, batt_m_batt_lang__loader_ModuleSource)
#endif
#ifndef _BATT_OP_as_ro_m_batt_lang__loader_ModuleSource
#define _BATT_OP_as_ro_m_batt_lang__loader_ModuleSource
BATT_DEFINE_SLICE_AS_RO(m_batt_lang__loader_ModuleSource, batt_m_batt_lang__loader_ModuleSource)
#endif
#ifndef _BATT_OP_new_fill_m_batt_lang__loader_SourceEntry
#define _BATT_OP_new_fill_m_batt_lang__loader_SourceEntry
BATT_DEFINE_NEW_SLICE_FILL(m_batt_lang__loader_SourceEntry, batt_m_batt_lang__loader_SourceEntry)
#endif
#ifndef _BATT_OP_mut_set_m_batt_lang__loader_SourceEntry
#define _BATT_OP_mut_set_m_batt_lang__loader_SourceEntry
BATT_DEFINE_MUT_SLICE_SET(m_batt_lang__loader_SourceEntry, batt_m_batt_lang__loader_SourceEntry)
#endif

static inline batt_m_project_GraphBuilder *_batt_new_m_project_GraphBuilder(batt_arena *arena, batt_m_project_GraphBuilder val) {
    batt_m_project_GraphBuilder *p = BATT_ARENA_NEW(arena, batt_m_project_GraphBuilder);
    *p = val;
    return p;
}

static inline batt_m_util__list__T_text_List *_batt_new_m_util__list__T_text_List(batt_arena *arena, batt_m_util__list__T_text_List val) {
    batt_m_util__list__T_text_List *p = BATT_ARENA_NEW(arena, batt_m_util__list__T_text_List);
    *p = val;
    return p;
}

static inline batt_m_util__list__T_batt_lang__loader_ModuleSource_List *_batt_new_m_util__list__T_batt_lang__loader_ModuleSource_List(batt_arena *arena, batt_m_util__list__T_batt_lang__loader_ModuleSource_List val) {
    batt_m_util__list__T_batt_lang__loader_ModuleSource_List *p = BATT_ARENA_NEW(arena, batt_m_util__list__T_batt_lang__loader_ModuleSource_List);
    *p = val;
    return p;
}

batt_m_batt_lang__manifest_GraphResult batt_m_project_load_graph_io(batt_arena *arena, batt_fs_Fs *fs, batt_text target) {
    batt_m_batt_lang__manifest_ManifestResult _batt_m_0 = batt_m_project_fn_load_manifest_io(arena, fs, target);
    if (_batt_m_0.tag != batt_m_batt_lang__manifest_ManifestResult_tag_Ok) {
        return (batt_m_batt_lang__manifest_GraphResult){ .tag = batt_m_batt_lang__manifest_GraphResult_tag_Err, .data = { .Err = _batt_m_0.data.Err } };
    }
    batt_m_batt_lang__manifest_Manifest root = _batt_m_0.data.Ok;
    batt_m_project_GraphBuilder *gb = _batt_new_m_project_GraphBuilder(arena, (batt_m_project_GraphBuilder){ .visiting = _batt_call_fn_batt_m_util__list__T_text_make(arena, INT64_C(16), BATT_TEXT(""), __FILE__, __LINE__), .pkgs = _batt_call_fn_batt_m_util__list__T_batt_lang__manifest_Manifest_make(arena, INT64_C(16), batt_m_batt_lang__manifest_empty_manifest(arena), __FILE__, __LINE__), .has_err = false, .err = batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, BATT_TEXT(""), INT64_C(0), INT64_C(0), __FILE__, __LINE__), BATT_TEXT("")) });
    batt_m_util__list__T_text_List_push(arena, &gb->visiting, root.name);
    {
        batt_slice_m_batt_lang__manifest_DepEntry _batt_it_1 = root.deps;
        for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1.len; _batt_i_1++) {
            batt_m_batt_lang__manifest_DepEntry d = _batt_it_1.ptr[_batt_i_1];
            batt_m_project_fn_load_dep_rec(arena, fs, gb, d.name, batt_m_util__strbuf_path_join(arena, root.dir, d.path));
            if (gb->has_err) {
                return (batt_m_batt_lang__manifest_GraphResult){ .tag = batt_m_batt_lang__manifest_GraphResult_tag_Err, .data = { .Err = gb->err } };
            }
        }
    }
    return batt_m_batt_lang__manifest_build_graph(arena, root, batt_m_util__list__T_batt_lang__manifest_Manifest_List_slice(arena, &gb->pkgs));
}

batt_m_batt_lang__manifest_FlagsResult batt_m_project_resolve_graph_build_flags_io(batt_arena *arena, batt_proc_Proc *proc, const batt_m_batt_lang__manifest_PackageGraph *g, batt_text os_name) {
    batt_slice_text cflags = ((batt_slice_text){ .ptr = nullptr, .len = 0 });
    batt_slice_text ldflags = ((batt_slice_text){ .ptr = nullptr, .len = 0 });
    {
        batt_slice_m_batt_lang__manifest_Manifest _batt_it_2 = batt_m_batt_lang__manifest_PackageGraph_packages(arena, g);
        for (size_t _batt_i_2 = 0; _batt_i_2 < _batt_it_2.len; _batt_i_2++) {
            batt_m_batt_lang__manifest_Manifest pkg = _batt_it_2.ptr[_batt_i_2];
            batt_m_batt_lang__manifest_FlagsResult _batt_m_3 = batt_m_project_fn_resolve_build_flags_io(arena, proc, pkg, os_name);
            if (_batt_m_3.tag != batt_m_batt_lang__manifest_FlagsResult_tag_Ok) {
                return _batt_m_3;
            }
            batt_m_batt_lang__manifest_ResolvedFlags rf = _batt_m_3.data.Ok;
            cflags = batt_m_batt_lang__manifest_concat_text_slices(arena, cflags, rf.cflags);
            ldflags = batt_m_batt_lang__manifest_concat_text_slices(arena, ldflags, rf.ldflags);
        }
    }
    batt_m_batt_lang__manifest_FlagsResult _batt_m_4 = batt_m_project_fn_resolve_build_flags_io(arena, proc, batt_m_batt_lang__manifest_PackageGraph_root(arena, g), os_name);
    if (_batt_m_4.tag != batt_m_batt_lang__manifest_FlagsResult_tag_Ok) {
        return _batt_m_4;
    }
    batt_m_batt_lang__manifest_ResolvedFlags rf_root = _batt_m_4.data.Ok;
    cflags = batt_m_batt_lang__manifest_concat_text_slices(arena, cflags, rf_root.cflags);
    ldflags = batt_m_batt_lang__manifest_concat_text_slices(arena, ldflags, rf_root.ldflags);
    return (batt_m_batt_lang__manifest_FlagsResult){ .tag = batt_m_batt_lang__manifest_FlagsResult_tag_Ok, .data = { .Ok = (batt_m_batt_lang__manifest_ResolvedFlags){ .cflags = cflags, .ldflags = ldflags } } };
}

batt_m_project_LoadEffectsResult batt_m_project_load_platform_effects(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, const batt_m_batt_lang__manifest_PackageGraph *graph, batt_m_batt_lang__ast_PlatformFile pf) {
    batt_slice_m_batt_lang__ast_EffectItem empty_d = ((batt_slice_m_batt_lang__ast_EffectItem){ .ptr = nullptr, .len = 0 });
    batt_m_batt_lang__loader_LoadedEffect dummy_eff = (batt_m_batt_lang__loader_LoadedEffect){ .pkg_name = BATT_TEXT(""), .alias = BATT_TEXT(""), .file = (batt_m_batt_lang__ast_EffectFile){ .filename = BATT_TEXT(""), .decls = empty_d } };
    batt_m_util__list__T_batt_lang__loader_LoadedEffect_List out = _batt_call_fn_batt_m_util__list__T_batt_lang__loader_LoadedEffect_make(arena, INT64_C(8), dummy_eff, __FILE__, __LINE__);
    batt_m_batt_lang__manifest_Manifest plat_m = _batt_call_fn_batt_m_batt_lang__manifest_PackageGraph_plat(arena, graph, __FILE__, __LINE__);
    batt_slice_m_batt_lang__manifest_Manifest pkgs = batt_m_batt_lang__manifest_PackageGraph_packages(arena, graph);
    {
        batt_slice_m_batt_lang__ast_UseDecl _batt_it_5 = pf.uses;
        for (size_t _batt_i_5 = 0; _batt_i_5 < _batt_it_5.len; _batt_i_5++) {
            batt_m_batt_lang__ast_UseDecl u = _batt_it_5.ptr[_batt_i_5];
            bool has_dep = false;
            {
                batt_slice_m_batt_lang__manifest_DepEntry _batt_it_6 = plat_m.deps;
                for (size_t _batt_i_6 = 0; _batt_i_6 < _batt_it_6.len; _batt_i_6++) {
                    batt_m_batt_lang__manifest_DepEntry dep = _batt_it_6.ptr[_batt_i_6];
                    if (batt_text_eq(dep.name, u.name)) {
                        has_dep = true;
                        break;
                    }
                }
            }
            if (!has_dep) {
                batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, batt_m_util__diag_make(arena, u.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("platform '"), plat_m.name, BATT_TEXT("' does not declare effect dependency '"), u.name, BATT_TEXT("'") }, 5))));
                return ((batt_m_project_LoadEffectsResult){ .tag = batt_m_project_LoadEffectsResult_tag_Err });
            }
            int64_t pidx = batt_m_batt_lang__manifest_PackageGraph_find_pkg(arena, graph, u.name);
            if (pidx < INT64_C(0)) {
                batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, batt_m_util__diag_make(arena, u.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("effect package '"), u.name, BATT_TEXT("' not found") }, 3))));
                return ((batt_m_project_LoadEffectsResult){ .tag = batt_m_project_LoadEffectsResult_tag_Err });
            }
            batt_m_batt_lang__manifest_Manifest epkg = _batt_slice_get_m_batt_lang__manifest_Manifest(pkgs, pidx, __FILE__, __LINE__);
            batt_m_batt_lang__manifest_PackageKind _batt_m_7 = epkg.kind;
            if (_batt_m_7.tag != batt_m_batt_lang__manifest_PackageKind_tag_Effect) {
                batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, batt_m_util__diag_make(arena, u.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("dependency '"), u.name, BATT_TEXT("' is not an effect package (expected package.kind = \"effect\")") }, 3))));
                return ((batt_m_project_LoadEffectsResult){ .tag = batt_m_project_LoadEffectsResult_tag_Err });
            }
            batt_text epath = batt_m_batt_lang__manifest_def_path(arena, epkg);
            batt_fs_ReadResult _batt_m_8 = batt_fs_Fs_read_file(arena, fs, epath);
            if (_batt_m_8.tag != batt_fs_ReadResult_tag_Ok) {
                if (_batt_m_8.tag == batt_fs_ReadResult_tag_NotFound) {
                    batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, epath, INT64_C(0), INT64_C(0), __FILE__, __LINE__), BATT_TEXT("effect .effect.bt file not found"))));
                    return ((batt_m_project_LoadEffectsResult){ .tag = batt_m_project_LoadEffectsResult_tag_Err });
                }
                batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, epath, INT64_C(0), INT64_C(0), __FILE__, __LINE__), BATT_TEXT("failed to read effect .effect.bt file"))));
                return ((batt_m_project_LoadEffectsResult){ .tag = batt_m_project_LoadEffectsResult_tag_Err });
            }
            batt_text esrc = _batt_m_8.data.Ok;
            batt_m_batt_lang__parser_ParseEffectResult _batt_m_9 = batt_m_batt_lang__parser_parse_effect(arena, epath, esrc);
            if (_batt_m_9.tag != batt_m_batt_lang__parser_ParseEffectResult_tag_Ok) {
                batt_m_util__diag_Diag d = _batt_m_9.data.Err;
                batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, d));
                return ((batt_m_project_LoadEffectsResult){ .tag = batt_m_project_LoadEffectsResult_tag_Err });
            }
            batt_m_batt_lang__ast_EffectFile ef = _batt_m_9.data.Ok;
            batt_m_util__list__T_batt_lang__loader_LoadedEffect_List_push(arena, &out, (batt_m_batt_lang__loader_LoadedEffect){ .pkg_name = epkg.name, .alias = u.alias, .file = ef });
        }
    }
    return (batt_m_project_LoadEffectsResult){ .tag = batt_m_project_LoadEffectsResult_tag_Ok, .data = { .Ok = batt_m_util__list__T_batt_lang__loader_LoadedEffect_List_slice(arena, &out) } };
}

batt_m_project_LoadAppResult batt_m_project_load_app_from_graph(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, const batt_m_batt_lang__manifest_PackageGraph *graph) {
    batt_m_batt_lang__manifest_Manifest root_m = batt_m_batt_lang__manifest_PackageGraph_root(arena, graph);
    batt_m_batt_lang__manifest_PackageKind _batt_m_10 = root_m.kind;
    if (_batt_m_10.tag != batt_m_batt_lang__manifest_PackageKind_tag_App) {
        batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, batt_m_util__strbuf_path_join(arena, root_m.dir, BATT_TEXT("batt.toml")), INT64_C(0), INT64_C(0), __FILE__, __LINE__), BATT_TEXT("expected package.kind = \"app\""))));
        return ((batt_m_project_LoadAppResult){ .tag = batt_m_project_LoadAppResult_tag_Err });
    }
    batt_m_batt_lang__manifest_Manifest plat_m = _batt_call_fn_batt_m_batt_lang__manifest_PackageGraph_plat(arena, graph, __FILE__, __LINE__);
    batt_text main_path = batt_m_batt_lang__manifest_entry_path(arena, root_m);
    batt_fs_ReadResult _batt_m_11 = batt_fs_Fs_read_file(arena, fs, main_path);
    if (_batt_m_11.tag != batt_fs_ReadResult_tag_Ok) {
        if (_batt_m_11.tag == batt_fs_ReadResult_tag_NotFound) {
            batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, main_path, INT64_C(0), INT64_C(0), __FILE__, __LINE__), BATT_TEXT("entry file not found"))));
            return ((batt_m_project_LoadAppResult){ .tag = batt_m_project_LoadAppResult_tag_Err });
        }
        batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, main_path, INT64_C(0), INT64_C(0), __FILE__, __LINE__), BATT_TEXT("failed to read entry file"))));
        return ((batt_m_project_LoadAppResult){ .tag = batt_m_project_LoadAppResult_tag_Err });
    }
    batt_text content = _batt_m_11.data.Ok;
    batt_m_batt_lang__parser_ParseSourceResult _batt_m_12 = batt_m_batt_lang__parser_parse_source(arena, main_path, content);
    if (_batt_m_12.tag != batt_m_batt_lang__parser_ParseSourceResult_tag_Ok) {
        batt_m_util__diag_Diag d = _batt_m_12.data.Err;
        batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, d));
        return ((batt_m_project_LoadAppResult){ .tag = batt_m_project_LoadAppResult_tag_Err });
    }
    batt_m_batt_lang__ast_SourceFile sf = _batt_m_12.data.Ok;
    if ((batt_text_len(sf.platform_name) > INT64_C(0)) && !batt_text_eq(sf.platform_name, plat_m.name)) {
        batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, batt_m_util__diag_make(arena, sf.platform_pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("file declares platform '"), sf.platform_name, BATT_TEXT("', expected '"), plat_m.name, BATT_TEXT("' from batt.toml") }, 5))));
        return ((batt_m_project_LoadAppResult){ .tag = batt_m_project_LoadAppResult_tag_Err });
    }
    batt_text bp_p = batt_m_batt_lang__manifest_def_path(arena, plat_m);
    batt_fs_ReadResult _batt_m_13 = batt_fs_Fs_read_file(arena, fs, bp_p);
    if (_batt_m_13.tag != batt_fs_ReadResult_tag_Ok) {
        if (_batt_m_13.tag == batt_fs_ReadResult_tag_NotFound) {
            batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, bp_p, INT64_C(0), INT64_C(0), __FILE__, __LINE__), BATT_TEXT("platform .platform.bt file not found"))));
            return ((batt_m_project_LoadAppResult){ .tag = batt_m_project_LoadAppResult_tag_Err });
        }
        batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, bp_p, INT64_C(0), INT64_C(0), __FILE__, __LINE__), BATT_TEXT("failed to read platform .platform.bt file"))));
        return ((batt_m_project_LoadAppResult){ .tag = batt_m_project_LoadAppResult_tag_Err });
    }
    batt_text bp_src = _batt_m_13.data.Ok;
    batt_m_batt_lang__parser_ParsePlatformResult _batt_m_14 = batt_m_batt_lang__parser_parse_platform(arena, bp_p, bp_src);
    if (_batt_m_14.tag != batt_m_batt_lang__parser_ParsePlatformResult_tag_Ok) {
        batt_m_util__diag_Diag d = _batt_m_14.data.Err;
        batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, d));
        return ((batt_m_project_LoadAppResult){ .tag = batt_m_project_LoadAppResult_tag_Err });
    }
    batt_m_batt_lang__ast_PlatformFile pf = _batt_m_14.data.Ok;
    batt_m_project_LoadEffectsResult _batt_m_15 = batt_m_project_load_platform_effects(arena, cli, fs, graph, pf);
    if (_batt_m_15.tag != batt_m_project_LoadEffectsResult_tag_Ok) {
        return (batt_m_project_LoadAppResult){ .tag = batt_m_project_LoadAppResult_tag_Err };
    }
    batt_slice_m_batt_lang__loader_LoadedEffect effects = _batt_m_15.data.Ok;
    batt_slice_m_batt_lang__loader_ModuleSource mod_sources = batt_m_project_fn_collect_graph_module_sources(arena, fs, graph);
    batt_m_batt_lang__loader_LoadResult _batt_m_16 = batt_m_batt_lang__loader_load(arena, sf, graph, mod_sources);
    if (_batt_m_16.tag != batt_m_batt_lang__loader_LoadResult_tag_Ok) {
        batt_m_util__diag_Diag d = _batt_m_16.data.Err;
        batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, d));
        return ((batt_m_project_LoadAppResult){ .tag = batt_m_project_LoadAppResult_tag_Err });
    }
    batt_slice_m_batt_lang__loader_Module mods = _batt_m_16.data.Ok;
    batt_m_batt_lang__loader_EmbedSpecResult _batt_m_17 = batt_m_batt_lang__loader_collect_embed_specs(arena, sf, mods, root_m.dir);
    if (_batt_m_17.tag != batt_m_batt_lang__loader_EmbedSpecResult_tag_Ok) {
        batt_m_util__diag_Diag d = _batt_m_17.data.Err;
        batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, d));
        return ((batt_m_project_LoadAppResult){ .tag = batt_m_project_LoadAppResult_tag_Err });
    }
    batt_slice_m_batt_lang__loader_EmbedSpec specs = _batt_m_17.data.Ok;
    batt_m_batt_lang__loader_EmbedAsset dummy_emb = (batt_m_batt_lang__loader_EmbedAsset){ .pkg_name = BATT_TEXT(""), .rel_path = BATT_TEXT(""), .bundle_name = BATT_TEXT(""), .is_empty = true, .is_valid_utf8 = true, .content = BATT_TEXT("") };
    batt_m_util__list__T_batt_lang__loader_EmbedAsset_List emb_list = _batt_call_fn_batt_m_util__list__T_batt_lang__loader_EmbedAsset_make(arena, INT64_C(8), dummy_emb, __FILE__, __LINE__);
    {
        batt_slice_m_batt_lang__loader_EmbedSpec _batt_it_18 = specs;
        for (size_t _batt_i_18 = 0; _batt_i_18 < _batt_it_18.len; _batt_i_18++) {
            int64_t idx = (int64_t)_batt_i_18;
            batt_m_batt_lang__loader_EmbedSpec spec = _batt_it_18.ptr[_batt_i_18];
            batt_text full_path = batt_m_util__strbuf_path_join(arena, spec.pkg_dir, spec.rel_path);
            batt_fs_ReadResult _batt_m_19 = batt_fs_Fs_read_file(arena, fs, full_path);
            if (_batt_m_19.tag != batt_fs_ReadResult_tag_Ok) {
                if (_batt_m_19.tag == batt_fs_ReadResult_tag_NotFound) {
                    batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, batt_m_util__diag_make(arena, spec.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("embedded file not found: '"), spec.rel_path, BATT_TEXT("'") }, 3))));
                    return ((batt_m_project_LoadAppResult){ .tag = batt_m_project_LoadAppResult_tag_Err });
                }
                batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, batt_m_util__diag_make(arena, spec.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("failed to read embedded file: '"), spec.rel_path, BATT_TEXT("'") }, 3))));
                return ((batt_m_project_LoadAppResult){ .tag = batt_m_project_LoadAppResult_tag_Err });
            }
            batt_text emb_content = _batt_m_19.data.Ok;
            batt_m_batt_lang__loader_EmbedAssetResult _batt_m_20 = _batt_call_fn_batt_m_batt_lang__loader_build_embed_asset(arena, idx, spec, emb_content, __FILE__, __LINE__);
            if (_batt_m_20.tag != batt_m_batt_lang__loader_EmbedAssetResult_tag_Ok) {
                batt_m_util__diag_Diag d = _batt_m_20.data.Err;
                batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, d));
                return ((batt_m_project_LoadAppResult){ .tag = batt_m_project_LoadAppResult_tag_Err });
            }
            batt_m_batt_lang__loader_EmbedAsset asset = _batt_m_20.data.Ok;
            batt_m_util__list__T_batt_lang__loader_EmbedAsset_List_push(arena, &emb_list, asset);
        }
    }
    batt_slice_m_batt_lang__loader_EmbedAsset embeds = batt_m_util__list__T_batt_lang__loader_EmbedAsset_List_slice(arena, &emb_list);
    return (batt_m_project_LoadAppResult){ .tag = batt_m_project_LoadAppResult_tag_Ok, .data = { .Ok = (batt_m_project_LoadedApp){ .graph = graph, .sf = sf, .pf = pf, .effects = effects, .mods = mods, .embeds = embeds } } };
}

batt_m_project_LoadTestAppResult batt_m_project_load_tests_from_graph(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, const batt_m_batt_lang__manifest_PackageGraph *graph) {
    batt_m_batt_lang__manifest_Manifest root_m = batt_m_batt_lang__manifest_PackageGraph_root(arena, graph);
    batt_m_util__list__T_text_List *paths_l = _batt_new_m_util__list__T_text_List(arena, _batt_call_fn_batt_m_util__list__T_text_make(arena, INT64_C(16), BATT_TEXT(""), __FILE__, __LINE__));
    batt_m_util__list__T_text_List *names_l = _batt_new_m_util__list__T_text_List(arena, _batt_call_fn_batt_m_util__list__T_text_make(arena, INT64_C(16), BATT_TEXT(""), __FILE__, __LINE__));
    batt_m_util__list__T_text_List *in_root_l = _batt_new_m_util__list__T_text_List(arena, _batt_call_fn_batt_m_util__list__T_text_make(arena, INT64_C(16), BATT_TEXT(""), __FILE__, __LINE__));
    batt_m_project_fn_collect_test_files_in_dir(arena, fs, root_m.dir, true, paths_l, names_l, in_root_l);
    batt_m_project_fn_collect_test_files_in_dir(arena, fs, batt_m_util__strbuf_path_join(arena, root_m.dir, BATT_TEXT("tests")), false, paths_l, names_l, in_root_l);
    batt_slice_text t_paths = batt_m_util__list__T_text_List_slice(arena, paths_l);
    batt_slice_text t_names = batt_m_util__list__T_text_List_slice(arena, names_l);
    batt_slice_text t_in_root = batt_m_util__list__T_text_List_slice(arena, in_root_l);
    if ((int64_t)t_paths.len == INT64_C(0)) {
        return ((batt_m_project_LoadTestAppResult){ .tag = batt_m_project_LoadTestAppResult_tag_Empty });
    }
    batt_slice_m_batt_lang__loader_ModuleSource base_sources = batt_m_project_fn_collect_graph_module_sources(arena, fs, graph);
    batt_slice_m_batt_lang__loader_SourceEntry empty_se = ((batt_slice_m_batt_lang__loader_SourceEntry){ .ptr = nullptr, .len = 0 });
    batt_m_batt_lang__loader_ModuleSource dummy_ms = (batt_m_batt_lang__loader_ModuleSource){ .pkg_dir = BATT_TEXT(""), .mod_name = BATT_TEXT(""), .bh_path = BATT_TEXT(""), .bh_src = BATT_TEXT(""), .has_impl = false, .impl_is_dir = false, .impl_path = BATT_TEXT(""), .impl_files = empty_se };
    batt_mut_slice_m_batt_lang__loader_ModuleSource mod_sources_buf = _batt_new_slice_fill_m_batt_lang__loader_ModuleSource(arena, dummy_ms, batt_add_i64((int64_t)base_sources.len, (int64_t)t_paths.len), __FILE__, __LINE__);
    {
        batt_slice_m_batt_lang__loader_ModuleSource _batt_it_21 = base_sources;
        for (size_t _batt_i_21 = 0; _batt_i_21 < _batt_it_21.len; _batt_i_21++) {
            int64_t i = (int64_t)_batt_i_21;
            batt_m_batt_lang__loader_ModuleSource ms = _batt_it_21.ptr[_batt_i_21];
            _batt_mut_slice_set_m_batt_lang__loader_ModuleSource(mod_sources_buf, i, ms, __FILE__, __LINE__);
        }
    }
    int64_t ms_cnt = (int64_t)base_sources.len;
    batt_m_util__diag_Pos zpos = _batt_call_fn_batt_m_util__diag_make_pos(arena, BATT_TEXT(""), INT64_C(0), INT64_C(0), __FILE__, __LINE__);
    batt_slice_m_batt_lang__ast_UseTypeArg empty_uta = ((batt_slice_m_batt_lang__ast_UseTypeArg){ .ptr = nullptr, .len = 0 });
    batt_m_batt_lang__ast_UseDecl dummy_u = (batt_m_batt_lang__ast_UseDecl){ .pos = zpos, .pkg_name = BATT_TEXT(""), .name = BATT_TEXT(""), .args = empty_uta, .alias = BATT_TEXT("") };
    batt_m_util__list__T_batt_lang__ast_UseDecl_List root_uses = _batt_call_fn_batt_m_util__list__T_batt_lang__ast_UseDecl_make(arena, INT64_C(16), dummy_u, __FILE__, __LINE__);
    batt_m_util__list__T_text_List used_mod_names = _batt_call_fn_batt_m_util__list__T_text_make(arena, INT64_C(16), BATT_TEXT(""), __FILE__, __LINE__);
    int64_t bb_seq = INT64_C(0);
    {
        batt_slice_text _batt_it_22 = t_paths;
        for (size_t _batt_i_22 = 0; _batt_i_22 < _batt_it_22.len; _batt_i_22++) {
            int64_t ti = (int64_t)_batt_i_22;
            batt_text tpath = _batt_it_22.ptr[_batt_i_22];
            batt_text tname = _batt_slice_get_text(t_names, ti, __FILE__, __LINE__);
            bool in_root = batt_text_eq(_batt_slice_get_text(t_in_root, ti, __FILE__, __LINE__), BATT_TEXT("1"));
            batt_fs_ReadResult _batt_m_23 = batt_fs_Fs_read_file(arena, fs, tpath);
            if (_batt_m_23.tag != batt_fs_ReadResult_tag_Ok) {
                if (_batt_m_23.tag == batt_fs_ReadResult_tag_NotFound) {
                    batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, tpath, INT64_C(0), INT64_C(0), __FILE__, __LINE__), BATT_TEXT("test file not found"))));
                    return ((batt_m_project_LoadTestAppResult){ .tag = batt_m_project_LoadTestAppResult_tag_Err });
                }
                batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, tpath, INT64_C(0), INT64_C(0), __FILE__, __LINE__), BATT_TEXT("failed to read test file"))));
                return ((batt_m_project_LoadTestAppResult){ .tag = batt_m_project_LoadTestAppResult_tag_Err });
            }
            batt_text tsrc = _batt_m_23.data.Ok;
            bool attached_wb = false;
            if (in_root) {
                batt_text mod_name = batt_text_sub(tname, INT64_C(0), true, batt_sub_i64(batt_text_len(tname), INT64_C(8)));
                {
                    int64_t _batt_e_24 = (int64_t)base_sources.len;
                    for (int64_t mi = INT64_C(0); mi < _batt_e_24; mi++) {
                        batt_m_batt_lang__loader_ModuleSource ms = _batt_mut_slice_get_m_batt_lang__loader_ModuleSource(mod_sources_buf, mi, __FILE__, __LINE__);
                        if (((batt_text_eq(ms.pkg_dir, root_m.dir) && batt_text_eq(ms.mod_name, mod_name)) && batt_text_ends_with(ms.bh_path, BATT_TEXT(".h.bt"))) && !batt_text_ends_with(ms.bh_path, BATT_TEXT(".ph.bt"))) {
                            batt_m_batt_lang__parser_ParseHeaderResult _batt_m_25 = batt_m_batt_lang__parser_parse_header(arena, ms.bh_path, ms.bh_src);
                            if (_batt_m_25.tag != batt_m_batt_lang__parser_ParseHeaderResult_tag_Ok) {
                                batt_m_util__diag_Diag d = _batt_m_25.data.Err;
                                batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, d));
                                return ((batt_m_project_LoadTestAppResult){ .tag = batt_m_project_LoadTestAppResult_tag_Err });
                            }
                            batt_m_batt_lang__ast_HeaderFile hf = _batt_m_25.data.Ok;
                            if ((int64_t)hf.type_params.len == INT64_C(0)) {
                                _batt_mut_slice_set_m_batt_lang__loader_ModuleSource(mod_sources_buf, mi, (batt_m_batt_lang__loader_ModuleSource){ .pkg_dir = ms.pkg_dir, .mod_name = ms.mod_name, .bh_path = ms.bh_path, .bh_src = ms.bh_src, .has_impl = true, .impl_is_dir = true, .impl_path = ms.impl_path, .impl_files = batt_m_project_fn_append_source_entry(arena, ms.impl_files, (batt_m_batt_lang__loader_SourceEntry){ .path = tpath, .content = tsrc }) }, __FILE__, __LINE__);
                                if (!batt_m_project_fn_contains_str(arena, batt_m_util__list__T_text_List_slice(arena, &used_mod_names), mod_name)) {
                                    batt_m_util__list__T_text_List_push(arena, &used_mod_names, mod_name);
                                    batt_m_util__list__T_batt_lang__ast_UseDecl_List_push(arena, &root_uses, (batt_m_batt_lang__ast_UseDecl){ .pos = _batt_call_fn_batt_m_util__diag_make_pos(arena, tpath, INT64_C(1), INT64_C(1), __FILE__, __LINE__), .pkg_name = BATT_TEXT(""), .name = mod_name, .args = empty_uta, .alias = mod_name });
                                }
                                attached_wb = true;
                                break;
                            }
                        }
                    }
                }
            }
            if (!attached_wb) {
                batt_text syn_name = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("_batt_test_"), batt_i64_to_text(arena, bb_seq) }, 2);
                bb_seq = batt_add_i64(bb_seq, INT64_C(1));
                batt_slice_m_batt_lang__loader_SourceEntry one_ent = _batt_as_ro_slice_m_batt_lang__loader_SourceEntry(_batt_new_slice_copy_m_batt_lang__loader_SourceEntry(arena, (const batt_m_batt_lang__loader_SourceEntry[]){ (batt_m_batt_lang__loader_SourceEntry){ .path = tpath, .content = tsrc } }, 1));
                _batt_mut_slice_set_m_batt_lang__loader_ModuleSource(mod_sources_buf, ms_cnt, (batt_m_batt_lang__loader_ModuleSource){ .pkg_dir = root_m.dir, .mod_name = syn_name, .bh_path = batt_m_util__strbuf_path_join(arena, root_m.dir, batt_text_join(arena, (const batt_text[]){ syn_name, BATT_TEXT(".h.bt") }, 2)), .bh_src = BATT_TEXT(""), .has_impl = true, .impl_is_dir = false, .impl_path = tpath, .impl_files = one_ent }, __FILE__, __LINE__);
                ms_cnt = batt_add_i64(ms_cnt, INT64_C(1));
                batt_m_util__list__T_batt_lang__ast_UseDecl_List_push(arena, &root_uses, (batt_m_batt_lang__ast_UseDecl){ .pos = _batt_call_fn_batt_m_util__diag_make_pos(arena, tpath, INT64_C(1), INT64_C(1), __FILE__, __LINE__), .pkg_name = BATT_TEXT(""), .name = syn_name, .args = empty_uta, .alias = syn_name });
            }
        }
    }
    batt_slice_m_batt_lang__ast_RefinedTypeDecl empty_t = ((batt_slice_m_batt_lang__ast_RefinedTypeDecl){ .ptr = nullptr, .len = 0 });
    batt_slice_m_batt_lang__ast_FnShapeDecl empty_fsh = ((batt_slice_m_batt_lang__ast_FnShapeDecl){ .ptr = nullptr, .len = 0 });
    batt_slice_m_batt_lang__ast_StructDecl empty_s = ((batt_slice_m_batt_lang__ast_StructDecl){ .ptr = nullptr, .len = 0 });
    batt_slice_m_batt_lang__ast_EnumDecl empty_e = ((batt_slice_m_batt_lang__ast_EnumDecl){ .ptr = nullptr, .len = 0 });
    batt_slice_m_batt_lang__ast_FuncDecl empty_fn = ((batt_slice_m_batt_lang__ast_FuncDecl){ .ptr = nullptr, .len = 0 });
    batt_slice_m_batt_lang__ast_TestDecl empty_td = ((batt_slice_m_batt_lang__ast_TestDecl){ .ptr = nullptr, .len = 0 });
    batt_m_batt_lang__ast_SourceFile dummy_sf = (batt_m_batt_lang__ast_SourceFile){ .filename = BATT_TEXT("<batt test>"), .platform_pos = zpos, .platform_name = BATT_TEXT(""), .uses = batt_m_util__list__T_batt_lang__ast_UseDecl_List_slice(arena, &root_uses), .types = empty_t, .fn_shapes = empty_fsh, .structs = empty_s, .enums = empty_e, .funcs = empty_fn, .tests = empty_td };
    batt_slice_m_batt_lang__ast_UseDecl empty_pu = ((batt_slice_m_batt_lang__ast_UseDecl){ .ptr = nullptr, .len = 0 });
    batt_slice_m_batt_lang__ast_EntryDecl empty_pe = ((batt_slice_m_batt_lang__ast_EntryDecl){ .ptr = nullptr, .len = 0 });
    batt_m_batt_lang__ast_PlatformFile dummy_pf = (batt_m_batt_lang__ast_PlatformFile){ .filename = BATT_TEXT("<batt test>"), .uses = empty_pu, .entries = empty_pe };
    batt_slice_m_batt_lang__loader_LoadedEffect empty_effs = ((batt_slice_m_batt_lang__loader_LoadedEffect){ .ptr = nullptr, .len = 0 });
    batt_m_batt_lang__loader_LoadResult _batt_m_26 = batt_m_batt_lang__loader_load(arena, dummy_sf, graph, _batt_as_ro_slice_m_batt_lang__loader_ModuleSource(_batt_mut_slice_sub_m_batt_lang__loader_ModuleSource(mod_sources_buf, INT64_C(0), true, ms_cnt, __FILE__, __LINE__)));
    if (_batt_m_26.tag != batt_m_batt_lang__loader_LoadResult_tag_Ok) {
        batt_m_util__diag_Diag d = _batt_m_26.data.Err;
        batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, d));
        return ((batt_m_project_LoadTestAppResult){ .tag = batt_m_project_LoadTestAppResult_tag_Err });
    }
    batt_slice_m_batt_lang__loader_Module mods = _batt_m_26.data.Ok;
    batt_m_batt_lang__loader_EmbedSpecResult _batt_m_27 = batt_m_batt_lang__loader_collect_embed_specs(arena, dummy_sf, mods, root_m.dir);
    if (_batt_m_27.tag != batt_m_batt_lang__loader_EmbedSpecResult_tag_Ok) {
        batt_m_util__diag_Diag d = _batt_m_27.data.Err;
        batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, d));
        return ((batt_m_project_LoadTestAppResult){ .tag = batt_m_project_LoadTestAppResult_tag_Err });
    }
    batt_slice_m_batt_lang__loader_EmbedSpec specs = _batt_m_27.data.Ok;
    batt_m_batt_lang__loader_EmbedAsset dummy_emb = (batt_m_batt_lang__loader_EmbedAsset){ .pkg_name = BATT_TEXT(""), .rel_path = BATT_TEXT(""), .bundle_name = BATT_TEXT(""), .is_empty = true, .is_valid_utf8 = true, .content = BATT_TEXT("") };
    batt_m_util__list__T_batt_lang__loader_EmbedAsset_List emb_list = _batt_call_fn_batt_m_util__list__T_batt_lang__loader_EmbedAsset_make(arena, INT64_C(8), dummy_emb, __FILE__, __LINE__);
    {
        batt_slice_m_batt_lang__loader_EmbedSpec _batt_it_28 = specs;
        for (size_t _batt_i_28 = 0; _batt_i_28 < _batt_it_28.len; _batt_i_28++) {
            int64_t idx = (int64_t)_batt_i_28;
            batt_m_batt_lang__loader_EmbedSpec spec = _batt_it_28.ptr[_batt_i_28];
            batt_text full_path = batt_m_util__strbuf_path_join(arena, spec.pkg_dir, spec.rel_path);
            batt_fs_ReadResult _batt_m_29 = batt_fs_Fs_read_file(arena, fs, full_path);
            if (_batt_m_29.tag != batt_fs_ReadResult_tag_Ok) {
                if (_batt_m_29.tag == batt_fs_ReadResult_tag_NotFound) {
                    batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, batt_m_util__diag_make(arena, spec.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("embedded file not found: '"), spec.rel_path, BATT_TEXT("'") }, 3))));
                    return ((batt_m_project_LoadTestAppResult){ .tag = batt_m_project_LoadTestAppResult_tag_Err });
                }
                batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, batt_m_util__diag_make(arena, spec.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("failed to read embedded file: '"), spec.rel_path, BATT_TEXT("'") }, 3))));
                return ((batt_m_project_LoadTestAppResult){ .tag = batt_m_project_LoadTestAppResult_tag_Err });
            }
            batt_text emb_content = _batt_m_29.data.Ok;
            batt_m_batt_lang__loader_EmbedAssetResult _batt_m_30 = _batt_call_fn_batt_m_batt_lang__loader_build_embed_asset(arena, idx, spec, emb_content, __FILE__, __LINE__);
            if (_batt_m_30.tag != batt_m_batt_lang__loader_EmbedAssetResult_tag_Ok) {
                batt_m_util__diag_Diag d = _batt_m_30.data.Err;
                batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, d));
                return ((batt_m_project_LoadTestAppResult){ .tag = batt_m_project_LoadTestAppResult_tag_Err });
            }
            batt_m_batt_lang__loader_EmbedAsset asset = _batt_m_30.data.Ok;
            batt_m_util__list__T_batt_lang__loader_EmbedAsset_List_push(arena, &emb_list, asset);
        }
    }
    return (batt_m_project_LoadTestAppResult){ .tag = batt_m_project_LoadTestAppResult_tag_Ok, .data = { .Ok = (batt_m_project_LoadedApp){ .graph = graph, .sf = dummy_sf, .pf = dummy_pf, .effects = empty_effs, .mods = mods, .embeds = batt_m_util__list__T_batt_lang__loader_EmbedAsset_List_slice(arena, &emb_list) } } };
}

int64_t batt_m_project_write_embed_assets(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, batt_text out_dir, batt_slice_m_batt_lang__loader_EmbedAsset embeds) {
    bool has_non_empty = false;
    {
        batt_slice_m_batt_lang__loader_EmbedAsset _batt_it_31 = embeds;
        for (size_t _batt_i_31 = 0; _batt_i_31 < _batt_it_31.len; _batt_i_31++) {
            batt_m_batt_lang__loader_EmbedAsset emb = _batt_it_31.ptr[_batt_i_31];
            if (!emb.is_empty) {
                has_non_empty = true;
                break;
            }
        }
    }
    if (!has_non_empty) {
        return INT64_C(0);
    }
    batt_text emb_dir = batt_m_util__strbuf_path_join(arena, out_dir, BATT_TEXT("embeds"));
    batt_fs_IoStatus _batt_m_32 = batt_fs_Fs_mkdir_all(arena, fs, emb_dir);
    if (_batt_m_32 != batt_fs_IoStatus_Ok) {
        batt_cli_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to create embeds directory"));
        return INT64_C(1);
    }
    {
        batt_slice_m_batt_lang__loader_EmbedAsset _batt_it_33 = embeds;
        for (size_t _batt_i_33 = 0; _batt_i_33 < _batt_it_33.len; _batt_i_33++) {
            batt_m_batt_lang__loader_EmbedAsset emb = _batt_it_33.ptr[_batt_i_33];
            if (!emb.is_empty) {
                batt_text dst = batt_m_util__strbuf_path_join(arena, emb_dir, emb.bundle_name);
                batt_fs_IoStatus _batt_m_34 = batt_fs_Fs_write_file(arena, fs, dst, emb.content);
                if (_batt_m_34 != batt_fs_IoStatus_Ok) {
                    batt_cli_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to write embedded asset"));
                    return INT64_C(1);
                }
            }
        }
    }
    return INT64_C(0);
}

static bool batt_m_project_fn_contains_str(batt_arena *, batt_slice_text arr, batt_text s) {
    {
        batt_slice_text _batt_it_35 = arr;
        for (size_t _batt_i_35 = 0; _batt_i_35 < _batt_it_35.len; _batt_i_35++) {
            batt_text x = _batt_it_35.ptr[_batt_i_35];
            if (batt_text_eq(x, s)) {
                return true;
            }
        }
    }
    return false;
}

static int64_t batt_m_project_fn_find_manifest_idx(batt_arena *, batt_slice_m_batt_lang__manifest_Manifest pkgs, batt_text name) {
    {
        batt_slice_m_batt_lang__manifest_Manifest _batt_it_36 = pkgs;
        for (size_t _batt_i_36 = 0; _batt_i_36 < _batt_it_36.len; _batt_i_36++) {
            int64_t i = (int64_t)_batt_i_36;
            batt_m_batt_lang__manifest_Manifest p = _batt_it_36.ptr[_batt_i_36];
            if (batt_text_eq(p.name, name)) {
                {
                    int64_t _batt_result = i;
#ifndef BATT_NO_CONTRACTS
                    _BATT_CONTRACT(((_batt_result >= batt_neg_i64(INT64_C(1))) && (_batt_result < (int64_t)pkgs.len)), "ensures failed: find_manifest_idx");
#endif
                    return _batt_result;
                }
            }
        }
    }
    {
        int64_t _batt_result = batt_neg_i64(INT64_C(1));
#ifndef BATT_NO_CONTRACTS
        _BATT_CONTRACT(((_batt_result >= batt_neg_i64(INT64_C(1))) && (_batt_result < (int64_t)pkgs.len)), "ensures failed: find_manifest_idx");
#endif
        return _batt_result;
    }
}

static batt_m_batt_lang__manifest_ManifestResult batt_m_project_fn_load_manifest_io(batt_arena *arena, batt_fs_Fs *fs, batt_text target) {
    batt_text t = target;
    if (batt_text_len(t) == INT64_C(0)) {
        t = BATT_TEXT(".");
    }
    batt_text manifest_path = BATT_TEXT("");
    batt_text dir = BATT_TEXT("");
    {
        batt_fs_PathKind _batt_m_37 = batt_fs_Fs_stat(arena, fs, t);
        switch (_batt_m_37) {
        case batt_fs_PathKind_Dir: {
            dir = t;
            manifest_path = batt_m_util__strbuf_path_join(arena, t, BATT_TEXT("batt.toml"));
            break;
        }
        case batt_fs_PathKind_File: {
            manifest_path = t;
            dir = batt_m_util__strbuf_path_dir(arena, t);
            break;
        }
        case batt_fs_PathKind_Missing:
        case batt_fs_PathKind_Other: {
            return (batt_m_batt_lang__manifest_ManifestResult){ .tag = batt_m_batt_lang__manifest_ManifestResult_tag_Err, .data = { .Err = batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, t, INT64_C(0), INT64_C(0), __FILE__, __LINE__), BATT_TEXT("package path not found (expected directory containing batt.toml)")) } };
        }
        }
    }
    batt_fs_ReadResult _batt_m_38 = batt_fs_Fs_read_file(arena, fs, manifest_path);
    if (_batt_m_38.tag != batt_fs_ReadResult_tag_Ok) {
        if (_batt_m_38.tag == batt_fs_ReadResult_tag_NotFound) {
            return (batt_m_batt_lang__manifest_ManifestResult){ .tag = batt_m_batt_lang__manifest_ManifestResult_tag_Err, .data = { .Err = batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, manifest_path, INT64_C(0), INT64_C(0), __FILE__, __LINE__), BATT_TEXT("batt.toml not found")) } };
        }
        return (batt_m_batt_lang__manifest_ManifestResult){ .tag = batt_m_batt_lang__manifest_ManifestResult_tag_Err, .data = { .Err = batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, manifest_path, INT64_C(0), INT64_C(0), __FILE__, __LINE__), BATT_TEXT("failed to read batt.toml")) } };
    }
    batt_text content = _batt_m_38.data.Ok;
    batt_m_batt_lang__manifest_ManifestResult _batt_m_39 = batt_m_batt_lang__manifest_parse_manifest(arena, manifest_path, content);
    if (_batt_m_39.tag != batt_m_batt_lang__manifest_ManifestResult_tag_Ok) {
        return _batt_m_39;
    }
    batt_m_batt_lang__manifest_Manifest m = _batt_m_39.data.Ok;
    return (batt_m_batt_lang__manifest_ManifestResult){ .tag = batt_m_batt_lang__manifest_ManifestResult_tag_Ok, .data = { .Ok = batt_m_batt_lang__manifest_with_dir(arena, m, dir) } };
}

static void batt_m_project_fn_load_dep_rec(batt_arena *arena, batt_fs_Fs *fs, batt_m_project_GraphBuilder *gb, batt_text dep_name, batt_text dep_dir) {
    if (gb->has_err) {
        return;
    }
    if (batt_m_project_fn_contains_str(arena, batt_m_util__list__T_text_List_slice(arena, &gb->visiting), dep_name)) {
        gb->has_err = true;
        gb->err = batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, dep_dir, INT64_C(0), INT64_C(0), __FILE__, __LINE__), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("cyclic package dependency involving '"), dep_name, BATT_TEXT("'") }, 3));
        return;
    }
    if (batt_m_project_fn_find_manifest_idx(arena, batt_m_util__list__T_batt_lang__manifest_Manifest_List_slice(arena, &gb->pkgs), dep_name) >= INT64_C(0)) {
        return;
    }
    batt_m_batt_lang__manifest_ManifestResult _batt_m_40 = batt_m_project_fn_load_manifest_io(arena, fs, dep_dir);
    if (_batt_m_40.tag != batt_m_batt_lang__manifest_ManifestResult_tag_Ok) {
        batt_m_util__diag_Diag d = _batt_m_40.data.Err;
        gb->has_err = true;
        gb->err = d;
        return;
    }
    batt_m_batt_lang__manifest_Manifest m = _batt_m_40.data.Ok;
    if (!batt_text_eq(m.name, dep_name)) {
        gb->has_err = true;
        gb->err = batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, batt_m_util__strbuf_path_join(arena, dep_dir, BATT_TEXT("batt.toml")), INT64_C(0), INT64_C(0), __FILE__, __LINE__), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("dependency '"), dep_name, BATT_TEXT("' points to package named '"), m.name, BATT_TEXT("'") }, 5));
        return;
    }
    batt_m_util__list__T_text_List_push(arena, &gb->visiting, dep_name);
    {
        batt_slice_m_batt_lang__manifest_DepEntry _batt_it_41 = m.deps;
        for (size_t _batt_i_41 = 0; _batt_i_41 < _batt_it_41.len; _batt_i_41++) {
            batt_m_batt_lang__manifest_DepEntry d = _batt_it_41.ptr[_batt_i_41];
            batt_m_project_fn_load_dep_rec(arena, fs, gb, d.name, batt_m_util__strbuf_path_join(arena, m.dir, d.path));
            if (gb->has_err) {
                return;
            }
        }
    }
    _batt_call_fn_batt_m_util__list__T_text_List_drop(arena, &gb->visiting, __FILE__, __LINE__);
    batt_m_util__list__T_batt_lang__manifest_Manifest_List_push(arena, &gb->pkgs, m);
}

static batt_m_batt_lang__manifest_FlagsResult batt_m_project_fn_resolve_build_flags_io(batt_arena *arena, batt_proc_Proc *proc, batt_m_batt_lang__manifest_Manifest m, batt_text os_name) {
    batt_m_batt_lang__manifest_BuildConfig cfg = batt_m_batt_lang__manifest_effective_build(arena, m, os_name);
    batt_slice_text cflags = ((batt_slice_text){ .ptr = nullptr, .len = 0 });
    batt_slice_text ldflags = ((batt_slice_text){ .ptr = nullptr, .len = 0 });
    {
        batt_slice_text _batt_it_42 = cfg.pkg_config;
        for (size_t _batt_i_42 = 0; _batt_i_42 < _batt_it_42.len; _batt_i_42++) {
            batt_text pkg = _batt_it_42.ptr[_batt_i_42];
            batt_slice_text c_argv = _batt_as_ro_slice_text(_batt_new_slice_copy_text(arena, (const batt_text[]){ BATT_TEXT("pkg-config"), BATT_TEXT("--cflags"), pkg }, 3));
            batt_proc_ProcOutput c_out = _batt_call_e_proc_Proc_exec(arena, proc, c_argv, __FILE__, __LINE__);
            if (c_out.exit_code != INT64_C(0)) {
                return (batt_m_batt_lang__manifest_FlagsResult){ .tag = batt_m_batt_lang__manifest_FlagsResult_tag_Err, .data = { .Err = batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, BATT_TEXT(""), INT64_C(0), INT64_C(0), __FILE__, __LINE__), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("pkg-config --cflags "), pkg, BATT_TEXT(" failed: "), batt_m_util__strbuf_text_trim(arena, c_out.err) }, 4)) } };
            }
            cflags = batt_m_batt_lang__manifest_concat_text_slices(arena, cflags, batt_m_batt_lang__manifest_split_fields(arena, c_out.out));
            batt_slice_text l_argv = _batt_as_ro_slice_text(_batt_new_slice_copy_text(arena, (const batt_text[]){ BATT_TEXT("pkg-config"), BATT_TEXT("--libs"), pkg }, 3));
            batt_proc_ProcOutput l_out = _batt_call_e_proc_Proc_exec(arena, proc, l_argv, __FILE__, __LINE__);
            if (l_out.exit_code != INT64_C(0)) {
                return (batt_m_batt_lang__manifest_FlagsResult){ .tag = batt_m_batt_lang__manifest_FlagsResult_tag_Err, .data = { .Err = batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, BATT_TEXT(""), INT64_C(0), INT64_C(0), __FILE__, __LINE__), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("pkg-config --libs "), pkg, BATT_TEXT(" failed: "), batt_m_util__strbuf_text_trim(arena, l_out.err) }, 4)) } };
            }
            ldflags = batt_m_batt_lang__manifest_concat_text_slices(arena, ldflags, batt_m_batt_lang__manifest_split_fields(arena, l_out.out));
        }
    }
    cflags = batt_m_batt_lang__manifest_concat_text_slices(arena, cflags, cfg.cflags);
    ldflags = batt_m_batt_lang__manifest_concat_text_slices(arena, ldflags, cfg.ldflags);
    return (batt_m_batt_lang__manifest_FlagsResult){ .tag = batt_m_batt_lang__manifest_FlagsResult_tag_Ok, .data = { .Ok = (batt_m_batt_lang__manifest_ResolvedFlags){ .cflags = cflags, .ldflags = ldflags } } };
}

static bool batt_m_project_fn_is_pure_source_name(batt_arena *, batt_text name) {
    return ((((((batt_text_ends_with(name, BATT_TEXT(".bt")) && !batt_text_ends_with(name, BATT_TEXT(".test.bt"))) && !batt_text_ends_with(name, BATT_TEXT(".h.bt"))) && !batt_text_ends_with(name, BATT_TEXT(".ph.bt"))) && !batt_text_ends_with(name, BATT_TEXT(".p.bt"))) && !batt_text_ends_with(name, BATT_TEXT(".platform.bt"))) && !batt_text_ends_with(name, BATT_TEXT(".effect.bt")));
}

static void batt_m_project_fn_scan_dir_modules(batt_arena *arena, batt_fs_Fs *fs, batt_text dir, batt_m_util__list__T_batt_lang__loader_ModuleSource_List *out) {
    batt_fs_PathKind _batt_m_43 = batt_fs_Fs_stat(arena, fs, dir);
    if (_batt_m_43 != batt_fs_PathKind_Dir) {
        return;
    }
    batt_fs_DirListResult _batt_m_44 = batt_fs_Fs_list_dir(arena, fs, dir);
    if (_batt_m_44.tag != batt_fs_DirListResult_tag_Ok) {
        return;
    }
    batt_slice_text entries = _batt_m_44.data.Ok;
    batt_m_batt_lang__loader_SourceEntry empty_ent = (batt_m_batt_lang__loader_SourceEntry){ .path = BATT_TEXT(""), .content = BATT_TEXT("") };
    {
        batt_slice_text _batt_it_45 = entries;
        for (size_t _batt_i_45 = 0; _batt_i_45 < _batt_it_45.len; _batt_i_45++) {
            batt_text ent_name = _batt_it_45.ptr[_batt_i_45];
            bool is_ph = batt_text_ends_with(ent_name, BATT_TEXT(".ph.bt"));
            bool is_h = (!is_ph && batt_text_ends_with(ent_name, BATT_TEXT(".h.bt")));
            if (is_h || is_ph) {
                batt_text bh_path = batt_m_util__strbuf_path_join(arena, dir, ent_name);
                {
                    batt_fs_PathKind _batt_m_46 = batt_fs_Fs_stat(arena, fs, bh_path);
                    if (_batt_m_46 == batt_fs_PathKind_File) {
                        batt_fs_ReadResult _batt_m_47 = batt_fs_Fs_read_file(arena, fs, bh_path);
                        if (_batt_m_47.tag != batt_fs_ReadResult_tag_Ok) {
                            continue;
                        }
                        batt_text bh_src = _batt_m_47.data.Ok;
                        int64_t ext_len = INT64_C(5);
                        batt_text impl_ext = BATT_TEXT(".bt");
                        if (is_ph) {
                            ext_len = INT64_C(6);
                            impl_ext = BATT_TEXT(".p.bt");
                        }
                        batt_text mod_name = batt_text_sub(ent_name, INT64_C(0), true, batt_sub_i64(batt_text_len(ent_name), ext_len));
                        batt_text impl_path = batt_m_util__strbuf_path_join(arena, dir, batt_text_join(arena, (const batt_text[]){ mod_name, impl_ext }, 2));
                        batt_m_util__list__T_batt_lang__loader_SourceEntry_List impl_files = _batt_call_fn_batt_m_util__list__T_batt_lang__loader_SourceEntry_make(arena, INT64_C(4), empty_ent, __FILE__, __LINE__);
                        bool has_impl = false;
                        bool impl_is_dir = false;
                        {
                            batt_fs_PathKind _batt_m_48 = batt_fs_Fs_stat(arena, fs, impl_path);
                            switch (_batt_m_48) {
                            case batt_fs_PathKind_File: {
                                {
                                    batt_fs_ReadResult _batt_m_49 = batt_fs_Fs_read_file(arena, fs, impl_path);
                                    if (_batt_m_49.tag == batt_fs_ReadResult_tag_Ok) {
                                        batt_text src = _batt_m_49.data.Ok;
                                        has_impl = true;
                                        batt_m_util__list__T_batt_lang__loader_SourceEntry_List_push(arena, &impl_files, (batt_m_batt_lang__loader_SourceEntry){ .path = impl_path, .content = src });
                                    }
                                }
                                break;
                            }
                            case batt_fs_PathKind_Dir: {
                                {
                                    batt_fs_DirListResult _batt_m_50 = batt_fs_Fs_list_dir(arena, fs, impl_path);
                                    if (_batt_m_50.tag == batt_fs_DirListResult_tag_Ok) {
                                        batt_slice_text sub_entries = _batt_m_50.data.Ok;
                                        has_impl = true;
                                        impl_is_dir = true;
                                        {
                                            batt_slice_text _batt_it_51 = sub_entries;
                                            for (size_t _batt_i_51 = 0; _batt_i_51 < _batt_it_51.len; _batt_i_51++) {
                                                batt_text sub_name = _batt_it_51.ptr[_batt_i_51];
                                                if (batt_m_project_fn_is_pure_source_name(arena, sub_name) || (is_ph && batt_text_ends_with(sub_name, BATT_TEXT(".p.bt")))) {
                                                    batt_text fp = batt_m_util__strbuf_path_join(arena, impl_path, sub_name);
                                                    {
                                                        batt_fs_PathKind _batt_m_52 = batt_fs_Fs_stat(arena, fs, fp);
                                                        if (_batt_m_52 == batt_fs_PathKind_File) {
                                                            {
                                                                batt_fs_ReadResult _batt_m_53 = batt_fs_Fs_read_file(arena, fs, fp);
                                                                if (_batt_m_53.tag == batt_fs_ReadResult_tag_Ok) {
                                                                    batt_text src = _batt_m_53.data.Ok;
                                                                    batt_m_util__list__T_batt_lang__loader_SourceEntry_List_push(arena, &impl_files, (batt_m_batt_lang__loader_SourceEntry){ .path = fp, .content = src });
                                                                }
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                                break;
                            }
                            case batt_fs_PathKind_Missing:
                            case batt_fs_PathKind_Other: {
                                break;
                            }
                            }
                        }
                        batt_m_util__list__T_batt_lang__loader_ModuleSource_List_push(arena, out, (batt_m_batt_lang__loader_ModuleSource){ .pkg_dir = dir, .mod_name = mod_name, .bh_path = bh_path, .bh_src = bh_src, .has_impl = has_impl, .impl_is_dir = impl_is_dir, .impl_path = impl_path, .impl_files = batt_m_util__list__T_batt_lang__loader_SourceEntry_List_slice(arena, &impl_files) });
                    }
                }
            }
        }
    }
}

static batt_slice_m_batt_lang__loader_ModuleSource batt_m_project_fn_collect_graph_module_sources(batt_arena *arena, batt_fs_Fs *fs, const batt_m_batt_lang__manifest_PackageGraph *graph) {
    batt_slice_m_batt_lang__loader_SourceEntry empty_se = ((batt_slice_m_batt_lang__loader_SourceEntry){ .ptr = nullptr, .len = 0 });
    batt_m_batt_lang__loader_ModuleSource dummy_ms = (batt_m_batt_lang__loader_ModuleSource){ .pkg_dir = BATT_TEXT(""), .mod_name = BATT_TEXT(""), .bh_path = BATT_TEXT(""), .bh_src = BATT_TEXT(""), .has_impl = false, .impl_is_dir = false, .impl_path = BATT_TEXT(""), .impl_files = empty_se };
    batt_m_util__list__T_batt_lang__loader_ModuleSource_List *out = _batt_new_m_util__list__T_batt_lang__loader_ModuleSource_List(arena, _batt_call_fn_batt_m_util__list__T_batt_lang__loader_ModuleSource_make(arena, INT64_C(32), dummy_ms, __FILE__, __LINE__));
    batt_m_batt_lang__manifest_Manifest root_m = batt_m_batt_lang__manifest_PackageGraph_root(arena, graph);
    batt_m_project_fn_scan_dir_modules(arena, fs, root_m.dir, out);
    {
        batt_slice_m_batt_lang__manifest_Manifest _batt_it_54 = batt_m_batt_lang__manifest_PackageGraph_packages(arena, graph);
        for (size_t _batt_i_54 = 0; _batt_i_54 < _batt_it_54.len; _batt_i_54++) {
            batt_m_batt_lang__manifest_Manifest pkg = _batt_it_54.ptr[_batt_i_54];
            batt_m_project_fn_scan_dir_modules(arena, fs, pkg.dir, out);
            {
                batt_m_batt_lang__manifest_PackageKind _batt_m_55 = pkg.kind;
                if (_batt_m_55.tag == batt_m_batt_lang__manifest_PackageKind_tag_Platform) {
                    batt_m_project_fn_scan_dir_modules(arena, fs, batt_m_batt_lang__manifest_modules_dir(arena, pkg), out);
                }
            }
        }
    }
    return batt_m_util__list__T_batt_lang__loader_ModuleSource_List_slice(arena, out);
}

static void batt_m_project_fn_collect_test_files_in_dir(batt_arena *arena, batt_fs_Fs *fs, batt_text dir, bool in_root, batt_m_util__list__T_text_List *out_paths, batt_m_util__list__T_text_List *out_names, batt_m_util__list__T_text_List *out_in_root) {
    batt_fs_PathKind _batt_m_56 = batt_fs_Fs_stat(arena, fs, dir);
    if (_batt_m_56 != batt_fs_PathKind_Dir) {
        return;
    }
    batt_fs_DirListResult _batt_m_57 = batt_fs_Fs_list_dir(arena, fs, dir);
    if (_batt_m_57.tag != batt_fs_DirListResult_tag_Ok) {
        return;
    }
    batt_slice_text entries = _batt_m_57.data.Ok;
    {
        batt_slice_text _batt_it_58 = entries;
        for (size_t _batt_i_58 = 0; _batt_i_58 < _batt_it_58.len; _batt_i_58++) {
            batt_text ent_name = _batt_it_58.ptr[_batt_i_58];
            if (batt_text_ends_with(ent_name, BATT_TEXT(".test.bt"))) {
                batt_text fp = batt_m_util__strbuf_path_join(arena, dir, ent_name);
                {
                    batt_fs_PathKind _batt_m_59 = batt_fs_Fs_stat(arena, fs, fp);
                    if (_batt_m_59 == batt_fs_PathKind_File) {
                        batt_m_util__list__T_text_List_push(arena, out_paths, fp);
                        batt_m_util__list__T_text_List_push(arena, out_names, ent_name);
                        if (in_root) {
                            batt_m_util__list__T_text_List_push(arena, out_in_root, BATT_TEXT("1"));
                        } else {
                            batt_m_util__list__T_text_List_push(arena, out_in_root, BATT_TEXT("0"));
                        }
                    }
                }
            }
        }
    }
}

static batt_slice_m_batt_lang__loader_SourceEntry batt_m_project_fn_append_source_entry(batt_arena *arena, batt_slice_m_batt_lang__loader_SourceEntry entries, batt_m_batt_lang__loader_SourceEntry extra) {
    int64_t n = (int64_t)entries.len;
    batt_mut_slice_m_batt_lang__loader_SourceEntry out = _batt_new_slice_fill_m_batt_lang__loader_SourceEntry(arena, extra, batt_add_i64(n, INT64_C(1)), __FILE__, __LINE__);
    {
        batt_slice_m_batt_lang__loader_SourceEntry _batt_it_60 = entries;
        for (size_t _batt_i_60 = 0; _batt_i_60 < _batt_it_60.len; _batt_i_60++) {
            int64_t i = (int64_t)_batt_i_60;
            batt_m_batt_lang__loader_SourceEntry e = _batt_it_60.ptr[_batt_i_60];
            _batt_mut_slice_set_m_batt_lang__loader_SourceEntry(out, i, e, __FILE__, __LINE__);
        }
    }
    _batt_mut_slice_set_m_batt_lang__loader_SourceEntry(out, n, extra, __FILE__, __LINE__);
    return _batt_as_ro_slice_m_batt_lang__loader_SourceEntry(out);
}
