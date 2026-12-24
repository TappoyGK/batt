#include "_batt_plat.h"
#include "mod_builder.h"
#include "mod_util__strbuf.h"
#include "mod_util__diag.h"
#include "mod_batt_lang__ast.h"
#include "mod_batt_lang__manifest.h"
#include "mod_batt_lang__loader.h"
#include "mod_batt_lang__checker.h"
#include "mod_codegen.h"
#include "mod_project.h"
#include "mod_util__chunk_chain__T_text.h"

typedef struct batt_m_builder_HashState batt_m_builder_HashState;
typedef struct batt_m_builder_CompileJob batt_m_builder_CompileJob;
typedef struct batt_m_builder_CompileQueue batt_m_builder_CompileQueue;
BATT_DECLARE_SLICE(m_builder_HashState, batt_m_builder_HashState)
BATT_DECLARE_SLICE(m_builder_CompileJob, batt_m_builder_CompileJob)
BATT_DECLARE_SLICE(m_builder_CompileQueue, batt_m_builder_CompileQueue)
struct batt_m_builder_HashState {
    int64_t h1;
    int64_t h2;
    int64_t total_len;
};
struct batt_m_builder_CompileJob {
    batt_text c_path;
    batt_text tmp_obj_path;
    batt_text obj_path;
};
struct batt_m_builder_CompileQueue {
    batt_mut_slice_m_builder_CompileJob jobs;
    int64_t pid;
};
BATT_DEFINE_OPT(m_builder_HashState, batt_m_builder_HashState)
BATT_DEFINE_OPT(m_builder_CompileJob, batt_m_builder_CompileJob)
BATT_DEFINE_OPT(m_builder_CompileQueue, batt_m_builder_CompileQueue)

BATT_DEFINE_NEW_SLICE_CAP(m_builder_CompileJob, batt_m_builder_CompileJob)
BATT_DEFINE_MUT_SLICE_PUSH(m_builder_CompileJob, batt_m_builder_CompileJob)
BATT_DEFINE_SLICE_GET(m_builder_CompileJob, batt_m_builder_CompileJob)

static int64_t batt_m_builder_fn_parse_pos_i64(batt_arena *arena, batt_text s);
static batt_m_builder_HashState batt_m_builder_fn_make_hash(batt_arena *arena);
static void batt_m_builder_HashState_update_text(batt_arena *arena, batt_m_builder_HashState *self, batt_text s);
static batt_text batt_m_builder_HashState_to_key(batt_arena *arena, const batt_m_builder_HashState *self);
static batt_opt_text batt_m_builder_fn_resolve_cache_dir(batt_arena *arena, batt_fs_Fs *fs, batt_env_Env *env);
static batt_m_builder_CompileQueue * batt_m_builder_fn_make_compile_queue(batt_arena *arena, int64_t pid);
static void batt_m_builder_CompileQueue_push_unique(batt_arena *arena, batt_m_builder_CompileQueue *self, batt_text c_path, batt_text obj_path);
static batt_opt_text batt_m_builder_fn_prepare_unit_cached(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, batt_m_builder_CompileQueue *queue, batt_text cache_dir, batt_text tmp_dir, batt_text unit_name, batt_text c_code, batt_text existing_c_path, batt_m_builder_HashState base_hash);
static batt_slice_text batt_m_builder_fn_build_compile_argv(batt_arena *arena, batt_text tmp_dir, batt_m_builder_BuildOpts opts, batt_slice_text cflags, batt_m_builder_CompileJob job);
static void batt_m_builder_fn_report_compile_failure(batt_arena *arena, batt_cli_Cli *cli, batt_proc_ProcOutput res);
static void batt_m_builder_fn_remove_tmp_obj(batt_arena *arena, batt_fs_Fs *fs, batt_text path);
static bool batt_m_builder_fn_finalize_compile_job(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, batt_m_builder_CompileJob job, batt_proc_ProcOutput res);
static int64_t batt_m_builder_fn_run_compile_jobs(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, batt_proc_Proc *proc, const batt_m_builder_CompileQueue *queue, batt_text tmp_dir, batt_m_builder_BuildOpts opts, batt_slice_text cflags);
static void batt_m_builder_fn_mark_header(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog, batt_slice_m_batt_lang__loader_Module raw_mods, batt_text canon, batt_mut_slice_bool used);
static void batt_m_builder_fn_mark_header_uses(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog, batt_slice_m_batt_lang__loader_Module raw_mods, batt_m_batt_lang__loader_Module m, batt_mut_slice_bool used);
static void batt_m_builder_fn_mark_uses(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog, batt_slice_m_batt_lang__loader_Module raw_mods, batt_m_batt_lang__loader_UseSite site, batt_slice_m_batt_lang__ast_UseDecl uses, batt_mut_slice_bool used);
static bool batt_m_builder_fn_has_own_files(batt_arena *arena, batt_m_batt_lang__checker_ModuleInfo m);
static bool batt_m_builder_fn_is_written_to(batt_arena *arena, batt_m_batt_lang__loader_Module m, batt_text canon);
static batt_m_builder_HashState batt_m_builder_fn_hash_headers(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog, batt_slice_m_batt_lang__loader_Module raw_mods, batt_text canon, batt_slice_text codes, batt_m_builder_HashState base);

static inline batt_m_builder_CompileQueue *_batt_new_m_builder_CompileQueue(batt_arena *arena, batt_m_builder_CompileQueue val) {
    batt_m_builder_CompileQueue *p = BATT_ARENA_NEW(arena, batt_m_builder_CompileQueue);
    *p = val;
    return p;
}

