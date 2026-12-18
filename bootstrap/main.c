#include "_batt_plat.h"
#include "mod_util__strbuf.h"
#include "mod_util__diag.h"
#include "mod_util__toml.h"
#include "mod_batt_lang__ast.h"
#include "mod_batt_lang__parser.h"
#include "mod_batt_lang__manifest.h"
#include "mod_batt_lang__loader.h"
#include "mod_batt_lang__checker.h"
#include "mod_codegen.h"
#include "mod_util__list__T_text.h"
#include "mod_util__list__T_batt_lang__manifest_Manifest.h"
#include "mod_util__list__T_batt_lang__loader_SourceEntry.h"
#include "mod_util__list__T_batt_lang__loader_ModuleSource.h"
#include "mod_util__list__T_batt_lang__loader_EmbedAsset.h"
#include "mod_util__list__T_batt_lang__loader_LoadedEffect.h"

typedef struct batt_GraphBuilder batt_GraphBuilder;
typedef struct batt_LoadedApp batt_LoadedApp;
typedef struct batt_BuildOpts batt_BuildOpts;
typedef struct batt_HashState batt_HashState;
typedef struct batt_CompileJob batt_CompileJob;
typedef struct batt_CompileQueue batt_CompileQueue;
typedef struct batt_LoadEffectsResult batt_LoadEffectsResult;
typedef struct batt_LoadAppResult batt_LoadAppResult;
typedef struct batt_ParseBuildOptsResult batt_ParseBuildOptsResult;
BATT_DECLARE_SLICE(GraphBuilder, batt_GraphBuilder)
BATT_DECLARE_SLICE(LoadedApp, batt_LoadedApp)
BATT_DECLARE_SLICE(BuildOpts, batt_BuildOpts)
BATT_DECLARE_SLICE(HashState, batt_HashState)
BATT_DECLARE_SLICE(CompileJob, batt_CompileJob)
BATT_DECLARE_SLICE(CompileQueue, batt_CompileQueue)
BATT_DECLARE_SLICE(LoadEffectsResult, batt_LoadEffectsResult)
BATT_DECLARE_SLICE(LoadAppResult, batt_LoadAppResult)
BATT_DECLARE_SLICE(ParseBuildOptsResult, batt_ParseBuildOptsResult)
struct batt_GraphBuilder {
    batt_m_util__list__T_text_List visiting;
    batt_m_util__list__T_batt_lang__manifest_Manifest_List pkgs;
    bool has_err;
    batt_m_util__diag_Diag err;
};
struct batt_LoadedApp {
    const batt_m_batt_lang__manifest_PackageGraph *graph;
    batt_m_batt_lang__ast_SourceFile sf;
    batt_m_batt_lang__ast_PlatformFile pf;
    batt_slice_m_batt_lang__loader_LoadedEffect effects;
    batt_slice_m_batt_lang__loader_Module mods;
    batt_slice_m_batt_lang__loader_EmbedAsset embeds;
};
struct batt_BuildOpts {
    batt_text target;
    batt_text output;
    bool no_contracts;
    bool unchecked;
    int64_t jobs;
    batt_slice_text run_args;
};
struct batt_HashState {
    int64_t h1;
    int64_t h2;
    int64_t total_len;
};
struct batt_CompileJob {
    batt_text c_path;
    batt_text tmp_obj_path;
    batt_text obj_path;
};
struct batt_CompileQueue {
    batt_mut_slice_CompileJob jobs;
    int64_t len;
    int64_t pid;
};
typedef enum batt_LoadEffectsResult_tag : int32_t {
    batt_LoadEffectsResult_tag_Ok = 0,
    batt_LoadEffectsResult_tag_Err = 1,
} batt_LoadEffectsResult_tag;
struct batt_LoadEffectsResult {
    batt_LoadEffectsResult_tag tag;
    union {
        batt_slice_m_batt_lang__loader_LoadedEffect Ok;
    } data;
};
typedef enum batt_LoadAppResult_tag : int32_t {
    batt_LoadAppResult_tag_Ok = 0,
    batt_LoadAppResult_tag_Err = 1,
} batt_LoadAppResult_tag;
struct batt_LoadAppResult {
    batt_LoadAppResult_tag tag;
    union {
        batt_LoadedApp Ok;
    } data;
};
typedef enum batt_ParseBuildOptsResult_tag : int32_t {
    batt_ParseBuildOptsResult_tag_Ok = 0,
    batt_ParseBuildOptsResult_tag_Err = 1,
} batt_ParseBuildOptsResult_tag;
struct batt_ParseBuildOptsResult {
    batt_ParseBuildOptsResult_tag tag;
    union {
        batt_BuildOpts Ok;
        batt_text Err;
    } data;
};

static void batt_fn_print_usage(batt_arena *arena, batt_cli_Cli *cli);
static int64_t batt_fn_inspect_toml(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, batt_text path);
static int64_t batt_fn_inspect_parse(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, batt_text path);
static bool batt_fn_contains_str(batt_arena *arena, batt_slice_text arr, batt_text s);
static int64_t batt_fn_find_manifest_idx(batt_arena *arena, batt_slice_m_batt_lang__manifest_Manifest pkgs, batt_text name);
static batt_m_batt_lang__manifest_ManifestResult batt_fn_load_manifest_io(batt_arena *arena, batt_fs_Fs *fs, batt_text target);
static void batt_fn_load_dep_rec(batt_arena *arena, batt_fs_Fs *fs, batt_GraphBuilder *gb, batt_text dep_name, batt_text dep_dir);
static batt_m_batt_lang__manifest_GraphResult batt_fn_load_graph_io(batt_arena *arena, batt_fs_Fs *fs, batt_text target);
static batt_m_batt_lang__manifest_FlagsResult batt_fn_resolve_build_flags_io(batt_arena *arena, batt_proc_Proc *proc, batt_m_batt_lang__manifest_Manifest m, batt_text os_name);
static batt_m_batt_lang__manifest_FlagsResult batt_fn_resolve_graph_build_flags_io(batt_arena *arena, batt_proc_Proc *proc, const batt_m_batt_lang__manifest_PackageGraph *g, batt_text os_name);
static bool batt_fn_is_pure_source_name(batt_arena *arena, batt_text name);
static void batt_fn_scan_dir_modules(batt_arena *arena, batt_fs_Fs *fs, batt_text dir, batt_m_util__list__T_batt_lang__loader_ModuleSource_List *out);
static batt_slice_m_batt_lang__loader_ModuleSource batt_fn_collect_graph_module_sources(batt_arena *arena, batt_fs_Fs *fs, const batt_m_batt_lang__manifest_PackageGraph *graph);
static batt_LoadEffectsResult batt_fn_load_platform_effects(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, const batt_m_batt_lang__manifest_PackageGraph *graph, batt_m_batt_lang__ast_PlatformFile pf);
static batt_LoadAppResult batt_fn_load_app_from_graph(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, const batt_m_batt_lang__manifest_PackageGraph *graph);
static int64_t batt_fn_write_embed_assets(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, batt_text out_dir, batt_slice_m_batt_lang__loader_EmbedAsset embeds);
static int64_t batt_fn_inspect_load(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, batt_text target);
static int64_t batt_fn_run_check(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, batt_text target);
static int64_t batt_fn_run_emit_effect_file(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, batt_text pkg_name, batt_text eff_path, batt_text out_path);
static int64_t batt_fn_run_emit_platform_pkg(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, const batt_m_batt_lang__manifest_PackageGraph *graph, batt_text out_path);
static int64_t batt_fn_emit_loaded_app(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, batt_LoadedApp app, batt_text out_dir);
static int64_t batt_fn_run_emit(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, batt_text target, batt_text out_path);
static int64_t batt_fn_parse_pos_i64(batt_arena *arena, batt_text s);
static batt_ParseBuildOptsResult batt_fn_parse_build_opts(batt_arena *arena, batt_cli_Cli *cli, int64_t start_idx, int64_t argc, bool allow_output);
static batt_HashState batt_fn_make_hash(batt_arena *arena);
static void batt_HashState_update_text(batt_arena *arena, batt_HashState *self, batt_text s);
static batt_text batt_HashState_to_key(batt_arena *arena, const batt_HashState *self);
static batt_text batt_fn_resolve_cache_dir(batt_arena *arena, batt_fs_Fs *fs, batt_env_Env *env);
static batt_CompileQueue * batt_fn_make_compile_queue(batt_arena *arena, int64_t pid);
static void batt_CompileQueue_push_unique(batt_arena *arena, batt_CompileQueue *self, batt_text c_path, batt_text obj_path);
static batt_text batt_fn_prepare_unit_cached(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, batt_CompileQueue *queue, batt_text cache_dir, batt_text tmp_dir, batt_text unit_name, batt_text c_code, batt_text existing_c_path, batt_HashState base_hash);
static batt_slice_text batt_fn_build_compile_argv(batt_arena *arena, batt_text tmp_dir, batt_BuildOpts opts, batt_slice_text cflags, batt_CompileJob job);
static void batt_fn_report_compile_failure(batt_arena *arena, batt_cli_Cli *cli, batt_proc_ProcOutput res);
static void batt_fn_remove_tmp_obj(batt_arena *arena, batt_fs_Fs *fs, batt_text path);
static bool batt_fn_finalize_compile_job(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, batt_CompileJob job, batt_proc_ProcOutput res);
static int64_t batt_fn_run_compile_jobs(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, batt_proc_Proc *proc, const batt_CompileQueue *queue, batt_text tmp_dir, batt_BuildOpts opts, batt_slice_text cflags);
static void batt_fn_mark_mod_by_canon(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog, batt_slice_m_batt_lang__loader_Module raw_mods, batt_text canon, batt_mut_slice_bool used);
static void batt_fn_mark_mod_deps(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog, batt_slice_m_batt_lang__loader_Module raw_mods, batt_text owner_pkg, batt_slice_m_batt_lang__loader_TypeParamBind owner_binds, batt_slice_m_batt_lang__ast_UseDecl uses, batt_mut_slice_bool used);
static int64_t batt_fn_compile_to_binary(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, batt_proc_Proc *proc, batt_env_Env *env, batt_BuildOpts opts, batt_text out_path_in, batt_text tmp_dir);
static void batt_fn_cleanup_tmp_dir(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, batt_text tmp_dir);
static int64_t batt_fn_run_build(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, batt_proc_Proc *proc, batt_env_Env *env, batt_BuildOpts opts);
static int64_t batt_fn_run_exec(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, batt_proc_Proc *proc, batt_env_Env *env, batt_BuildOpts opts);

#ifndef _BATT_OP_get_m_batt_lang__manifest_Manifest
#define _BATT_OP_get_m_batt_lang__manifest_Manifest
BATT_DEFINE_SLICE_GET(m_batt_lang__manifest_Manifest, batt_m_batt_lang__manifest_Manifest)
#endif
#ifndef _BATT_OP_new_fill_CompileJob
#define _BATT_OP_new_fill_CompileJob
BATT_DEFINE_NEW_SLICE_FILL(CompileJob, batt_CompileJob)
#endif
#ifndef _BATT_OP_mut_get_CompileJob
#define _BATT_OP_mut_get_CompileJob
BATT_DEFINE_MUT_SLICE_GET(CompileJob, batt_CompileJob)
#endif
#ifndef _BATT_OP_mut_set_CompileJob
#define _BATT_OP_mut_set_CompileJob
BATT_DEFINE_MUT_SLICE_SET(CompileJob, batt_CompileJob)
#endif

static inline batt_GraphBuilder *_batt_new_GraphBuilder(batt_arena *arena, batt_GraphBuilder val) {
    batt_GraphBuilder *p = BATT_ARENA_NEW(arena, batt_GraphBuilder);
    *p = val;
    return p;
}

static inline batt_m_util__list__T_batt_lang__loader_ModuleSource_List *_batt_new_m_util__list__T_batt_lang__loader_ModuleSource_List(batt_arena *arena, batt_m_util__list__T_batt_lang__loader_ModuleSource_List val) {
    batt_m_util__list__T_batt_lang__loader_ModuleSource_List *p = BATT_ARENA_NEW(arena, batt_m_util__list__T_batt_lang__loader_ModuleSource_List);
    *p = val;
    return p;
}

static inline batt_CompileQueue *_batt_new_CompileQueue(batt_arena *arena, batt_CompileQueue val) {
    batt_CompileQueue *p = BATT_ARENA_NEW(arena, batt_CompileQueue);
    *p = val;
    return p;
}

#ifdef BATT_NO_CONTRACTS
static inline batt_ParseBuildOptsResult _batt_call_fn_batt_fn_parse_build_opts(batt_arena *arena, batt_cli_Cli *cli, int64_t start_idx, int64_t argc, bool allow_output, const char *, int) {
    return batt_fn_parse_build_opts(arena, cli, start_idx, argc, allow_output);
}
#else
static inline batt_ParseBuildOptsResult _batt_call_fn_batt_fn_parse_build_opts(batt_arena *arena, batt_cli_Cli *cli, int64_t start_idx, int64_t argc, bool allow_output, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(((start_idx >= INT64_C(0)) && (start_idx <= argc)), "requires failed: parse_build_opts", _batt_file, _batt_line);
    return batt_fn_parse_build_opts(arena, cli, start_idx, argc, allow_output);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline batt_CompileQueue * _batt_call_fn_batt_fn_make_compile_queue(batt_arena *arena, int64_t pid, const char *, int) {
    return batt_fn_make_compile_queue(arena, pid);
}
#else
static inline batt_CompileQueue * _batt_call_fn_batt_fn_make_compile_queue(batt_arena *arena, int64_t pid, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT((pid > INT64_C(0)), "requires failed: make_compile_queue", _batt_file, _batt_line);
    return batt_fn_make_compile_queue(arena, pid);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline void _batt_call_fn_batt_CompileQueue_push_unique(batt_arena *arena, batt_CompileQueue *self, batt_text c_path, batt_text obj_path, const char *, int) {
    batt_CompileQueue_push_unique(arena, self, c_path, obj_path);
}
#else
static inline void _batt_call_fn_batt_CompileQueue_push_unique(batt_arena *arena, batt_CompileQueue *self, batt_text c_path, batt_text obj_path, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(((int64_t)self->jobs.len > INT64_C(0)), "requires failed: push_unique", _batt_file, _batt_line);
    batt_CompileQueue_push_unique(arena, self, c_path, obj_path);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline void _batt_call_fn_batt_fn_mark_mod_by_canon(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog, batt_slice_m_batt_lang__loader_Module raw_mods, batt_text canon, batt_mut_slice_bool used, const char *, int) {
    batt_fn_mark_mod_by_canon(arena, prog, raw_mods, canon, used);
}
#else
static inline void _batt_call_fn_batt_fn_mark_mod_by_canon(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog, batt_slice_m_batt_lang__loader_Module raw_mods, batt_text canon, batt_mut_slice_bool used, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(((int64_t)used.len == (int64_t)prog.modules.len), "requires failed: mark_mod_by_canon", _batt_file, _batt_line);
    batt_fn_mark_mod_by_canon(arena, prog, raw_mods, canon, used);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline void _batt_call_fn_batt_fn_mark_mod_deps(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog, batt_slice_m_batt_lang__loader_Module raw_mods, batt_text owner_pkg, batt_slice_m_batt_lang__loader_TypeParamBind owner_binds, batt_slice_m_batt_lang__ast_UseDecl uses, batt_mut_slice_bool used, const char *, int) {
    batt_fn_mark_mod_deps(arena, prog, raw_mods, owner_pkg, owner_binds, uses, used);
}
#else
static inline void _batt_call_fn_batt_fn_mark_mod_deps(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog, batt_slice_m_batt_lang__loader_Module raw_mods, batt_text owner_pkg, batt_slice_m_batt_lang__loader_TypeParamBind owner_binds, batt_slice_m_batt_lang__ast_UseDecl uses, batt_mut_slice_bool used, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(((int64_t)used.len == (int64_t)prog.modules.len), "requires failed: mark_mod_deps", _batt_file, _batt_line);
    batt_fn_mark_mod_deps(arena, prog, raw_mods, owner_pkg, owner_binds, uses, used);
}
#endif

static void batt_fn_print_usage(batt_arena *arena, batt_cli_Cli *cli) {
    batt_cli_Cli_eprintln(arena, cli, BATT_TEXT(
        "usage: batt <command> [options] [dir|batt.toml]\n"
        "\n"
        "commands:\n"
        "  check    type-check and validate a batt package\n"
        "  build    compile a batt app package to an executable\n"
        "  run      compile and run a batt app package\n"
        "  emit     emit generated C23 sources (-o <dir>) or platform header\n"
        "  version  print batt version"
    ));
}

static int64_t batt_fn_inspect_toml(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, batt_text path) {
    batt_fs_ReadResult _batt_m_0 = batt_fs_Fs_read_file(arena, fs, path);
    switch (_batt_m_0.tag) {
    case batt_fs_ReadResult_tag_Ok: break;
    case batt_fs_ReadResult_tag_NotFound: {
        batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, path, INT64_C(0), INT64_C(0), __FILE__, __LINE__), BATT_TEXT("file not found"))));
        return INT64_C(1);
    }
    case batt_fs_ReadResult_tag_IoError: {
        batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, path, INT64_C(0), INT64_C(0), __FILE__, __LINE__), BATT_TEXT("failed to read file"))));
        return INT64_C(1);
    }
    }
    batt_text content = _batt_m_0.data.Ok;
    batt_m_util__toml_ParseResult _batt_m_1 = batt_m_util__toml_parse(arena, path, content);
    if (_batt_m_1.tag != batt_m_util__toml_ParseResult_tag_Ok) {
        batt_m_util__diag_Diag d = _batt_m_1.data.Err;
        batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, d));
        return INT64_C(1);
    }
    batt_m_util__toml_Document doc = _batt_m_1.data.Ok;
    {
        batt_slice_m_util__toml_Entry _batt_it_2 = doc.entries;
        for (size_t _batt_i_2 = 0; _batt_i_2 < _batt_it_2.len; _batt_i_2++) {
            batt_m_util__toml_Entry e = _batt_it_2.ptr[_batt_i_2];
            batt_m_util__strbuf_StrBuf *line = batt_m_util__strbuf_make(arena);
            if (batt_text_len(e.section) > INT64_C(0)) {
                batt_m_util__strbuf_StrBuf_push_text(arena, line, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("["), e.section, BATT_TEXT("] ") }, 3));
            }
            batt_m_util__strbuf_StrBuf_push_text(arena, line, batt_text_join(arena, (const batt_text[]){ e.key, BATT_TEXT(" = ") }, 2));
            {
                batt_m_util__toml_Value _batt_m_3 = e.value;
                switch (_batt_m_3.tag) {
                case batt_m_util__toml_Value_tag_Str: {
                    batt_text s = _batt_m_3.data.Str;
                    batt_m_util__strbuf_StrBuf_push_text(arena, line, s);
                    break;
                }
                case batt_m_util__toml_Value_tag_StrList: {
                    batt_slice_text items = _batt_m_3.data.StrList;
                    batt_m_util__strbuf_StrBuf_push_byte(arena, line, (uint8_t)91);
                    {
                        batt_slice_text _batt_it_4 = items;
                        for (size_t _batt_i_4 = 0; _batt_i_4 < _batt_it_4.len; _batt_i_4++) {
                            int64_t j = (int64_t)_batt_i_4;
                            batt_text item = _batt_it_4.ptr[_batt_i_4];
                            if (j > INT64_C(0)) {
                                batt_m_util__strbuf_StrBuf_push_text(arena, line, BATT_TEXT(", "));
                            }
                            batt_m_util__strbuf_StrBuf_push_text(arena, line, item);
                        }
                    }
                    batt_m_util__strbuf_StrBuf_push_byte(arena, line, (uint8_t)93);
                    break;
                }
                }
            }
            batt_cli_Cli_println(arena, cli, batt_m_util__strbuf_StrBuf_to_text(arena, line));
        }
    }
    return INT64_C(0);
}

