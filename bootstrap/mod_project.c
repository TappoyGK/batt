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
BATT_DECLARE_SLICE(m_project_GraphBuilder, batt_m_project_GraphBuilder)
struct batt_m_project_GraphBuilder {
    batt_m_util__list__T_text_List visiting;
    batt_m_util__list__T_batt_lang__manifest_Manifest_List pkgs;
    bool has_err;
    batt_m_util__diag_Diag err;
};

#ifndef _BATT_OPT_i64
#define _BATT_OPT_i64
typedef struct batt_opt_i64 { bool ok; int64_t value; } batt_opt_i64;
#endif

#ifndef _BATT_OP_get_m_batt_lang__manifest_Manifest
#define _BATT_OP_get_m_batt_lang__manifest_Manifest
BATT_DEFINE_SLICE_GET(m_batt_lang__manifest_Manifest, batt_m_batt_lang__manifest_Manifest)
#endif
#ifndef _BATT_OP_new_cap_m_batt_lang__loader_ModuleSource
#define _BATT_OP_new_cap_m_batt_lang__loader_ModuleSource
BATT_DEFINE_NEW_SLICE_CAP(m_batt_lang__loader_ModuleSource, batt_m_batt_lang__loader_ModuleSource)
#endif
#ifndef _BATT_OP_mut_push_m_batt_lang__loader_ModuleSource
#define _BATT_OP_mut_push_m_batt_lang__loader_ModuleSource
BATT_DEFINE_MUT_SLICE_PUSH(m_batt_lang__loader_ModuleSource, batt_m_batt_lang__loader_ModuleSource)
#endif
#ifndef _BATT_OP_new_empty_m_batt_lang__ast_UseTypeArg
#define _BATT_OP_new_empty_m_batt_lang__ast_UseTypeArg
BATT_DEFINE_NEW_SLICE_EMPTY(m_batt_lang__ast_UseTypeArg, batt_m_batt_lang__ast_UseTypeArg)
#endif
#ifndef _BATT_OP_as_ro_m_batt_lang__ast_UseTypeArg
#define _BATT_OP_as_ro_m_batt_lang__ast_UseTypeArg
BATT_DEFINE_SLICE_AS_RO(m_batt_lang__ast_UseTypeArg, batt_m_batt_lang__ast_UseTypeArg)
#endif
#ifndef _BATT_OP_mut_get_m_batt_lang__loader_ModuleSource
#define _BATT_OP_mut_get_m_batt_lang__loader_ModuleSource
BATT_DEFINE_MUT_SLICE_GET(m_batt_lang__loader_ModuleSource, batt_m_batt_lang__loader_ModuleSource)
#endif
#ifndef _BATT_OP_mut_set_m_batt_lang__loader_ModuleSource
#define _BATT_OP_mut_set_m_batt_lang__loader_ModuleSource
BATT_DEFINE_MUT_SLICE_SET(m_batt_lang__loader_ModuleSource, batt_m_batt_lang__loader_ModuleSource)
#endif
#ifndef _BATT_OP_new_copy_m_batt_lang__loader_SourceEntry
#define _BATT_OP_new_copy_m_batt_lang__loader_SourceEntry
BATT_DEFINE_NEW_SLICE_COPY(m_batt_lang__loader_SourceEntry, batt_m_batt_lang__loader_SourceEntry)
#endif
#ifndef _BATT_OP_as_ro_m_batt_lang__loader_SourceEntry
#define _BATT_OP_as_ro_m_batt_lang__loader_SourceEntry
BATT_DEFINE_SLICE_AS_RO(m_batt_lang__loader_SourceEntry, batt_m_batt_lang__loader_SourceEntry)
#endif
#ifndef _BATT_OP_new_empty_m_batt_lang__ast_RefinedTypeDecl
#define _BATT_OP_new_empty_m_batt_lang__ast_RefinedTypeDecl
BATT_DEFINE_NEW_SLICE_EMPTY(m_batt_lang__ast_RefinedTypeDecl, batt_m_batt_lang__ast_RefinedTypeDecl)
#endif
#ifndef _BATT_OP_as_ro_m_batt_lang__ast_RefinedTypeDecl
#define _BATT_OP_as_ro_m_batt_lang__ast_RefinedTypeDecl
BATT_DEFINE_SLICE_AS_RO(m_batt_lang__ast_RefinedTypeDecl, batt_m_batt_lang__ast_RefinedTypeDecl)
#endif
#ifndef _BATT_OP_new_empty_m_batt_lang__ast_FnShapeDecl
#define _BATT_OP_new_empty_m_batt_lang__ast_FnShapeDecl
BATT_DEFINE_NEW_SLICE_EMPTY(m_batt_lang__ast_FnShapeDecl, batt_m_batt_lang__ast_FnShapeDecl)
#endif
#ifndef _BATT_OP_as_ro_m_batt_lang__ast_FnShapeDecl
#define _BATT_OP_as_ro_m_batt_lang__ast_FnShapeDecl
BATT_DEFINE_SLICE_AS_RO(m_batt_lang__ast_FnShapeDecl, batt_m_batt_lang__ast_FnShapeDecl)
#endif
#ifndef _BATT_OP_new_empty_m_batt_lang__ast_StructDecl
#define _BATT_OP_new_empty_m_batt_lang__ast_StructDecl
BATT_DEFINE_NEW_SLICE_EMPTY(m_batt_lang__ast_StructDecl, batt_m_batt_lang__ast_StructDecl)
#endif
#ifndef _BATT_OP_as_ro_m_batt_lang__ast_StructDecl
#define _BATT_OP_as_ro_m_batt_lang__ast_StructDecl
BATT_DEFINE_SLICE_AS_RO(m_batt_lang__ast_StructDecl, batt_m_batt_lang__ast_StructDecl)
#endif
#ifndef _BATT_OP_new_empty_m_batt_lang__ast_EnumDecl
#define _BATT_OP_new_empty_m_batt_lang__ast_EnumDecl
BATT_DEFINE_NEW_SLICE_EMPTY(m_batt_lang__ast_EnumDecl, batt_m_batt_lang__ast_EnumDecl)
#endif
#ifndef _BATT_OP_as_ro_m_batt_lang__ast_EnumDecl
#define _BATT_OP_as_ro_m_batt_lang__ast_EnumDecl
BATT_DEFINE_SLICE_AS_RO(m_batt_lang__ast_EnumDecl, batt_m_batt_lang__ast_EnumDecl)
#endif
#ifndef _BATT_OP_new_empty_m_batt_lang__ast_FuncDecl
#define _BATT_OP_new_empty_m_batt_lang__ast_FuncDecl
BATT_DEFINE_NEW_SLICE_EMPTY(m_batt_lang__ast_FuncDecl, batt_m_batt_lang__ast_FuncDecl)
#endif
#ifndef _BATT_OP_as_ro_m_batt_lang__ast_FuncDecl
#define _BATT_OP_as_ro_m_batt_lang__ast_FuncDecl
BATT_DEFINE_SLICE_AS_RO(m_batt_lang__ast_FuncDecl, batt_m_batt_lang__ast_FuncDecl)
#endif
#ifndef _BATT_OP_new_empty_m_batt_lang__ast_TestDecl
#define _BATT_OP_new_empty_m_batt_lang__ast_TestDecl
BATT_DEFINE_NEW_SLICE_EMPTY(m_batt_lang__ast_TestDecl, batt_m_batt_lang__ast_TestDecl)
#endif
#ifndef _BATT_OP_as_ro_m_batt_lang__ast_TestDecl
#define _BATT_OP_as_ro_m_batt_lang__ast_TestDecl
BATT_DEFINE_SLICE_AS_RO(m_batt_lang__ast_TestDecl, batt_m_batt_lang__ast_TestDecl)
#endif
#ifndef _BATT_OP_new_empty_m_batt_lang__ast_UseDecl
#define _BATT_OP_new_empty_m_batt_lang__ast_UseDecl
BATT_DEFINE_NEW_SLICE_EMPTY(m_batt_lang__ast_UseDecl, batt_m_batt_lang__ast_UseDecl)
#endif
#ifndef _BATT_OP_as_ro_m_batt_lang__ast_UseDecl
#define _BATT_OP_as_ro_m_batt_lang__ast_UseDecl
BATT_DEFINE_SLICE_AS_RO(m_batt_lang__ast_UseDecl, batt_m_batt_lang__ast_UseDecl)
#endif
#ifndef _BATT_OP_new_empty_m_batt_lang__ast_EntryDecl
#define _BATT_OP_new_empty_m_batt_lang__ast_EntryDecl
BATT_DEFINE_NEW_SLICE_EMPTY(m_batt_lang__ast_EntryDecl, batt_m_batt_lang__ast_EntryDecl)
#endif
#ifndef _BATT_OP_as_ro_m_batt_lang__ast_EntryDecl
#define _BATT_OP_as_ro_m_batt_lang__ast_EntryDecl
BATT_DEFINE_SLICE_AS_RO(m_batt_lang__ast_EntryDecl, batt_m_batt_lang__ast_EntryDecl)
#endif
#ifndef _BATT_OP_new_empty_m_batt_lang__loader_LoadedEffect
#define _BATT_OP_new_empty_m_batt_lang__loader_LoadedEffect
BATT_DEFINE_NEW_SLICE_EMPTY(m_batt_lang__loader_LoadedEffect, batt_m_batt_lang__loader_LoadedEffect)
#endif
#ifndef _BATT_OP_as_ro_m_batt_lang__loader_LoadedEffect
#define _BATT_OP_as_ro_m_batt_lang__loader_LoadedEffect
BATT_DEFINE_SLICE_AS_RO(m_batt_lang__loader_LoadedEffect, batt_m_batt_lang__loader_LoadedEffect)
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