#ifdef BATT_NO_CONTRACTS
static inline batt_m_builder_CompileQueue * _batt_call_fn_batt_m_builder_fn_make_compile_queue(batt_arena *arena, int64_t pid, const char *, int) {
    return batt_m_builder_fn_make_compile_queue(arena, pid);
}
#else
static inline batt_m_builder_CompileQueue * _batt_call_fn_batt_m_builder_fn_make_compile_queue(batt_arena *arena, int64_t pid, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT((pid > INT64_C(0)), "requires failed: make_compile_queue", _batt_file, _batt_line);
    return batt_m_builder_fn_make_compile_queue(arena, pid);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline void _batt_call_fn_batt_m_builder_CompileQueue_push_unique(batt_arena *arena, batt_m_builder_CompileQueue *self, batt_text c_path, batt_text obj_path, const char *, int) {
    batt_m_builder_CompileQueue_push_unique(arena, self, c_path, obj_path);
}
#else
static inline void _batt_call_fn_batt_m_builder_CompileQueue_push_unique(batt_arena *arena, batt_m_builder_CompileQueue *self, batt_text c_path, batt_text obj_path, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(((int64_t)(*(&self->jobs))->cap > INT64_C(0)), "requires failed: push_unique", _batt_file, _batt_line);
    batt_m_builder_CompileQueue_push_unique(arena, self, c_path, obj_path);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline void _batt_call_fn_batt_m_builder_fn_mark_header(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog, batt_slice_m_batt_lang__loader_Module raw_mods, batt_text canon, batt_mut_slice_bool used, const char *, int) {
    batt_m_builder_fn_mark_header(arena, prog, raw_mods, canon, used);
}
#else
static inline void _batt_call_fn_batt_m_builder_fn_mark_header(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog, batt_slice_m_batt_lang__loader_Module raw_mods, batt_text canon, batt_mut_slice_bool used, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(((int64_t)used->len == batt_m_batt_lang__checker_Modules_len(arena, &prog.modules)), "requires failed: mark_header", _batt_file, _batt_line);
    batt_m_builder_fn_mark_header(arena, prog, raw_mods, canon, used);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline void _batt_call_fn_batt_m_builder_fn_mark_header_uses(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog, batt_slice_m_batt_lang__loader_Module raw_mods, batt_m_batt_lang__loader_Module m, batt_mut_slice_bool used, const char *, int) {
    batt_m_builder_fn_mark_header_uses(arena, prog, raw_mods, m, used);
}
#else
static inline void _batt_call_fn_batt_m_builder_fn_mark_header_uses(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog, batt_slice_m_batt_lang__loader_Module raw_mods, batt_m_batt_lang__loader_Module m, batt_mut_slice_bool used, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(((int64_t)used->len == batt_m_batt_lang__checker_Modules_len(arena, &prog.modules)), "requires failed: mark_header_uses", _batt_file, _batt_line);
    batt_m_builder_fn_mark_header_uses(arena, prog, raw_mods, m, used);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline void _batt_call_fn_batt_m_builder_fn_mark_uses(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog, batt_slice_m_batt_lang__loader_Module raw_mods, batt_m_batt_lang__loader_UseSite site, batt_slice_m_batt_lang__ast_UseDecl uses, batt_mut_slice_bool used, const char *, int) {
    batt_m_builder_fn_mark_uses(arena, prog, raw_mods, site, uses, used);
}
#else
static inline void _batt_call_fn_batt_m_builder_fn_mark_uses(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog, batt_slice_m_batt_lang__loader_Module raw_mods, batt_m_batt_lang__loader_UseSite site, batt_slice_m_batt_lang__ast_UseDecl uses, batt_mut_slice_bool used, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(((int64_t)used->len == batt_m_batt_lang__checker_Modules_len(arena, &prog.modules)), "requires failed: mark_uses", _batt_file, _batt_line);
    batt_m_builder_fn_mark_uses(arena, prog, raw_mods, site, uses, used);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline batt_m_builder_HashState _batt_call_fn_batt_m_builder_fn_hash_headers(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog, batt_slice_m_batt_lang__loader_Module raw_mods, batt_text canon, batt_slice_text codes, batt_m_builder_HashState base, const char *, int) {
    return batt_m_builder_fn_hash_headers(arena, prog, raw_mods, canon, codes, base);
}
#else
static inline batt_m_builder_HashState _batt_call_fn_batt_m_builder_fn_hash_headers(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog, batt_slice_m_batt_lang__loader_Module raw_mods, batt_text canon, batt_slice_text codes, batt_m_builder_HashState base, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(((int64_t)codes->len == batt_m_batt_lang__checker_Modules_len(arena, &prog.modules)), "requires failed: hash_headers", _batt_file, _batt_line);
    return batt_m_builder_fn_hash_headers(arena, prog, raw_mods, canon, codes, base);
}
#endif

batt_m_builder_ParseBuildOptsResult batt_m_builder_parse_build_opts(batt_arena *arena, batt_cli_Cli *cli, int64_t start_idx, int64_t argc, bool allow_output) {
    batt_m_util__chunk_chain__T_text_ChunkChain rargs = batt_m_util__chunk_chain__T_text_make(arena);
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
                int64_t _batt_e_0 = argc;
                for (int64_t j = batt_add_i64(i, INT64_C(1)); j < _batt_e_0; j++) {
                    batt_m_util__chunk_chain__T_text_ChunkChain_push(arena, &rargs, _batt_call_e_cli_Cli_arg(arena, cli, j, __FILE__, __LINE__));
                }
            }
            break;
        }
        if (allow_output && batt_text_eq(a, BATT_TEXT("-o"))) {
            if (batt_add_i64(i, INT64_C(1)) >= argc) {
                return (batt_m_builder_ParseBuildOptsResult){ .tag = batt_m_builder_ParseBuildOptsResult_tag_Err, .data = { .Err = BATT_TEXT("error: -o requires an output path argument") } };
            }
            output = _batt_call_e_cli_Cli_arg(arena, cli, batt_add_i64(i, INT64_C(1)), __FILE__, __LINE__);
            i = batt_add_i64(i, INT64_C(2));
        } else if (batt_text_eq(a, BATT_TEXT("-j"))) {
            if (batt_add_i64(i, INT64_C(1)) >= argc) {
                return (batt_m_builder_ParseBuildOptsResult){ .tag = batt_m_builder_ParseBuildOptsResult_tag_Err, .data = { .Err = BATT_TEXT("error: -j requires a positive integer argument") } };
            }
            batt_text jv = _batt_call_e_cli_Cli_arg(arena, cli, batt_add_i64(i, INT64_C(1)), __FILE__, __LINE__);
            int64_t parsed = batt_m_builder_fn_parse_pos_i64(arena, jv);
            if (parsed <= INT64_C(0)) {
                return (batt_m_builder_ParseBuildOptsResult){ .tag = batt_m_builder_ParseBuildOptsResult_tag_Err, .data = { .Err = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("error: invalid -j value '"), jv, BATT_TEXT("' (expected positive integer)") }, 3) } };
            }
            jobs = parsed;
            i = batt_add_i64(i, INT64_C(2));
        } else if (batt_text_eq(a, BATT_TEXT("--no-contracts"))) {
            no_contracts = true;
            i = batt_add_i64(i, INT64_C(1));
        } else if (batt_text_eq(a, BATT_TEXT("--unchecked"))) {
            unchecked = true;
            i = batt_add_i64(i, INT64_C(1));
        } else if (batt_text_is_empty(target)) {
            target = a;
            i = batt_add_i64(i, INT64_C(1));
        } else {
            batt_m_util__chunk_chain__T_text_ChunkChain_push(arena, &rargs, a);
            i = batt_add_i64(i, INT64_C(1));
        }
    }
    return (batt_m_builder_ParseBuildOptsResult){
        .tag = batt_m_builder_ParseBuildOptsResult_tag_Ok,
        .data = {
            .Ok = (batt_m_builder_BuildOpts){
                .target = target,
                .output = output,
                .no_contracts = no_contracts,
                .unchecked = unchecked,
                .jobs = jobs,
                .run_args = batt_m_util__chunk_chain__T_text_ChunkChain_to_slice(arena, &rargs),
            },
        },
    };
}