static int64_t batt_fn_inspect_parse(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, batt_text path) {
    batt_fs_ReadResult _batt_m_5 = batt_fs_Fs_read_file(arena, fs, path);
    switch (_batt_m_5.tag) {
    case batt_fs_ReadResult_tag_Ok: break;
    case batt_fs_ReadResult_tag_NotFound: {
        batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, path, INT64_C(0), INT64_C(0), __FILE__, __LINE__), BATT_TEXT("file not found"))));
        return INT64_C(1);
    }
    case batt_fs_ReadResult_tag_IoError: {
        batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, path, INT64_C(0), INT64_C(0), __FILE__, __LINE__), BATT_TEXT("failed to read file"))));
        return INT64_C(1);
    }
    }
    batt_text content = _batt_m_5.data.Ok;
    if (batt_text_ends_with(path, BATT_TEXT(".platform.bt"))) {
        batt_m_batt_lang__parser_ParsePlatformResult _batt_m_6 = batt_m_batt_lang__parser_parse_platform(arena, path, content);
        if (_batt_m_6.tag != batt_m_batt_lang__parser_ParsePlatformResult_tag_Ok) {
            batt_m_util__diag_Diag d = _batt_m_6.data.Err;
            batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, d));
            return INT64_C(1);
        }
        batt_m_batt_lang__ast_PlatformFile pf = _batt_m_6.data.Ok;
        batt_cli_Cli_println(arena, cli, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("platform "), path, BATT_TEXT(": "), batt_i64_to_text(arena, (int64_t)pf.uses.len), BATT_TEXT(" effects, "), batt_i64_to_text(arena, (int64_t)pf.entries.len), BATT_TEXT(" entries") }, 7));
        return INT64_C(0);
    }
    if (batt_text_ends_with(path, BATT_TEXT(".effect.bt"))) {
        batt_m_batt_lang__parser_ParseEffectResult _batt_m_7 = batt_m_batt_lang__parser_parse_effect(arena, path, content);
        if (_batt_m_7.tag != batt_m_batt_lang__parser_ParseEffectResult_tag_Ok) {
            batt_m_util__diag_Diag d = _batt_m_7.data.Err;
            batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, d));
            return INT64_C(1);
        }
        batt_m_batt_lang__ast_EffectFile ef = _batt_m_7.data.Ok;
        batt_cli_Cli_println(arena, cli, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("effect "), path, BATT_TEXT(": "), batt_i64_to_text(arena, (int64_t)ef.decls.len), BATT_TEXT(" decls") }, 5));
        return INT64_C(0);
    }
    if (batt_text_ends_with(path, BATT_TEXT(".h.bt")) || batt_text_ends_with(path, BATT_TEXT(".ph.bt"))) {
        batt_m_batt_lang__parser_ParseHeaderResult _batt_m_8 = batt_m_batt_lang__parser_parse_header(arena, path, content);
        if (_batt_m_8.tag != batt_m_batt_lang__parser_ParseHeaderResult_tag_Ok) {
            batt_m_util__diag_Diag d = _batt_m_8.data.Err;
            batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, d));
            return INT64_C(1);
        }
        batt_m_batt_lang__ast_HeaderFile hf = _batt_m_8.data.Ok;
        batt_cli_Cli_println(arena, cli, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("header "), path, BATT_TEXT(": "), batt_i64_to_text(arena, (int64_t)hf.structs.len), BATT_TEXT(" structs, "), batt_i64_to_text(arena, (int64_t)hf.enums.len), BATT_TEXT(" enums, "), batt_i64_to_text(arena, (int64_t)hf.func_sigs.len), BATT_TEXT(" fns") }, 9));
        return INT64_C(0);
    }
    batt_m_batt_lang__parser_ParseSourceResult _batt_m_9 = batt_m_batt_lang__parser_parse_source(arena, path, content);
    if (_batt_m_9.tag != batt_m_batt_lang__parser_ParseSourceResult_tag_Ok) {
        batt_m_util__diag_Diag d = _batt_m_9.data.Err;
        batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, d));
        return INT64_C(1);
    }
    batt_m_batt_lang__ast_SourceFile sf = _batt_m_9.data.Ok;
    batt_cli_Cli_println(arena, cli, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("source "), path, BATT_TEXT(": "), batt_i64_to_text(arena, (int64_t)sf.structs.len), BATT_TEXT(" structs, "), batt_i64_to_text(arena, (int64_t)sf.enums.len), BATT_TEXT(" enums, "), batt_i64_to_text(arena, (int64_t)sf.funcs.len), BATT_TEXT(" fns") }, 9));
    return INT64_C(0);
}

static bool batt_fn_contains_str(batt_arena *, batt_slice_text arr, batt_text s) {
    {
        batt_slice_text _batt_it_10 = arr;
        for (size_t _batt_i_10 = 0; _batt_i_10 < _batt_it_10.len; _batt_i_10++) {
            batt_text x = _batt_it_10.ptr[_batt_i_10];
            if (batt_text_eq(x, s)) {
                return true;
            }
        }
    }
    return false;
}

static int64_t batt_fn_find_manifest_idx(batt_arena *, batt_slice_m_batt_lang__manifest_Manifest pkgs, batt_text name) {
    {
        batt_slice_m_batt_lang__manifest_Manifest _batt_it_11 = pkgs;
        for (size_t _batt_i_11 = 0; _batt_i_11 < _batt_it_11.len; _batt_i_11++) {
            int64_t i = (int64_t)_batt_i_11;
            batt_m_batt_lang__manifest_Manifest p = _batt_it_11.ptr[_batt_i_11];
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

static batt_m_batt_lang__manifest_ManifestResult batt_fn_load_manifest_io(batt_arena *arena, batt_fs_Fs *fs, batt_text target) {
    batt_text t = target;
    if (batt_text_len(t) == INT64_C(0)) {
        t = BATT_TEXT(".");
    }
    batt_text manifest_path = BATT_TEXT("");
    batt_text dir = BATT_TEXT("");
    {
        batt_fs_PathKind _batt_m_12 = batt_fs_Fs_stat(arena, fs, t);
        switch (_batt_m_12) {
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
    batt_fs_ReadResult _batt_m_13 = batt_fs_Fs_read_file(arena, fs, manifest_path);
    switch (_batt_m_13.tag) {
    case batt_fs_ReadResult_tag_Ok: break;
    case batt_fs_ReadResult_tag_NotFound: {
        return (batt_m_batt_lang__manifest_ManifestResult){ .tag = batt_m_batt_lang__manifest_ManifestResult_tag_Err, .data = { .Err = batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, manifest_path, INT64_C(0), INT64_C(0), __FILE__, __LINE__), BATT_TEXT("batt.toml not found")) } };
    }
    case batt_fs_ReadResult_tag_IoError: {
        return (batt_m_batt_lang__manifest_ManifestResult){ .tag = batt_m_batt_lang__manifest_ManifestResult_tag_Err, .data = { .Err = batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, manifest_path, INT64_C(0), INT64_C(0), __FILE__, __LINE__), BATT_TEXT("failed to read batt.toml")) } };
    }
    }
    batt_text content = _batt_m_13.data.Ok;
    batt_m_batt_lang__manifest_ManifestResult _batt_m_14 = batt_m_batt_lang__manifest_parse_manifest(arena, manifest_path, content);
    if (_batt_m_14.tag != batt_m_batt_lang__manifest_ManifestResult_tag_Ok) {
        batt_m_util__diag_Diag d = _batt_m_14.data.Err;
        return (batt_m_batt_lang__manifest_ManifestResult){ .tag = batt_m_batt_lang__manifest_ManifestResult_tag_Err, .data = { .Err = d } };
    }
    batt_m_batt_lang__manifest_Manifest m = _batt_m_14.data.Ok;
    return (batt_m_batt_lang__manifest_ManifestResult){ .tag = batt_m_batt_lang__manifest_ManifestResult_tag_Ok, .data = { .Ok = batt_m_batt_lang__manifest_with_dir(arena, m, dir) } };
}

static void batt_fn_load_dep_rec(batt_arena *arena, batt_fs_Fs *fs, batt_GraphBuilder *gb, batt_text dep_name, batt_text dep_dir) {
    if (gb->has_err) {
        return;
    }
    if (batt_fn_contains_str(arena, batt_m_util__list__T_text_List_slice(arena, &gb->visiting), dep_name)) {
        gb->has_err = true;
        gb->err = batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, dep_dir, INT64_C(0), INT64_C(0), __FILE__, __LINE__), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("cyclic package dependency involving '"), dep_name, BATT_TEXT("'") }, 3));
        return;
    }
    if (batt_fn_find_manifest_idx(arena, batt_m_util__list__T_batt_lang__manifest_Manifest_List_slice(arena, &gb->pkgs), dep_name) >= INT64_C(0)) {
        return;
    }
    batt_m_batt_lang__manifest_ManifestResult _batt_m_15 = batt_fn_load_manifest_io(arena, fs, dep_dir);
    if (_batt_m_15.tag != batt_m_batt_lang__manifest_ManifestResult_tag_Ok) {
        batt_m_util__diag_Diag d = _batt_m_15.data.Err;
        gb->has_err = true;
        gb->err = d;
        return;
    }
    batt_m_batt_lang__manifest_Manifest m = _batt_m_15.data.Ok;
    if (!batt_text_eq(m.name, dep_name)) {
        gb->has_err = true;
        gb->err = batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, batt_m_util__strbuf_path_join(arena, dep_dir, BATT_TEXT("batt.toml")), INT64_C(0), INT64_C(0), __FILE__, __LINE__), batt_text_join(arena, (const batt_text[]){ BATT_TEXT("dependency '"), dep_name, BATT_TEXT("' points to package named '"), m.name, BATT_TEXT("'") }, 5));
        return;
    }
    batt_m_util__list__T_text_List_push(arena, &gb->visiting, dep_name);
    {
        batt_slice_m_batt_lang__manifest_DepEntry _batt_it_16 = m.deps;
        for (size_t _batt_i_16 = 0; _batt_i_16 < _batt_it_16.len; _batt_i_16++) {
            batt_m_batt_lang__manifest_DepEntry d = _batt_it_16.ptr[_batt_i_16];
            batt_fn_load_dep_rec(arena, fs, gb, d.name, batt_m_util__strbuf_path_join(arena, m.dir, d.path));
            if (gb->has_err) {
                return;
            }
        }
    }
    _batt_call_fn_batt_m_util__list__T_text_List_drop(arena, &gb->visiting, __FILE__, __LINE__);
    batt_m_util__list__T_batt_lang__manifest_Manifest_List_push(arena, &gb->pkgs, m);
}

static batt_m_batt_lang__manifest_GraphResult batt_fn_load_graph_io(batt_arena *arena, batt_fs_Fs *fs, batt_text target) {
    batt_m_batt_lang__manifest_ManifestResult _batt_m_17 = batt_fn_load_manifest_io(arena, fs, target);
    if (_batt_m_17.tag != batt_m_batt_lang__manifest_ManifestResult_tag_Ok) {
        batt_m_util__diag_Diag d = _batt_m_17.data.Err;
        return (batt_m_batt_lang__manifest_GraphResult){ .tag = batt_m_batt_lang__manifest_GraphResult_tag_Err, .data = { .Err = d } };
    }
    batt_m_batt_lang__manifest_Manifest root = _batt_m_17.data.Ok;
    batt_GraphBuilder *gb = _batt_new_GraphBuilder(arena, (batt_GraphBuilder){ .visiting = _batt_call_fn_batt_m_util__list__T_text_make(arena, INT64_C(16), BATT_TEXT(""), __FILE__, __LINE__), .pkgs = _batt_call_fn_batt_m_util__list__T_batt_lang__manifest_Manifest_make(arena, INT64_C(16), batt_m_batt_lang__manifest_empty_manifest(arena), __FILE__, __LINE__), .has_err = false, .err = batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, BATT_TEXT(""), INT64_C(0), INT64_C(0), __FILE__, __LINE__), BATT_TEXT("")) });
    batt_m_util__list__T_text_List_push(arena, &gb->visiting, root.name);
    {
        batt_slice_m_batt_lang__manifest_DepEntry _batt_it_18 = root.deps;
        for (size_t _batt_i_18 = 0; _batt_i_18 < _batt_it_18.len; _batt_i_18++) {
            batt_m_batt_lang__manifest_DepEntry d = _batt_it_18.ptr[_batt_i_18];
            batt_fn_load_dep_rec(arena, fs, gb, d.name, batt_m_util__strbuf_path_join(arena, root.dir, d.path));
            if (gb->has_err) {
                return (batt_m_batt_lang__manifest_GraphResult){ .tag = batt_m_batt_lang__manifest_GraphResult_tag_Err, .data = { .Err = gb->err } };
            }
        }
    }
    return batt_m_batt_lang__manifest_build_graph(arena, root, batt_m_util__list__T_batt_lang__manifest_Manifest_List_slice(arena, &gb->pkgs));
}