static bool batt_m_project_fn_contains_str(batt_arena *arena, batt_slice_text arr, batt_text s);
static batt_opt_i64 batt_m_project_fn_find_manifest_idx(batt_arena *arena, batt_slice_m_batt_lang__manifest_Manifest pkgs, batt_text name);
static batt_m_batt_lang__manifest_ManifestResult batt_m_project_fn_load_manifest_io(batt_arena *arena, batt_fs_Fs *fs, batt_text target);
static void batt_m_project_fn_load_dep_rec(batt_arena *arena, batt_fs_Fs *fs, batt_m_project_GraphBuilder *gb, batt_text dep_name, batt_text dep_dir);
static batt_m_batt_lang__manifest_FlagsResult batt_m_project_fn_resolve_build_flags_io(batt_arena *arena, batt_proc_Proc *proc, batt_m_batt_lang__manifest_Manifest m, batt_text os_name);
static bool batt_m_project_fn_is_pure_source_name(batt_arena *arena, batt_text name);
static void batt_m_project_fn_scan_dir_modules(batt_arena *arena, batt_fs_Fs *fs, batt_text dir, batt_m_util__list__T_batt_lang__loader_ModuleSource_List *out);
static batt_slice_m_batt_lang__loader_ModuleSource batt_m_project_fn_collect_graph_module_sources(batt_arena *arena, batt_fs_Fs *fs, const batt_m_batt_lang__manifest_PackageGraph *graph);
static void batt_m_project_fn_collect_test_files_in_dir(batt_arena *arena, batt_fs_Fs *fs, batt_text dir, bool in_root, batt_m_util__list__T_text_List *out_paths, batt_m_util__list__T_text_List *out_names, batt_m_util__list__T_text_List *out_in_root);
static batt_slice_m_batt_lang__loader_SourceEntry batt_m_project_fn_append_source_entry(batt_arena *arena, batt_slice_m_batt_lang__loader_SourceEntry entries, batt_m_batt_lang__loader_SourceEntry extra);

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
    batt_m_project_GraphBuilder *gb = _batt_new_m_project_GraphBuilder(arena, (batt_m_project_GraphBuilder){ .visiting = batt_m_util__list__T_text_make(arena), .pkgs = batt_m_util__list__T_batt_lang__manifest_Manifest_make(arena), .has_err = false, .err = batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, BATT_TEXT(""), INT64_C(0), INT64_C(0), __FILE__, __LINE__), BATT_TEXT("")) });
    batt_m_util__list__T_text_List_push(arena, &gb->visiting, root.name);
    {
        batt_slice_m_batt_lang__manifest_DepEntry _batt_it_1 = root.deps;
        for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
            batt_m_batt_lang__manifest_DepEntry d = _batt_it_1->ptr[_batt_i_1];
            batt_m_project_fn_load_dep_rec(arena, fs, gb, d.name, batt_m_util__strbuf_path_join(arena, root.dir, d.path));
            if (gb->has_err) {
                return (batt_m_batt_lang__manifest_GraphResult){ .tag = batt_m_batt_lang__manifest_GraphResult_tag_Err, .data = { .Err = gb->err } };
            }
        }
    }
    return batt_m_batt_lang__manifest_build_graph(arena, root, batt_m_util__list__T_batt_lang__manifest_Manifest_List_slice(arena, &gb->pkgs));
}

batt_m_batt_lang__manifest_FlagsResult batt_m_project_resolve_graph_build_flags_io(batt_arena *arena, batt_proc_Proc *proc, const batt_m_batt_lang__manifest_PackageGraph *g, batt_text os_name) {
    batt_slice_text cflags = _batt_as_ro_slice_text(_batt_new_slice_empty_text(arena));
    batt_slice_text ldflags = _batt_as_ro_slice_text(_batt_new_slice_empty_text(arena));
    {
        batt_slice_m_batt_lang__manifest_Manifest _batt_it_0 = batt_m_batt_lang__manifest_PackageGraph_packages(arena, g);
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__manifest_Manifest pkg = _batt_it_0->ptr[_batt_i_0];
            batt_m_batt_lang__manifest_FlagsResult _batt_m_1 = batt_m_project_fn_resolve_build_flags_io(arena, proc, pkg, os_name);
            if (_batt_m_1.tag != batt_m_batt_lang__manifest_FlagsResult_tag_Ok) {
                return _batt_m_1;
            }
            batt_m_batt_lang__manifest_ResolvedFlags rf = _batt_m_1.data.Ok;
            cflags = batt_m_batt_lang__manifest_concat_text_slices(arena, cflags, rf.cflags);
            ldflags = batt_m_batt_lang__manifest_concat_text_slices(arena, ldflags, rf.ldflags);
        }
    }
    batt_m_batt_lang__manifest_FlagsResult _batt_m_2 = batt_m_project_fn_resolve_build_flags_io(arena, proc, batt_m_batt_lang__manifest_PackageGraph_root(arena, g), os_name);
    if (_batt_m_2.tag != batt_m_batt_lang__manifest_FlagsResult_tag_Ok) {
        return _batt_m_2;
    }
    batt_m_batt_lang__manifest_ResolvedFlags rf_root = _batt_m_2.data.Ok;
    cflags = batt_m_batt_lang__manifest_concat_text_slices(arena, cflags, rf_root.cflags);
    ldflags = batt_m_batt_lang__manifest_concat_text_slices(arena, ldflags, rf_root.ldflags);
    return (batt_m_batt_lang__manifest_FlagsResult){ .tag = batt_m_batt_lang__manifest_FlagsResult_tag_Ok, .data = { .Ok = (batt_m_batt_lang__manifest_ResolvedFlags){ .cflags = cflags, .ldflags = ldflags } } };
}