int64_t batt_m_builder_compile_to_binary(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, batt_proc_Proc *proc, batt_env_Env *env, batt_m_builder_BuildOpts opts, batt_text out_path_in, batt_text tmp_dir) {
    batt_m_batt_lang__manifest_GraphResult _batt_m_0 = batt_m_project_load_graph_io(arena, fs, opts.target);
    if (_batt_m_0.tag != batt_m_batt_lang__manifest_GraphResult_tag_Ok) {
        batt_m_util__diag_Diag d = _batt_m_0.data.Err;
        batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, d));
        return INT64_C(1);
    }
    const batt_m_batt_lang__manifest_PackageGraph *graph = _batt_m_0.data.Ok;
    batt_m_project_LoadAppResult _batt_m_1 = batt_m_project_load_app_from_graph(arena, cli, fs, graph);
    if (_batt_m_1.tag != batt_m_project_LoadAppResult_tag_Ok) {
        return INT64_C(1);
    }
    batt_m_project_LoadedApp app = _batt_m_1.data.Ok;
    batt_text out_path = out_path_in;
    if (batt_text_is_empty(out_path)) {
        batt_m_batt_lang__manifest_Manifest root_m = batt_m_batt_lang__manifest_PackageGraph_root(arena, app.graph);
        out_path = root_m.name;
    }
    batt_m_batt_lang__checker_CheckResult _batt_m_2 = batt_m_batt_lang__checker_check_program(arena, app.pf, app.effects, app.mods, app.sf, app.embeds);
    if (_batt_m_2.tag != batt_m_batt_lang__checker_CheckResult_tag_Ok) {
        batt_m_util__diag_Diag d = _batt_m_2.data.Err;
        batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, d));
        return INT64_C(1);
    }
    batt_m_batt_lang__checker_CheckedProgram checked = _batt_m_2.data.Ok;
    batt_m_batt_lang__checker_CheckedProgram prog = batt_m_codegen_with_c_names(arena, checked);
    if (batt_m_project_write_embed_assets(arena, cli, fs, tmp_dir, app.embeds) != INT64_C(0)) {
        return INT64_C(1);
    }
    batt_text rt_code = batt_m_codegen_emit_runtime_only_header(arena, true);
    batt_fs_IoStatus _batt_m_3 = batt_fs_Fs_write_file(arena, fs, batt_m_util__strbuf_path_join(arena, tmp_dir, BATT_TEXT("_batt_runtime.h")), rt_code);
    if (_batt_m_3 != batt_fs_IoStatus_Ok) {
        batt_cli_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to write runtime header"));
        return INT64_C(1);
    }
    batt_mut_slice_text eff_hdr_codes = _batt_new_slice_fill_text(arena, BATT_TEXT(""), (int64_t)app.effects->len, __FILE__, __LINE__);
    {
        batt_slice_m_batt_lang__checker_EffectInfo _batt_it_4 = prog.effects;
        for (size_t _batt_i_4 = 0; _batt_i_4 < _batt_it_4->len; _batt_i_4++) {
            int64_t ehi = (int64_t)_batt_i_4;
            batt_m_batt_lang__checker_EffectInfo eff = _batt_it_4->ptr[_batt_i_4];
            batt_text eh_name = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("eff_"), eff.pkg_name, BATT_TEXT(".h") }, 3);
            batt_text eh_code = _batt_call_fn_batt_m_codegen_emit_effect_header(arena, prog, ehi, true, __FILE__, __LINE__);
            _batt_mut_slice_set_text(eff_hdr_codes, ehi, eh_code, __FILE__, __LINE__);
            batt_fs_IoStatus _batt_m_5 = batt_fs_Fs_write_file(arena, fs, batt_m_util__strbuf_path_join(arena, tmp_dir, eh_name), eh_code);
            if (_batt_m_5 != batt_fs_IoStatus_Ok) {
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
    batt_m_codegen_EmitResult _batt_m_6 = batt_m_codegen_emit_platform_header(arena, prog, hdr_name, true);
    if (_batt_m_6.tag != batt_m_codegen_EmitResult_tag_Ok) {
        batt_m_util__diag_Diag d = _batt_m_6.data.Err;
        batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, d));
        return INT64_C(1);
    }
    batt_text plat_hdr_code = _batt_m_6.data.Ok;
    batt_fs_IoStatus _batt_m_7 = batt_fs_Fs_write_file(arena, fs, hdr_path, hdr_code);
    if (_batt_m_7 != batt_fs_IoStatus_Ok) {
        batt_cli_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to write generated header"));
        return INT64_C(1);
    }
    batt_fs_IoStatus _batt_m_8 = batt_fs_Fs_write_file(arena, fs, plat_hdr_path, plat_hdr_code);
    if (_batt_m_8 != batt_fs_IoStatus_Ok) {
        batt_cli_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to write platform header"));
        return INT64_C(1);
    }
    batt_mut_slice_text mod_hdr_codes = _batt_new_slice_fill_text(arena, BATT_TEXT(""), batt_m_batt_lang__checker_Modules_len(arena, &prog.modules), __FILE__, __LINE__);
    {
        batt_slice_m_batt_lang__checker_ModuleInfo _batt_it_9 = prog.modules.list;
        for (size_t _batt_i_9 = 0; _batt_i_9 < _batt_it_9->len; _batt_i_9++) {
            int64_t mhi = (int64_t)_batt_i_9;
            batt_m_batt_lang__checker_ModuleInfo pm = _batt_it_9->ptr[_batt_i_9];
            if (!batt_m_builder_fn_has_own_files(arena, pm)) {
                continue;
            }
            batt_text mh_name = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("mod_"), pm.name, BATT_TEXT(".h") }, 3);
            batt_m_codegen_EmitResult _batt_m_10 = _batt_call_fn_batt_m_codegen_emit_module_header(arena, prog, plat_hdr_name, pm.id, true, __FILE__, __LINE__);
            if (_batt_m_10.tag != batt_m_codegen_EmitResult_tag_Ok) {
                batt_m_util__diag_Diag d = _batt_m_10.data.Err;
                batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, d));
                return INT64_C(1);
            }
            batt_text mh_code = _batt_m_10.data.Ok;
            _batt_mut_slice_set_text(mod_hdr_codes, mhi, mh_code, __FILE__, __LINE__);
            batt_fs_IoStatus _batt_m_11 = batt_fs_Fs_write_file(arena, fs, batt_m_util__strbuf_path_join(arena, tmp_dir, mh_name), mh_code);
            if (_batt_m_11 != batt_fs_IoStatus_Ok) {
                batt_cli_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to write module header"));
                return INT64_C(1);
            }
        }
    }
    batt_text osn = batt_env_Env_os_name(arena, env);
    batt_m_batt_lang__manifest_FlagsResult _batt_m_12 = batt_m_project_resolve_graph_build_flags_io(arena, proc, app.graph, osn);
    if (_batt_m_12.tag != batt_m_batt_lang__manifest_FlagsResult_tag_Ok) {
        batt_m_util__diag_Diag d = _batt_m_12.data.Err;
        batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, d));
        return INT64_C(1);
    }
    batt_m_batt_lang__manifest_ResolvedFlags flags = _batt_m_12.data.Ok;
    batt_opt_text _batt_m_13 = batt_m_builder_fn_resolve_cache_dir(arena, fs, env);
    if (!_batt_m_13.ok) {
        batt_cli_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to create build cache directory"));
        return INT64_C(1);
    }
    batt_text cache_dir = _batt_m_13.value;
    batt_m_builder_HashState hdr_hash = batt_m_builder_fn_make_hash(arena);
    batt_m_builder_HashState_update_text(arena, &hdr_hash, BATT_TEXT("batt_obj_v2"));
    batt_m_builder_HashState_update_text(arena, &hdr_hash, osn);
    if (opts.no_contracts) {
        batt_m_builder_HashState_update_text(arena, &hdr_hash, BATT_TEXT("NC"));
    }
    if (opts.unchecked) {
        batt_m_builder_HashState_update_text(arena, &hdr_hash, BATT_TEXT("UC"));
    }
    {
        batt_slice_text _batt_it_14 = flags.cflags;
        for (size_t _batt_i_14 = 0; _batt_i_14 < _batt_it_14->len; _batt_i_14++) {
            batt_text cf = _batt_it_14->ptr[_batt_i_14];
            batt_m_builder_HashState_update_text(arena, &hdr_hash, cf);
        }
    }
    batt_m_builder_HashState_update_text(arena, &hdr_hash, rt_code);
    {
        batt_mut_slice_text _batt_it_15 = eff_hdr_codes;
        for (size_t _batt_i_15 = 0; _batt_i_15 < _batt_it_15->len; _batt_i_15++) {
            batt_text ehc = _batt_it_15->ptr[_batt_i_15];
            batt_m_builder_HashState_update_text(arena, &hdr_hash, ehc);
        }
    }
    batt_m_builder_HashState_update_text(arena, &hdr_hash, hdr_code);
    batt_m_builder_HashState plat_base_hash = hdr_hash;
    batt_m_builder_HashState_update_text(arena, &plat_base_hash, plat_hdr_code);
    {
        batt_slice_m_batt_lang__loader_EmbedAsset _batt_it_16 = app.embeds;
        for (size_t _batt_i_16 = 0; _batt_i_16 < _batt_it_16->len; _batt_i_16++) {
            batt_m_batt_lang__loader_EmbedAsset emb = _batt_it_16->ptr[_batt_i_16];
            batt_m_builder_HashState_update_text(arena, &plat_base_hash, emb.bundle_name);
            batt_m_builder_HashState_update_text(arena, &plat_base_hash, emb.content);
        }
    }
    batt_m_util__chunk_chain__T_text_ChunkChain objs = batt_m_util__chunk_chain__T_text_make(arena);
    batt_m_builder_CompileQueue *queue = _batt_call_fn_batt_m_builder_fn_make_compile_queue(arena, _batt_call_e_proc_Proc_pid(arena, proc, __FILE__, __LINE__), __FILE__, __LINE__);
    {
        batt_slice_m_batt_lang__checker_ModuleInfo _batt_it_17 = prog.modules.list;
        for (size_t _batt_i_17 = 0; _batt_i_17 < _batt_it_17->len; _batt_i_17++) {
            batt_m_batt_lang__checker_ModuleInfo pm = _batt_it_17->ptr[_batt_i_17];
            if (!batt_m_builder_fn_has_own_files(arena, pm)) {
                continue;
            }
            batt_m_builder_HashState mod_hash = _batt_call_fn_batt_m_builder_fn_hash_headers(arena, prog, app.mods, pm.name, _batt_as_ro_slice_text(mod_hdr_codes), plat_base_hash, __FILE__, __LINE__);
            batt_m_codegen_EmitResult _batt_m_18 = _batt_call_fn_batt_m_codegen_emit_module_source(arena, prog, plat_hdr_name, pm.id, true, __FILE__, __LINE__);
            if (_batt_m_18.tag != batt_m_codegen_EmitResult_tag_Ok) {
                batt_m_util__diag_Diag d = _batt_m_18.data.Err;
                batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, d));
                return INT64_C(1);
            }
            batt_text mod_c = _batt_m_18.data.Ok;
            batt_text unit_name = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("mod_"), pm.name }, 2);
            batt_opt_text _batt_m_19 = batt_m_builder_fn_prepare_unit_cached(arena, cli, fs, queue, cache_dir, tmp_dir, unit_name, mod_c, BATT_TEXT(""), mod_hash);
            if (!_batt_m_19.ok) {
                return INT64_C(1);
            }
            batt_text obj = _batt_m_19.value;
            batt_m_util__chunk_chain__T_text_ChunkChain_push(arena, &objs, obj);
        }
    }
    batt_m_builder_HashState main_hash = _batt_call_fn_batt_m_builder_fn_hash_headers(arena, prog, app.mods, BATT_TEXT(""), _batt_as_ro_slice_text(mod_hdr_codes), plat_base_hash, __FILE__, __LINE__);
    batt_m_codegen_EmitResult _batt_m_20 = batt_m_codegen_emit_main_source(arena, prog, plat_hdr_name, true);
    if (_batt_m_20.tag != batt_m_codegen_EmitResult_tag_Ok) {
        batt_m_util__diag_Diag d = _batt_m_20.data.Err;
        batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, d));
        return INT64_C(1);
    }
    batt_text main_c = _batt_m_20.data.Ok;
    batt_opt_text _batt_m_21 = batt_m_builder_fn_prepare_unit_cached(arena, cli, fs, queue, cache_dir, tmp_dir, BATT_TEXT("main"), main_c, BATT_TEXT(""), main_hash);
    if (!_batt_m_21.ok) {
        return INT64_C(1);
    }
    batt_text main_obj = _batt_m_21.value;
    batt_m_util__chunk_chain__T_text_ChunkChain_push(arena, &objs, main_obj);
    batt_slice_m_batt_lang__manifest_Manifest all_pkgs = batt_m_batt_lang__manifest_PackageGraph_packages(arena, app.graph);
    {
        batt_slice_m_batt_lang__loader_LoadedEffect _batt_it_22 = app.effects;
        for (size_t _batt_i_22 = 0; _batt_i_22 < _batt_it_22->len; _batt_i_22++) {
            batt_m_batt_lang__loader_LoadedEffect eff = _batt_it_22->ptr[_batt_i_22];
            {
                batt_opt_i64 _batt_m_23 = batt_m_batt_lang__manifest_PackageGraph_find_pkg(arena, app.graph, eff.pkg_name);
                if (_batt_m_23.ok) {
                    int64_t epidx = _batt_m_23.value;
                    batt_m_batt_lang__manifest_Manifest epkg = _batt_slice_get_m_batt_lang__manifest_Manifest(all_pkgs, epidx, __FILE__, __LINE__);
                    {
                        batt_slice_text _batt_it_24 = batt_m_batt_lang__manifest_impl_paths(arena, epkg);
                        for (size_t _batt_i_24 = 0; _batt_i_24 < _batt_it_24->len; _batt_i_24++) {
                            batt_text impl_p = _batt_it_24->ptr[_batt_i_24];
                            batt_fs_ReadResult _batt_m_25 = batt_fs_Fs_read_file(arena, fs, impl_p);
                            if (_batt_m_25.tag != batt_fs_ReadResult_tag_Ok) {
                                if (_batt_m_25.tag == batt_fs_ReadResult_tag_NotFound) {
                                    batt_cli_Cli_eprintln(arena, cli, BATT_TEXT("error: effect impl C file not found"));
                                    return INT64_C(1);
                                }
                                batt_cli_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to read effect impl C file"));
                                return INT64_C(1);
                            }
                            batt_text impl_src = _batt_m_25.data.Ok;
                            batt_opt_text _batt_m_26 = batt_m_builder_fn_prepare_unit_cached(arena, cli, fs, queue, cache_dir, tmp_dir, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("eff_"), eff.pkg_name }, 2), impl_src, impl_p, hdr_hash);
                            if (!_batt_m_26.ok) {
                                return INT64_C(1);
                            }
                            batt_text impl_obj = _batt_m_26.value;
                            batt_m_util__chunk_chain__T_text_ChunkChain_push(arena, &objs, impl_obj);
                        }
                    }
                }
            }
        }
    }
    {
        batt_slice_text _batt_it_27 = batt_m_batt_lang__manifest_impl_paths(arena, m);
        for (size_t _batt_i_27 = 0; _batt_i_27 < _batt_it_27->len; _batt_i_27++) {
            batt_text impl_p = _batt_it_27->ptr[_batt_i_27];
            batt_fs_ReadResult _batt_m_28 = batt_fs_Fs_read_file(arena, fs, impl_p);
            if (_batt_m_28.tag != batt_fs_ReadResult_tag_Ok) {
                if (_batt_m_28.tag == batt_fs_ReadResult_tag_NotFound) {
                    batt_cli_Cli_eprintln(arena, cli, BATT_TEXT("error: platform impl C file not found"));
                    return INT64_C(1);
                }
                batt_cli_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to read platform impl C file"));
                return INT64_C(1);
            }
            batt_text impl_src = _batt_m_28.data.Ok;
            batt_opt_text _batt_m_29 = batt_m_builder_fn_prepare_unit_cached(arena, cli, fs, queue, cache_dir, tmp_dir, BATT_TEXT("impl"), impl_src, impl_p, hdr_hash);
            if (!_batt_m_29.ok) {
                return INT64_C(1);
            }
            batt_text impl_obj = _batt_m_29.value;
            batt_m_util__chunk_chain__T_text_ChunkChain_push(arena, &objs, impl_obj);
        }
    }
    if (batt_m_builder_fn_run_compile_jobs(arena, cli, fs, proc, queue, tmp_dir, opts, flags.cflags) != INT64_C(0)) {
        return INT64_C(1);
    }
    batt_m_util__chunk_chain__T_text_ChunkChain argv = batt_m_util__chunk_chain__T_text_make(arena);
    batt_m_util__chunk_chain__T_text_ChunkChain_push(arena, &argv, BATT_TEXT("clang"));
    {
        batt_slice_text _batt_it_30 = batt_m_util__chunk_chain__T_text_ChunkChain_to_slice(arena, &objs);
        for (size_t _batt_i_30 = 0; _batt_i_30 < _batt_it_30->len; _batt_i_30++) {
            batt_text obj = _batt_it_30->ptr[_batt_i_30];
            batt_m_util__chunk_chain__T_text_ChunkChain_push(arena, &argv, obj);
        }
    }
    {
        batt_slice_text _batt_it_31 = flags.ldflags;
        for (size_t _batt_i_31 = 0; _batt_i_31 < _batt_it_31->len; _batt_i_31++) {
            batt_text lf = _batt_it_31->ptr[_batt_i_31];
            batt_m_util__chunk_chain__T_text_ChunkChain_push(arena, &argv, lf);
        }
    }
    batt_m_util__chunk_chain__T_text_ChunkChain_push(arena, &argv, BATT_TEXT("-o"));
    batt_m_util__chunk_chain__T_text_ChunkChain_push(arena, &argv, out_path);
    batt_proc_ProcOutput res = _batt_call_e_proc_Proc_exec(arena, proc, batt_m_util__chunk_chain__T_text_ChunkChain_to_slice(arena, &argv), __FILE__, __LINE__);
    if (res.exit_code != INT64_C(0)) {
        if (!batt_text_is_empty(res.err)) {
            batt_cli_Cli_eprint(arena, cli, res.err);
        } else {
            batt_cli_Cli_eprintln(arena, cli, BATT_TEXT("error: clang link failed"));
        }
        return INT64_C(1);
    }
    return INT64_C(0);
}