static batt_m_batt_lang__manifest_FlagsResult batt_fn_resolve_build_flags_io(batt_arena *arena, batt_proc_Proc *proc, batt_m_batt_lang__manifest_Manifest m, batt_text os_name) {
    batt_m_batt_lang__manifest_BuildConfig cfg = batt_m_batt_lang__manifest_effective_build(arena, m, os_name);
    batt_slice_text cflags = ((batt_slice_text){ .ptr = nullptr, .len = 0 });
    batt_slice_text ldflags = ((batt_slice_text){ .ptr = nullptr, .len = 0 });
    {
        batt_slice_text _batt_it_19 = cfg.pkg_config;
        for (size_t _batt_i_19 = 0; _batt_i_19 < _batt_it_19.len; _batt_i_19++) {
            batt_text pkg = _batt_it_19.ptr[_batt_i_19];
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

static batt_m_batt_lang__manifest_FlagsResult batt_fn_resolve_graph_build_flags_io(batt_arena *arena, batt_proc_Proc *proc, const batt_m_batt_lang__manifest_PackageGraph *g, batt_text os_name) {
    batt_slice_text cflags = ((batt_slice_text){ .ptr = nullptr, .len = 0 });
    batt_slice_text ldflags = ((batt_slice_text){ .ptr = nullptr, .len = 0 });
    {
        batt_slice_m_batt_lang__manifest_Manifest _batt_it_20 = batt_m_batt_lang__manifest_PackageGraph_packages(arena, g);
        for (size_t _batt_i_20 = 0; _batt_i_20 < _batt_it_20.len; _batt_i_20++) {
            batt_m_batt_lang__manifest_Manifest pkg = _batt_it_20.ptr[_batt_i_20];
            batt_m_batt_lang__manifest_FlagsResult _batt_m_21 = batt_fn_resolve_build_flags_io(arena, proc, pkg, os_name);
            if (_batt_m_21.tag != batt_m_batt_lang__manifest_FlagsResult_tag_Ok) {
                batt_m_util__diag_Diag d = _batt_m_21.data.Err;
                return (batt_m_batt_lang__manifest_FlagsResult){ .tag = batt_m_batt_lang__manifest_FlagsResult_tag_Err, .data = { .Err = d } };
            }
            batt_m_batt_lang__manifest_ResolvedFlags rf = _batt_m_21.data.Ok;
            cflags = batt_m_batt_lang__manifest_concat_text_slices(arena, cflags, rf.cflags);
            ldflags = batt_m_batt_lang__manifest_concat_text_slices(arena, ldflags, rf.ldflags);
        }
    }
    batt_m_batt_lang__manifest_FlagsResult _batt_m_22 = batt_fn_resolve_build_flags_io(arena, proc, batt_m_batt_lang__manifest_PackageGraph_root(arena, g), os_name);
    if (_batt_m_22.tag != batt_m_batt_lang__manifest_FlagsResult_tag_Ok) {
        batt_m_util__diag_Diag d = _batt_m_22.data.Err;
        return (batt_m_batt_lang__manifest_FlagsResult){ .tag = batt_m_batt_lang__manifest_FlagsResult_tag_Err, .data = { .Err = d } };
    }
    batt_m_batt_lang__manifest_ResolvedFlags rf_root = _batt_m_22.data.Ok;
    cflags = batt_m_batt_lang__manifest_concat_text_slices(arena, cflags, rf_root.cflags);
    ldflags = batt_m_batt_lang__manifest_concat_text_slices(arena, ldflags, rf_root.ldflags);
    return (batt_m_batt_lang__manifest_FlagsResult){ .tag = batt_m_batt_lang__manifest_FlagsResult_tag_Ok, .data = { .Ok = (batt_m_batt_lang__manifest_ResolvedFlags){ .cflags = cflags, .ldflags = ldflags } } };
}

static bool batt_fn_is_pure_source_name(batt_arena *, batt_text name) {
    return (((((batt_text_ends_with(name, BATT_TEXT(".bt")) && !batt_text_ends_with(name, BATT_TEXT(".h.bt"))) && !batt_text_ends_with(name, BATT_TEXT(".ph.bt"))) && !batt_text_ends_with(name, BATT_TEXT(".p.bt"))) && !batt_text_ends_with(name, BATT_TEXT(".platform.bt"))) && !batt_text_ends_with(name, BATT_TEXT(".effect.bt")));
}

static void batt_fn_scan_dir_modules(batt_arena *arena, batt_fs_Fs *fs, batt_text dir, batt_m_util__list__T_batt_lang__loader_ModuleSource_List *out) {
    batt_fs_PathKind _batt_m_23 = batt_fs_Fs_stat(arena, fs, dir);
    if (_batt_m_23 != batt_fs_PathKind_Dir) {
        return;
    }
    batt_fs_DirListResult _batt_m_24 = batt_fs_Fs_list_dir(arena, fs, dir);
    if (_batt_m_24.tag != batt_fs_DirListResult_tag_Ok) {
        return;
    }
    batt_slice_text entries = _batt_m_24.data.Ok;
    batt_m_batt_lang__loader_SourceEntry empty_ent = (batt_m_batt_lang__loader_SourceEntry){ .path = BATT_TEXT(""), .content = BATT_TEXT("") };
    {
        batt_slice_text _batt_it_25 = entries;
        for (size_t _batt_i_25 = 0; _batt_i_25 < _batt_it_25.len; _batt_i_25++) {
            batt_text ent_name = _batt_it_25.ptr[_batt_i_25];
            bool is_ph = batt_text_ends_with(ent_name, BATT_TEXT(".ph.bt"));
            bool is_h = (!is_ph && batt_text_ends_with(ent_name, BATT_TEXT(".h.bt")));
            if (is_h || is_ph) {
                batt_text bh_path = batt_m_util__strbuf_path_join(arena, dir, ent_name);
                {
                    batt_fs_PathKind _batt_m_26 = batt_fs_Fs_stat(arena, fs, bh_path);
                    if (_batt_m_26 == batt_fs_PathKind_File) {
                        batt_fs_ReadResult _batt_m_27 = batt_fs_Fs_read_file(arena, fs, bh_path);
                        if (_batt_m_27.tag != batt_fs_ReadResult_tag_Ok) {
                            continue;
                        }
                        batt_text bh_src = _batt_m_27.data.Ok;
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
                            batt_fs_PathKind _batt_m_28 = batt_fs_Fs_stat(arena, fs, impl_path);
                            switch (_batt_m_28) {
                            case batt_fs_PathKind_File: {
                                {
                                    batt_fs_ReadResult _batt_m_29 = batt_fs_Fs_read_file(arena, fs, impl_path);
                                    if (_batt_m_29.tag == batt_fs_ReadResult_tag_Ok) {
                                        batt_text src = _batt_m_29.data.Ok;
                                        has_impl = true;
                                        batt_m_util__list__T_batt_lang__loader_SourceEntry_List_push(arena, &impl_files, (batt_m_batt_lang__loader_SourceEntry){ .path = impl_path, .content = src });
                                    }
                                }
                                break;
                            }
                            case batt_fs_PathKind_Dir: {
                                {
                                    batt_fs_DirListResult _batt_m_30 = batt_fs_Fs_list_dir(arena, fs, impl_path);
                                    if (_batt_m_30.tag == batt_fs_DirListResult_tag_Ok) {
                                        batt_slice_text sub_entries = _batt_m_30.data.Ok;
                                        has_impl = true;
                                        impl_is_dir = true;
                                        {
                                            batt_slice_text _batt_it_31 = sub_entries;
                                            for (size_t _batt_i_31 = 0; _batt_i_31 < _batt_it_31.len; _batt_i_31++) {
                                                batt_text sub_name = _batt_it_31.ptr[_batt_i_31];
                                                if (batt_fn_is_pure_source_name(arena, sub_name) || (is_ph && batt_text_ends_with(sub_name, BATT_TEXT(".p.bt")))) {
                                                    batt_text fp = batt_m_util__strbuf_path_join(arena, impl_path, sub_name);
                                                    {
                                                        batt_fs_PathKind _batt_m_32 = batt_fs_Fs_stat(arena, fs, fp);
                                                        if (_batt_m_32 == batt_fs_PathKind_File) {
                                                            {
                                                                batt_fs_ReadResult _batt_m_33 = batt_fs_Fs_read_file(arena, fs, fp);
                                                                if (_batt_m_33.tag == batt_fs_ReadResult_tag_Ok) {
                                                                    batt_text src = _batt_m_33.data.Ok;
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

static batt_slice_m_batt_lang__loader_ModuleSource batt_fn_collect_graph_module_sources(batt_arena *arena, batt_fs_Fs *fs, const batt_m_batt_lang__manifest_PackageGraph *graph) {
    batt_slice_m_batt_lang__loader_SourceEntry empty_se = ((batt_slice_m_batt_lang__loader_SourceEntry){ .ptr = nullptr, .len = 0 });
    batt_m_batt_lang__loader_ModuleSource dummy_ms = (batt_m_batt_lang__loader_ModuleSource){ .pkg_dir = BATT_TEXT(""), .mod_name = BATT_TEXT(""), .bh_path = BATT_TEXT(""), .bh_src = BATT_TEXT(""), .has_impl = false, .impl_is_dir = false, .impl_path = BATT_TEXT(""), .impl_files = empty_se };
    batt_m_util__list__T_batt_lang__loader_ModuleSource_List *out = _batt_new_m_util__list__T_batt_lang__loader_ModuleSource_List(arena, _batt_call_fn_batt_m_util__list__T_batt_lang__loader_ModuleSource_make(arena, INT64_C(32), dummy_ms, __FILE__, __LINE__));
    batt_m_batt_lang__manifest_Manifest root_m = batt_m_batt_lang__manifest_PackageGraph_root(arena, graph);
    batt_fn_scan_dir_modules(arena, fs, root_m.dir, out);
    {
        batt_slice_m_batt_lang__manifest_Manifest _batt_it_34 = batt_m_batt_lang__manifest_PackageGraph_packages(arena, graph);
        for (size_t _batt_i_34 = 0; _batt_i_34 < _batt_it_34.len; _batt_i_34++) {
            batt_m_batt_lang__manifest_Manifest pkg = _batt_it_34.ptr[_batt_i_34];
            batt_fn_scan_dir_modules(arena, fs, pkg.dir, out);
            {
                batt_m_batt_lang__manifest_PackageKind _batt_m_35 = pkg.kind;
                if (_batt_m_35.tag == batt_m_batt_lang__manifest_PackageKind_tag_Platform) {
                    batt_fn_scan_dir_modules(arena, fs, batt_m_batt_lang__manifest_modules_dir(arena, pkg), out);
                }
            }
        }
    }
    return batt_m_util__list__T_batt_lang__loader_ModuleSource_List_slice(arena, out);
}

static batt_LoadEffectsResult batt_fn_load_platform_effects(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, const batt_m_batt_lang__manifest_PackageGraph *graph, batt_m_batt_lang__ast_PlatformFile pf) {
    batt_slice_m_batt_lang__ast_EffectItem empty_d = ((batt_slice_m_batt_lang__ast_EffectItem){ .ptr = nullptr, .len = 0 });
    batt_m_batt_lang__loader_LoadedEffect dummy_eff = (batt_m_batt_lang__loader_LoadedEffect){ .pkg_name = BATT_TEXT(""), .alias = BATT_TEXT(""), .file = (batt_m_batt_lang__ast_EffectFile){ .filename = BATT_TEXT(""), .decls = empty_d } };
    batt_m_util__list__T_batt_lang__loader_LoadedEffect_List out = _batt_call_fn_batt_m_util__list__T_batt_lang__loader_LoadedEffect_make(arena, INT64_C(8), dummy_eff, __FILE__, __LINE__);
    batt_m_batt_lang__manifest_Manifest plat_m = _batt_call_fn_batt_m_batt_lang__manifest_PackageGraph_plat(arena, graph, __FILE__, __LINE__);
    batt_slice_m_batt_lang__manifest_Manifest pkgs = batt_m_batt_lang__manifest_PackageGraph_packages(arena, graph);
    {
        batt_slice_m_batt_lang__ast_UseDecl _batt_it_36 = pf.uses;
        for (size_t _batt_i_36 = 0; _batt_i_36 < _batt_it_36.len; _batt_i_36++) {
            batt_m_batt_lang__ast_UseDecl u = _batt_it_36.ptr[_batt_i_36];
            bool has_dep = false;
            {
                batt_slice_m_batt_lang__manifest_DepEntry _batt_it_37 = plat_m.deps;
                for (size_t _batt_i_37 = 0; _batt_i_37 < _batt_it_37.len; _batt_i_37++) {
                    batt_m_batt_lang__manifest_DepEntry dep = _batt_it_37.ptr[_batt_i_37];
                    if (batt_text_eq(dep.name, u.name)) {
                        has_dep = true;
                        break;
                    }
                }
            }
            if (!has_dep) {
                batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, batt_m_util__diag_make(arena, u.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("platform '"), plat_m.name, BATT_TEXT("' does not declare effect dependency '"), u.name, BATT_TEXT("'") }, 5))));
                return ((batt_LoadEffectsResult){ .tag = batt_LoadEffectsResult_tag_Err });
            }
            int64_t pidx = batt_m_batt_lang__manifest_PackageGraph_find_pkg(arena, graph, u.name);
            if (pidx < INT64_C(0)) {
                batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, batt_m_util__diag_make(arena, u.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("effect package '"), u.name, BATT_TEXT("' not found") }, 3))));
                return ((batt_LoadEffectsResult){ .tag = batt_LoadEffectsResult_tag_Err });
            }
            batt_m_batt_lang__manifest_Manifest epkg = _batt_slice_get_m_batt_lang__manifest_Manifest(pkgs, pidx, __FILE__, __LINE__);
            batt_m_batt_lang__manifest_PackageKind _batt_m_38 = epkg.kind;
            if (_batt_m_38.tag != batt_m_batt_lang__manifest_PackageKind_tag_Effect) {
                batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, batt_m_util__diag_make(arena, u.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("dependency '"), u.name, BATT_TEXT("' is not an effect package (expected package.kind = \"effect\")") }, 3))));
                return ((batt_LoadEffectsResult){ .tag = batt_LoadEffectsResult_tag_Err });
            }
            batt_text epath = batt_m_batt_lang__manifest_def_path(arena, epkg);
            batt_fs_ReadResult _batt_m_39 = batt_fs_Fs_read_file(arena, fs, epath);
            switch (_batt_m_39.tag) {
            case batt_fs_ReadResult_tag_Ok: break;
            case batt_fs_ReadResult_tag_NotFound: {
                batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, epath, INT64_C(0), INT64_C(0), __FILE__, __LINE__), BATT_TEXT("effect .effect.bt file not found"))));
                return ((batt_LoadEffectsResult){ .tag = batt_LoadEffectsResult_tag_Err });
            }
            case batt_fs_ReadResult_tag_IoError: {
                batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, epath, INT64_C(0), INT64_C(0), __FILE__, __LINE__), BATT_TEXT("failed to read effect .effect.bt file"))));
                return ((batt_LoadEffectsResult){ .tag = batt_LoadEffectsResult_tag_Err });
            }
            }
            batt_text esrc = _batt_m_39.data.Ok;
            batt_m_batt_lang__parser_ParseEffectResult _batt_m_40 = batt_m_batt_lang__parser_parse_effect(arena, epath, esrc);
            if (_batt_m_40.tag != batt_m_batt_lang__parser_ParseEffectResult_tag_Ok) {
                batt_m_util__diag_Diag d = _batt_m_40.data.Err;
                batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, d));
                return ((batt_LoadEffectsResult){ .tag = batt_LoadEffectsResult_tag_Err });
            }
            batt_m_batt_lang__ast_EffectFile ef = _batt_m_40.data.Ok;
            batt_m_util__list__T_batt_lang__loader_LoadedEffect_List_push(arena, &out, (batt_m_batt_lang__loader_LoadedEffect){ .pkg_name = epkg.name, .alias = u.alias, .file = ef });
        }
    }
    return (batt_LoadEffectsResult){ .tag = batt_LoadEffectsResult_tag_Ok, .data = { .Ok = batt_m_util__list__T_batt_lang__loader_LoadedEffect_List_slice(arena, &out) } };
}