batt_m_project_LoadEffectsResult batt_m_project_load_platform_effects(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, const batt_m_batt_lang__manifest_PackageGraph *graph, batt_m_batt_lang__ast_PlatformFile pf) {
    batt_m_util__list__T_batt_lang__loader_LoadedEffect_List out = batt_m_util__list__T_batt_lang__loader_LoadedEffect_make(arena);
    batt_m_batt_lang__manifest_Manifest plat_m = _batt_call_fn_batt_m_batt_lang__manifest_PackageGraph_plat(arena, graph, __FILE__, __LINE__);
    batt_slice_m_batt_lang__manifest_Manifest pkgs = batt_m_batt_lang__manifest_PackageGraph_packages(arena, graph);
    {
        batt_slice_m_batt_lang__ast_UseDecl _batt_it_0 = pf.uses;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__ast_UseDecl u = _batt_it_0->ptr[_batt_i_0];
            bool has_dep = false;
            {
                batt_slice_m_batt_lang__manifest_DepEntry _batt_it_1 = plat_m.deps;
                for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
                    batt_m_batt_lang__manifest_DepEntry dep = _batt_it_1->ptr[_batt_i_1];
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
            batt_opt_i64 _batt_m_2 = batt_m_batt_lang__manifest_PackageGraph_find_pkg(arena, graph, u.name);
            if (!_batt_m_2.ok) {
                batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, batt_m_util__diag_make(arena, u.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("effect package '"), u.name, BATT_TEXT("' not found") }, 3))));
                return ((batt_m_project_LoadEffectsResult){ .tag = batt_m_project_LoadEffectsResult_tag_Err });
            }
            int64_t pidx = _batt_m_2.value;
            batt_m_batt_lang__manifest_Manifest epkg = _batt_slice_get_m_batt_lang__manifest_Manifest(pkgs, pidx, __FILE__, __LINE__);
            batt_m_batt_lang__manifest_PackageKind _batt_m_3 = epkg.kind;
            if (_batt_m_3.tag != batt_m_batt_lang__manifest_PackageKind_tag_Effect) {
                batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, batt_m_util__diag_make(arena, u.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("dependency '"), u.name, BATT_TEXT("' is not an effect package (expected package.kind = \"effect\")") }, 3))));
                return ((batt_m_project_LoadEffectsResult){ .tag = batt_m_project_LoadEffectsResult_tag_Err });
            }
            batt_text epath = batt_m_batt_lang__manifest_def_path(arena, epkg);
            batt_fs_ReadResult _batt_m_4 = batt_fs_Fs_read_file(arena, fs, epath);
            if (_batt_m_4.tag != batt_fs_ReadResult_tag_Ok) {
                if (_batt_m_4.tag == batt_fs_ReadResult_tag_NotFound) {
                    batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, epath, INT64_C(0), INT64_C(0), __FILE__, __LINE__), BATT_TEXT("effect .effect.bt file not found"))));
                    return ((batt_m_project_LoadEffectsResult){ .tag = batt_m_project_LoadEffectsResult_tag_Err });
                }
                batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, epath, INT64_C(0), INT64_C(0), __FILE__, __LINE__), BATT_TEXT("failed to read effect .effect.bt file"))));
                return ((batt_m_project_LoadEffectsResult){ .tag = batt_m_project_LoadEffectsResult_tag_Err });
            }
            batt_text esrc = _batt_m_4.data.Ok;
            batt_m_batt_lang__parser_ParseEffectResult _batt_m_5 = batt_m_batt_lang__parser_parse_effect(arena, epath, esrc);
            if (_batt_m_5.tag != batt_m_batt_lang__parser_ParseEffectResult_tag_Ok) {
                batt_m_util__diag_Diag d = _batt_m_5.data.Err;
                batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, d));
                return ((batt_m_project_LoadEffectsResult){ .tag = batt_m_project_LoadEffectsResult_tag_Err });
            }
            batt_m_batt_lang__ast_EffectFile ef = _batt_m_5.data.Ok;
            batt_m_util__list__T_batt_lang__loader_LoadedEffect_List_push(arena, &out, (batt_m_batt_lang__loader_LoadedEffect){ .pkg_name = epkg.name, .alias = u.alias, .file = ef });
        }
    }
    return (batt_m_project_LoadEffectsResult){ .tag = batt_m_project_LoadEffectsResult_tag_Ok, .data = { .Ok = batt_m_util__list__T_batt_lang__loader_LoadedEffect_List_slice(arena, &out) } };
}