batt_m_builder_TestCompileResult batt_m_builder_compile_tests_to_binary(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, batt_proc_Proc *proc, batt_env_Env *env, batt_m_builder_BuildOpts opts, batt_text out_path, batt_text tmp_dir) {
    batt_m_batt_lang__manifest_GraphResult _batt_m_0 = batt_m_project_load_graph_io(arena, fs, opts.target);
    if (_batt_m_0.tag != batt_m_batt_lang__manifest_GraphResult_tag_Ok) {
        batt_m_util__diag_Diag d = _batt_m_0.data.Err;
        batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, d));
        return ((batt_m_builder_TestCompileResult){ .tag = batt_m_builder_TestCompileResult_tag_Err });
    }
    const batt_m_batt_lang__manifest_PackageGraph *graph = _batt_m_0.data.Ok;
    batt_m_project_LoadTestAppResult _batt_m_1 = batt_m_project_load_tests_from_graph(arena, cli, fs, graph);
    if (_batt_m_1.tag != batt_m_project_LoadTestAppResult_tag_Ok) {
        if (_batt_m_1.tag == batt_m_project_LoadTestAppResult_tag_Empty) {
            batt_cli_Cli_println(arena, cli, BATT_TEXT("0 passed, 0 failed (no test files found)"));
            return ((batt_m_builder_TestCompileResult){ .tag = batt_m_builder_TestCompileResult_tag_Empty });
        }
        return ((batt_m_builder_TestCompileResult){ .tag = batt_m_builder_TestCompileResult_tag_Err });
    }
    batt_m_project_LoadedApp app = _batt_m_1.data.Ok;
    batt_m_batt_lang__checker_CheckResult _batt_m_2 = batt_m_batt_lang__checker_check_program(arena, app.pf, app.effects, app.mods, app.sf, app.embeds);
    if (_batt_m_2.tag != batt_m_batt_lang__checker_CheckResult_tag_Ok) {
        batt_m_util__diag_Diag d = _batt_m_2.data.Err;
        batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, d));
        return ((batt_m_builder_TestCompileResult){ .tag = batt_m_builder_TestCompileResult_tag_Err });
    }
    batt_m_batt_lang__checker_CheckedProgram checked = _batt_m_2.data.Ok;
    batt_m_batt_lang__checker_CheckedProgram prog = batt_m_codegen_with_c_names(arena, checked);
    if (prog.tests->len == 0) {
        batt_cli_Cli_println(arena, cli, BATT_TEXT("0 passed, 0 failed (no tests found)"));
        return ((batt_m_builder_TestCompileResult){ .tag = batt_m_builder_TestCompileResult_tag_Empty });
    }
    if (batt_m_project_write_embed_assets(arena, cli, fs, tmp_dir, app.embeds) != INT64_C(0)) {
        return ((batt_m_builder_TestCompileResult){ .tag = batt_m_builder_TestCompileResult_tag_Err });
    }
    batt_text rt_code = batt_m_codegen_emit_runtime_only_header(arena, true);
    batt_fs_IoStatus _batt_m_3 = batt_fs_Fs_write_file(arena, fs, batt_m_util__strbuf_path_join(arena, tmp_dir, BATT_TEXT("_batt_runtime.h")), rt_code);
    if (_batt_m_3 != batt_fs_IoStatus_Ok) {
        batt_cli_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to write runtime header"));
        return ((batt_m_builder_TestCompileResult){ .tag = batt_m_builder_TestCompileResult_tag_Err });
    }
    batt_text hdr_name = BATT_TEXT("_batt_test.h");
    batt_text plat_hdr_name = BATT_TEXT("_batt_plat.h");
    batt_text hdr_code = BATT_TEXT(
        "#pragma once\n"
        "#include \"_batt_runtime.h\"\n"
    );
    batt_m_codegen_EmitResult _batt_m_4 = batt_m_codegen_emit_platform_header(arena, prog, hdr_name, true);
    if (_batt_m_4.tag != batt_m_codegen_EmitResult_tag_Ok) {
        batt_m_util__diag_Diag d = _batt_m_4.data.Err;
        batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, d));
        return ((batt_m_builder_TestCompileResult){ .tag = batt_m_builder_TestCompileResult_tag_Err });
    }
    batt_text plat_hdr_code = _batt_m_4.data.Ok;
    batt_fs_IoStatus _batt_m_5 = batt_fs_Fs_write_file(arena, fs, batt_m_util__strbuf_path_join(arena, tmp_dir, hdr_name), hdr_code);
    if (_batt_m_5 != batt_fs_IoStatus_Ok) {
        batt_cli_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to write test header"));
        return ((batt_m_builder_TestCompileResult){ .tag = batt_m_builder_TestCompileResult_tag_Err });
    }
    batt_fs_IoStatus _batt_m_6 = batt_fs_Fs_write_file(arena, fs, batt_m_util__strbuf_path_join(arena, tmp_dir, plat_hdr_name), plat_hdr_code);
    if (_batt_m_6 != batt_fs_IoStatus_Ok) {
        batt_cli_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to write platform header"));
        return ((batt_m_builder_TestCompileResult){ .tag = batt_m_builder_TestCompileResult_tag_Err });
    }
    batt_mut_slice_text mod_hdr_codes = _batt_new_slice_fill_text(arena, BATT_TEXT(""), batt_m_batt_lang__checker_Modules_len(arena, &prog.modules), __FILE__, __LINE__);
    {
        batt_slice_m_batt_lang__checker_ModuleInfo _batt_it_7 = prog.modules.list;
        for (size_t _batt_i_7 = 0; _batt_i_7 < _batt_it_7->len; _batt_i_7++) {
            int64_t mhi = (int64_t)_batt_i_7;
            batt_m_batt_lang__checker_ModuleInfo pm = _batt_it_7->ptr[_batt_i_7];
            if (!batt_m_builder_fn_has_own_files(arena, pm)) {
                continue;
            }
            batt_text mh_name = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("mod_"), pm.name, BATT_TEXT(".h") }, 3);
            batt_m_codegen_EmitResult _batt_m_8 = _batt_call_fn_batt_m_codegen_emit_module_header(arena, prog, plat_hdr_name, pm.id, true, __FILE__, __LINE__);
            if (_batt_m_8.tag != batt_m_codegen_EmitResult_tag_Ok) {
                batt_m_util__diag_Diag d = _batt_m_8.data.Err;
                batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, d));
                return ((batt_m_builder_TestCompileResult){ .tag = batt_m_builder_TestCompileResult_tag_Err });
            }
            batt_text mh_code = _batt_m_8.data.Ok;
            _batt_mut_slice_set_text(mod_hdr_codes, mhi, mh_code, __FILE__, __LINE__);
            batt_fs_IoStatus _batt_m_9 = batt_fs_Fs_write_file(arena, fs, batt_m_util__strbuf_path_join(arena, tmp_dir, mh_name), mh_code);
            if (_batt_m_9 != batt_fs_IoStatus_Ok) {
                batt_cli_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to write module header"));
                return ((batt_m_builder_TestCompileResult){ .tag = batt_m_builder_TestCompileResult_tag_Err });
            }
        }
    }
    batt_text osn = batt_env_Env_os_name(arena, env);
    batt_m_batt_lang__manifest_FlagsResult _batt_m_10 = batt_m_project_resolve_graph_build_flags_io(arena, proc, app.graph, osn);
    if (_batt_m_10.tag != batt_m_batt_lang__manifest_FlagsResult_tag_Ok) {
        batt_m_util__diag_Diag d = _batt_m_10.data.Err;
        batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, d));
        return ((batt_m_builder_TestCompileResult){ .tag = batt_m_builder_TestCompileResult_tag_Err });
    }
    batt_m_batt_lang__manifest_ResolvedFlags flags = _batt_m_10.data.Ok;
    batt_opt_text _batt_m_11 = batt_m_builder_fn_resolve_cache_dir(arena, fs, env);
    if (!_batt_m_11.ok) {
        batt_cli_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to create build cache directory"));
        return ((batt_m_builder_TestCompileResult){ .tag = batt_m_builder_TestCompileResult_tag_Err });
    }
    batt_text cache_dir = _batt_m_11.value;
    batt_m_builder_HashState hdr_hash = batt_m_builder_fn_make_hash(arena);
    batt_m_builder_HashState_update_text(arena, &hdr_hash, BATT_TEXT("batt_test_obj_v1"));
    batt_m_builder_HashState_update_text(arena, &hdr_hash, osn);
    if (opts.no_contracts) {
        batt_m_builder_HashState_update_text(arena, &hdr_hash, BATT_TEXT("NC"));
    }
    if (opts.unchecked) {
        batt_m_builder_HashState_update_text(arena, &hdr_hash, BATT_TEXT("UC"));
    }
    {
        batt_slice_text _batt_it_12 = flags.cflags;
        for (size_t _batt_i_12 = 0; _batt_i_12 < _batt_it_12->len; _batt_i_12++) {
            batt_text cf = _batt_it_12->ptr[_batt_i_12];
            batt_m_builder_HashState_update_text(arena, &hdr_hash, cf);
        }
    }
    batt_m_builder_HashState_update_text(arena, &hdr_hash, rt_code);
    batt_m_builder_HashState_update_text(arena, &hdr_hash, hdr_code);
    batt_m_builder_HashState plat_base_hash = hdr_hash;
    batt_m_builder_HashState_update_text(arena, &plat_base_hash, plat_hdr_code);
    {
        batt_slice_m_batt_lang__loader_EmbedAsset _batt_it_13 = app.embeds;
        for (size_t _batt_i_13 = 0; _batt_i_13 < _batt_it_13->len; _batt_i_13++) {
            batt_m_batt_lang__loader_EmbedAsset emb = _batt_it_13->ptr[_batt_i_13];
            batt_m_builder_HashState_update_text(arena, &plat_base_hash, emb.bundle_name);
            batt_m_builder_HashState_update_text(arena, &plat_base_hash, emb.content);
        }
    }
    batt_m_util__chunk_chain__T_text_ChunkChain objs = batt_m_util__chunk_chain__T_text_make(arena);
    batt_m_builder_CompileQueue *queue = _batt_call_fn_batt_m_builder_fn_make_compile_queue(arena, _batt_call_e_proc_Proc_pid(arena, proc, __FILE__, __LINE__), __FILE__, __LINE__);
    {
        batt_slice_m_batt_lang__checker_ModuleInfo _batt_it_14 = prog.modules.list;
        for (size_t _batt_i_14 = 0; _batt_i_14 < _batt_it_14->len; _batt_i_14++) {
            batt_m_batt_lang__checker_ModuleInfo pm = _batt_it_14->ptr[_batt_i_14];
            if (!batt_m_builder_fn_has_own_files(arena, pm)) {
                continue;
            }
            batt_m_builder_HashState mod_hash = _batt_call_fn_batt_m_builder_fn_hash_headers(arena, prog, app.mods, pm.name, _batt_as_ro_slice_text(mod_hdr_codes), plat_base_hash, __FILE__, __LINE__);
            batt_m_codegen_EmitResult _batt_m_15 = _batt_call_fn_batt_m_codegen_emit_module_source(arena, prog, plat_hdr_name, pm.id, true, __FILE__, __LINE__);
            if (_batt_m_15.tag != batt_m_codegen_EmitResult_tag_Ok) {
                batt_m_util__diag_Diag d = _batt_m_15.data.Err;
                batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, d));
                return ((batt_m_builder_TestCompileResult){ .tag = batt_m_builder_TestCompileResult_tag_Err });
            }
            batt_text mod_c = _batt_m_15.data.Ok;
            batt_text unit_name = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("mod_"), pm.name }, 2);
            batt_opt_text _batt_m_16 = batt_m_builder_fn_prepare_unit_cached(arena, cli, fs, queue, cache_dir, tmp_dir, unit_name, mod_c, BATT_TEXT(""), mod_hash);
            if (!_batt_m_16.ok) {
                return ((batt_m_builder_TestCompileResult){ .tag = batt_m_builder_TestCompileResult_tag_Err });
            }
            batt_text obj = _batt_m_16.value;
            batt_m_util__chunk_chain__T_text_ChunkChain_push(arena, &objs, obj);
        }
    }
    batt_mut_slice_bool main_used = _batt_new_slice_fill_bool(arena, false, batt_m_batt_lang__checker_Modules_len(arena, &prog.modules), __FILE__, __LINE__);
    {
        batt_slice_m_batt_lang__checker_TestInfo _batt_it_17 = prog.tests;
        for (size_t _batt_i_17 = 0; _batt_i_17 < _batt_it_17->len; _batt_i_17++) {
            batt_m_batt_lang__checker_TestInfo ti = _batt_it_17->ptr[_batt_i_17];
            if (batt_m_batt_lang__checker_Modules_has(arena, &prog.modules, ti.module_idx)) {
                _batt_call_fn_batt_m_builder_fn_mark_header(arena, prog, app.mods, _batt_call_fn_batt_m_batt_lang__checker_Modules_at(arena, &prog.modules, ti.module_idx, __FILE__, __LINE__)->name, main_used, __FILE__, __LINE__);
            }
        }
    }
    batt_m_builder_HashState main_hash = plat_base_hash;
    {
        batt_mut_slice_bool _batt_it_18 = main_used;
        for (size_t _batt_i_18 = 0; _batt_i_18 < _batt_it_18->len; _batt_i_18++) {
            int64_t mdi = (int64_t)_batt_i_18;
            bool is_used = _batt_it_18->ptr[_batt_i_18];
            if (is_used) {
                batt_m_builder_HashState_update_text(arena, &main_hash, _batt_mut_slice_get_text(mod_hdr_codes, mdi, __FILE__, __LINE__));
            }
        }
    }
    batt_text main_c = batt_m_codegen_emit_test_main_source(arena, prog, plat_hdr_name, true);
    batt_opt_text _batt_m_19 = batt_m_builder_fn_prepare_unit_cached(arena, cli, fs, queue, cache_dir, tmp_dir, BATT_TEXT("test_main"), main_c, BATT_TEXT(""), main_hash);
    if (!_batt_m_19.ok) {
        return ((batt_m_builder_TestCompileResult){ .tag = batt_m_builder_TestCompileResult_tag_Err });
    }
    batt_text main_obj = _batt_m_19.value;
    batt_m_util__chunk_chain__T_text_ChunkChain_push(arena, &objs, main_obj);
    if (batt_m_builder_fn_run_compile_jobs(arena, cli, fs, proc, queue, tmp_dir, opts, flags.cflags) != INT64_C(0)) {
        return ((batt_m_builder_TestCompileResult){ .tag = batt_m_builder_TestCompileResult_tag_Err });
    }
    batt_m_util__chunk_chain__T_text_ChunkChain argv = batt_m_util__chunk_chain__T_text_make(arena);
    batt_m_util__chunk_chain__T_text_ChunkChain_push(arena, &argv, BATT_TEXT("clang"));
    {
        batt_slice_text _batt_it_20 = batt_m_util__chunk_chain__T_text_ChunkChain_to_slice(arena, &objs);
        for (size_t _batt_i_20 = 0; _batt_i_20 < _batt_it_20->len; _batt_i_20++) {
            batt_text obj = _batt_it_20->ptr[_batt_i_20];
            batt_m_util__chunk_chain__T_text_ChunkChain_push(arena, &argv, obj);
        }
    }
    {
        batt_slice_text _batt_it_21 = flags.ldflags;
        for (size_t _batt_i_21 = 0; _batt_i_21 < _batt_it_21->len; _batt_i_21++) {
            batt_text lf = _batt_it_21->ptr[_batt_i_21];
            batt_m_util__chunk_chain__T_text_ChunkChain_push(arena, &argv, lf);
        }
    }
    batt_m_util__chunk_chain__T_text_ChunkChain_push(arena, &argv, BATT_TEXT("-o"));
    batt_m_util__chunk_chain__T_text_ChunkChain_push(arena, &argv, out_path);
    batt_proc_ProcOutput res = _batt_call_e_proc_Proc_exec(arena, proc, batt_m_util__chunk_chain__T_text_ChunkChain_to_slice(arena, &argv), __FILE__, __LINE__);
    if (res.exit_code != INT64_C(0)) {
        if (!batt_text_is_empty(res.err)) {
            batt_cli_Cli_eprint(arena, cli, res.err);
        } else {
            batt_cli_Cli_eprintln(arena, cli, BATT_TEXT("error: clang link failed"));
        }
        return ((batt_m_builder_TestCompileResult){ .tag = batt_m_builder_TestCompileResult_tag_Err });
    }
    return ((batt_m_builder_TestCompileResult){ .tag = batt_m_builder_TestCompileResult_tag_Ok });
}