static batt_LoadAppResult batt_fn_load_app_from_graph(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, const batt_m_batt_lang__manifest_PackageGraph *graph) {
    batt_m_batt_lang__manifest_Manifest root_m = batt_m_batt_lang__manifest_PackageGraph_root(arena, graph);
    batt_m_batt_lang__manifest_PackageKind _batt_m_41 = root_m.kind;
    if (_batt_m_41.tag != batt_m_batt_lang__manifest_PackageKind_tag_App) {
        batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, batt_m_util__strbuf_path_join(arena, root_m.dir, BATT_TEXT("batt.toml")), INT64_C(0), INT64_C(0), __FILE__, __LINE__), BATT_TEXT("expected package.kind = \"app\""))));
        return ((batt_LoadAppResult){ .tag = batt_LoadAppResult_tag_Err });
    }
    batt_m_batt_lang__manifest_Manifest plat_m = _batt_call_fn_batt_m_batt_lang__manifest_PackageGraph_plat(arena, graph, __FILE__, __LINE__);
    batt_text main_path = batt_m_batt_lang__manifest_entry_path(arena, root_m);
    batt_fs_ReadResult _batt_m_42 = batt_fs_Fs_read_file(arena, fs, main_path);
    switch (_batt_m_42.tag) {
    case batt_fs_ReadResult_tag_Ok: break;
    case batt_fs_ReadResult_tag_NotFound: {
        batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, main_path, INT64_C(0), INT64_C(0), __FILE__, __LINE__), BATT_TEXT("entry file not found"))));
        return ((batt_LoadAppResult){ .tag = batt_LoadAppResult_tag_Err });
    }
    case batt_fs_ReadResult_tag_IoError: {
        batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, main_path, INT64_C(0), INT64_C(0), __FILE__, __LINE__), BATT_TEXT("failed to read entry file"))));
        return ((batt_LoadAppResult){ .tag = batt_LoadAppResult_tag_Err });
    }
    }
    batt_text content = _batt_m_42.data.Ok;
    batt_m_batt_lang__parser_ParseSourceResult _batt_m_43 = batt_m_batt_lang__parser_parse_source(arena, main_path, content);
    if (_batt_m_43.tag != batt_m_batt_lang__parser_ParseSourceResult_tag_Ok) {
        batt_m_util__diag_Diag d = _batt_m_43.data.Err;
        batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, d));
        return ((batt_LoadAppResult){ .tag = batt_LoadAppResult_tag_Err });
    }
    batt_m_batt_lang__ast_SourceFile sf = _batt_m_43.data.Ok;
    if ((batt_text_len(sf.platform_name) > INT64_C(0)) && !batt_text_eq(sf.platform_name, plat_m.name)) {
        batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, batt_m_util__diag_make(arena, sf.platform_pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("file declares platform '"), sf.platform_name, BATT_TEXT("', expected '"), plat_m.name, BATT_TEXT("' from batt.toml") }, 5))));
        return ((batt_LoadAppResult){ .tag = batt_LoadAppResult_tag_Err });
    }
    batt_text bp_p = batt_m_batt_lang__manifest_def_path(arena, plat_m);
    batt_fs_ReadResult _batt_m_44 = batt_fs_Fs_read_file(arena, fs, bp_p);
    switch (_batt_m_44.tag) {
    case batt_fs_ReadResult_tag_Ok: break;
    case batt_fs_ReadResult_tag_NotFound: {
        batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, bp_p, INT64_C(0), INT64_C(0), __FILE__, __LINE__), BATT_TEXT("platform .platform.bt file not found"))));
        return ((batt_LoadAppResult){ .tag = batt_LoadAppResult_tag_Err });
    }
    case batt_fs_ReadResult_tag_IoError: {
        batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, bp_p, INT64_C(0), INT64_C(0), __FILE__, __LINE__), BATT_TEXT("failed to read platform .platform.bt file"))));
        return ((batt_LoadAppResult){ .tag = batt_LoadAppResult_tag_Err });
    }
    }
    batt_text bp_src = _batt_m_44.data.Ok;
    batt_m_batt_lang__parser_ParsePlatformResult _batt_m_45 = batt_m_batt_lang__parser_parse_platform(arena, bp_p, bp_src);
    if (_batt_m_45.tag != batt_m_batt_lang__parser_ParsePlatformResult_tag_Ok) {
        batt_m_util__diag_Diag d = _batt_m_45.data.Err;
        batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, d));
        return ((batt_LoadAppResult){ .tag = batt_LoadAppResult_tag_Err });
    }
    batt_m_batt_lang__ast_PlatformFile pf = _batt_m_45.data.Ok;
    batt_LoadEffectsResult _batt_m_46 = batt_fn_load_platform_effects(arena, cli, fs, graph, pf);
    if (_batt_m_46.tag != batt_LoadEffectsResult_tag_Ok) {
        return ((batt_LoadAppResult){ .tag = batt_LoadAppResult_tag_Err });
    }
    batt_slice_m_batt_lang__loader_LoadedEffect effects = _batt_m_46.data.Ok;
    batt_slice_m_batt_lang__loader_ModuleSource mod_sources = batt_fn_collect_graph_module_sources(arena, fs, graph);
    batt_m_batt_lang__loader_LoadResult _batt_m_47 = batt_m_batt_lang__loader_load(arena, sf, graph, mod_sources);
    if (_batt_m_47.tag != batt_m_batt_lang__loader_LoadResult_tag_Ok) {
        batt_m_util__diag_Diag d = _batt_m_47.data.Err;
        batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, d));
        return ((batt_LoadAppResult){ .tag = batt_LoadAppResult_tag_Err });
    }
    batt_slice_m_batt_lang__loader_Module mods = _batt_m_47.data.Ok;
    batt_m_batt_lang__loader_EmbedSpecResult _batt_m_48 = batt_m_batt_lang__loader_collect_embed_specs(arena, sf, mods, root_m.dir);
    if (_batt_m_48.tag != batt_m_batt_lang__loader_EmbedSpecResult_tag_Ok) {
        batt_m_util__diag_Diag d = _batt_m_48.data.Err;
        batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, d));
        return ((batt_LoadAppResult){ .tag = batt_LoadAppResult_tag_Err });
    }
    batt_slice_m_batt_lang__loader_EmbedSpec specs = _batt_m_48.data.Ok;
    batt_m_batt_lang__loader_EmbedAsset dummy_emb = (batt_m_batt_lang__loader_EmbedAsset){ .pkg_name = BATT_TEXT(""), .rel_path = BATT_TEXT(""), .bundle_name = BATT_TEXT(""), .is_empty = true, .is_valid_utf8 = true, .content = BATT_TEXT("") };
    batt_m_util__list__T_batt_lang__loader_EmbedAsset_List emb_list = _batt_call_fn_batt_m_util__list__T_batt_lang__loader_EmbedAsset_make(arena, INT64_C(8), dummy_emb, __FILE__, __LINE__);
    {
        batt_slice_m_batt_lang__loader_EmbedSpec _batt_it_49 = specs;
        for (size_t _batt_i_49 = 0; _batt_i_49 < _batt_it_49.len; _batt_i_49++) {
            int64_t idx = (int64_t)_batt_i_49;
            batt_m_batt_lang__loader_EmbedSpec spec = _batt_it_49.ptr[_batt_i_49];
            batt_text full_path = batt_m_util__strbuf_path_join(arena, spec.pkg_dir, spec.rel_path);
            batt_fs_ReadResult _batt_m_50 = batt_fs_Fs_read_file(arena, fs, full_path);
            switch (_batt_m_50.tag) {
            case batt_fs_ReadResult_tag_Ok: break;
            case batt_fs_ReadResult_tag_NotFound: {
                batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, batt_m_util__diag_make(arena, spec.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("embedded file not found: '"), spec.rel_path, BATT_TEXT("'") }, 3))));
                return ((batt_LoadAppResult){ .tag = batt_LoadAppResult_tag_Err });
            }
            case batt_fs_ReadResult_tag_IoError: {
                batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, batt_m_util__diag_make(arena, spec.pos, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("failed to read embedded file: '"), spec.rel_path, BATT_TEXT("'") }, 3))));
                return ((batt_LoadAppResult){ .tag = batt_LoadAppResult_tag_Err });
            }
            }
            batt_text emb_content = _batt_m_50.data.Ok;
            batt_m_batt_lang__loader_EmbedAssetResult _batt_m_51 = _batt_call_fn_batt_m_batt_lang__loader_build_embed_asset(arena, idx, spec, emb_content, __FILE__, __LINE__);
            if (_batt_m_51.tag != batt_m_batt_lang__loader_EmbedAssetResult_tag_Ok) {
                batt_m_util__diag_Diag d = _batt_m_51.data.Err;
                batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, d));
                return ((batt_LoadAppResult){ .tag = batt_LoadAppResult_tag_Err });
            }
            batt_m_batt_lang__loader_EmbedAsset asset = _batt_m_51.data.Ok;
            batt_m_util__list__T_batt_lang__loader_EmbedAsset_List_push(arena, &emb_list, asset);
        }
    }
    batt_slice_m_batt_lang__loader_EmbedAsset embeds = batt_m_util__list__T_batt_lang__loader_EmbedAsset_List_slice(arena, &emb_list);
    return (batt_LoadAppResult){ .tag = batt_LoadAppResult_tag_Ok, .data = { .Ok = (batt_LoadedApp){ .graph = graph, .sf = sf, .pf = pf, .effects = effects, .mods = mods, .embeds = embeds } } };
}

static int64_t batt_fn_write_embed_assets(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, batt_text out_dir, batt_slice_m_batt_lang__loader_EmbedAsset embeds) {
    bool has_non_empty = false;
    {
        batt_slice_m_batt_lang__loader_EmbedAsset _batt_it_52 = embeds;
        for (size_t _batt_i_52 = 0; _batt_i_52 < _batt_it_52.len; _batt_i_52++) {
            batt_m_batt_lang__loader_EmbedAsset emb = _batt_it_52.ptr[_batt_i_52];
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
    batt_fs_IoStatus _batt_m_53 = batt_fs_Fs_mkdir_all(arena, fs, emb_dir);
    if (_batt_m_53 != batt_fs_IoStatus_Ok) {
        batt_cli_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to create embeds directory"));
        return INT64_C(1);
    }
    {
        batt_slice_m_batt_lang__loader_EmbedAsset _batt_it_54 = embeds;
        for (size_t _batt_i_54 = 0; _batt_i_54 < _batt_it_54.len; _batt_i_54++) {
            batt_m_batt_lang__loader_EmbedAsset emb = _batt_it_54.ptr[_batt_i_54];
            if (!emb.is_empty) {
                batt_text dst = batt_m_util__strbuf_path_join(arena, emb_dir, emb.bundle_name);
                batt_fs_IoStatus _batt_m_55 = batt_fs_Fs_write_file(arena, fs, dst, emb.content);
                if (_batt_m_55 != batt_fs_IoStatus_Ok) {
                    batt_cli_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to write embedded asset"));
                    return INT64_C(1);
                }
            }
        }
    }
    return INT64_C(0);
}

static int64_t batt_fn_inspect_load(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, batt_text target) {
    batt_m_batt_lang__manifest_GraphResult _batt_m_56 = batt_fn_load_graph_io(arena, fs, target);
    if (_batt_m_56.tag != batt_m_batt_lang__manifest_GraphResult_tag_Ok) {
        batt_m_util__diag_Diag d = _batt_m_56.data.Err;
        batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, d));
        return INT64_C(1);
    }
    const batt_m_batt_lang__manifest_PackageGraph *graph = _batt_m_56.data.Ok;
    batt_LoadAppResult _batt_m_57 = batt_fn_load_app_from_graph(arena, cli, fs, graph);
    if (_batt_m_57.tag != batt_LoadAppResult_tag_Ok) {
        return INT64_C(1);
    }
    batt_LoadedApp app = _batt_m_57.data.Ok;
    batt_m_batt_lang__manifest_Manifest plat_m = _batt_call_fn_batt_m_batt_lang__manifest_PackageGraph_plat(arena, app.graph, __FILE__, __LINE__);
    batt_cli_Cli_println(arena, cli, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("platform "), plat_m.name, BATT_TEXT(" ("), plat_m.version, BATT_TEXT("): "), batt_i64_to_text(arena, (int64_t)app.mods.len), BATT_TEXT(" modules") }, 7));
    {
        batt_slice_m_batt_lang__loader_Module _batt_it_58 = app.mods;
        for (size_t _batt_i_58 = 0; _batt_i_58 < _batt_it_58.len; _batt_i_58++) {
            batt_m_batt_lang__loader_Module m = _batt_it_58.ptr[_batt_i_58];
            batt_cli_Cli_println(arena, cli, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("  "), m.name, BATT_TEXT(" ("), batt_i64_to_text(arena, (int64_t)m.files.len), BATT_TEXT(" files)") }, 5));
        }
    }
    return INT64_C(0);
}

static int64_t batt_fn_run_check(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, batt_text target) {
    {
        batt_arena_mark _batt_am_0 = batt_arena_enter(arena);
        batt_m_batt_lang__manifest_GraphResult _batt_m_59 = batt_fn_load_graph_io(arena, fs, target);
        if (_batt_m_59.tag != batt_m_batt_lang__manifest_GraphResult_tag_Ok) {
            batt_m_util__diag_Diag d = _batt_m_59.data.Err;
            batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, d));
            {
                int64_t _batt_result = INT64_C(1);
                batt_arena_leave(arena, _batt_am_0);
                return _batt_result;
            }
        }
        const batt_m_batt_lang__manifest_PackageGraph *graph = _batt_m_59.data.Ok;
        batt_LoadAppResult _batt_m_60 = batt_fn_load_app_from_graph(arena, cli, fs, graph);
        if (_batt_m_60.tag != batt_LoadAppResult_tag_Ok) {
            {
                int64_t _batt_result = INT64_C(1);
                batt_arena_leave(arena, _batt_am_0);
                return _batt_result;
            }
        }
        batt_LoadedApp app = _batt_m_60.data.Ok;
        batt_m_batt_lang__checker_CheckResult _batt_m_61 = batt_m_batt_lang__checker_check_program(arena, app.pf, app.effects, app.mods, app.sf, app.embeds);
        if (_batt_m_61.tag != batt_m_batt_lang__checker_CheckResult_tag_Ok) {
            batt_m_util__diag_Diag d = _batt_m_61.data.Err;
            batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, d));
            {
                int64_t _batt_result = INT64_C(1);
                batt_arena_leave(arena, _batt_am_0);
                return _batt_result;
            }
        }
        {
            int64_t _batt_result = INT64_C(0);
            batt_arena_leave(arena, _batt_am_0);
            return _batt_result;
        }
    }
    return INT64_C(0);
}

static int64_t batt_fn_run_emit_effect_file(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, batt_text pkg_name, batt_text eff_path, batt_text out_path) {
    {
        batt_arena_mark _batt_am_1 = batt_arena_enter(arena);
        batt_fs_ReadResult _batt_m_62 = batt_fs_Fs_read_file(arena, fs, eff_path);
        switch (_batt_m_62.tag) {
        case batt_fs_ReadResult_tag_Ok: break;
        case batt_fs_ReadResult_tag_NotFound: {
            batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, eff_path, INT64_C(0), INT64_C(0), __FILE__, __LINE__), BATT_TEXT("file not found"))));
            {
                int64_t _batt_result = INT64_C(1);
                batt_arena_leave(arena, _batt_am_1);
                return _batt_result;
            }
        }
        case batt_fs_ReadResult_tag_IoError: {
            batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, eff_path, INT64_C(0), INT64_C(0), __FILE__, __LINE__), BATT_TEXT("failed to read file"))));
            {
                int64_t _batt_result = INT64_C(1);
                batt_arena_leave(arena, _batt_am_1);
                return _batt_result;
            }
        }
        }
        batt_text src = _batt_m_62.data.Ok;
        batt_m_batt_lang__parser_ParseEffectResult _batt_m_63 = batt_m_batt_lang__parser_parse_effect(arena, eff_path, src);
        if (_batt_m_63.tag != batt_m_batt_lang__parser_ParseEffectResult_tag_Ok) {
            batt_m_util__diag_Diag d = _batt_m_63.data.Err;
            batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, d));
            {
                int64_t _batt_result = INT64_C(1);
                batt_arena_leave(arena, _batt_am_1);
                return _batt_result;
            }
        }
        batt_m_batt_lang__ast_EffectFile ef = _batt_m_63.data.Ok;
        batt_m_batt_lang__loader_LoadedEffect eff = (batt_m_batt_lang__loader_LoadedEffect){ .pkg_name = pkg_name, .alias = pkg_name, .file = ef };
        batt_text hdr = batt_m_codegen_emit_effect_header(arena, eff, false);
        if (batt_text_len(out_path) > INT64_C(0)) {
            batt_fs_IoStatus _batt_m_64 = batt_fs_Fs_write_file(arena, fs, out_path, hdr);
            if (_batt_m_64 != batt_fs_IoStatus_Ok) {
                batt_cli_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to write generated header"));
                {
                    int64_t _batt_result = INT64_C(1);
                    batt_arena_leave(arena, _batt_am_1);
                    return _batt_result;
                }
            }
        } else {
            batt_cli_Cli_print(arena, cli, hdr);
        }
        {
            int64_t _batt_result = INT64_C(0);
            batt_arena_leave(arena, _batt_am_1);
            return _batt_result;
        }
    }
    return INT64_C(1);
}