batt_m_project_LoadAppResult batt_m_project_load_app_from_graph(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, const batt_m_batt_lang__manifest_PackageGraph *graph) {
    batt_m_batt_lang__manifest_Manifest root_m = batt_m_batt_lang__manifest_PackageGraph_root(arena, graph);
    batt_m_batt_lang__manifest_PackageKind _batt_m_0 = root_m.kind;
    if (_batt_m_0.tag != batt_m_batt_lang__manifest_PackageKind_tag_App) {
        batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, batt_m_util__strbuf_path_join(arena, root_m.dir, BATT_TEXT("batt.toml")), INT64_C(0), INT64_C(0), __FILE__, __LINE__), BATT_TEXT("expected package.kind = \"app\""))));
        return ((batt_m_project_LoadAppResult){ .tag = batt_m_project_LoadAppResult_tag_Err });
    }
    batt_m_batt_lang__manifest_Manifest plat_m = _batt_call_fn_batt_m_batt_lang__manifest_PackageGraph_plat(arena, graph, __FILE__, __LINE__);
    batt_text main_path = batt_m_batt_lang__manifest_entry_path(arena, root_m);
    batt_fs_ReadResult _batt_m_1 = batt_fs_Fs_read_file(arena, fs, main_path);
    if (_batt_m_1.tag != batt_fs_ReadResult_tag_Ok) {
        if (_batt_m_1.tag == batt_fs_ReadResult_tag_NotFound) {
            batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, main_path, INT64_C(0), INT64_C(0), __FILE__, __LINE__), BATT_TEXT("entry file not found"))));
            return ((batt_m_project_LoadAppResult){ .tag = batt_m_project_LoadAppResult_tag_Err });
        }
        batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, main_path, INT64_C(0), INT64_C(0), __FILE__, __LINE__), BATT_TEXT("failed to read entry file"))));
        return ((batt_m_project_LoadAppResult){ .tag = batt_m_project_LoadAppResult_tag_Err });
    }
    batt_text content = _batt_m_1.data.Ok;
    batt_m_batt_lang__parser_ParseSourceResult _batt_m_2 = batt_m_batt_lang__parser_parse_source(arena, main_path, content);
    if (_batt_m_2.tag != batt_m_batt_lang__parser_ParseSourceResult_tag_Ok) {
        batt_m_util__diag_Diag d = _batt_m_2.data.Err;
        batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, d));
        return ((batt_m_project_LoadAppResult){ .tag = batt_m_project_LoadAppResult_tag_Err });
    }
    batt_m_batt_lang__ast_SourceFile sf = _batt_m_2.data.Ok;
    if (!batt_text_is_empty(sf.platform_name) && !batt_text_eq(sf.platform_name, plat_m.name)) {
        batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, batt_m_util__diag_make(arena, sf.platform_pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("file declares platform '"), sf.platform_name, BATT_TEXT("', expected '"), plat_m.name, BATT_TEXT("' from batt.toml") }, 5))));
        return ((batt_m_project_LoadAppResult){ .tag = batt_m_project_LoadAppResult_tag_Err });
    }
    batt_text bp_p = batt_m_batt_lang__manifest_def_path(arena, plat_m);
    batt_fs_ReadResult _batt_m_3 = batt_fs_Fs_read_file(arena, fs, bp_p);
    if (_batt_m_3.tag != batt_fs_ReadResult_tag_Ok) {
        if (_batt_m_3.tag == batt_fs_ReadResult_tag_NotFound) {
            batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, bp_p, INT64_C(0), INT64_C(0), __FILE__, __LINE__), BATT_TEXT("platform .platform.bt file not found"))));
            return ((batt_m_project_LoadAppResult){ .tag = batt_m_project_LoadAppResult_tag_Err });
        }
        batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, bp_p, INT64_C(0), INT64_C(0), __FILE__, __LINE__), BATT_TEXT("failed to read platform .platform.bt file"))));
        return ((batt_m_project_LoadAppResult){ .tag = batt_m_project_LoadAppResult_tag_Err });
    }
    batt_text bp_src = _batt_m_3.data.Ok;
    batt_m_batt_lang__parser_ParsePlatformResult _batt_m_4 = batt_m_batt_lang__parser_parse_platform(arena, bp_p, bp_src);
    if (_batt_m_4.tag != batt_m_batt_lang__parser_ParsePlatformResult_tag_Ok) {
        batt_m_util__diag_Diag d = _batt_m_4.data.Err;
        batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, d));
        return ((batt_m_project_LoadAppResult){ .tag = batt_m_project_LoadAppResult_tag_Err });
    }
    batt_m_batt_lang__ast_PlatformFile pf = _batt_m_4.data.Ok;
    batt_m_project_LoadEffectsResult _batt_m_5 = batt_m_project_load_platform_effects(arena, cli, fs, graph, pf);
    if (_batt_m_5.tag != batt_m_project_LoadEffectsResult_tag_Ok) {
        return (batt_m_project_LoadAppResult){ .tag = batt_m_project_LoadAppResult_tag_Err };
    }
    batt_slice_m_batt_lang__loader_LoadedEffect effects = _batt_m_5.data.Ok;
    batt_slice_m_batt_lang__loader_ModuleSource mod_sources = batt_m_project_fn_collect_graph_module_sources(arena, fs, graph);
    batt_m_batt_lang__loader_LoadResult _batt_m_6 = batt_m_batt_lang__loader_load(arena, sf, graph, mod_sources);
    if (_batt_m_6.tag != batt_m_batt_lang__loader_LoadResult_tag_Ok) {
        batt_m_util__diag_Diag d = _batt_m_6.data.Err;
        batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, d));
        return ((batt_m_project_LoadAppResult){ .tag = batt_m_project_LoadAppResult_tag_Err });
    }
    batt_slice_m_batt_lang__loader_Module mods = _batt_m_6.data.Ok;
    batt_m_batt_lang__loader_EmbedSpecResult _batt_m_7 = batt_m_batt_lang__loader_collect_embed_specs(arena, sf, mods, root_m.dir);
    if (_batt_m_7.tag != batt_m_batt_lang__loader_EmbedSpecResult_tag_Ok) {
        batt_m_util__diag_Diag d = _batt_m_7.data.Err;
        batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, d));
        return ((batt_m_project_LoadAppResult){ .tag = batt_m_project_LoadAppResult_tag_Err });
    }
    batt_slice_m_batt_lang__loader_EmbedSpec specs = _batt_m_7.data.Ok;
    batt_m_util__list__T_batt_lang__loader_EmbedAsset_List emb_list = batt_m_util__list__T_batt_lang__loader_EmbedAsset_make(arena);
    {
        batt_slice_m_batt_lang__loader_EmbedSpec _batt_it_8 = specs;
        for (size_t _batt_i_8 = 0; _batt_i_8 < _batt_it_8->len; _batt_i_8++) {
            int64_t idx = (int64_t)_batt_i_8;
            batt_m_batt_lang__loader_EmbedSpec spec = _batt_it_8->ptr[_batt_i_8];
            batt_text full_path = batt_m_util__strbuf_path_join(arena, spec.pkg_dir, spec.rel_path);
            batt_fs_ReadResult _batt_m_9 = batt_fs_Fs_read_file(arena, fs, full_path);
            if (_batt_m_9.tag != batt_fs_ReadResult_tag_Ok) {
                if (_batt_m_9.tag == batt_fs_ReadResult_tag_NotFound) {
                    batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, batt_m_util__diag_make(arena, spec.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("embedded file not found: '"), spec.rel_path, BATT_TEXT("'") }, 3))));
                    return ((batt_m_project_LoadAppResult){ .tag = batt_m_project_LoadAppResult_tag_Err });
                }
                batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, batt_m_util__diag_make(arena, spec.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("failed to read embedded file: '"), spec.rel_path, BATT_TEXT("'") }, 3))));
                return ((batt_m_project_LoadAppResult){ .tag = batt_m_project_LoadAppResult_tag_Err });
            }
            batt_text emb_content = _batt_m_9.data.Ok;
            batt_m_batt_lang__loader_EmbedAssetResult _batt_m_10 = _batt_call_fn_batt_m_batt_lang__loader_build_embed_asset(arena, idx, spec, emb_content, __FILE__, __LINE__);
            if (_batt_m_10.tag != batt_m_batt_lang__loader_EmbedAssetResult_tag_Ok) {
                batt_m_util__diag_Diag d = _batt_m_10.data.Err;
                batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, d));
                return ((batt_m_project_LoadAppResult){ .tag = batt_m_project_LoadAppResult_tag_Err });
            }
            batt_m_batt_lang__loader_EmbedAsset asset = _batt_m_10.data.Ok;
            batt_m_util__list__T_batt_lang__loader_EmbedAsset_List_push(arena, &emb_list, asset);
        }
    }
    batt_slice_m_batt_lang__loader_EmbedAsset embeds = batt_m_util__list__T_batt_lang__loader_EmbedAsset_List_slice(arena, &emb_list);
    return (batt_m_project_LoadAppResult){ .tag = batt_m_project_LoadAppResult_tag_Ok, .data = { .Ok = (batt_m_project_LoadedApp){ .graph = graph, .sf = sf, .pf = pf, .effects = effects, .mods = mods, .embeds = embeds } } };
}