void batt_m_builder_cleanup_tmp_dir(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, batt_text tmp_dir) {
    batt_fs_IoStatus _batt_m_0 = batt_fs_Fs_remove_all(arena, fs, tmp_dir);
    if (_batt_m_0 != batt_fs_IoStatus_Ok) {
        batt_cli_Cli_eprintln(arena, cli, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("warning: failed to remove temporary directory "), tmp_dir }, 2));
        return;
    }
}

static int64_t batt_m_builder_fn_parse_pos_i64(batt_arena *, batt_text s) {
    if (batt_text_is_empty(s)) {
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
        batt_text _batt_it_0 = s;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0.len; _batt_i_0++) {
            uint8_t ch = _batt_it_0.ptr[_batt_i_0];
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

static batt_m_builder_HashState batt_m_builder_fn_make_hash(batt_arena *) {
    return (batt_m_builder_HashState){ .h1 = INT64_C(5381), .h2 = INT64_C(7919), .total_len = INT64_C(0) };
}

static void batt_m_builder_HashState_update_text(batt_arena *, batt_m_builder_HashState *self, batt_text s) {
    int64_t a = self->h1;
    int64_t b = self->h2;
    {
        batt_text _batt_it_0 = s;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0.len; _batt_i_0++) {
            uint8_t ch = _batt_it_0.ptr[_batt_i_0];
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

static batt_text batt_m_builder_HashState_to_key(batt_arena *arena, const batt_m_builder_HashState *self) {
    {
        batt_text _batt_result = batt_text_join(arena, (const batt_text[]){ batt_i64_to_text(arena, self->h1), BATT_TEXT("_"), batt_i64_to_text(arena, self->h2), BATT_TEXT("_"), batt_i64_to_text(arena, self->total_len) }, 5);
#ifndef BATT_NO_CONTRACTS
        _BATT_CONTRACT(!batt_text_is_empty(_batt_result), "ensures failed: to_key");
#endif
        return _batt_result;
    }
}

static batt_opt_text batt_m_builder_fn_resolve_cache_dir(batt_arena *arena, batt_fs_Fs *fs, batt_env_Env *env) {
    batt_text dir = BATT_TEXT("");
    {
        batt_env_EnvResult _batt_m_0 = batt_env_Env_get(arena, env, BATT_TEXT("BATT_CACHE_DIR"));
        if (_batt_m_0.tag == batt_env_EnvResult_tag_Found) {
            batt_text v = _batt_m_0.data.Found;
            if (!batt_text_is_empty(v)) {
                dir = v;
            }
        }
    }
    if (batt_text_is_empty(dir)) {
        batt_text tmp = BATT_TEXT("/tmp");
        {
            batt_env_EnvResult _batt_m_1 = batt_env_Env_get(arena, env, BATT_TEXT("TMPDIR"));
            if (_batt_m_1.tag == batt_env_EnvResult_tag_Found) {
                batt_text v = _batt_m_1.data.Found;
                if (!batt_text_is_empty(v)) {
                    tmp = v;
                }
            }
        }
        dir = batt_m_util__strbuf_path_join(arena, tmp, BATT_TEXT("batt_cache"));
    }
    batt_fs_IoStatus _batt_m_2 = batt_fs_Fs_mkdir_all(arena, fs, dir);
    if (_batt_m_2 != batt_fs_IoStatus_Ok) {
        return (batt_opt_text){ .ok = false };
    }
    return (batt_opt_text){ .ok = true, .value = dir };
}

static batt_m_builder_CompileQueue * batt_m_builder_fn_make_compile_queue(batt_arena *arena, int64_t pid) {
    return _batt_new_m_builder_CompileQueue(arena, (batt_m_builder_CompileQueue){
        .jobs = _batt_new_slice_cap_m_builder_CompileJob(arena, INT64_C(16), __FILE__, __LINE__),
        .pid = pid,
    });
}

static void batt_m_builder_CompileQueue_push_unique(batt_arena *arena, batt_m_builder_CompileQueue *self, batt_text c_path, batt_text obj_path) {
    {
        batt_mut_slice_m_builder_CompileJob _batt_it_0 = self->jobs;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_builder_CompileJob job = _batt_it_0->ptr[_batt_i_0];
            if (batt_text_eq(job.obj_path, obj_path)) {
                return;
            }
        }
    }
    if ((int64_t)(*(&self->jobs))->len == (int64_t)(*(&self->jobs))->cap) {
        batt_mut_slice_m_builder_CompileJob next = _batt_new_slice_cap_m_builder_CompileJob(arena, batt_mul_i64((int64_t)(*(&self->jobs))->cap, INT64_C(2)), __FILE__, __LINE__);
        {
            batt_mut_slice_m_builder_CompileJob _batt_it_1 = self->jobs;
            for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
                batt_m_builder_CompileJob prev = _batt_it_1->ptr[_batt_i_1];
                _batt_mut_slice_push_m_builder_CompileJob(next, prev, __FILE__, __LINE__);
            }
        }
        self->jobs = next;
    }
    batt_text tmp_obj = batt_text_join(arena, (const batt_text[]){ obj_path, BATT_TEXT("."), batt_i64_to_text(arena, self->pid), BATT_TEXT("."), batt_i64_to_text(arena, (int64_t)(*(&self->jobs))->len), BATT_TEXT(".tmp") }, 6);
    _batt_mut_slice_push_m_builder_CompileJob(*(&self->jobs), (batt_m_builder_CompileJob){ .c_path = c_path, .tmp_obj_path = tmp_obj, .obj_path = obj_path }, __FILE__, __LINE__);
}

static batt_opt_text batt_m_builder_fn_prepare_unit_cached(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, batt_m_builder_CompileQueue *queue, batt_text cache_dir, batt_text tmp_dir, batt_text unit_name, batt_text c_code, batt_text existing_c_path, batt_m_builder_HashState base_hash) {
    batt_m_builder_HashState h = base_hash;
    batt_m_builder_HashState_update_text(arena, &h, c_code);
    batt_text obj_path = batt_m_util__strbuf_path_join(arena, cache_dir, batt_text_join(arena, (const batt_text[]){ batt_m_builder_HashState_to_key(arena, &h), BATT_TEXT(".o") }, 2));
    {
        batt_fs_PathKind _batt_m_0 = batt_fs_Fs_stat(arena, fs, obj_path);
        if (_batt_m_0 == batt_fs_PathKind_File) {
            return (batt_opt_text){ .ok = true, .value = obj_path };
        }
    }
    batt_text c_path = existing_c_path;
    if (batt_text_is_empty(c_path)) {
        c_path = batt_m_util__strbuf_path_join(arena, tmp_dir, batt_text_join(arena, (const batt_text[]){ unit_name, BATT_TEXT(".c") }, 2));
        batt_fs_IoStatus _batt_m_1 = batt_fs_Fs_write_file(arena, fs, c_path, c_code);
        if (_batt_m_1 != batt_fs_IoStatus_Ok) {
            batt_cli_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to write generated C unit"));
            return (batt_opt_text){ .ok = false };
        }
    }
    _batt_call_fn_batt_m_builder_CompileQueue_push_unique(arena, queue, c_path, obj_path, __FILE__, __LINE__);
    return (batt_opt_text){ .ok = true, .value = obj_path };
}

static batt_slice_text batt_m_builder_fn_build_compile_argv(batt_arena *arena, batt_text tmp_dir, batt_m_builder_BuildOpts opts, batt_slice_text cflags, batt_m_builder_CompileJob job) {
    batt_m_util__chunk_chain__T_text_ChunkChain argv = batt_m_util__chunk_chain__T_text_make(arena);
    batt_m_util__chunk_chain__T_text_ChunkChain_push(arena, &argv, BATT_TEXT("clang"));
    batt_m_util__chunk_chain__T_text_ChunkChain_push(arena, &argv, BATT_TEXT("-std=c23"));
    batt_m_util__chunk_chain__T_text_ChunkChain_push(arena, &argv, BATT_TEXT("-c"));
    batt_m_util__chunk_chain__T_text_ChunkChain_push(arena, &argv, BATT_TEXT("-I"));
    batt_m_util__chunk_chain__T_text_ChunkChain_push(arena, &argv, tmp_dir);
    if (opts.no_contracts) {
        batt_m_util__chunk_chain__T_text_ChunkChain_push(arena, &argv, BATT_TEXT("-DBATT_NO_CONTRACTS"));
    }
    if (opts.unchecked) {
        batt_m_util__chunk_chain__T_text_ChunkChain_push(arena, &argv, BATT_TEXT("-DBATT_UNCHECKED"));
    }
    {
        batt_slice_text _batt_it_0 = cflags;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_text cf = _batt_it_0->ptr[_batt_i_0];
            batt_m_util__chunk_chain__T_text_ChunkChain_push(arena, &argv, cf);
        }
    }
    batt_m_util__chunk_chain__T_text_ChunkChain_push(arena, &argv, job.c_path);
    batt_m_util__chunk_chain__T_text_ChunkChain_push(arena, &argv, BATT_TEXT("-o"));
    batt_m_util__chunk_chain__T_text_ChunkChain_push(arena, &argv, job.tmp_obj_path);
    return batt_m_util__chunk_chain__T_text_ChunkChain_to_slice(arena, &argv);
}

static void batt_m_builder_fn_report_compile_failure(batt_arena *arena, batt_cli_Cli *cli, batt_proc_ProcOutput res) {
    if (!batt_text_is_empty(res.err)) {
        batt_cli_Cli_eprint(arena, cli, res.err);
    } else {
        batt_cli_Cli_eprintln(arena, cli, BATT_TEXT("error: clang compilation failed"));
    }
}

static void batt_m_builder_fn_remove_tmp_obj(batt_arena *arena, batt_fs_Fs *fs, batt_text path) {
    {
        batt_fs_PathKind _batt_m_0 = batt_fs_Fs_stat(arena, fs, path);
        if (_batt_m_0 == batt_fs_PathKind_File) {
            batt_fs_IoStatus _batt_m_1 = batt_fs_Fs_remove_all(arena, fs, path);
            if (_batt_m_1 != batt_fs_IoStatus_Ok) {
                return;
            }
        }
    }
}

static bool batt_m_builder_fn_finalize_compile_job(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, batt_m_builder_CompileJob job, batt_proc_ProcOutput res) {
    if (res.exit_code != INT64_C(0)) {
        batt_m_builder_fn_remove_tmp_obj(arena, fs, job.tmp_obj_path);
        batt_m_builder_fn_report_compile_failure(arena, cli, res);
        return false;
    }
    batt_fs_IoStatus _batt_m_0 = _batt_call_e_fs_Fs_rename(arena, fs, job.tmp_obj_path, job.obj_path, __FILE__, __LINE__);
    if (_batt_m_0 != batt_fs_IoStatus_Ok) {
        batt_m_builder_fn_remove_tmp_obj(arena, fs, job.tmp_obj_path);
        batt_cli_Cli_eprintln(arena, cli, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("error: failed to commit cached object file "), job.obj_path }, 2));
        return false;
    }
    return true;
}