static int64_t batt_fn_run_emit_platform_pkg(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, const batt_m_batt_lang__manifest_PackageGraph *graph, batt_text out_path) {
    batt_text bp_path = batt_m_batt_lang__manifest_def_path(arena, batt_m_batt_lang__manifest_PackageGraph_root(arena, graph));
    batt_fs_ReadResult _batt_m_65 = batt_fs_Fs_read_file(arena, fs, bp_path);
    switch (_batt_m_65.tag) {
    case batt_fs_ReadResult_tag_Ok: break;
    case batt_fs_ReadResult_tag_NotFound: {
        batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, bp_path, INT64_C(0), INT64_C(0), __FILE__, __LINE__), BATT_TEXT("file not found"))));
        return INT64_C(1);
    }
    case batt_fs_ReadResult_tag_IoError: {
        batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, batt_m_util__diag_make(arena, _batt_call_fn_batt_m_util__diag_make_pos(arena, bp_path, INT64_C(0), INT64_C(0), __FILE__, __LINE__), BATT_TEXT("failed to read file"))));
        return INT64_C(1);
    }
    }
    batt_text src = _batt_m_65.data.Ok;
    batt_m_batt_lang__parser_ParsePlatformResult _batt_m_66 = batt_m_batt_lang__parser_parse_platform(arena, bp_path, src);
    if (_batt_m_66.tag != batt_m_batt_lang__parser_ParsePlatformResult_tag_Ok) {
        batt_m_util__diag_Diag d = _batt_m_66.data.Err;
        batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, d));
        return INT64_C(1);
    }
    batt_m_batt_lang__ast_PlatformFile pf = _batt_m_66.data.Ok;
    batt_LoadEffectsResult _batt_m_67 = batt_fn_load_platform_effects(arena, cli, fs, graph, pf);
    if (_batt_m_67.tag != batt_LoadEffectsResult_tag_Ok) {
        return INT64_C(1);
    }
    batt_slice_m_batt_lang__loader_LoadedEffect effects = _batt_m_67.data.Ok;
    batt_text hdr = batt_m_codegen_emit_header(arena, pf, effects, false);
    if (batt_text_len(out_path) > INT64_C(0)) {
        batt_fs_IoStatus _batt_m_68 = batt_fs_Fs_write_file(arena, fs, out_path, hdr);
        if (_batt_m_68 != batt_fs_IoStatus_Ok) {
            batt_cli_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to write generated header"));
            return INT64_C(1);
        }
    } else {
        batt_cli_Cli_print(arena, cli, hdr);
    }
    return INT64_C(0);
}

static int64_t batt_fn_emit_loaded_app(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, batt_LoadedApp app, batt_text out_dir) {
    batt_m_batt_lang__checker_CheckResult _batt_m_69 = batt_m_batt_lang__checker_check_program(arena, app.pf, app.effects, app.mods, app.sf, app.embeds);
    if (_batt_m_69.tag != batt_m_batt_lang__checker_CheckResult_tag_Ok) {
        batt_m_util__diag_Diag d = _batt_m_69.data.Err;
        batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, d));
        return INT64_C(1);
    }
    batt_m_batt_lang__checker_CheckedProgram prog = _batt_m_69.data.Ok;
    batt_fs_IoStatus _batt_m_70 = batt_fs_Fs_mkdir_all(arena, fs, out_dir);
    if (_batt_m_70 != batt_fs_IoStatus_Ok) {
        batt_cli_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to create output directory"));
        return INT64_C(1);
    }
    if (batt_fn_write_embed_assets(arena, cli, fs, out_dir, app.embeds) != INT64_C(0)) {
        return INT64_C(1);
    }
    batt_fs_IoStatus _batt_m_71 = batt_fs_Fs_write_file(arena, fs, batt_m_util__strbuf_path_join(arena, out_dir, BATT_TEXT("_batt_runtime.h")), batt_m_codegen_emit_runtime_only_header(arena, false));
    if (_batt_m_71 != batt_fs_IoStatus_Ok) {
        batt_cli_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to write runtime header"));
        return INT64_C(1);
    }
    {
        batt_slice_m_batt_lang__loader_LoadedEffect _batt_it_72 = app.effects;
        for (size_t _batt_i_72 = 0; _batt_i_72 < _batt_it_72.len; _batt_i_72++) {
            batt_m_batt_lang__loader_LoadedEffect eff = _batt_it_72.ptr[_batt_i_72];
            batt_text eh_name = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("eff_"), eff.pkg_name, BATT_TEXT(".h") }, 3);
            batt_fs_IoStatus _batt_m_73 = batt_fs_Fs_write_file(arena, fs, batt_m_util__strbuf_path_join(arena, out_dir, eh_name), batt_m_codegen_emit_effect_header(arena, eff, false));
            if (_batt_m_73 != batt_fs_IoStatus_Ok) {
                batt_cli_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to write effect header"));
                return INT64_C(1);
            }
        }
    }
    batt_m_batt_lang__manifest_Manifest plat_m = _batt_call_fn_batt_m_batt_lang__manifest_PackageGraph_plat(arena, app.graph, __FILE__, __LINE__);
    batt_text hdr_name = batt_text_join(arena, (const batt_text[]){ plat_m.name, BATT_TEXT(".h") }, 2);
    batt_text plat_hdr_name = BATT_TEXT("_batt_plat.h");
    batt_fs_IoStatus _batt_m_74 = batt_fs_Fs_write_file(arena, fs, batt_m_util__strbuf_path_join(arena, out_dir, hdr_name), batt_m_codegen_emit_header(arena, app.pf, app.effects, false));
    if (_batt_m_74 != batt_fs_IoStatus_Ok) {
        batt_cli_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to write generated header"));
        return INT64_C(1);
    }
    batt_fs_IoStatus _batt_m_75 = batt_fs_Fs_write_file(arena, fs, batt_m_util__strbuf_path_join(arena, out_dir, plat_hdr_name), batt_m_codegen_emit_platform_header(arena, prog, hdr_name, false));
    if (_batt_m_75 != batt_fs_IoStatus_Ok) {
        batt_cli_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to write platform header"));
        return INT64_C(1);
    }
    {
        batt_slice_m_batt_lang__checker_ModuleInfo _batt_it_76 = prog.modules;
        for (size_t _batt_i_76 = 0; _batt_i_76 < _batt_it_76.len; _batt_i_76++) {
            int64_t mi = (int64_t)_batt_i_76;
            batt_m_batt_lang__checker_ModuleInfo pm = _batt_it_76.ptr[_batt_i_76];
            batt_text mod_h_file = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("mod_"), pm.name, BATT_TEXT(".h") }, 3);
            batt_text mod_h = _batt_call_fn_batt_m_codegen_emit_module_header(arena, prog, plat_hdr_name, mi, false, __FILE__, __LINE__);
            batt_fs_IoStatus _batt_m_77 = batt_fs_Fs_write_file(arena, fs, batt_m_util__strbuf_path_join(arena, out_dir, mod_h_file), mod_h);
            if (_batt_m_77 != batt_fs_IoStatus_Ok) {
                batt_cli_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to write generated module header"));
                return INT64_C(1);
            }
            batt_text mod_c_file = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("mod_"), pm.name, BATT_TEXT(".c") }, 3);
            batt_text mod_c = _batt_call_fn_batt_m_codegen_emit_module_source(arena, prog, plat_hdr_name, mi, false, __FILE__, __LINE__);
            batt_fs_IoStatus _batt_m_78 = batt_fs_Fs_write_file(arena, fs, batt_m_util__strbuf_path_join(arena, out_dir, mod_c_file), mod_c);
            if (_batt_m_78 != batt_fs_IoStatus_Ok) {
                batt_cli_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to write generated module C file"));
                return INT64_C(1);
            }
        }
    }
    batt_text main_c = batt_m_codegen_emit_main_source(arena, prog, plat_hdr_name, false);
    batt_fs_IoStatus _batt_m_79 = batt_fs_Fs_write_file(arena, fs, batt_m_util__strbuf_path_join(arena, out_dir, BATT_TEXT("main.c")), main_c);
    if (_batt_m_79 != batt_fs_IoStatus_Ok) {
        batt_cli_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to write generated main.c"));
        return INT64_C(1);
    }
    return INT64_C(0);
}

static int64_t batt_fn_run_emit(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, batt_text target, batt_text out_path) {
    if (batt_text_ends_with(target, BATT_TEXT(".effect.bt"))) {
        batt_text base = batt_m_util__strbuf_path_base(arena, target);
        batt_text pkg_name = batt_text_sub(base, INT64_C(0), true, batt_sub_i64(batt_text_len(base), INT64_C(10)));
        return batt_fn_run_emit_effect_file(arena, cli, fs, pkg_name, target, out_path);
    }
    {
        batt_arena_mark _batt_am_2 = batt_arena_enter(arena);
        batt_m_batt_lang__manifest_GraphResult _batt_m_80 = batt_fn_load_graph_io(arena, fs, target);
        if (_batt_m_80.tag != batt_m_batt_lang__manifest_GraphResult_tag_Ok) {
            batt_m_util__diag_Diag d = _batt_m_80.data.Err;
            batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, d));
            {
                int64_t _batt_result = INT64_C(1);
                batt_arena_leave(arena, _batt_am_2);
                return _batt_result;
            }
        }
        const batt_m_batt_lang__manifest_PackageGraph *graph = _batt_m_80.data.Ok;
        batt_m_batt_lang__manifest_Manifest root_m = batt_m_batt_lang__manifest_PackageGraph_root(arena, graph);
        {
            batt_m_batt_lang__manifest_PackageKind _batt_m_81 = root_m.kind;
            switch (_batt_m_81.tag) {
            case batt_m_batt_lang__manifest_PackageKind_tag_Platform: {
                {
                    int64_t _batt_result = batt_fn_run_emit_platform_pkg(arena, cli, fs, graph, out_path);
                    batt_arena_leave(arena, _batt_am_2);
                    return _batt_result;
                }
            }
            case batt_m_batt_lang__manifest_PackageKind_tag_Effect: {
                {
                    int64_t _batt_result = batt_fn_run_emit_effect_file(arena, cli, fs, root_m.name, batt_m_batt_lang__manifest_def_path(arena, root_m), out_path);
                    batt_arena_leave(arena, _batt_am_2);
                    return _batt_result;
                }
            }
            case batt_m_batt_lang__manifest_PackageKind_tag_Lib: {
                batt_cli_Cli_eprintln(arena, cli, BATT_TEXT("error: cannot emit library package directly"));
                {
                    int64_t _batt_result = INT64_C(1);
                    batt_arena_leave(arena, _batt_am_2);
                    return _batt_result;
                }
            }
            case batt_m_batt_lang__manifest_PackageKind_tag_App: {
                if (batt_text_len(out_path) == INT64_C(0)) {
                    batt_cli_Cli_eprintln(arena, cli, BATT_TEXT("usage: batt emit -o <dir> [dir|batt.toml]"));
                    {
                        int64_t _batt_result = INT64_C(2);
                        batt_arena_leave(arena, _batt_am_2);
                        return _batt_result;
                    }
                }
                batt_LoadAppResult _batt_m_82 = batt_fn_load_app_from_graph(arena, cli, fs, graph);
                if (_batt_m_82.tag != batt_LoadAppResult_tag_Ok) {
                    {
                        int64_t _batt_result = INT64_C(1);
                        batt_arena_leave(arena, _batt_am_2);
                        return _batt_result;
                    }
                }
                batt_LoadedApp app = _batt_m_82.data.Ok;
                {
                    int64_t _batt_result = batt_fn_emit_loaded_app(arena, cli, fs, app, out_path);
                    batt_arena_leave(arena, _batt_am_2);
                    return _batt_result;
                }
            }
            }
        }
        batt_arena_leave(arena, _batt_am_2);
    }
    return INT64_C(1);
}

static int64_t batt_fn_parse_pos_i64(batt_arena *, batt_text s) {
    if (batt_text_len(s) == INT64_C(0)) {
        {
            int64_t _batt_result = INT64_C(0);
#ifndef BATT_NO_CONTRACTS
            _BATT_CONTRACT((_batt_result >= INT64_C(0)), "ensures failed: parse_pos_i64");
#endif
            return _batt_result;
        }
    }
    int64_t v = INT64_C(0);
    {
        batt_text _batt_it_83 = s;
        for (size_t _batt_i_83 = 0; _batt_i_83 < _batt_it_83.len; _batt_i_83++) {
            uint8_t ch = _batt_it_83.ptr[_batt_i_83];
            int64_t d = batt_sub_i64(batt_u8_to_i64(ch), INT64_C(48));
            if (((d < INT64_C(0)) || (d > INT64_C(9))) || (v > INT64_C(1000000))) {
                {
                    int64_t _batt_result = INT64_C(0);
#ifndef BATT_NO_CONTRACTS
                    _BATT_CONTRACT((_batt_result >= INT64_C(0)), "ensures failed: parse_pos_i64");
#endif
                    return _batt_result;
                }
            }
            v = batt_add_i64(batt_mul_i64(v, INT64_C(10)), d);
        }
    }
    {
        int64_t _batt_result = v;
#ifndef BATT_NO_CONTRACTS
        _BATT_CONTRACT((_batt_result >= INT64_C(0)), "ensures failed: parse_pos_i64");
#endif
        return _batt_result;
    }
}

static batt_ParseBuildOptsResult batt_fn_parse_build_opts(batt_arena *arena, batt_cli_Cli *cli, int64_t start_idx, int64_t argc, bool allow_output) {
    batt_m_util__list__T_text_List rargs = _batt_call_fn_batt_m_util__list__T_text_make(arena, INT64_C(8), BATT_TEXT(""), __FILE__, __LINE__);
    batt_text target = BATT_TEXT("");
    batt_text output = BATT_TEXT("");
    bool no_contracts = false;
    bool unchecked = false;
    int64_t jobs = INT64_C(0);
    int64_t i = start_idx;
    while (i < argc) {
        batt_text a = _batt_call_e_cli_Cli_arg(arena, cli, i, __FILE__, __LINE__);
        if (batt_text_eq(a, BATT_TEXT("--"))) {
            {
                int64_t _batt_e_84 = argc;
                for (int64_t j = batt_add_i64(i, INT64_C(1)); j < _batt_e_84; j++) {
                    batt_m_util__list__T_text_List_push(arena, &rargs, _batt_call_e_cli_Cli_arg(arena, cli, j, __FILE__, __LINE__));
                }
            }
            break;
        }
        if (allow_output && batt_text_eq(a, BATT_TEXT("-o"))) {
            if (batt_add_i64(i, INT64_C(1)) >= argc) {
                return (batt_ParseBuildOptsResult){ .tag = batt_ParseBuildOptsResult_tag_Err, .data = { .Err = BATT_TEXT("error: -o requires an output path argument") } };
            }
            output = _batt_call_e_cli_Cli_arg(arena, cli, batt_add_i64(i, INT64_C(1)), __FILE__, __LINE__);
            i = batt_add_i64(i, INT64_C(2));
        } else if (batt_text_eq(a, BATT_TEXT("-j"))) {
            if (batt_add_i64(i, INT64_C(1)) >= argc) {
                return (batt_ParseBuildOptsResult){ .tag = batt_ParseBuildOptsResult_tag_Err, .data = { .Err = BATT_TEXT("error: -j requires a positive integer argument") } };
            }
            batt_text jv = _batt_call_e_cli_Cli_arg(arena, cli, batt_add_i64(i, INT64_C(1)), __FILE__, __LINE__);
            int64_t parsed = batt_fn_parse_pos_i64(arena, jv);
            if (parsed <= INT64_C(0)) {
                return (batt_ParseBuildOptsResult){ .tag = batt_ParseBuildOptsResult_tag_Err, .data = { .Err = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("error: invalid -j value '"), jv, BATT_TEXT("' (expected positive integer)") }, 3) } };
            }
            jobs = parsed;
            i = batt_add_i64(i, INT64_C(2));
        } else if (batt_text_eq(a, BATT_TEXT("--no-contracts"))) {
            no_contracts = true;
            i = batt_add_i64(i, INT64_C(1));
        } else if (batt_text_eq(a, BATT_TEXT("--unchecked"))) {
            unchecked = true;
            i = batt_add_i64(i, INT64_C(1));
        } else if (batt_text_len(target) == INT64_C(0)) {
            target = a;
            i = batt_add_i64(i, INT64_C(1));
        } else {
            batt_m_util__list__T_text_List_push(arena, &rargs, a);
            i = batt_add_i64(i, INT64_C(1));
        }
    }
    return (batt_ParseBuildOptsResult){ .tag = batt_ParseBuildOptsResult_tag_Ok, .data = { .Ok = (batt_BuildOpts){ .target = target, .output = output, .no_contracts = no_contracts, .unchecked = unchecked, .jobs = jobs, .run_args = batt_m_util__list__T_text_List_slice(arena, &rargs) } } };
}