batt_m_project_LoadTestAppResult batt_m_project_load_tests_from_graph(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, const batt_m_batt_lang__manifest_PackageGraph *graph) {
    batt_m_batt_lang__manifest_Manifest root_m = batt_m_batt_lang__manifest_PackageGraph_root(arena, graph);
    batt_m_util__list__T_text_List *paths_l = _batt_new_m_util__list__T_text_List(arena, batt_m_util__list__T_text_make(arena));
    batt_m_util__list__T_text_List *names_l = _batt_new_m_util__list__T_text_List(arena, batt_m_util__list__T_text_make(arena));
    batt_m_util__list__T_text_List *in_root_l = _batt_new_m_util__list__T_text_List(arena, batt_m_util__list__T_text_make(arena));
    batt_m_project_fn_collect_test_files_in_dir(arena, fs, root_m.dir, true, paths_l, names_l, in_root_l);
    batt_m_project_fn_collect_test_files_in_dir(arena, fs, batt_m_util__strbuf_path_join(arena, root_m.dir, BATT_TEXT("tests")), false, paths_l, names_l, in_root_l);
    batt_slice_text t_paths = batt_m_util__list__T_text_List_slice(arena, paths_l);
    batt_slice_text t_names = batt_m_util__list__T_text_List_slice(arena, names_l);
    batt_slice_text t_in_root = batt_m_util__list__T_text_List_slice(arena, in_root_l);
    if (t_paths->len == 0) {
        return ((batt_m_project_LoadTestAppResult){ .tag = batt_m_project_LoadTestAppResult_tag_Empty });
    }
    batt_slice_m_batt_lang__loader_ModuleSource base_sources = batt_m_project_fn_collect_graph_module_sources(arena, fs, graph);
    batt_mut_slice_m_batt_lang__loader_ModuleSource mod_sources_buf = _batt_new_slice_cap_m_batt_lang__loader_ModuleSource(arena, batt_add_i64((int64_t)base_sources->len, (int64_t)t_paths->len), __FILE__, __LINE__);
    {
        batt_slice_m_batt_lang__loader_ModuleSource _batt_it_0 = base_sources;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__loader_ModuleSource ms = _batt_it_0->ptr[_batt_i_0];
            _batt_mut_slice_push_m_batt_lang__loader_ModuleSource(mod_sources_buf, ms, __FILE__, __LINE__);
        }
    }
    batt_m_util__diag_Pos zpos = _batt_call_fn_batt_m_util__diag_make_pos(arena, BATT_TEXT(""), INT64_C(0), INT64_C(0), __FILE__, __LINE__);
    batt_slice_m_batt_lang__ast_UseTypeArg empty_uta = _batt_as_ro_slice_m_batt_lang__ast_UseTypeArg(_batt_new_slice_empty_m_batt_lang__ast_UseTypeArg(arena));
    batt_m_util__list__T_batt_lang__ast_UseDecl_List root_uses = batt_m_util__list__T_batt_lang__ast_UseDecl_make(arena);
    batt_m_util__list__T_text_List used_mod_names = batt_m_util__list__T_text_make(arena);
    int64_t bb_seq = INT64_C(0);
    {
        batt_slice_text _batt_it_1 = t_paths;
        for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
            int64_t ti = (int64_t)_batt_i_1;
            batt_text tpath = _batt_it_1->ptr[_batt_i_1];
            batt_text tname = _batt_slice_get_text(t_names, ti, __FILE__, __LINE__);
            bool in_root = batt_text_eq(_batt_slice_get_text(t_in_root, ti, __FILE__, __LINE__), BATT_TEXT("1"));
            batt_fs_ReadResult _batt_m_2 = batt_fs_Fs_read_file(arena, fs, tpath);
            if (_batt_m_2.tag != batt_fs_ReadResult_tag_Ok) {
                if (_batt_m_2.tag == batt_fs_ReadResult_tag_NotFound) {
                    batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, tpath, INT64_C(0), INT64_C(0), __FILE__, __LINE__), BATT_TEXT("test file not found"))));
                    return ((batt_m_project_LoadTestAppResult){ .tag = batt_m_project_LoadTestAppResult_tag_Err });
                }
                batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, tpath, INT64_C(0), INT64_C(0), __FILE__, __LINE__), BATT_TEXT("failed to read test file"))));
                return ((batt_m_project_LoadTestAppResult){ .tag = batt_m_project_LoadTestAppResult_tag_Err });
            }
            batt_text tsrc = _batt_m_2.data.Ok;
            bool attached_wb = false;
            if (in_root) {
                batt_text mod_name = batt_text_sub(tname, INT64_C(0), true, batt_sub_i64(batt_text_len(tname), INT64_C(8)));
                {
                    int64_t _batt_e_3 = (int64_t)base_sources->len;
                    for (int64_t mi = INT64_C(0); mi < _batt_e_3; mi++) {
                        batt_m_batt_lang__loader_ModuleSource ms = _batt_mut_slice_get_m_batt_lang__loader_ModuleSource(mod_sources_buf, mi, __FILE__, __LINE__);
                        if (((batt_text_eq(ms.pkg_dir, root_m.dir) && batt_text_eq(ms.mod_name, mod_name)) && batt_text_ends_with(ms.bh_path, BATT_TEXT(".h.bt"))) && !batt_text_ends_with(ms.bh_path, BATT_TEXT(".ph.bt"))) {
                            batt_m_batt_lang__parser_ParseHeaderResult _batt_m_4 = batt_m_batt_lang__parser_parse_header(arena, ms.bh_path, ms.bh_src);
                            if (_batt_m_4.tag != batt_m_batt_lang__parser_ParseHeaderResult_tag_Ok) {
                                batt_m_util__diag_Diag d = _batt_m_4.data.Err;
                                batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, d));
                                return ((batt_m_project_LoadTestAppResult){ .tag = batt_m_project_LoadTestAppResult_tag_Err });
                            }
                            batt_m_batt_lang__ast_HeaderFile hf = _batt_m_4.data.Ok;
                            if (hf.type_params->len == 0) {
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
                _batt_mut_slice_push_m_batt_lang__loader_ModuleSource(mod_sources_buf, (batt_m_batt_lang__loader_ModuleSource){ .pkg_dir = root_m.dir, .mod_name = syn_name, .bh_path = batt_m_util__strbuf_path_join(arena, root_m.dir, batt_text_join(arena, (const batt_text[]){ syn_name, BATT_TEXT(".h.bt") }, 2)), .bh_src = BATT_TEXT(""), .has_impl = true, .impl_is_dir = false, .impl_path = tpath, .impl_files = one_ent }, __FILE__, __LINE__);
                batt_m_util__list__T_batt_lang__ast_UseDecl_List_push(arena, &root_uses, (batt_m_batt_lang__ast_UseDecl){ .pos = _batt_call_fn_batt_m_util__diag_make_pos(arena, tpath, INT64_C(1), INT64_C(1), __FILE__, __LINE__), .pkg_name = BATT_TEXT(""), .name = syn_name, .args = empty_uta, .alias = syn_name });
            }
        }
    }
    batt_slice_m_batt_lang__ast_RefinedTypeDecl empty_t = _batt_as_ro_slice_m_batt_lang__ast_RefinedTypeDecl(_batt_new_slice_empty_m_batt_lang__ast_RefinedTypeDecl(arena));
    batt_slice_m_batt_lang__ast_FnShapeDecl empty_fsh = _batt_as_ro_slice_m_batt_lang__ast_FnShapeDecl(_batt_new_slice_empty_m_batt_lang__ast_FnShapeDecl(arena));
    batt_slice_m_batt_lang__ast_StructDecl empty_s = _batt_as_ro_slice_m_batt_lang__ast_StructDecl(_batt_new_slice_empty_m_batt_lang__ast_StructDecl(arena));
    batt_slice_m_batt_lang__ast_EnumDecl empty_e = _batt_as_ro_slice_m_batt_lang__ast_EnumDecl(_batt_new_slice_empty_m_batt_lang__ast_EnumDecl(arena));
    batt_slice_m_batt_lang__ast_FuncDecl empty_fn = _batt_as_ro_slice_m_batt_lang__ast_FuncDecl(_batt_new_slice_empty_m_batt_lang__ast_FuncDecl(arena));
    batt_slice_m_batt_lang__ast_TestDecl empty_td = _batt_as_ro_slice_m_batt_lang__ast_TestDecl(_batt_new_slice_empty_m_batt_lang__ast_TestDecl(arena));
    batt_m_batt_lang__ast_SourceFile dummy_sf = (batt_m_batt_lang__ast_SourceFile){ .filename = BATT_TEXT("<batt test>"), .platform_pos = zpos, .platform_name = BATT_TEXT(""), .uses = batt_m_util__list__T_batt_lang__ast_UseDecl_List_slice(arena, &root_uses), .types = empty_t, .fn_shapes = empty_fsh, .structs = empty_s, .enums = empty_e, .funcs = empty_fn, .tests = empty_td };
    batt_slice_m_batt_lang__ast_UseDecl empty_pu = _batt_as_ro_slice_m_batt_lang__ast_UseDecl(_batt_new_slice_empty_m_batt_lang__ast_UseDecl(arena));
    batt_slice_m_batt_lang__ast_EntryDecl empty_pe = _batt_as_ro_slice_m_batt_lang__ast_EntryDecl(_batt_new_slice_empty_m_batt_lang__ast_EntryDecl(arena));
    batt_m_batt_lang__ast_PlatformFile dummy_pf = (batt_m_batt_lang__ast_PlatformFile){ .filename = BATT_TEXT("<batt test>"), .uses = empty_pu, .entries = empty_pe };
    batt_slice_m_batt_lang__loader_LoadedEffect empty_effs = _batt_as_ro_slice_m_batt_lang__loader_LoadedEffect(_batt_new_slice_empty_m_batt_lang__loader_LoadedEffect(arena));
    batt_m_batt_lang__loader_LoadResult _batt_m_5 = batt_m_batt_lang__loader_load(arena, dummy_sf, graph, _batt_as_ro_slice_m_batt_lang__loader_ModuleSource(mod_sources_buf));
    if (_batt_m_5.tag != batt_m_batt_lang__loader_LoadResult_tag_Ok) {
        batt_m_util__diag_Diag d = _batt_m_5.data.Err;
        batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, d));
        return ((batt_m_project_LoadTestAppResult){ .tag = batt_m_project_LoadTestAppResult_tag_Err });
    }
    batt_slice_m_batt_lang__loader_Module mods = _batt_m_5.data.Ok;
    batt_m_batt_lang__loader_EmbedSpecResult _batt_m_6 = batt_m_batt_lang__loader_collect_embed_specs(arena, dummy_sf, mods, root_m.dir);
    if (_batt_m_6.tag != batt_m_batt_lang__loader_EmbedSpecResult_tag_Ok) {
        batt_m_util__diag_Diag d = _batt_m_6.data.Err;
        batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, d));
        return ((batt_m_project_LoadTestAppResult){ .tag = batt_m_project_LoadTestAppResult_tag_Err });
    }
    batt_slice_m_batt_lang__loader_EmbedSpec specs = _batt_m_6.data.Ok;
    batt_m_util__list__T_batt_lang__loader_EmbedAsset_List emb_list = batt_m_util__list__T_batt_lang__loader_EmbedAsset_make(arena);
    {
        batt_slice_m_batt_lang__loader_EmbedSpec _batt_it_7 = specs;
        for (size_t _batt_i_7 = 0; _batt_i_7 < _batt_it_7->len; _batt_i_7++) {
            int64_t idx = (int64_t)_batt_i_7;
            batt_m_batt_lang__loader_EmbedSpec spec = _batt_it_7->ptr[_batt_i_7];
            batt_text full_path = batt_m_util__strbuf_path_join(arena, spec.pkg_dir, spec.rel_path);
            batt_fs_ReadResult _batt_m_8 = batt_fs_Fs_read_file(arena, fs, full_path);
            if (_batt_m_8.tag != batt_fs_ReadResult_tag_Ok) {
                if (_batt_m_8.tag == batt_fs_ReadResult_tag_NotFound) {
                    batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, batt_m_util__diag_make(arena, spec.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("embedded file not found: '"), spec.rel_path, BATT_TEXT("'") }, 3))));
                    return ((batt_m_project_LoadTestAppResult){ .tag = batt_m_project_LoadTestAppResult_tag_Err });
                }
                batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, batt_m_util__diag_make(arena, spec.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("failed to read embedded file: '"), spec.rel_path, BATT_TEXT("'") }, 3))));
                return ((batt_m_project_LoadTestAppResult){ .tag = batt_m_project_LoadTestAppResult_tag_Err });
            }
            batt_text emb_content = _batt_m_8.data.Ok;
            batt_m_batt_lang__loader_EmbedAssetResult _batt_m_9 = _batt_call_fn_batt_m_batt_lang__loader_build_embed_asset(arena, idx, spec, emb_content, __FILE__, __LINE__);
            if (_batt_m_9.tag != batt_m_batt_lang__loader_EmbedAssetResult_tag_Ok) {
                batt_m_util__diag_Diag d = _batt_m_9.data.Err;
                batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, d));
                return ((batt_m_project_LoadTestAppResult){ .tag = batt_m_project_LoadTestAppResult_tag_Err });
            }
            batt_m_batt_lang__loader_EmbedAsset asset = _batt_m_9.data.Ok;
            batt_m_util__list__T_batt_lang__loader_EmbedAsset_List_push(arena, &emb_list, asset);
        }
    }
    return (batt_m_project_LoadTestAppResult){ .tag = batt_m_project_LoadTestAppResult_tag_Ok, .data = { .Ok = (batt_m_project_LoadedApp){ .graph = graph, .sf = dummy_sf, .pf = dummy_pf, .effects = empty_effs, .mods = mods, .embeds = batt_m_util__list__T_batt_lang__loader_EmbedAsset_List_slice(arena, &emb_list) } } };
}