static int64_t batt_m_builder_fn_run_compile_jobs(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, batt_proc_Proc *proc, const batt_m_builder_CompileQueue *queue, batt_text tmp_dir, batt_m_builder_BuildOpts opts, batt_slice_text cflags) {
    if ((*(&queue->jobs))->len == 0) {
        return INT64_C(0);
    }
    int64_t max_jobs = opts.jobs;
    if (max_jobs <= INT64_C(0)) {
        max_jobs = _batt_call_e_proc_Proc_cpu_count(arena, proc, __FILE__, __LINE__);
    }
    if (max_jobs > (int64_t)(*(&queue->jobs))->len) {
        max_jobs = (int64_t)(*(&queue->jobs))->len;
    }
    if (max_jobs <= INT64_C(1)) {
        {
            batt_slice_m_builder_CompileJob _batt_it_0 = queue->jobs;
            for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
                batt_m_builder_CompileJob job = _batt_it_0->ptr[_batt_i_0];
                batt_slice_text argv = batt_m_builder_fn_build_compile_argv(arena, tmp_dir, opts, cflags, job);
                batt_proc_ProcOutput res = _batt_call_e_proc_Proc_exec(arena, proc, argv, __FILE__, __LINE__);
                if (!batt_m_builder_fn_finalize_compile_job(arena, cli, fs, job, res)) {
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
        int64_t _batt_e_1 = (int64_t)(*(&queue->jobs))->len;
        for (int64_t i = INT64_C(0); i < _batt_e_1; i++) {
            if (failed) {
                break;
            }
            if (in_flight == max_jobs) {
                batt_proc_WaitResult wr = batt_proc_Proc_wait_any(arena, proc);
                in_flight = batt_sub_i64(in_flight, INT64_C(1));
                if (((wr.handle < INT64_C(0)) || (wr.handle >= (int64_t)handle_to_job->len)) || (_batt_mut_slice_get_i64(handle_to_job, wr.handle, __FILE__, __LINE__) < INT64_C(0))) {
                    batt_cli_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to wait for clang process"));
                    failed = true;
                    break;
                }
                int64_t done_idx = _batt_mut_slice_get_i64(handle_to_job, wr.handle, __FILE__, __LINE__);
                _batt_mut_slice_set_i64(handle_to_job, wr.handle, batt_neg_i64(INT64_C(1)), __FILE__, __LINE__);
                if (!batt_m_builder_fn_finalize_compile_job(arena, cli, fs, _batt_slice_get_m_builder_CompileJob(queue->jobs, done_idx, __FILE__, __LINE__), wr.output)) {
                    failed = true;
                    break;
                }
            }
            batt_slice_text argv = batt_m_builder_fn_build_compile_argv(arena, tmp_dir, opts, cflags, _batt_slice_get_m_builder_CompileJob(queue->jobs, i, __FILE__, __LINE__));
            int64_t h = _batt_call_e_proc_Proc_spawn(arena, proc, argv, __FILE__, __LINE__);
            if (h < INT64_C(0)) {
                batt_cli_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to spawn clang process"));
                failed = true;
                break;
            }
            if (h >= (int64_t)handle_to_job->len) {
                int64_t nc = batt_mul_i64((int64_t)handle_to_job->len, INT64_C(2));
                while (nc <= h) {
                    nc = batt_mul_i64(nc, INT64_C(2));
                }
                batt_mut_slice_i64 next = _batt_new_slice_fill_i64(arena, batt_neg_i64(INT64_C(1)), nc, __FILE__, __LINE__);
                {
                    int64_t _batt_e_2 = (int64_t)handle_to_job->len;
                    for (int64_t k = INT64_C(0); k < _batt_e_2; k++) {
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
        if (((wr.handle >= INT64_C(0)) && (wr.handle < (int64_t)handle_to_job->len)) && (_batt_mut_slice_get_i64(handle_to_job, wr.handle, __FILE__, __LINE__) >= INT64_C(0))) {
            int64_t done_idx = _batt_mut_slice_get_i64(handle_to_job, wr.handle, __FILE__, __LINE__);
            _batt_mut_slice_set_i64(handle_to_job, wr.handle, batt_neg_i64(INT64_C(1)), __FILE__, __LINE__);
            if (!batt_m_builder_fn_finalize_compile_job(arena, cli, fs, _batt_slice_get_m_builder_CompileJob(queue->jobs, done_idx, __FILE__, __LINE__), wr.output)) {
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

static void batt_m_builder_fn_mark_header(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog, batt_slice_m_batt_lang__loader_Module raw_mods, batt_text canon, batt_mut_slice_bool used) {
    if (batt_text_is_empty(canon)) {
        return;
    }
    {
        batt_slice_m_batt_lang__checker_ModuleInfo _batt_it_0 = prog.modules.list;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            int64_t j = (int64_t)_batt_i_0;
            batt_m_batt_lang__checker_ModuleInfo m = _batt_it_0->ptr[_batt_i_0];
            if (batt_text_eq(m.name, canon)) {
                if (!_batt_mut_slice_get_bool(used, j, __FILE__, __LINE__)) {
                    _batt_mut_slice_set_bool(used, j, true, __FILE__, __LINE__);
                    _batt_call_fn_batt_m_builder_fn_mark_header_uses(arena, prog, raw_mods, m.mod_ast, used, __FILE__, __LINE__);
                    {
                        batt_m_batt_lang__loader_Home _batt_m_1 = m.mod_ast.home;
                        if (_batt_m_1.tag == batt_m_batt_lang__loader_Home_tag_Module) {
                            batt_text home = _batt_m_1.data.Module;
                            _batt_call_fn_batt_m_builder_fn_mark_header(arena, prog, raw_mods, home, used, __FILE__, __LINE__);
                        }
                    }
                    {
                        batt_slice_m_batt_lang__checker_ModuleInfo _batt_it_2 = prog.modules.list;
                        for (size_t _batt_i_2 = 0; _batt_i_2 < _batt_it_2->len; _batt_i_2++) {
                            batt_m_batt_lang__checker_ModuleInfo r = _batt_it_2->ptr[_batt_i_2];
                            if (batt_m_builder_fn_is_written_to(arena, r.mod_ast, canon)) {
                                _batt_call_fn_batt_m_builder_fn_mark_header(arena, prog, raw_mods, r.name, used, __FILE__, __LINE__);
                            }
                        }
                    }
                }
                break;
            }
        }
    }
}

static void batt_m_builder_fn_mark_header_uses(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog, batt_slice_m_batt_lang__loader_Module raw_mods, batt_m_batt_lang__loader_Module m, batt_mut_slice_bool used) {
    {
        batt_slice_m_batt_lang__loader_TypeParamBind _batt_it_0 = m.type_binds;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__loader_TypeParamBind tb = _batt_it_0->ptr[_batt_i_0];
            _batt_call_fn_batt_m_builder_fn_mark_header(arena, prog, raw_mods, tb.target_mod, used, __FILE__, __LINE__);
        }
    }
    _batt_call_fn_batt_m_builder_fn_mark_uses(arena, prog, raw_mods, batt_m_batt_lang__loader_module_site(arena, m), m.header.uses, used, __FILE__, __LINE__);
}

static void batt_m_builder_fn_mark_uses(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog, batt_slice_m_batt_lang__loader_Module raw_mods, batt_m_batt_lang__loader_UseSite site, batt_slice_m_batt_lang__ast_UseDecl uses, batt_mut_slice_bool used) {
    {
        batt_slice_m_batt_lang__ast_UseDecl _batt_it_0 = uses;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__ast_UseDecl u = _batt_it_0->ptr[_batt_i_0];
            {
                batt_opt_text _batt_m_1 = batt_m_batt_lang__loader_resolve_use_canon(arena, raw_mods, site, uses, u);
                if (_batt_m_1.ok) {
                    batt_text canon = _batt_m_1.value;
                    _batt_call_fn_batt_m_builder_fn_mark_header(arena, prog, raw_mods, canon, used, __FILE__, __LINE__);
                }
            }
        }
    }
}

static bool batt_m_builder_fn_has_own_files(batt_arena *, batt_m_batt_lang__checker_ModuleInfo m) {
    bool own = false;
    {
        batt_m_batt_lang__loader_Home _batt_m_0 = m.mod_ast.home;
        if (_batt_m_0.tag == batt_m_batt_lang__loader_Home_tag_Own) {
            own = true;
        }
    }
    return own;
}

static bool batt_m_builder_fn_is_written_to(batt_arena *, batt_m_batt_lang__loader_Module m, batt_text canon) {
    {
        batt_m_batt_lang__loader_Home _batt_m_0 = m.home;
        switch (_batt_m_0.tag) {
        case batt_m_batt_lang__loader_Home_tag_Own: {
            return false;
        }
        case batt_m_batt_lang__loader_Home_tag_Main: {
            return batt_text_is_empty(canon);
        }
        case batt_m_batt_lang__loader_Home_tag_Module: {
            batt_text home = _batt_m_0.data.Module;
            return batt_text_eq(home, canon);
        }
        }
    }
}

static batt_m_builder_HashState batt_m_builder_fn_hash_headers(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog, batt_slice_m_batt_lang__loader_Module raw_mods, batt_text canon, batt_slice_text codes, batt_m_builder_HashState base) {
    batt_mut_slice_bool used = _batt_new_slice_fill_bool(arena, false, batt_m_batt_lang__checker_Modules_len(arena, &prog.modules), __FILE__, __LINE__);
    if (batt_text_is_empty(canon)) {
        _batt_call_fn_batt_m_builder_fn_mark_uses(arena, prog, raw_mods, batt_m_batt_lang__loader_main_site(arena, prog.source_file), prog.source_file.uses, used, __FILE__, __LINE__);
    }
    {
        batt_slice_m_batt_lang__checker_ModuleInfo _batt_it_0 = prog.modules.list;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__checker_ModuleInfo m = _batt_it_0->ptr[_batt_i_0];
            if (batt_text_eq(m.name, canon) || batt_m_builder_fn_is_written_to(arena, m.mod_ast, canon)) {
                _batt_call_fn_batt_m_builder_fn_mark_header(arena, prog, raw_mods, m.name, used, __FILE__, __LINE__);
                {
                    batt_slice_m_batt_lang__ast_SourceFile _batt_it_1 = m.mod_ast.files;
                    for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
                        batt_m_batt_lang__ast_SourceFile sf = _batt_it_1->ptr[_batt_i_1];
                        _batt_call_fn_batt_m_builder_fn_mark_uses(arena, prog, raw_mods, batt_m_batt_lang__loader_module_site(arena, m.mod_ast), sf.uses, used, __FILE__, __LINE__);
                    }
                }
            }
        }
    }
    batt_m_builder_HashState h = base;
    {
        batt_mut_slice_bool _batt_it_2 = used;
        for (size_t _batt_i_2 = 0; _batt_i_2 < _batt_it_2->len; _batt_i_2++) {
            int64_t i = (int64_t)_batt_i_2;
            bool is_used = _batt_it_2->ptr[_batt_i_2];
            if (is_used) {
                batt_m_builder_HashState_update_text(arena, &h, _batt_slice_get_text(codes, i, __FILE__, __LINE__));
            }
        }
    }
    return h;
}