static batt_HashState batt_fn_make_hash(batt_arena *) {
    return (batt_HashState){ .h1 = INT64_C(5381), .h2 = INT64_C(7919), .total_len = INT64_C(0) };
}

static void batt_HashState_update_text(batt_arena *, batt_HashState *self, batt_text s) {
    int64_t a = self->h1;
    int64_t b = self->h2;
    {
        batt_text _batt_it_85 = s;
        for (size_t _batt_i_85 = 0; _batt_i_85 < _batt_it_85.len; _batt_i_85++) {
            uint8_t ch = _batt_it_85.ptr[_batt_i_85];
            int64_t v = batt_u8_to_i64(ch);
            a = batt_mod_i64((batt_add_i64(batt_mul_i64(a, INT64_C(131)), v)), INT64_C(2147483647));
            b = batt_mod_i64((batt_add_i64(batt_mul_i64(b, INT64_C(137)), v)), INT64_C(2147483629));
        }
    }
    a = batt_mod_i64((batt_add_i64(batt_mul_i64(a, INT64_C(131)), INT64_C(257))), INT64_C(2147483647));
    b = batt_mod_i64((batt_add_i64(batt_mul_i64(b, INT64_C(137)), INT64_C(263))), INT64_C(2147483629));
    self->h1 = a;
    self->h2 = b;
    self->total_len = batt_add_i64(self->total_len, batt_text_len(s));
}

static batt_text batt_HashState_to_key(batt_arena *arena, const batt_HashState *self) {
    {
        batt_text _batt_result = batt_text_join(arena, (const batt_text[]){ batt_i64_to_text(arena, self->h1), BATT_TEXT("_"), batt_i64_to_text(arena, self->h2), BATT_TEXT("_"), batt_i64_to_text(arena, self->total_len) }, 5);
#ifndef BATT_NO_CONTRACTS
        _BATT_CONTRACT((batt_text_len(_batt_result) > INT64_C(0)), "ensures failed: to_key");
#endif
        return _batt_result;
    }
}

static batt_text batt_fn_resolve_cache_dir(batt_arena *arena, batt_fs_Fs *fs, batt_env_Env *env) {
    batt_text dir = BATT_TEXT("");
    {
        batt_env_EnvResult _batt_m_86 = batt_env_Env_get(arena, env, BATT_TEXT("BATT_CACHE_DIR"));
        if (_batt_m_86.tag == batt_env_EnvResult_tag_Found) {
            batt_text v = _batt_m_86.data.Found;
            if (batt_text_len(v) > INT64_C(0)) {
                dir = v;
            }
        }
    }
    if (batt_text_len(dir) == INT64_C(0)) {
        batt_text tmp = BATT_TEXT("/tmp");
        {
            batt_env_EnvResult _batt_m_87 = batt_env_Env_get(arena, env, BATT_TEXT("TMPDIR"));
            if (_batt_m_87.tag == batt_env_EnvResult_tag_Found) {
                batt_text v = _batt_m_87.data.Found;
                if (batt_text_len(v) > INT64_C(0)) {
                    tmp = v;
                }
            }
        }
        dir = batt_m_util__strbuf_path_join(arena, tmp, BATT_TEXT("batt_cache"));
    }
    batt_fs_IoStatus _batt_m_88 = batt_fs_Fs_mkdir_all(arena, fs, dir);
    if (_batt_m_88 != batt_fs_IoStatus_Ok) {
        return BATT_TEXT("");
    }
    return dir;
}

static batt_CompileQueue * batt_fn_make_compile_queue(batt_arena *arena, int64_t pid) {
    batt_CompileJob dummy = (batt_CompileJob){ .c_path = BATT_TEXT(""), .tmp_obj_path = BATT_TEXT(""), .obj_path = BATT_TEXT("") };
    return _batt_new_CompileQueue(arena, (batt_CompileQueue){ .jobs = _batt_new_slice_fill_CompileJob(arena, dummy, INT64_C(16), __FILE__, __LINE__), .len = INT64_C(0), .pid = pid });
}

static void batt_CompileQueue_push_unique(batt_arena *arena, batt_CompileQueue *self, batt_text c_path, batt_text obj_path) {
    {
        int64_t _batt_e_89 = self->len;
        for (int64_t i = INT64_C(0); i < _batt_e_89; i++) {
            if (batt_text_eq(_batt_mut_slice_get_CompileJob(self->jobs, i, __FILE__, __LINE__).obj_path, obj_path)) {
                return;
            }
        }
    }
    if (self->len == (int64_t)self->jobs.len) {
        int64_t nc = batt_mul_i64((int64_t)self->jobs.len, INT64_C(2));
        batt_CompileJob dummy = (batt_CompileJob){ .c_path = BATT_TEXT(""), .tmp_obj_path = BATT_TEXT(""), .obj_path = BATT_TEXT("") };
        batt_mut_slice_CompileJob next = _batt_new_slice_fill_CompileJob(arena, dummy, nc, __FILE__, __LINE__);
        {
            int64_t _batt_e_90 = self->len;
            for (int64_t i = INT64_C(0); i < _batt_e_90; i++) {
                _batt_mut_slice_set_CompileJob(next, i, _batt_mut_slice_get_CompileJob(self->jobs, i, __FILE__, __LINE__), __FILE__, __LINE__);
            }
        }
        self->jobs = next;
    }
    batt_text tmp_obj = batt_text_join(arena, (const batt_text[]){ obj_path, BATT_TEXT("."), batt_i64_to_text(arena, self->pid), BATT_TEXT("."), batt_i64_to_text(arena, self->len), BATT_TEXT(".tmp") }, 6);
    _batt_mut_slice_set_CompileJob(self->jobs, self->len, (batt_CompileJob){ .c_path = c_path, .tmp_obj_path = tmp_obj, .obj_path = obj_path }, __FILE__, __LINE__);
    self->len = batt_add_i64(self->len, INT64_C(1));
}

static batt_text batt_fn_prepare_unit_cached(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, batt_CompileQueue *queue, batt_text cache_dir, batt_text tmp_dir, batt_text unit_name, batt_text c_code, batt_text existing_c_path, batt_HashState base_hash) {
    batt_HashState h = base_hash;
    batt_HashState_update_text(arena, &h, c_code);
    batt_text obj_path = batt_m_util__strbuf_path_join(arena, cache_dir, batt_text_join(arena, (const batt_text[]){ batt_HashState_to_key(arena, &h), BATT_TEXT(".o") }, 2));
    {
        batt_fs_PathKind _batt_m_91 = batt_fs_Fs_stat(arena, fs, obj_path);
        if (_batt_m_91 == batt_fs_PathKind_File) {
            return obj_path;
        }
    }
    batt_text c_path = existing_c_path;
    if (batt_text_len(c_path) == INT64_C(0)) {
        c_path = batt_m_util__strbuf_path_join(arena, tmp_dir, batt_text_join(arena, (const batt_text[]){ unit_name, BATT_TEXT(".c") }, 2));
        batt_fs_IoStatus _batt_m_92 = batt_fs_Fs_write_file(arena, fs, c_path, c_code);
        if (_batt_m_92 != batt_fs_IoStatus_Ok) {
            batt_cli_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to write generated C unit"));
            return BATT_TEXT("");
        }
    }
    _batt_call_fn_batt_CompileQueue_push_unique(arena, queue, c_path, obj_path, __FILE__, __LINE__);
    return obj_path;
}

static batt_slice_text batt_fn_build_compile_argv(batt_arena *arena, batt_text tmp_dir, batt_BuildOpts opts, batt_slice_text cflags, batt_CompileJob job) {
    batt_m_util__list__T_text_List argv = _batt_call_fn_batt_m_util__list__T_text_make(arena, INT64_C(16), BATT_TEXT(""), __FILE__, __LINE__);
    batt_m_util__list__T_text_List_push(arena, &argv, BATT_TEXT("clang"));
    batt_m_util__list__T_text_List_push(arena, &argv, BATT_TEXT("-std=c23"));
    batt_m_util__list__T_text_List_push(arena, &argv, BATT_TEXT("-c"));
    batt_m_util__list__T_text_List_push(arena, &argv, BATT_TEXT("-I"));
    batt_m_util__list__T_text_List_push(arena, &argv, tmp_dir);
    if (opts.no_contracts) {
        batt_m_util__list__T_text_List_push(arena, &argv, BATT_TEXT("-DBATT_NO_CONTRACTS"));
    }
    if (opts.unchecked) {
        batt_m_util__list__T_text_List_push(arena, &argv, BATT_TEXT("-DBATT_UNCHECKED"));
    }
    {
        batt_slice_text _batt_it_93 = cflags;
        for (size_t _batt_i_93 = 0; _batt_i_93 < _batt_it_93.len; _batt_i_93++) {
            batt_text cf = _batt_it_93.ptr[_batt_i_93];
            batt_m_util__list__T_text_List_push(arena, &argv, cf);
        }
    }
    batt_m_util__list__T_text_List_push(arena, &argv, job.c_path);
    batt_m_util__list__T_text_List_push(arena, &argv, BATT_TEXT("-o"));
    batt_m_util__list__T_text_List_push(arena, &argv, job.tmp_obj_path);
    return batt_m_util__list__T_text_List_slice(arena, &argv);
}

static void batt_fn_report_compile_failure(batt_arena *arena, batt_cli_Cli *cli, batt_proc_ProcOutput res) {
    if (batt_text_len(res.err) > INT64_C(0)) {
        batt_cli_Cli_eprint(arena, cli, res.err);
    } else {
        batt_cli_Cli_eprintln(arena, cli, BATT_TEXT("error: clang compilation failed"));
    }
}

static void batt_fn_remove_tmp_obj(batt_arena *arena, batt_fs_Fs *fs, batt_text path) {
    {
        batt_fs_PathKind _batt_m_94 = batt_fs_Fs_stat(arena, fs, path);
        if (_batt_m_94 == batt_fs_PathKind_File) {
            batt_fs_IoStatus _batt_m_95 = batt_fs_Fs_remove_all(arena, fs, path);
            if (_batt_m_95 != batt_fs_IoStatus_Ok) {
                return;
            }
        }
    }
}

static bool batt_fn_finalize_compile_job(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, batt_CompileJob job, batt_proc_ProcOutput res) {
    if (res.exit_code != INT64_C(0)) {
        batt_fn_remove_tmp_obj(arena, fs, job.tmp_obj_path);
        batt_fn_report_compile_failure(arena, cli, res);
        return false;
    }
    batt_fs_IoStatus _batt_m_96 = _batt_call_e_fs_Fs_rename(arena, fs, job.tmp_obj_path, job.obj_path, __FILE__, __LINE__);
    if (_batt_m_96 != batt_fs_IoStatus_Ok) {
        batt_fn_remove_tmp_obj(arena, fs, job.tmp_obj_path);
        batt_cli_Cli_eprintln(arena, cli, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("error: failed to commit cached object file "), job.obj_path }, 2));
        return false;
    }
    return true;
}

static int64_t batt_fn_run_compile_jobs(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, batt_proc_Proc *proc, const batt_CompileQueue *queue, batt_text tmp_dir, batt_BuildOpts opts, batt_slice_text cflags) {
    if (queue->len == INT64_C(0)) {
        return INT64_C(0);
    }
    int64_t max_jobs = opts.jobs;
    if (max_jobs <= INT64_C(0)) {
        max_jobs = _batt_call_e_proc_Proc_cpu_count(arena, proc, __FILE__, __LINE__);
    }
    if (max_jobs > queue->len) {
        max_jobs = queue->len;
    }
    if (max_jobs <= INT64_C(1)) {
        {
            int64_t _batt_e_97 = queue->len;
            for (int64_t i = INT64_C(0); i < _batt_e_97; i++) {
                batt_CompileJob job = _batt_mut_slice_get_CompileJob(queue->jobs, i, __FILE__, __LINE__);
                batt_slice_text argv = batt_fn_build_compile_argv(arena, tmp_dir, opts, cflags, job);
                batt_proc_ProcOutput res = _batt_call_e_proc_Proc_exec(arena, proc, argv, __FILE__, __LINE__);
                if (!batt_fn_finalize_compile_job(arena, cli, fs, job, res)) {
                    return INT64_C(1);
                }
            }
        }
        return INT64_C(0);
    }
    batt_mut_slice_i64 handle_to_job = _batt_new_slice_fill_i64(arena, batt_neg_i64(INT64_C(1)), max_jobs, __FILE__, __LINE__);
    int64_t in_flight = INT64_C(0);
    bool failed = false;
    {
        int64_t _batt_e_98 = queue->len;
        for (int64_t i = INT64_C(0); i < _batt_e_98; i++) {
            if (failed) {
                break;
            }
            if (in_flight == max_jobs) {
                batt_proc_WaitResult wr = batt_proc_Proc_wait_any(arena, proc);
                in_flight = batt_sub_i64(in_flight, INT64_C(1));
                if (((wr.handle < INT64_C(0)) || (wr.handle >= (int64_t)handle_to_job.len)) || (_batt_mut_slice_get_i64(handle_to_job, wr.handle, __FILE__, __LINE__) < INT64_C(0))) {
                    batt_cli_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to wait for clang process"));
                    failed = true;
                    break;
                }
                int64_t done_idx = _batt_mut_slice_get_i64(handle_to_job, wr.handle, __FILE__, __LINE__);
                _batt_mut_slice_set_i64(handle_to_job, wr.handle, batt_neg_i64(INT64_C(1)), __FILE__, __LINE__);
                if (!batt_fn_finalize_compile_job(arena, cli, fs, _batt_mut_slice_get_CompileJob(queue->jobs, done_idx, __FILE__, __LINE__), wr.output)) {
                    failed = true;
                    break;
                }
            }
            batt_slice_text argv = batt_fn_build_compile_argv(arena, tmp_dir, opts, cflags, _batt_mut_slice_get_CompileJob(queue->jobs, i, __FILE__, __LINE__));
            int64_t h = _batt_call_e_proc_Proc_spawn(arena, proc, argv, __FILE__, __LINE__);
            if (h < INT64_C(0)) {
                batt_cli_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to spawn clang process"));
                failed = true;
                break;
            }
            if (h >= (int64_t)handle_to_job.len) {
                int64_t nc = batt_mul_i64((int64_t)handle_to_job.len, INT64_C(2));
                while (nc <= h) {
                    nc = batt_mul_i64(nc, INT64_C(2));
                }
                batt_mut_slice_i64 next = _batt_new_slice_fill_i64(arena, batt_neg_i64(INT64_C(1)), nc, __FILE__, __LINE__);
                {
                    int64_t _batt_e_99 = (int64_t)handle_to_job.len;
                    for (int64_t k = INT64_C(0); k < _batt_e_99; k++) {
                        _batt_mut_slice_set_i64(next, k, _batt_mut_slice_get_i64(handle_to_job, k, __FILE__, __LINE__), __FILE__, __LINE__);
                    }
                }
                handle_to_job = next;
            }
            _batt_mut_slice_set_i64(handle_to_job, h, i, __FILE__, __LINE__);
            in_flight = batt_add_i64(in_flight, INT64_C(1));
        }
    }
    while (in_flight > INT64_C(0)) {
        batt_proc_WaitResult wr = batt_proc_Proc_wait_any(arena, proc);
        in_flight = batt_sub_i64(in_flight, INT64_C(1));
        if (((wr.handle >= INT64_C(0)) && (wr.handle < (int64_t)handle_to_job.len)) && (_batt_mut_slice_get_i64(handle_to_job, wr.handle, __FILE__, __LINE__) >= INT64_C(0))) {
            int64_t done_idx = _batt_mut_slice_get_i64(handle_to_job, wr.handle, __FILE__, __LINE__);
            _batt_mut_slice_set_i64(handle_to_job, wr.handle, batt_neg_i64(INT64_C(1)), __FILE__, __LINE__);
            if (!batt_fn_finalize_compile_job(arena, cli, fs, _batt_mut_slice_get_CompileJob(queue->jobs, done_idx, __FILE__, __LINE__), wr.output)) {
                failed = true;
            }
        } else {
            failed = true;
        }
    }
    if (failed) {
        return INT64_C(1);
    }
    return INT64_C(0);
}