int64_t batt_m_project_write_embed_assets(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, batt_text out_dir, batt_slice_m_batt_lang__loader_EmbedAsset embeds) {
    bool has_non_empty = false;
    {
        batt_slice_m_batt_lang__loader_EmbedAsset _batt_it_0 = embeds;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__loader_EmbedAsset emb = _batt_it_0->ptr[_batt_i_0];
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
    batt_fs_IoStatus _batt_m_1 = batt_fs_Fs_mkdir_all(arena, fs, emb_dir);
    if (_batt_m_1 != batt_fs_IoStatus_Ok) {
        batt_cli_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to create embeds directory"));
        return INT64_C(1);
    }
    {
        batt_slice_m_batt_lang__loader_EmbedAsset _batt_it_2 = embeds;
        for (size_t _batt_i_2 = 0; _batt_i_2 < _batt_it_2->len; _batt_i_2++) {
            batt_m_batt_lang__loader_EmbedAsset emb = _batt_it_2->ptr[_batt_i_2];
            if (!emb.is_empty) {
                batt_text dst = batt_m_util__strbuf_path_join(arena, emb_dir, emb.bundle_name);
                batt_fs_IoStatus _batt_m_3 = batt_fs_Fs_write_file(arena, fs, dst, emb.content);
                if (_batt_m_3 != batt_fs_IoStatus_Ok) {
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
        batt_slice_text _batt_it_0 = arr;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_text x = _batt_it_0->ptr[_batt_i_0];
            if (batt_text_eq(x, s)) {
                return true;
            }
        }
    }
    return false;
}

static batt_opt_i64 batt_m_project_fn_find_manifest_idx(batt_arena *, batt_slice_m_batt_lang__manifest_Manifest pkgs, batt_text name) {
    {
        batt_slice_m_batt_lang__manifest_Manifest _batt_it_0 = pkgs;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            int64_t i = (int64_t)_batt_i_0;
            batt_m_batt_lang__manifest_Manifest p = _batt_it_0->ptr[_batt_i_0];
            if (batt_text_eq(p.name, name)) {
                {
                    int64_t _batt_result = i;
#ifndef BATT_NO_CONTRACTS
                    _BATT_CONTRACT(((_batt_result >= INT64_C(0)) && (_batt_result < (int64_t)pkgs->len)), "ensures failed: find_manifest_idx");
#endif
                    return (batt_opt_i64){ .ok = true, .value = _batt_result };
                }
            }
        }
    }
    return (batt_opt_i64){ .ok = false };
}

static batt_m_batt_lang__manifest_ManifestResult batt_m_project_fn_load_manifest_io(batt_arena *arena, batt_fs_Fs *fs, batt_text target) {
    batt_text t = target;
    if (batt_text_is_empty(t)) {
        t = BATT_TEXT(".");
    }
    batt_text manifest_path = BATT_TEXT("");
    batt_text dir = BATT_TEXT("");
    {
        batt_fs_PathKind _batt_m_0 = batt_fs_Fs_stat(arena, fs, t);
        switch (_batt_m_0) {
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
    batt_fs_ReadResult _batt_m_1 = batt_fs_Fs_read_file(arena, fs, manifest_path);
    if (_batt_m_1.tag != batt_fs_ReadResult_tag_Ok) {
        if (_batt_m_1.tag == batt_fs_ReadResult_tag_NotFound) {
            return (batt_m_batt_lang__manifest_ManifestResult){ .tag = batt_m_batt_lang__manifest_ManifestResult_tag_Err, .data = { .Err = batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, manifest_path, INT64_C(0), INT64_C(0), __FILE__, __LINE__), BATT_TEXT("batt.toml not found")) } };
        }
        return (batt_m_batt_lang__manifest_ManifestResult){ .tag = batt_m_batt_lang__manifest_ManifestResult_tag_Err, .data = { .Err = batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, manifest_path, INT64_C(0), INT64_C(0), __FILE__, __LINE__), BATT_TEXT("failed to read batt.toml")) } };
    }
    batt_text content = _batt_m_1.data.Ok;
    batt_m_batt_lang__manifest_ManifestResult _batt_m_2 = batt_m_batt_lang__manifest_parse_manifest(arena, manifest_path, content);
    if (_batt_m_2.tag != batt_m_batt_lang__manifest_ManifestResult_tag_Ok) {
        return _batt_m_2;
    }
    batt_m_batt_lang__manifest_Manifest m = _batt_m_2.data.Ok;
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
    {
        batt_opt_i64 _batt_m_0 = batt_m_project_fn_find_manifest_idx(arena, batt_m_util__list__T_batt_lang__manifest_Manifest_List_slice(arena, &gb->pkgs), dep_name);
        if (_batt_m_0.ok) {
            return;
        }
    }
    batt_m_batt_lang__manifest_ManifestResult _batt_m_1 = batt_m_project_fn_load_manifest_io(arena, fs, dep_dir);
    if (_batt_m_1.tag != batt_m_batt_lang__manifest_ManifestResult_tag_Ok) {
        batt_m_util__diag_Diag d = _batt_m_1.data.Err;
        gb->has_err = true;
        gb->err = d;
        return;
    }
    batt_m_batt_lang__manifest_Manifest m = _batt_m_1.data.Ok;
    if (!batt_text_eq(m.name, dep_name)) {
        gb->has_err = true;
        gb->err = batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, batt_m_util__strbuf_path_join(arena, dep_dir, BATT_TEXT("batt.toml")), INT64_C(0), INT64_C(0), __FILE__, __LINE__), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("dependency '"), dep_name, BATT_TEXT("' points to package named '"), m.name, BATT_TEXT("'") }, 5));
        return;
    }
    batt_m_util__list__T_text_List_push(arena, &gb->visiting, dep_name);
    {
        batt_slice_m_batt_lang__manifest_DepEntry _batt_it_2 = m.deps;
        for (size_t _batt_i_2 = 0; _batt_i_2 < _batt_it_2->len; _batt_i_2++) {
            batt_m_batt_lang__manifest_DepEntry d = _batt_it_2->ptr[_batt_i_2];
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
    batt_slice_text cflags = _batt_as_ro_slice_text(_batt_new_slice_empty_text(arena));
    batt_slice_text ldflags = _batt_as_ro_slice_text(_batt_new_slice_empty_text(arena));
    {
        batt_slice_text _batt_it_0 = cfg.pkg_config;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_text pkg = _batt_it_0->ptr[_batt_i_0];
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
    batt_fs_PathKind _batt_m_0 = batt_fs_Fs_stat(arena, fs, dir);
    if (_batt_m_0 != batt_fs_PathKind_Dir) {
        return;
    }
    batt_fs_DirListResult _batt_m_1 = batt_fs_Fs_list_dir(arena, fs, dir);
    if (_batt_m_1.tag != batt_fs_DirListResult_tag_Ok) {
        return;
    }
    batt_slice_text entries = _batt_m_1.data.Ok;
    {
        batt_slice_text _batt_it_2 = entries;
        for (size_t _batt_i_2 = 0; _batt_i_2 < _batt_it_2->len; _batt_i_2++) {
            batt_text ent_name = _batt_it_2->ptr[_batt_i_2];
            bool is_ph = batt_text_ends_with(ent_name, BATT_TEXT(".ph.bt"));
            bool is_h = (!is_ph && batt_text_ends_with(ent_name, BATT_TEXT(".h.bt")));
            if (is_h || is_ph) {
                batt_text bh_path = batt_m_util__strbuf_path_join(arena, dir, ent_name);
                {
                    batt_fs_PathKind _batt_m_3 = batt_fs_Fs_stat(arena, fs, bh_path);
                    if (_batt_m_3 == batt_fs_PathKind_File) {
                        batt_fs_ReadResult _batt_m_4 = batt_fs_Fs_read_file(arena, fs, bh_path);
                        if (_batt_m_4.tag != batt_fs_ReadResult_tag_Ok) {
                            continue;
                        }
                        batt_text bh_src = _batt_m_4.data.Ok;
                        int64_t ext_len = INT64_C(5);
                        batt_text impl_ext = BATT_TEXT(".bt");
                        if (is_ph) {
                            ext_len = INT64_C(6);
                            impl_ext = BATT_TEXT(".p.bt");
                        }
                        batt_text mod_name = batt_text_sub(ent_name, INT64_C(0), true, batt_sub_i64(batt_text_len(ent_name), ext_len));
                        batt_text impl_path = batt_m_util__strbuf_path_join(arena, dir, batt_text_join(arena, (const batt_text[]){ mod_name, impl_ext }, 2));
                        batt_m_util__list__T_batt_lang__loader_SourceEntry_List impl_files = batt_m_util__list__T_batt_lang__loader_SourceEntry_make(arena);
                        bool has_impl = false;
                        bool impl_is_dir = false;
                        {
                            batt_fs_PathKind _batt_m_5 = batt_fs_Fs_stat(arena, fs, impl_path);
                            switch (_batt_m_5) {
                            case batt_fs_PathKind_File: {
                                {
                                    batt_fs_ReadResult _batt_m_6 = batt_fs_Fs_read_file(arena, fs, impl_path);
                                    if (_batt_m_6.tag == batt_fs_ReadResult_tag_Ok) {
                                        batt_text src = _batt_m_6.data.Ok;
                                        has_impl = true;
                                        batt_m_util__list__T_batt_lang__loader_SourceEntry_List_push(arena, &impl_files, (batt_m_batt_lang__loader_SourceEntry){ .path = impl_path, .content = src });
                                    }
                                }
                                break;
                            }
                            case batt_fs_PathKind_Dir: {
                                {
                                    batt_fs_DirListResult _batt_m_7 = batt_fs_Fs_list_dir(arena, fs, impl_path);
                                    if (_batt_m_7.tag == batt_fs_DirListResult_tag_Ok) {
                                        batt_slice_text sub_entries = _batt_m_7.data.Ok;
                                        has_impl = true;
                                        impl_is_dir = true;
                                        {
                                            batt_slice_text _batt_it_8 = sub_entries;
                                            for (size_t _batt_i_8 = 0; _batt_i_8 < _batt_it_8->len; _batt_i_8++) {
                                                batt_text sub_name = _batt_it_8->ptr[_batt_i_8];
                                                if (batt_m_project_fn_is_pure_source_name(arena, sub_name) || (is_ph && batt_text_ends_with(sub_name, BATT_TEXT(".p.bt")))) {
                                                    batt_text fp = batt_m_util__strbuf_path_join(arena, impl_path, sub_name);
                                                    {
                                                        batt_fs_PathKind _batt_m_9 = batt_fs_Fs_stat(arena, fs, fp);
                                                        if (_batt_m_9 == batt_fs_PathKind_File) {
                                                            {
                                                                batt_fs_ReadResult _batt_m_10 = batt_fs_Fs_read_file(arena, fs, fp);
                                                                if (_batt_m_10.tag == batt_fs_ReadResult_tag_Ok) {
                                                                    batt_text src = _batt_m_10.data.Ok;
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
    batt_m_util__list__T_batt_lang__loader_ModuleSource_List *out = _batt_new_m_util__list__T_batt_lang__loader_ModuleSource_List(arena, batt_m_util__list__T_batt_lang__loader_ModuleSource_make(arena));
    batt_m_batt_lang__manifest_Manifest root_m = batt_m_batt_lang__manifest_PackageGraph_root(arena, graph);
    batt_m_project_fn_scan_dir_modules(arena, fs, root_m.dir, out);
    {
        batt_slice_m_batt_lang__manifest_Manifest _batt_it_0 = batt_m_batt_lang__manifest_PackageGraph_packages(arena, graph);
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__manifest_Manifest pkg = _batt_it_0->ptr[_batt_i_0];
            batt_m_project_fn_scan_dir_modules(arena, fs, pkg.dir, out);
            {
                batt_m_batt_lang__manifest_PackageKind _batt_m_1 = pkg.kind;
                if (_batt_m_1.tag == batt_m_batt_lang__manifest_PackageKind_tag_Platform) {
                    batt_m_project_fn_scan_dir_modules(arena, fs, batt_m_batt_lang__manifest_modules_dir(arena, pkg), out);
                }
            }
        }
    }
    return batt_m_util__list__T_batt_lang__loader_ModuleSource_List_slice(arena, out);
}

static void batt_m_project_fn_collect_test_files_in_dir(batt_arena *arena, batt_fs_Fs *fs, batt_text dir, bool in_root, batt_m_util__list__T_text_List *out_paths, batt_m_util__list__T_text_List *out_names, batt_m_util__list__T_text_List *out_in_root) {
    batt_fs_PathKind _batt_m_0 = batt_fs_Fs_stat(arena, fs, dir);
    if (_batt_m_0 != batt_fs_PathKind_Dir) {
        return;
    }
    batt_fs_DirListResult _batt_m_1 = batt_fs_Fs_list_dir(arena, fs, dir);
    if (_batt_m_1.tag != batt_fs_DirListResult_tag_Ok) {
        return;
    }
    batt_slice_text entries = _batt_m_1.data.Ok;
    {
        batt_slice_text _batt_it_2 = entries;
        for (size_t _batt_i_2 = 0; _batt_i_2 < _batt_it_2->len; _batt_i_2++) {
            batt_text ent_name = _batt_it_2->ptr[_batt_i_2];
            if (batt_text_ends_with(ent_name, BATT_TEXT(".test.bt"))) {
                batt_text fp = batt_m_util__strbuf_path_join(arena, dir, ent_name);
                {
                    batt_fs_PathKind _batt_m_3 = batt_fs_Fs_stat(arena, fs, fp);
                    if (_batt_m_3 == batt_fs_PathKind_File) {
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
    int64_t n = (int64_t)entries->len;
    batt_mut_slice_m_batt_lang__loader_SourceEntry out = _batt_new_slice_fill_m_batt_lang__loader_SourceEntry(arena, extra, batt_add_i64(n, INT64_C(1)), __FILE__, __LINE__);
    {
        batt_slice_m_batt_lang__loader_SourceEntry _batt_it_0 = entries;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            int64_t i = (int64_t)_batt_i_0;
            batt_m_batt_lang__loader_SourceEntry e = _batt_it_0->ptr[_batt_i_0];
            _batt_mut_slice_set_m_batt_lang__loader_SourceEntry(out, i, e, __FILE__, __LINE__);
        }
    }
    _batt_mut_slice_set_m_batt_lang__loader_SourceEntry(out, n, extra, __FILE__, __LINE__);
    return _batt_as_ro_slice_m_batt_lang__loader_SourceEntry(out);
}