static void batt_fn_mark_mod_by_canon(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog, batt_slice_m_batt_lang__loader_Module raw_mods, batt_text canon, batt_mut_slice_bool used) {
    if (batt_text_len(canon) == INT64_C(0)) {
        return;
    }
    {
        batt_slice_m_batt_lang__checker_ModuleInfo _batt_it_100 = prog.modules;
        for (size_t _batt_i_100 = 0; _batt_i_100 < _batt_it_100.len; _batt_i_100++) {
            int64_t j = (int64_t)_batt_i_100;
            batt_m_batt_lang__checker_ModuleInfo m = _batt_it_100.ptr[_batt_i_100];
            if (batt_text_eq(m.name, canon)) {
                if (!_batt_mut_slice_get_bool(used, j, __FILE__, __LINE__)) {
                    _batt_mut_slice_set_bool(used, j, true, __FILE__, __LINE__);
                    {
                        batt_slice_m_batt_lang__loader_TypeParamBind _batt_it_101 = m.mod_ast.type_binds;
                        for (size_t _batt_i_101 = 0; _batt_i_101 < _batt_it_101.len; _batt_i_101++) {
                            batt_m_batt_lang__loader_TypeParamBind tb = _batt_it_101.ptr[_batt_i_101];
                            _batt_call_fn_batt_fn_mark_mod_by_canon(arena, prog, raw_mods, tb.target_mod, used, __FILE__, __LINE__);
                        }
                    }
                    _batt_call_fn_batt_fn_mark_mod_deps(arena, prog, raw_mods, m.mod_ast.pkg_name, m.mod_ast.type_binds, m.mod_ast.header.uses, used, __FILE__, __LINE__);
                }
                break;
            }
        }
    }
}

static void batt_fn_mark_mod_deps(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog, batt_slice_m_batt_lang__loader_Module raw_mods, batt_text owner_pkg, batt_slice_m_batt_lang__loader_TypeParamBind owner_binds, batt_slice_m_batt_lang__ast_UseDecl uses, batt_mut_slice_bool used) {
    {
        batt_slice_m_batt_lang__ast_UseDecl _batt_it_102 = uses;
        for (size_t _batt_i_102 = 0; _batt_i_102 < _batt_it_102.len; _batt_i_102++) {
            batt_m_batt_lang__ast_UseDecl u = _batt_it_102.ptr[_batt_i_102];
            batt_text canon = batt_m_batt_lang__loader_resolve_use_canon(arena, raw_mods, owner_pkg, uses, owner_binds, u);
            _batt_call_fn_batt_fn_mark_mod_by_canon(arena, prog, raw_mods, canon, used, __FILE__, __LINE__);
        }
    }
}

static int64_t batt_fn_compile_to_binary(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, batt_proc_Proc *proc, batt_env_Env *env, batt_BuildOpts opts, batt_text out_path_in, batt_text tmp_dir) {
    batt_m_batt_lang__manifest_GraphResult _batt_m_103 = batt_fn_load_graph_io(arena, fs, opts.target);
    if (_batt_m_103.tag != batt_m_batt_lang__manifest_GraphResult_tag_Ok) {
        batt_m_util__diag_Diag d = _batt_m_103.data.Err;
        batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, d));
        return INT64_C(1);
    }
    const batt_m_batt_lang__manifest_PackageGraph *graph = _batt_m_103.data.Ok;
    batt_LoadAppResult _batt_m_104 = batt_fn_load_app_from_graph(arena, cli, fs, graph);
    if (_batt_m_104.tag != batt_LoadAppResult_tag_Ok) {
        return INT64_C(1);
    }
    batt_LoadedApp app = _batt_m_104.data.Ok;
    batt_text out_path = out_path_in;
    if (batt_text_len(out_path) == INT64_C(0)) {
        batt_m_batt_lang__manifest_Manifest root_m = batt_m_batt_lang__manifest_PackageGraph_root(arena, app.graph);
        out_path = root_m.name;
    }
    batt_m_batt_lang__checker_CheckResult _batt_m_105 = batt_m_batt_lang__checker_check_program(arena, app.pf, app.effects, app.mods, app.sf, app.embeds);
    if (_batt_m_105.tag != batt_m_batt_lang__checker_CheckResult_tag_Ok) {
        batt_m_util__diag_Diag d = _batt_m_105.data.Err;
        batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, d));
        return INT64_C(1);
    }
    batt_m_batt_lang__checker_CheckedProgram prog = _batt_m_105.data.Ok;
    if (batt_fn_write_embed_assets(arena, cli, fs, tmp_dir, app.embeds) != INT64_C(0)) {
        return INT64_C(1);
    }
    batt_text rt_code = batt_m_codegen_emit_runtime_only_header(arena, true);
    batt_fs_IoStatus _batt_m_106 = batt_fs_Fs_write_file(arena, fs, batt_m_util__strbuf_path_join(arena, tmp_dir, BATT_TEXT("_batt_runtime.h")), rt_code);
    if (_batt_m_106 != batt_fs_IoStatus_Ok) {
        batt_cli_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to write runtime header"));
        return INT64_C(1);
    }
    batt_mut_slice_text eff_hdr_codes = _batt_new_slice_fill_text(arena, BATT_TEXT(""), (int64_t)app.effects.len, __FILE__, __LINE__);
    {
        batt_slice_m_batt_lang__loader_LoadedEffect _batt_it_107 = app.effects;
        for (size_t _batt_i_107 = 0; _batt_i_107 < _batt_it_107.len; _batt_i_107++) {
            int64_t ehi = (int64_t)_batt_i_107;
            batt_m_batt_lang__loader_LoadedEffect eff = _batt_it_107.ptr[_batt_i_107];
            batt_text eh_name = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("eff_"), eff.pkg_name, BATT_TEXT(".h") }, 3);
            batt_text eh_code = batt_m_codegen_emit_effect_header(arena, eff, true);
            _batt_mut_slice_set_text(eff_hdr_codes, ehi, eh_code, __FILE__, __LINE__);
            batt_fs_IoStatus _batt_m_108 = batt_fs_Fs_write_file(arena, fs, batt_m_util__strbuf_path_join(arena, tmp_dir, eh_name), eh_code);
            if (_batt_m_108 != batt_fs_IoStatus_Ok) {
                batt_cli_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to write effect header"));
                return INT64_C(1);
            }
        }
    }
    batt_m_batt_lang__manifest_Manifest m = _batt_call_fn_batt_m_batt_lang__manifest_PackageGraph_plat(arena, app.graph, __FILE__, __LINE__);
    batt_text hdr_name = batt_text_join(arena, (const batt_text[]){ m.name, BATT_TEXT(".h") }, 2);
    batt_text plat_hdr_name = BATT_TEXT("_batt_plat.h");
    batt_text hdr_path = batt_m_util__strbuf_path_join(arena, tmp_dir, hdr_name);
    batt_text plat_hdr_path = batt_m_util__strbuf_path_join(arena, tmp_dir, plat_hdr_name);
    batt_text hdr_code = batt_m_codegen_emit_header(arena, app.pf, app.effects, true);
    batt_text plat_hdr_code = batt_m_codegen_emit_platform_header(arena, prog, hdr_name, true);
    batt_fs_IoStatus _batt_m_109 = batt_fs_Fs_write_file(arena, fs, hdr_path, hdr_code);
    if (_batt_m_109 != batt_fs_IoStatus_Ok) {
        batt_cli_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to write generated header"));
        return INT64_C(1);
    }
    batt_fs_IoStatus _batt_m_110 = batt_fs_Fs_write_file(arena, fs, plat_hdr_path, plat_hdr_code);
    if (_batt_m_110 != batt_fs_IoStatus_Ok) {
        batt_cli_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to write platform header"));
        return INT64_C(1);
    }
    batt_mut_slice_text mod_hdr_codes = _batt_new_slice_fill_text(arena, BATT_TEXT(""), (int64_t)prog.modules.len, __FILE__, __LINE__);
    {
        batt_slice_m_batt_lang__checker_ModuleInfo _batt_it_111 = prog.modules;
        for (size_t _batt_i_111 = 0; _batt_i_111 < _batt_it_111.len; _batt_i_111++) {
            int64_t mhi = (int64_t)_batt_i_111;
            batt_m_batt_lang__checker_ModuleInfo pm = _batt_it_111.ptr[_batt_i_111];
            batt_text mh_name = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("mod_"), pm.name, BATT_TEXT(".h") }, 3);
            batt_text mh_code = _batt_call_fn_batt_m_codegen_emit_module_header(arena, prog, plat_hdr_name, mhi, true, __FILE__, __LINE__);
            _batt_mut_slice_set_text(mod_hdr_codes, mhi, mh_code, __FILE__, __LINE__);
            batt_fs_IoStatus _batt_m_112 = batt_fs_Fs_write_file(arena, fs, batt_m_util__strbuf_path_join(arena, tmp_dir, mh_name), mh_code);
            if (_batt_m_112 != batt_fs_IoStatus_Ok) {
                batt_cli_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to write module header"));
                return INT64_C(1);
            }
        }
    }
    batt_text osn = batt_env_Env_os_name(arena, env);
    batt_m_batt_lang__manifest_FlagsResult _batt_m_113 = batt_fn_resolve_graph_build_flags_io(arena, proc, app.graph, osn);
    if (_batt_m_113.tag != batt_m_batt_lang__manifest_FlagsResult_tag_Ok) {
        batt_m_util__diag_Diag d = _batt_m_113.data.Err;
        batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, d));
        return INT64_C(1);
    }
    batt_m_batt_lang__manifest_ResolvedFlags flags = _batt_m_113.data.Ok;
    batt_text cache_dir = batt_fn_resolve_cache_dir(arena, fs, env);
    if (batt_text_len(cache_dir) == INT64_C(0)) {
        batt_cli_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to create build cache directory"));
        return INT64_C(1);
    }
    batt_HashState hdr_hash = batt_fn_make_hash(arena);
    batt_HashState_update_text(arena, &hdr_hash, BATT_TEXT("batt_obj_v2"));
    batt_HashState_update_text(arena, &hdr_hash, osn);
    if (opts.no_contracts) {
        batt_HashState_update_text(arena, &hdr_hash, BATT_TEXT("NC"));
    }
    if (opts.unchecked) {
        batt_HashState_update_text(arena, &hdr_hash, BATT_TEXT("UC"));
    }
    {
        batt_slice_text _batt_it_114 = flags.cflags;
        for (size_t _batt_i_114 = 0; _batt_i_114 < _batt_it_114.len; _batt_i_114++) {
            batt_text cf = _batt_it_114.ptr[_batt_i_114];
            batt_HashState_update_text(arena, &hdr_hash, cf);
        }
    }
    batt_HashState_update_text(arena, &hdr_hash, rt_code);
    {
        batt_mut_slice_text _batt_it_115 = eff_hdr_codes;
        for (size_t _batt_i_115 = 0; _batt_i_115 < _batt_it_115.len; _batt_i_115++) {
            batt_text ehc = _batt_it_115.ptr[_batt_i_115];
            batt_HashState_update_text(arena, &hdr_hash, ehc);
        }
    }
    batt_HashState_update_text(arena, &hdr_hash, hdr_code);
    batt_HashState plat_base_hash = hdr_hash;
    batt_HashState_update_text(arena, &plat_base_hash, plat_hdr_code);
    {
        batt_slice_m_batt_lang__loader_EmbedAsset _batt_it_116 = app.embeds;
        for (size_t _batt_i_116 = 0; _batt_i_116 < _batt_it_116.len; _batt_i_116++) {
            batt_m_batt_lang__loader_EmbedAsset emb = _batt_it_116.ptr[_batt_i_116];
            batt_HashState_update_text(arena, &plat_base_hash, emb.bundle_name);
            batt_HashState_update_text(arena, &plat_base_hash, emb.content);
        }
    }
    batt_m_util__list__T_text_List objs = _batt_call_fn_batt_m_util__list__T_text_make(arena, INT64_C(16), BATT_TEXT(""), __FILE__, __LINE__);
    batt_CompileQueue *queue = _batt_call_fn_batt_fn_make_compile_queue(arena, _batt_call_e_proc_Proc_pid(arena, proc, __FILE__, __LINE__), __FILE__, __LINE__);
    {
        batt_slice_m_batt_lang__checker_ModuleInfo _batt_it_117 = prog.modules;
        for (size_t _batt_i_117 = 0; _batt_i_117 < _batt_it_117.len; _batt_i_117++) {
            int64_t mi = (int64_t)_batt_i_117;
            batt_m_batt_lang__checker_ModuleInfo pm = _batt_it_117.ptr[_batt_i_117];
            batt_mut_slice_bool used = _batt_new_slice_fill_bool(arena, false, (int64_t)prog.modules.len, __FILE__, __LINE__);
            _batt_mut_slice_set_bool(used, mi, true, __FILE__, __LINE__);
            batt_text owner_pkg = pm.mod_ast.pkg_name;
            batt_slice_m_batt_lang__loader_TypeParamBind owner_binds = pm.mod_ast.type_binds;
            {
                batt_slice_m_batt_lang__loader_TypeParamBind _batt_it_118 = owner_binds;
                for (size_t _batt_i_118 = 0; _batt_i_118 < _batt_it_118.len; _batt_i_118++) {
                    batt_m_batt_lang__loader_TypeParamBind tb = _batt_it_118.ptr[_batt_i_118];
                    _batt_call_fn_batt_fn_mark_mod_by_canon(arena, prog, app.mods, tb.target_mod, used, __FILE__, __LINE__);
                }
            }
            _batt_call_fn_batt_fn_mark_mod_deps(arena, prog, app.mods, owner_pkg, owner_binds, pm.mod_ast.header.uses, used, __FILE__, __LINE__);
            {
                batt_slice_m_batt_lang__ast_SourceFile _batt_it_119 = pm.mod_ast.files;
                for (size_t _batt_i_119 = 0; _batt_i_119 < _batt_it_119.len; _batt_i_119++) {
                    batt_m_batt_lang__ast_SourceFile sf = _batt_it_119.ptr[_batt_i_119];
                    _batt_call_fn_batt_fn_mark_mod_deps(arena, prog, app.mods, owner_pkg, owner_binds, sf.uses, used, __FILE__, __LINE__);
                }
            }
            batt_HashState mod_hash = plat_base_hash;
            {
                batt_mut_slice_bool _batt_it_120 = used;
                for (size_t _batt_i_120 = 0; _batt_i_120 < _batt_it_120.len; _batt_i_120++) {
                    int64_t di = (int64_t)_batt_i_120;
                    bool is_used = _batt_it_120.ptr[_batt_i_120];
                    if (is_used) {
                        batt_HashState_update_text(arena, &mod_hash, _batt_mut_slice_get_text(mod_hdr_codes, di, __FILE__, __LINE__));
                    }
                }
            }
            batt_text mod_c = _batt_call_fn_batt_m_codegen_emit_module_source(arena, prog, plat_hdr_name, mi, true, __FILE__, __LINE__);
            batt_text unit_name = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("mod_"), pm.name }, 2);
            batt_text obj = batt_fn_prepare_unit_cached(arena, cli, fs, queue, cache_dir, tmp_dir, unit_name, mod_c, BATT_TEXT(""), mod_hash);
            if (batt_text_len(obj) == INT64_C(0)) {
                return INT64_C(1);
            }
            batt_m_util__list__T_text_List_push(arena, &objs, obj);
        }
    }
    batt_mut_slice_bool main_used = _batt_new_slice_fill_bool(arena, false, (int64_t)prog.modules.len, __FILE__, __LINE__);
    batt_slice_m_batt_lang__loader_TypeParamBind empty_binds = ((batt_slice_m_batt_lang__loader_TypeParamBind){ .ptr = nullptr, .len = 0 });
    _batt_call_fn_batt_fn_mark_mod_deps(arena, prog, app.mods, BATT_TEXT(""), empty_binds, prog.source_file.uses, main_used, __FILE__, __LINE__);
    batt_HashState main_hash = plat_base_hash;
    {
        batt_mut_slice_bool _batt_it_121 = main_used;
        for (size_t _batt_i_121 = 0; _batt_i_121 < _batt_it_121.len; _batt_i_121++) {
            int64_t mdi = (int64_t)_batt_i_121;
            bool is_used = _batt_it_121.ptr[_batt_i_121];
            if (is_used) {
                batt_HashState_update_text(arena, &main_hash, _batt_mut_slice_get_text(mod_hdr_codes, mdi, __FILE__, __LINE__));
            }
        }
    }
    batt_text main_c = batt_m_codegen_emit_main_source(arena, prog, plat_hdr_name, true);
    batt_text main_obj = batt_fn_prepare_unit_cached(arena, cli, fs, queue, cache_dir, tmp_dir, BATT_TEXT("main"), main_c, BATT_TEXT(""), main_hash);
    if (batt_text_len(main_obj) == INT64_C(0)) {
        return INT64_C(1);
    }
    batt_m_util__list__T_text_List_push(arena, &objs, main_obj);
    batt_slice_m_batt_lang__manifest_Manifest all_pkgs = batt_m_batt_lang__manifest_PackageGraph_packages(arena, app.graph);
    {
        batt_slice_m_batt_lang__loader_LoadedEffect _batt_it_122 = app.effects;
        for (size_t _batt_i_122 = 0; _batt_i_122 < _batt_it_122.len; _batt_i_122++) {
            batt_m_batt_lang__loader_LoadedEffect eff = _batt_it_122.ptr[_batt_i_122];
            int64_t epidx = batt_m_batt_lang__manifest_PackageGraph_find_pkg(arena, app.graph, eff.pkg_name);
            if (epidx >= INT64_C(0)) {
                batt_m_batt_lang__manifest_Manifest epkg = _batt_slice_get_m_batt_lang__manifest_Manifest(all_pkgs, epidx, __FILE__, __LINE__);
                {
                    batt_slice_text _batt_it_123 = batt_m_batt_lang__manifest_impl_paths(arena, epkg);
                    for (size_t _batt_i_123 = 0; _batt_i_123 < _batt_it_123.len; _batt_i_123++) {
                        batt_text impl_p = _batt_it_123.ptr[_batt_i_123];
                        batt_fs_ReadResult _batt_m_124 = batt_fs_Fs_read_file(arena, fs, impl_p);
                        switch (_batt_m_124.tag) {
                        case batt_fs_ReadResult_tag_Ok: break;
                        case batt_fs_ReadResult_tag_NotFound: {
                            batt_cli_Cli_eprintln(arena, cli, BATT_TEXT("error: effect impl C file not found"));
                            return INT64_C(1);
                        }
                        case batt_fs_ReadResult_tag_IoError: {
                            batt_cli_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to read effect impl C file"));
                            return INT64_C(1);
                        }
                        }
                        batt_text impl_src = _batt_m_124.data.Ok;
                        batt_text impl_obj = batt_fn_prepare_unit_cached(arena, cli, fs, queue, cache_dir, tmp_dir, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("eff_"), eff.pkg_name }, 2), impl_src, impl_p, hdr_hash);
                        if (batt_text_len(impl_obj) == INT64_C(0)) {
                            return INT64_C(1);
                        }
                        batt_m_util__list__T_text_List_push(arena, &objs, impl_obj);
                    }
                }
            }
        }
    }
    {
        batt_slice_text _batt_it_125 = batt_m_batt_lang__manifest_impl_paths(arena, m);
        for (size_t _batt_i_125 = 0; _batt_i_125 < _batt_it_125.len; _batt_i_125++) {
            batt_text impl_p = _batt_it_125.ptr[_batt_i_125];
            batt_fs_ReadResult _batt_m_126 = batt_fs_Fs_read_file(arena, fs, impl_p);
            switch (_batt_m_126.tag) {
            case batt_fs_ReadResult_tag_Ok: break;
            case batt_fs_ReadResult_tag_NotFound: {
                batt_cli_Cli_eprintln(arena, cli, BATT_TEXT("error: platform impl C file not found"));
                return INT64_C(1);
            }
            case batt_fs_ReadResult_tag_IoError: {
                batt_cli_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to read platform impl C file"));
                return INT64_C(1);
            }
            }
            batt_text impl_src = _batt_m_126.data.Ok;
            batt_text impl_obj = batt_fn_prepare_unit_cached(arena, cli, fs, queue, cache_dir, tmp_dir, BATT_TEXT("impl"), impl_src, impl_p, hdr_hash);
            if (batt_text_len(impl_obj) == INT64_C(0)) {
                return INT64_C(1);
            }
            batt_m_util__list__T_text_List_push(arena, &objs, impl_obj);
        }
    }
    if (batt_fn_run_compile_jobs(arena, cli, fs, proc, queue, tmp_dir, opts, flags.cflags) != INT64_C(0)) {
        return INT64_C(1);
    }
    batt_m_util__list__T_text_List argv = _batt_call_fn_batt_m_util__list__T_text_make(arena, INT64_C(16), BATT_TEXT(""), __FILE__, __LINE__);
    batt_m_util__list__T_text_List_push(arena, &argv, BATT_TEXT("clang"));
    {
        batt_slice_text _batt_it_127 = batt_m_util__list__T_text_List_slice(arena, &objs);
        for (size_t _batt_i_127 = 0; _batt_i_127 < _batt_it_127.len; _batt_i_127++) {
            batt_text obj = _batt_it_127.ptr[_batt_i_127];
            batt_m_util__list__T_text_List_push(arena, &argv, obj);
        }
    }
    {
        batt_slice_text _batt_it_128 = flags.ldflags;
        for (size_t _batt_i_128 = 0; _batt_i_128 < _batt_it_128.len; _batt_i_128++) {
            batt_text lf = _batt_it_128.ptr[_batt_i_128];
            batt_m_util__list__T_text_List_push(arena, &argv, lf);
        }
    }
    batt_m_util__list__T_text_List_push(arena, &argv, BATT_TEXT("-o"));
    batt_m_util__list__T_text_List_push(arena, &argv, out_path);
    batt_proc_ProcOutput res = _batt_call_e_proc_Proc_exec(arena, proc, batt_m_util__list__T_text_List_slice(arena, &argv), __FILE__, __LINE__);
    if (res.exit_code != INT64_C(0)) {
        if (batt_text_len(res.err) > INT64_C(0)) {
            batt_cli_Cli_eprint(arena, cli, res.err);
        } else {
            batt_cli_Cli_eprintln(arena, cli, BATT_TEXT("error: clang link failed"));
        }
        return INT64_C(1);
    }
    return INT64_C(0);
}

static void batt_fn_cleanup_tmp_dir(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, batt_text tmp_dir) {
    batt_fs_IoStatus _batt_m_129 = batt_fs_Fs_remove_all(arena, fs, tmp_dir);
    if (_batt_m_129 != batt_fs_IoStatus_Ok) {
        batt_cli_Cli_eprintln(arena, cli, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("warning: failed to remove temporary directory "), tmp_dir }, 2));
        return;
    }
}

static int64_t batt_fn_run_build(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, batt_proc_Proc *proc, batt_env_Env *env, batt_BuildOpts opts) {
    {
        batt_arena_mark _batt_am_3 = batt_arena_enter(arena);
        batt_fs_PathResult _batt_m_130 = batt_fs_Fs_mkdir_temp(arena, fs, BATT_TEXT("batt_build_"));
        if (_batt_m_130.tag != batt_fs_PathResult_tag_Ok) {
            batt_cli_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to create temporary directory"));
            {
                int64_t _batt_result = INT64_C(1);
                batt_arena_leave(arena, _batt_am_3);
                return _batt_result;
            }
        }
        batt_text tmp_dir = _batt_m_130.data.Ok;
        int64_t code = batt_fn_compile_to_binary(arena, cli, fs, proc, env, opts, opts.output, tmp_dir);
        batt_fn_cleanup_tmp_dir(arena, cli, fs, tmp_dir);
        {
            int64_t _batt_result = code;
            batt_arena_leave(arena, _batt_am_3);
            return _batt_result;
        }
    }
    return INT64_C(1);
}

static int64_t batt_fn_run_exec(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, batt_proc_Proc *proc, batt_env_Env *env, batt_BuildOpts opts) {
    {
        batt_arena_mark _batt_am_4 = batt_arena_enter(arena);
        batt_fs_PathResult _batt_m_131 = batt_fs_Fs_mkdir_temp(arena, fs, BATT_TEXT("batt_run_"));
        if (_batt_m_131.tag != batt_fs_PathResult_tag_Ok) {
            batt_cli_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to create temporary directory"));
            {
                int64_t _batt_result = INT64_C(1);
                batt_arena_leave(arena, _batt_am_4);
                return _batt_result;
            }
        }
        batt_text tmp_dir = _batt_m_131.data.Ok;
        batt_text bin_path = batt_m_util__strbuf_path_join(arena, tmp_dir, BATT_TEXT("app"));
        int64_t code = batt_fn_compile_to_binary(arena, cli, fs, proc, env, opts, bin_path, tmp_dir);
        if (code != INT64_C(0)) {
            batt_fn_cleanup_tmp_dir(arena, cli, fs, tmp_dir);
            {
                int64_t _batt_result = code;
                batt_arena_leave(arena, _batt_am_4);
                return _batt_result;
            }
        }
        batt_mut_slice_text argv = _batt_new_slice_fill_text(arena, BATT_TEXT(""), batt_add_i64((int64_t)opts.run_args.len, INT64_C(1)), __FILE__, __LINE__);
        _batt_mut_slice_set_text(argv, INT64_C(0), bin_path, __FILE__, __LINE__);
        {
            batt_slice_text _batt_it_132 = opts.run_args;
            for (size_t _batt_i_132 = 0; _batt_i_132 < _batt_it_132.len; _batt_i_132++) {
                int64_t i = (int64_t)_batt_i_132;
                batt_text arg = _batt_it_132.ptr[_batt_i_132];
                _batt_mut_slice_set_text(argv, batt_add_i64(i, INT64_C(1)), arg, __FILE__, __LINE__);
            }
        }
        int64_t run_code = _batt_call_e_proc_Proc_run_passthrough(arena, proc, _batt_as_ro_slice_text(_batt_mut_slice_sub_text(argv, INT64_C(0), true, batt_add_i64((int64_t)opts.run_args.len, INT64_C(1)), __FILE__, __LINE__)), __FILE__, __LINE__);
        batt_fn_cleanup_tmp_dir(arena, cli, fs, tmp_dir);
        {
            int64_t _batt_result = run_code;
            batt_arena_leave(arena, _batt_am_4);
            return _batt_result;
        }
    }
    return INT64_C(1);
}

int64_t batt_app_main(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, batt_proc_Proc *proc, batt_env_Env *env) {
    int64_t argc = _batt_call_e_cli_Cli_arg_count(arena, cli, __FILE__, __LINE__);
    if (argc == INT64_C(0)) {
        batt_fn_print_usage(arena, cli);
        return INT64_C(2);
    }
    batt_text cmd = _batt_call_e_cli_Cli_arg(arena, cli, INT64_C(0), __FILE__, __LINE__);
    if ((batt_text_eq(cmd, BATT_TEXT("version")) || batt_text_eq(cmd, BATT_TEXT("--version"))) || batt_text_eq(cmd, BATT_TEXT("-v"))) {
        batt_cli_Cli_println(arena, cli, BATT_TEXT("batt 0.3.0-dev"));
        return INT64_C(0);
    }
    if ((batt_text_eq(cmd, BATT_TEXT("help")) || batt_text_eq(cmd, BATT_TEXT("--help"))) || batt_text_eq(cmd, BATT_TEXT("-h"))) {
        batt_fn_print_usage(arena, cli);
        return INT64_C(0);
    }
    if (batt_text_eq(cmd, BATT_TEXT("dump-toml"))) {
        if (argc < INT64_C(2)) {
            batt_cli_Cli_eprintln(arena, cli, BATT_TEXT("usage: batt dump-toml <file.toml>"));
            return INT64_C(2);
        }
        return batt_fn_inspect_toml(arena, cli, fs, _batt_call_e_cli_Cli_arg(arena, cli, INT64_C(1), __FILE__, __LINE__));
    }
    if (batt_text_eq(cmd, BATT_TEXT("parse"))) {
        if (argc < INT64_C(2)) {
            batt_cli_Cli_eprintln(arena, cli, BATT_TEXT("usage: batt parse <file.bt|file.bh|file.bp>"));
            return INT64_C(2);
        }
        return batt_fn_inspect_parse(arena, cli, fs, _batt_call_e_cli_Cli_arg(arena, cli, INT64_C(1), __FILE__, __LINE__));
    }
    if (batt_text_eq(cmd, BATT_TEXT("load"))) {
        batt_text target = BATT_TEXT(".");
        if (argc >= INT64_C(2)) {
            target = _batt_call_e_cli_Cli_arg(arena, cli, INT64_C(1), __FILE__, __LINE__);
        }
        return batt_fn_inspect_load(arena, cli, fs, target);
    }
    if (batt_text_eq(cmd, BATT_TEXT("check"))) {
        batt_text target = BATT_TEXT(".");
        if (argc >= INT64_C(2)) {
            target = _batt_call_e_cli_Cli_arg(arena, cli, INT64_C(1), __FILE__, __LINE__);
        }
        return batt_fn_run_check(arena, cli, fs, target);
    }
    if (batt_text_eq(cmd, BATT_TEXT("emit"))) {
        batt_text out_path = BATT_TEXT("");
        batt_text target = BATT_TEXT("");
        int64_t i = INT64_C(1);
        while (i < argc) {
            batt_text a = _batt_call_e_cli_Cli_arg(arena, cli, i, __FILE__, __LINE__);
            if (batt_text_eq(a, BATT_TEXT("-o")) && (batt_add_i64(i, INT64_C(1)) < argc)) {
                out_path = _batt_call_e_cli_Cli_arg(arena, cli, batt_add_i64(i, INT64_C(1)), __FILE__, __LINE__);
                i = batt_add_i64(i, INT64_C(2));
            } else {
                target = a;
                i = batt_add_i64(i, INT64_C(1));
            }
        }
        if (batt_text_len(target) == INT64_C(0)) {
            target = BATT_TEXT(".");
        }
        return batt_fn_run_emit(arena, cli, fs, target, out_path);
    }
    if (batt_text_eq(cmd, BATT_TEXT("build"))) {
        batt_ParseBuildOptsResult _batt_m_133 = _batt_call_fn_batt_fn_parse_build_opts(arena, cli, INT64_C(1), argc, true, __FILE__, __LINE__);
        if (_batt_m_133.tag != batt_ParseBuildOptsResult_tag_Ok) {
            batt_text msg = _batt_m_133.data.Err;
            batt_cli_Cli_eprintln(arena, cli, msg);
            return INT64_C(2);
        }
        batt_BuildOpts opts = _batt_m_133.data.Ok;
        return batt_fn_run_build(arena, cli, fs, proc, env, opts);
    }
    if (batt_text_eq(cmd, BATT_TEXT("run"))) {
        batt_ParseBuildOptsResult _batt_m_134 = _batt_call_fn_batt_fn_parse_build_opts(arena, cli, INT64_C(1), argc, false, __FILE__, __LINE__);
        if (_batt_m_134.tag != batt_ParseBuildOptsResult_tag_Ok) {
            batt_text msg = _batt_m_134.data.Err;
            batt_cli_Cli_eprintln(arena, cli, msg);
            return INT64_C(2);
        }
        batt_BuildOpts opts = _batt_m_134.data.Ok;
        return batt_fn_run_exec(arena, cli, fs, proc, env, opts);
    }
    batt_cli_Cli_eprintln(arena, cli, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("error: unknown command '"), cmd, BATT_TEXT("'") }, 3));
    batt_fn_print_usage(arena, cli);
    return INT64_C(2);
}
