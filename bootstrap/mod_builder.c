#include "_batt_plat.h"
#include "mod_builder.h"
#include "mod_util__strbuf.h"
#include "mod_util__diag.h"
#include "mod_batt_lang__manifest.h"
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
static batt_text batt_m_builder_fn_asan_flag(batt_arena *arena);
static batt_slice_text batt_m_builder_fn_build_compile_argv(batt_arena *arena, batt_text tmp_dir, batt_m_builder_BuildOpts opts, batt_slice_text cflags, batt_m_builder_CompileJob job);
static void batt_m_builder_fn_report_compile_failure(batt_arena *arena, batt_cli_Cli *cli, batt_proc_ProcOutput res);
static void batt_m_builder_fn_remove_tmp_obj(batt_arena *arena, batt_fs_Fs *fs, batt_text path);
static bool batt_m_builder_fn_finalize_compile_job(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, batt_m_builder_CompileJob job, batt_proc_ProcOutput res);
static int64_t batt_m_builder_fn_run_compile_jobs(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, batt_proc_Proc *proc, const batt_m_builder_CompileQueue *queue, batt_text tmp_dir, batt_m_builder_BuildOpts opts, batt_slice_text cflags);
static void batt_m_builder_fn_mark_header(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog, batt_m_batt_lang__checker_ModuleId id, batt_mut_slice_bool used);
static void batt_m_builder_fn_mark_headers(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog, batt_slice_m_batt_lang__checker_ModuleId ids, batt_mut_slice_bool used);
static batt_m_builder_HashState batt_m_builder_fn_hash_headers(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog, batt_m_batt_lang__checker_ModuleId id, batt_slice_text codes, batt_m_builder_HashState base);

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
static inline void _batt_call_fn_batt_m_builder_fn_mark_header(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog, batt_m_batt_lang__checker_ModuleId id, batt_mut_slice_bool used, const char *, int) {
    batt_m_builder_fn_mark_header(arena, prog, id, used);
}
#else
static inline void _batt_call_fn_batt_m_builder_fn_mark_header(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog, batt_m_batt_lang__checker_ModuleId id, batt_mut_slice_bool used, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(batt_m_batt_lang__checker_Modules_has(arena, &prog.modules, id), "requires failed: mark_header", _batt_file, _batt_line);
    _BATT_CONTRACT_AT(((int64_t)used->len == batt_m_batt_lang__checker_Modules_len(arena, &prog.modules)), "requires failed: mark_header", _batt_file, _batt_line);
    batt_m_builder_fn_mark_header(arena, prog, id, used);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline void _batt_call_fn_batt_m_builder_fn_mark_headers(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog, batt_slice_m_batt_lang__checker_ModuleId ids, batt_mut_slice_bool used, const char *, int) {
    batt_m_builder_fn_mark_headers(arena, prog, ids, used);
}
#else
static inline void _batt_call_fn_batt_m_builder_fn_mark_headers(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog, batt_slice_m_batt_lang__checker_ModuleId ids, batt_mut_slice_bool used, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(((int64_t)used->len == batt_m_batt_lang__checker_Modules_len(arena, &prog.modules)), "requires failed: mark_headers", _batt_file, _batt_line);
    batt_m_builder_fn_mark_headers(arena, prog, ids, used);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline batt_m_builder_HashState _batt_call_fn_batt_m_builder_fn_hash_headers(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog, batt_m_batt_lang__checker_ModuleId id, batt_slice_text codes, batt_m_builder_HashState base, const char *, int) {
    return batt_m_builder_fn_hash_headers(arena, prog, id, codes, base);
}
#else
static inline batt_m_builder_HashState _batt_call_fn_batt_m_builder_fn_hash_headers(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog, batt_m_batt_lang__checker_ModuleId id, batt_slice_text codes, batt_m_builder_HashState base, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(((int64_t)codes->len == batt_m_batt_lang__checker_Modules_len(arena, &prog.modules)), "requires failed: hash_headers", _batt_file, _batt_line);
    return batt_m_builder_fn_hash_headers(arena, prog, id, codes, base);
}
#endif

batt_m_builder_ParseBuildOptsResult batt_m_builder_parse_build_opts(batt_arena *arena, batt_cli_Cli *cli, int64_t start_idx, int64_t argc, bool allow_output) {
    batt_m_util__chunk_chain__T_text_ChunkChain rargs = batt_m_util__chunk_chain__T_text_make(arena);
    batt_text target = BATT_TEXT("");
    batt_text output = BATT_TEXT("");
    bool no_contracts = false;
    bool unchecked = false;
    bool asan = false;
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
        } else if (batt_text_eq(a, BATT_TEXT("--asan"))) {
            asan = true;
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
                .asan = asan,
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
    batt_m_codegen_NamedResult _batt_m_3 = batt_m_codegen_with_c_names(arena, checked);
    if (_batt_m_3.tag != batt_m_codegen_NamedResult_tag_Ok) {
        batt_m_util__diag_Diag d = _batt_m_3.data.Err;
        batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, d));
        return INT64_C(1);
    }
    batt_m_batt_lang__checker_CheckedProgram prog = _batt_m_3.data.Ok;
    if (batt_m_project_write_embed_assets(arena, cli, fs, tmp_dir, app.embeds) != INT64_C(0)) {
        return INT64_C(1);
    }
    batt_text rt_code = batt_m_codegen_emit_runtime_only_header(arena, true);
    batt_fs_IoStatus _batt_m_4 = batt_fs_Fs_write_file(arena, fs, batt_m_util__strbuf_path_join(arena, tmp_dir, BATT_TEXT("_batt_runtime.h")), rt_code);
    if (_batt_m_4 != batt_fs_IoStatus_Ok) {
        batt_cli_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to write runtime header"));
        return INT64_C(1);
    }
    batt_mut_slice_text eff_hdr_codes = _batt_new_slice_fill_text(arena, BATT_TEXT(""), (int64_t)app.effects->len, __FILE__, __LINE__);
    {
        batt_slice_m_batt_lang__checker_EffectInfo _batt_it_5 = prog.effects;
        for (size_t _batt_i_5 = 0; _batt_i_5 < _batt_it_5->len; _batt_i_5++) {
            int64_t ehi = (int64_t)_batt_i_5;
            batt_m_batt_lang__checker_EffectInfo eff = _batt_it_5->ptr[_batt_i_5];
            batt_text eh_name = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("eff_"), eff.pkg_name, BATT_TEXT(".h") }, 3);
            batt_text eh_code = _batt_call_fn_batt_m_codegen_emit_effect_header(arena, prog, ehi, true, __FILE__, __LINE__);
            _batt_mut_slice_set_text(eff_hdr_codes, ehi, eh_code, __FILE__, __LINE__);
            batt_fs_IoStatus _batt_m_6 = batt_fs_Fs_write_file(arena, fs, batt_m_util__strbuf_path_join(arena, tmp_dir, eh_name), eh_code);
            if (_batt_m_6 != batt_fs_IoStatus_Ok) {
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
    batt_text hdr_code = batt_m_codegen_emit_header(arena, prog, true);
    batt_m_codegen_EmitResult _batt_m_7 = batt_m_codegen_emit_platform_header(arena, prog, hdr_name, true);
    if (_batt_m_7.tag != batt_m_codegen_EmitResult_tag_Ok) {
        batt_m_util__diag_Diag d = _batt_m_7.data.Err;
        batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, d));
        return INT64_C(1);
    }
    batt_text plat_hdr_code = _batt_m_7.data.Ok;
    batt_fs_IoStatus _batt_m_8 = batt_fs_Fs_write_file(arena, fs, hdr_path, hdr_code);
    if (_batt_m_8 != batt_fs_IoStatus_Ok) {
        batt_cli_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to write generated header"));
        return INT64_C(1);
    }
    batt_fs_IoStatus _batt_m_9 = batt_fs_Fs_write_file(arena, fs, plat_hdr_path, plat_hdr_code);
    if (_batt_m_9 != batt_fs_IoStatus_Ok) {
        batt_cli_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to write platform header"));
        return INT64_C(1);
    }
    batt_mut_slice_text mod_hdr_codes = _batt_new_slice_fill_text(arena, BATT_TEXT(""), batt_m_batt_lang__checker_Modules_len(arena, &prog.modules), __FILE__, __LINE__);
    {
        batt_slice_m_batt_lang__checker_ModuleInfo _batt_it_10 = prog.modules.list;
        for (size_t _batt_i_10 = 0; _batt_i_10 < _batt_it_10->len; _batt_i_10++) {
            int64_t mhi = (int64_t)_batt_i_10;
            batt_m_batt_lang__checker_ModuleInfo pm = _batt_it_10->ptr[_batt_i_10];
            if (!batt_m_batt_lang__checker_ModuleInfo_has_files(arena, &pm)) {
                continue;
            }
            batt_text mh_name = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("mod_"), pm.name, BATT_TEXT(".h") }, 3);
            batt_m_codegen_EmitResult _batt_m_11 = _batt_call_fn_batt_m_codegen_emit_module_header(arena, prog, plat_hdr_name, pm.id, true, __FILE__, __LINE__);
            if (_batt_m_11.tag != batt_m_codegen_EmitResult_tag_Ok) {
                batt_m_util__diag_Diag d = _batt_m_11.data.Err;
                batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, d));
                return INT64_C(1);
            }
            batt_text mh_code = _batt_m_11.data.Ok;
            _batt_mut_slice_set_text(mod_hdr_codes, mhi, mh_code, __FILE__, __LINE__);
            batt_fs_IoStatus _batt_m_12 = batt_fs_Fs_write_file(arena, fs, batt_m_util__strbuf_path_join(arena, tmp_dir, mh_name), mh_code);
            if (_batt_m_12 != batt_fs_IoStatus_Ok) {
                batt_cli_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to write module header"));
                return INT64_C(1);
            }
        }
    }
    batt_text osn = batt_env_Env_os_name(arena, env);
    batt_m_batt_lang__manifest_FlagsResult _batt_m_13 = batt_m_project_resolve_graph_build_flags_io(arena, proc, app.graph, osn);
    if (_batt_m_13.tag != batt_m_batt_lang__manifest_FlagsResult_tag_Ok) {
        batt_m_util__diag_Diag d = _batt_m_13.data.Err;
        batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, d));
        return INT64_C(1);
    }
    batt_m_batt_lang__manifest_ResolvedFlags flags = _batt_m_13.data.Ok;
    batt_opt_text _batt_m_14 = batt_m_builder_fn_resolve_cache_dir(arena, fs, env);
    if (!_batt_m_14.ok) {
        batt_cli_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to create build cache directory"));
        return INT64_C(1);
    }
    batt_text cache_dir = _batt_m_14.value;
    batt_m_builder_HashState hdr_hash = batt_m_builder_fn_make_hash(arena);
    batt_m_builder_HashState_update_text(arena, &hdr_hash, BATT_TEXT("batt_obj_v2"));
    batt_m_builder_HashState_update_text(arena, &hdr_hash, osn);
    if (opts.no_contracts) {
        batt_m_builder_HashState_update_text(arena, &hdr_hash, BATT_TEXT("NC"));
    }
    if (opts.unchecked) {
        batt_m_builder_HashState_update_text(arena, &hdr_hash, BATT_TEXT("UC"));
    }
    if (opts.asan) {
        batt_m_builder_HashState_update_text(arena, &hdr_hash, BATT_TEXT("ASAN"));
    }
    {
        batt_slice_text _batt_it_15 = flags.cflags;
        for (size_t _batt_i_15 = 0; _batt_i_15 < _batt_it_15->len; _batt_i_15++) {
            batt_text cf = _batt_it_15->ptr[_batt_i_15];
            batt_m_builder_HashState_update_text(arena, &hdr_hash, cf);
        }
    }
    batt_m_builder_HashState_update_text(arena, &hdr_hash, rt_code);
    {
        batt_mut_slice_text _batt_it_16 = eff_hdr_codes;
        for (size_t _batt_i_16 = 0; _batt_i_16 < _batt_it_16->len; _batt_i_16++) {
            batt_text ehc = _batt_it_16->ptr[_batt_i_16];
            batt_m_builder_HashState_update_text(arena, &hdr_hash, ehc);
        }
    }
    batt_m_builder_HashState_update_text(arena, &hdr_hash, hdr_code);
    batt_m_builder_HashState plat_base_hash = hdr_hash;
    batt_m_builder_HashState_update_text(arena, &plat_base_hash, plat_hdr_code);
    {
        batt_slice_m_batt_lang__loader_EmbedAsset _batt_it_17 = app.embeds;
        for (size_t _batt_i_17 = 0; _batt_i_17 < _batt_it_17->len; _batt_i_17++) {
            batt_m_batt_lang__loader_EmbedAsset emb = _batt_it_17->ptr[_batt_i_17];
            batt_m_builder_HashState_update_text(arena, &plat_base_hash, emb.bundle_name);
            batt_m_builder_HashState_update_text(arena, &plat_base_hash, emb.content);
        }
    }
    batt_m_util__chunk_chain__T_text_ChunkChain objs = batt_m_util__chunk_chain__T_text_make(arena);
    batt_m_builder_CompileQueue *queue = _batt_call_fn_batt_m_builder_fn_make_compile_queue(arena, _batt_call_e_proc_Proc_pid(arena, proc, __FILE__, __LINE__), __FILE__, __LINE__);
    {
        batt_slice_m_batt_lang__checker_ModuleInfo _batt_it_18 = prog.modules.list;
        for (size_t _batt_i_18 = 0; _batt_i_18 < _batt_it_18->len; _batt_i_18++) {
            batt_m_batt_lang__checker_ModuleInfo pm = _batt_it_18->ptr[_batt_i_18];
            if (!batt_m_batt_lang__checker_ModuleInfo_has_files(arena, &pm)) {
                continue;
            }
            batt_m_builder_HashState mod_hash = _batt_call_fn_batt_m_builder_fn_hash_headers(arena, prog, pm.id, _batt_as_ro_slice_text(mod_hdr_codes), plat_base_hash, __FILE__, __LINE__);
            batt_m_codegen_EmitResult _batt_m_19 = _batt_call_fn_batt_m_codegen_emit_module_source(arena, prog, plat_hdr_name, pm.id, true, __FILE__, __LINE__);
            if (_batt_m_19.tag != batt_m_codegen_EmitResult_tag_Ok) {
                batt_m_util__diag_Diag d = _batt_m_19.data.Err;
                batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, d));
                return INT64_C(1);
            }
            batt_text mod_c = _batt_m_19.data.Ok;
            batt_text unit_name = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("mod_"), pm.name }, 2);
            batt_opt_text _batt_m_20 = batt_m_builder_fn_prepare_unit_cached(arena, cli, fs, queue, cache_dir, tmp_dir, unit_name, mod_c, BATT_TEXT(""), mod_hash);
            if (!_batt_m_20.ok) {
                return INT64_C(1);
            }
            batt_text obj = _batt_m_20.value;
            batt_m_util__chunk_chain__T_text_ChunkChain_push(arena, &objs, obj);
        }
    }
    batt_m_builder_HashState main_hash = _batt_call_fn_batt_m_builder_fn_hash_headers(arena, prog, batt_m_batt_lang__checker_no_module(arena), _batt_as_ro_slice_text(mod_hdr_codes), plat_base_hash, __FILE__, __LINE__);
    batt_m_codegen_EmitResult _batt_m_21 = batt_m_codegen_emit_main_source(arena, prog, plat_hdr_name, true);
    if (_batt_m_21.tag != batt_m_codegen_EmitResult_tag_Ok) {
        batt_m_util__diag_Diag d = _batt_m_21.data.Err;
        batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, d));
        return INT64_C(1);
    }
    batt_text main_c = _batt_m_21.data.Ok;
    batt_opt_text _batt_m_22 = batt_m_builder_fn_prepare_unit_cached(arena, cli, fs, queue, cache_dir, tmp_dir, BATT_TEXT("main"), main_c, BATT_TEXT(""), main_hash);
    if (!_batt_m_22.ok) {
        return INT64_C(1);
    }
    batt_text main_obj = _batt_m_22.value;
    batt_m_util__chunk_chain__T_text_ChunkChain_push(arena, &objs, main_obj);
    batt_slice_m_batt_lang__manifest_Manifest all_pkgs = batt_m_batt_lang__manifest_PackageGraph_packages(arena, app.graph);
    {
        batt_slice_m_batt_lang__loader_LoadedEffect _batt_it_23 = app.effects;
        for (size_t _batt_i_23 = 0; _batt_i_23 < _batt_it_23->len; _batt_i_23++) {
            batt_m_batt_lang__loader_LoadedEffect eff = _batt_it_23->ptr[_batt_i_23];
            {
                batt_opt_i64 _batt_m_24 = batt_m_batt_lang__manifest_PackageGraph_find_pkg(arena, app.graph, eff.pkg_name);
                if (_batt_m_24.ok) {
                    int64_t epidx = _batt_m_24.value;
                    batt_m_batt_lang__manifest_Manifest epkg = _batt_slice_get_m_batt_lang__manifest_Manifest(all_pkgs, epidx, __FILE__, __LINE__);
                    {
                        batt_slice_text _batt_it_25 = batt_m_batt_lang__manifest_impl_paths(arena, epkg);
                        for (size_t _batt_i_25 = 0; _batt_i_25 < _batt_it_25->len; _batt_i_25++) {
                            batt_text impl_p = _batt_it_25->ptr[_batt_i_25];
                            batt_fs_ReadResult _batt_m_26 = batt_fs_Fs_read_file(arena, fs, impl_p);
                            if (_batt_m_26.tag != batt_fs_ReadResult_tag_Ok) {
                                if (_batt_m_26.tag == batt_fs_ReadResult_tag_NotFound) {
                                    batt_cli_Cli_eprintln(arena, cli, BATT_TEXT("error: effect impl C file not found"));
                                    return INT64_C(1);
                                }
                                batt_cli_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to read effect impl C file"));
                                return INT64_C(1);
                            }
                            batt_text impl_src = _batt_m_26.data.Ok;
                            batt_opt_text _batt_m_27 = batt_m_builder_fn_prepare_unit_cached(arena, cli, fs, queue, cache_dir, tmp_dir, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("eff_"), eff.pkg_name }, 2), impl_src, impl_p, hdr_hash);
                            if (!_batt_m_27.ok) {
                                return INT64_C(1);
                            }
                            batt_text impl_obj = _batt_m_27.value;
                            batt_m_util__chunk_chain__T_text_ChunkChain_push(arena, &objs, impl_obj);
                        }
                    }
                }
            }
        }
    }
    {
        batt_slice_text _batt_it_28 = batt_m_batt_lang__manifest_impl_paths(arena, m);
        for (size_t _batt_i_28 = 0; _batt_i_28 < _batt_it_28->len; _batt_i_28++) {
            batt_text impl_p = _batt_it_28->ptr[_batt_i_28];
            batt_fs_ReadResult _batt_m_29 = batt_fs_Fs_read_file(arena, fs, impl_p);
            if (_batt_m_29.tag != batt_fs_ReadResult_tag_Ok) {
                if (_batt_m_29.tag == batt_fs_ReadResult_tag_NotFound) {
                    batt_cli_Cli_eprintln(arena, cli, BATT_TEXT("error: platform impl C file not found"));
                    return INT64_C(1);
                }
                batt_cli_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to read platform impl C file"));
                return INT64_C(1);
            }
            batt_text impl_src = _batt_m_29.data.Ok;
            batt_opt_text _batt_m_30 = batt_m_builder_fn_prepare_unit_cached(arena, cli, fs, queue, cache_dir, tmp_dir, BATT_TEXT("impl"), impl_src, impl_p, hdr_hash);
            if (!_batt_m_30.ok) {
                return INT64_C(1);
            }
            batt_text impl_obj = _batt_m_30.value;
            batt_m_util__chunk_chain__T_text_ChunkChain_push(arena, &objs, impl_obj);
        }
    }
    if (batt_m_builder_fn_run_compile_jobs(arena, cli, fs, proc, queue, tmp_dir, opts, flags.cflags) != INT64_C(0)) {
        return INT64_C(1);
    }
    batt_m_util__chunk_chain__T_text_ChunkChain argv = batt_m_util__chunk_chain__T_text_make(arena);
    batt_m_util__chunk_chain__T_text_ChunkChain_push(arena, &argv, BATT_TEXT("clang"));
    if (opts.asan) {
        batt_m_util__chunk_chain__T_text_ChunkChain_push(arena, &argv, batt_m_builder_fn_asan_flag(arena));
    }
    {
        batt_slice_text _batt_it_31 = batt_m_util__chunk_chain__T_text_ChunkChain_to_slice(arena, &objs);
        for (size_t _batt_i_31 = 0; _batt_i_31 < _batt_it_31->len; _batt_i_31++) {
            batt_text obj = _batt_it_31->ptr[_batt_i_31];
            batt_m_util__chunk_chain__T_text_ChunkChain_push(arena, &argv, obj);
        }
    }
    {
        batt_slice_text _batt_it_32 = flags.ldflags;
        for (size_t _batt_i_32 = 0; _batt_i_32 < _batt_it_32->len; _batt_i_32++) {
            batt_text lf = _batt_it_32->ptr[_batt_i_32];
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
    batt_m_codegen_NamedResult _batt_m_3 = batt_m_codegen_with_c_names(arena, checked);
    if (_batt_m_3.tag != batt_m_codegen_NamedResult_tag_Ok) {
        batt_m_util__diag_Diag d = _batt_m_3.data.Err;
        batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, d));
        return ((batt_m_builder_TestCompileResult){ .tag = batt_m_builder_TestCompileResult_tag_Err });
    }
    batt_m_batt_lang__checker_CheckedProgram prog = _batt_m_3.data.Ok;
    if (prog.tests->len == 0) {
        batt_cli_Cli_println(arena, cli, BATT_TEXT("0 passed, 0 failed (no tests found)"));
        return ((batt_m_builder_TestCompileResult){ .tag = batt_m_builder_TestCompileResult_tag_Empty });
    }
    if (batt_m_project_write_embed_assets(arena, cli, fs, tmp_dir, app.embeds) != INT64_C(0)) {
        return ((batt_m_builder_TestCompileResult){ .tag = batt_m_builder_TestCompileResult_tag_Err });
    }
    batt_text rt_code = batt_m_codegen_emit_runtime_only_header(arena, true);
    batt_fs_IoStatus _batt_m_4 = batt_fs_Fs_write_file(arena, fs, batt_m_util__strbuf_path_join(arena, tmp_dir, BATT_TEXT("_batt_runtime.h")), rt_code);
    if (_batt_m_4 != batt_fs_IoStatus_Ok) {
        batt_cli_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to write runtime header"));
        return ((batt_m_builder_TestCompileResult){ .tag = batt_m_builder_TestCompileResult_tag_Err });
    }
    batt_text hdr_name = BATT_TEXT("_batt_test.h");
    batt_text plat_hdr_name = BATT_TEXT("_batt_plat.h");
    batt_text hdr_code = BATT_TEXT(
        "#pragma once\n"
        "#include \"_batt_runtime.h\"\n"
    );
    batt_m_codegen_EmitResult _batt_m_5 = batt_m_codegen_emit_platform_header(arena, prog, hdr_name, true);
    if (_batt_m_5.tag != batt_m_codegen_EmitResult_tag_Ok) {
        batt_m_util__diag_Diag d = _batt_m_5.data.Err;
        batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, d));
        return ((batt_m_builder_TestCompileResult){ .tag = batt_m_builder_TestCompileResult_tag_Err });
    }
    batt_text plat_hdr_code = _batt_m_5.data.Ok;
    batt_fs_IoStatus _batt_m_6 = batt_fs_Fs_write_file(arena, fs, batt_m_util__strbuf_path_join(arena, tmp_dir, hdr_name), hdr_code);
    if (_batt_m_6 != batt_fs_IoStatus_Ok) {
        batt_cli_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to write test header"));
        return ((batt_m_builder_TestCompileResult){ .tag = batt_m_builder_TestCompileResult_tag_Err });
    }
    batt_fs_IoStatus _batt_m_7 = batt_fs_Fs_write_file(arena, fs, batt_m_util__strbuf_path_join(arena, tmp_dir, plat_hdr_name), plat_hdr_code);
    if (_batt_m_7 != batt_fs_IoStatus_Ok) {
        batt_cli_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to write platform header"));
        return ((batt_m_builder_TestCompileResult){ .tag = batt_m_builder_TestCompileResult_tag_Err });
    }
    batt_mut_slice_text mod_hdr_codes = _batt_new_slice_fill_text(arena, BATT_TEXT(""), batt_m_batt_lang__checker_Modules_len(arena, &prog.modules), __FILE__, __LINE__);
    {
        batt_slice_m_batt_lang__checker_ModuleInfo _batt_it_8 = prog.modules.list;
        for (size_t _batt_i_8 = 0; _batt_i_8 < _batt_it_8->len; _batt_i_8++) {
            int64_t mhi = (int64_t)_batt_i_8;
            batt_m_batt_lang__checker_ModuleInfo pm = _batt_it_8->ptr[_batt_i_8];
            if (!batt_m_batt_lang__checker_ModuleInfo_has_files(arena, &pm)) {
                continue;
            }
            batt_text mh_name = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("mod_"), pm.name, BATT_TEXT(".h") }, 3);
            batt_m_codegen_EmitResult _batt_m_9 = _batt_call_fn_batt_m_codegen_emit_module_header(arena, prog, plat_hdr_name, pm.id, true, __FILE__, __LINE__);
            if (_batt_m_9.tag != batt_m_codegen_EmitResult_tag_Ok) {
                batt_m_util__diag_Diag d = _batt_m_9.data.Err;
                batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, d));
                return ((batt_m_builder_TestCompileResult){ .tag = batt_m_builder_TestCompileResult_tag_Err });
            }
            batt_text mh_code = _batt_m_9.data.Ok;
            _batt_mut_slice_set_text(mod_hdr_codes, mhi, mh_code, __FILE__, __LINE__);
            batt_fs_IoStatus _batt_m_10 = batt_fs_Fs_write_file(arena, fs, batt_m_util__strbuf_path_join(arena, tmp_dir, mh_name), mh_code);
            if (_batt_m_10 != batt_fs_IoStatus_Ok) {
                batt_cli_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to write module header"));
                return ((batt_m_builder_TestCompileResult){ .tag = batt_m_builder_TestCompileResult_tag_Err });
            }
        }
    }
    batt_text osn = batt_env_Env_os_name(arena, env);
    batt_m_batt_lang__manifest_FlagsResult _batt_m_11 = batt_m_project_resolve_graph_build_flags_io(arena, proc, app.graph, osn);
    if (_batt_m_11.tag != batt_m_batt_lang__manifest_FlagsResult_tag_Ok) {
        batt_m_util__diag_Diag d = _batt_m_11.data.Err;
        batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, d));
        return ((batt_m_builder_TestCompileResult){ .tag = batt_m_builder_TestCompileResult_tag_Err });
    }
    batt_m_batt_lang__manifest_ResolvedFlags flags = _batt_m_11.data.Ok;
    batt_opt_text _batt_m_12 = batt_m_builder_fn_resolve_cache_dir(arena, fs, env);
    if (!_batt_m_12.ok) {
        batt_cli_Cli_eprintln(arena, cli, BATT_TEXT("error: failed to create build cache directory"));
        return ((batt_m_builder_TestCompileResult){ .tag = batt_m_builder_TestCompileResult_tag_Err });
    }
    batt_text cache_dir = _batt_m_12.value;
    batt_m_builder_HashState hdr_hash = batt_m_builder_fn_make_hash(arena);
    batt_m_builder_HashState_update_text(arena, &hdr_hash, BATT_TEXT("batt_test_obj_v1"));
    batt_m_builder_HashState_update_text(arena, &hdr_hash, osn);
    if (opts.no_contracts) {
        batt_m_builder_HashState_update_text(arena, &hdr_hash, BATT_TEXT("NC"));
    }
    if (opts.unchecked) {
        batt_m_builder_HashState_update_text(arena, &hdr_hash, BATT_TEXT("UC"));
    }
    if (opts.asan) {
        batt_m_builder_HashState_update_text(arena, &hdr_hash, BATT_TEXT("ASAN"));
    }
    {
        batt_slice_text _batt_it_13 = flags.cflags;
        for (size_t _batt_i_13 = 0; _batt_i_13 < _batt_it_13->len; _batt_i_13++) {
            batt_text cf = _batt_it_13->ptr[_batt_i_13];
            batt_m_builder_HashState_update_text(arena, &hdr_hash, cf);
        }
    }
    batt_m_builder_HashState_update_text(arena, &hdr_hash, rt_code);
    batt_m_builder_HashState_update_text(arena, &hdr_hash, hdr_code);
    batt_m_builder_HashState plat_base_hash = hdr_hash;
    batt_m_builder_HashState_update_text(arena, &plat_base_hash, plat_hdr_code);
    {
        batt_slice_m_batt_lang__loader_EmbedAsset _batt_it_14 = app.embeds;
        for (size_t _batt_i_14 = 0; _batt_i_14 < _batt_it_14->len; _batt_i_14++) {
            batt_m_batt_lang__loader_EmbedAsset emb = _batt_it_14->ptr[_batt_i_14];
            batt_m_builder_HashState_update_text(arena, &plat_base_hash, emb.bundle_name);
            batt_m_builder_HashState_update_text(arena, &plat_base_hash, emb.content);
        }
    }
    batt_m_util__chunk_chain__T_text_ChunkChain objs = batt_m_util__chunk_chain__T_text_make(arena);
    batt_m_builder_CompileQueue *queue = _batt_call_fn_batt_m_builder_fn_make_compile_queue(arena, _batt_call_e_proc_Proc_pid(arena, proc, __FILE__, __LINE__), __FILE__, __LINE__);
    {
        batt_slice_m_batt_lang__checker_ModuleInfo _batt_it_15 = prog.modules.list;
        for (size_t _batt_i_15 = 0; _batt_i_15 < _batt_it_15->len; _batt_i_15++) {
            batt_m_batt_lang__checker_ModuleInfo pm = _batt_it_15->ptr[_batt_i_15];
            if (!batt_m_batt_lang__checker_ModuleInfo_has_files(arena, &pm)) {
                continue;
            }
            batt_m_builder_HashState mod_hash = _batt_call_fn_batt_m_builder_fn_hash_headers(arena, prog, pm.id, _batt_as_ro_slice_text(mod_hdr_codes), plat_base_hash, __FILE__, __LINE__);
            batt_m_codegen_EmitResult _batt_m_16 = _batt_call_fn_batt_m_codegen_emit_module_source(arena, prog, plat_hdr_name, pm.id, true, __FILE__, __LINE__);
            if (_batt_m_16.tag != batt_m_codegen_EmitResult_tag_Ok) {
                batt_m_util__diag_Diag d = _batt_m_16.data.Err;
                batt_cli_Cli_eprintln(arena, cli, batt_m_util__diag_format(arena, d));
                return ((batt_m_builder_TestCompileResult){ .tag = batt_m_builder_TestCompileResult_tag_Err });
            }
            batt_text mod_c = _batt_m_16.data.Ok;
            batt_text unit_name = batt_text_join(arena, (const batt_text[]){ BATT_TEXT("mod_"), pm.name }, 2);
            batt_opt_text _batt_m_17 = batt_m_builder_fn_prepare_unit_cached(arena, cli, fs, queue, cache_dir, tmp_dir, unit_name, mod_c, BATT_TEXT(""), mod_hash);
            if (!_batt_m_17.ok) {
                return ((batt_m_builder_TestCompileResult){ .tag = batt_m_builder_TestCompileResult_tag_Err });
            }
            batt_text obj = _batt_m_17.value;
            batt_m_util__chunk_chain__T_text_ChunkChain_push(arena, &objs, obj);
        }
    }
    batt_mut_slice_bool main_used = _batt_new_slice_fill_bool(arena, false, batt_m_batt_lang__checker_Modules_len(arena, &prog.modules), __FILE__, __LINE__);
    {
        batt_slice_m_batt_lang__checker_TestInfo _batt_it_18 = prog.tests;
        for (size_t _batt_i_18 = 0; _batt_i_18 < _batt_it_18->len; _batt_i_18++) {
            batt_m_batt_lang__checker_TestInfo ti = _batt_it_18->ptr[_batt_i_18];
            if (batt_m_batt_lang__checker_Modules_has(arena, &prog.modules, ti.module_idx)) {
                _batt_call_fn_batt_m_builder_fn_mark_header(arena, prog, ti.module_idx, main_used, __FILE__, __LINE__);
            }
        }
    }
    batt_m_builder_HashState main_hash = plat_base_hash;
    {
        batt_mut_slice_bool _batt_it_19 = main_used;
        for (size_t _batt_i_19 = 0; _batt_i_19 < _batt_it_19->len; _batt_i_19++) {
            int64_t mdi = (int64_t)_batt_i_19;
            bool is_used = _batt_it_19->ptr[_batt_i_19];
            if (is_used) {
                batt_m_builder_HashState_update_text(arena, &main_hash, _batt_mut_slice_get_text(mod_hdr_codes, mdi, __FILE__, __LINE__));
            }
        }
    }
    batt_text main_c = batt_m_codegen_emit_test_main_source(arena, prog, plat_hdr_name, true);
    batt_opt_text _batt_m_20 = batt_m_builder_fn_prepare_unit_cached(arena, cli, fs, queue, cache_dir, tmp_dir, BATT_TEXT("test_main"), main_c, BATT_TEXT(""), main_hash);
    if (!_batt_m_20.ok) {
        return ((batt_m_builder_TestCompileResult){ .tag = batt_m_builder_TestCompileResult_tag_Err });
    }
    batt_text main_obj = _batt_m_20.value;
    batt_m_util__chunk_chain__T_text_ChunkChain_push(arena, &objs, main_obj);
    if (batt_m_builder_fn_run_compile_jobs(arena, cli, fs, proc, queue, tmp_dir, opts, flags.cflags) != INT64_C(0)) {
        return ((batt_m_builder_TestCompileResult){ .tag = batt_m_builder_TestCompileResult_tag_Err });
    }
    batt_m_util__chunk_chain__T_text_ChunkChain argv = batt_m_util__chunk_chain__T_text_make(arena);
    batt_m_util__chunk_chain__T_text_ChunkChain_push(arena, &argv, BATT_TEXT("clang"));
    if (opts.asan) {
        batt_m_util__chunk_chain__T_text_ChunkChain_push(arena, &argv, batt_m_builder_fn_asan_flag(arena));
    }
    {
        batt_slice_text _batt_it_21 = batt_m_util__chunk_chain__T_text_ChunkChain_to_slice(arena, &objs);
        for (size_t _batt_i_21 = 0; _batt_i_21 < _batt_it_21->len; _batt_i_21++) {
            batt_text obj = _batt_it_21->ptr[_batt_i_21];
            batt_m_util__chunk_chain__T_text_ChunkChain_push(arena, &argv, obj);
        }
    }
    {
        batt_slice_text _batt_it_22 = flags.ldflags;
        for (size_t _batt_i_22 = 0; _batt_i_22 < _batt_it_22->len; _batt_i_22++) {
            batt_text lf = _batt_it_22->ptr[_batt_i_22];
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

static batt_text batt_m_builder_fn_asan_flag(batt_arena *) {
    return BATT_TEXT("-fsanitize=address");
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
    if (opts.asan) {
        batt_m_util__chunk_chain__T_text_ChunkChain_push(arena, &argv, BATT_TEXT("-DBATT_ASAN"));
        batt_m_util__chunk_chain__T_text_ChunkChain_push(arena, &argv, batt_m_builder_fn_asan_flag(arena));
        batt_m_util__chunk_chain__T_text_ChunkChain_push(arena, &argv, BATT_TEXT("-fsanitize-address-use-after-return=always"));
        batt_m_util__chunk_chain__T_text_ChunkChain_push(arena, &argv, BATT_TEXT("-gline-tables-only"));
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

static void batt_m_builder_fn_mark_header(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog, batt_m_batt_lang__checker_ModuleId id, batt_mut_slice_bool used) {
    if (_batt_mut_slice_get_bool(used, id.index, __FILE__, __LINE__)) {
        return;
    }
    _batt_mut_slice_set_bool(used, id.index, true, __FILE__, __LINE__);
    batt_m_batt_lang__checker_ModuleId home = _batt_call_fn_batt_m_batt_lang__checker_Modules_at(arena, &prog.modules, id, __FILE__, __LINE__)->home;
    _batt_call_fn_batt_m_builder_fn_mark_headers(arena, prog, _batt_call_fn_batt_m_batt_lang__checker_Modules_at(arena, &prog.modules, id, __FILE__, __LINE__)->uses, used, __FILE__, __LINE__);
    if (!batt_m_batt_lang__checker_ModuleId_is_none(arena, &home)) {
        _batt_call_fn_batt_m_builder_fn_mark_header(arena, prog, home, used, __FILE__, __LINE__);
    }
    {
        batt_slice_m_batt_lang__checker_ModuleInfo _batt_it_0 = prog.modules.list;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__checker_ModuleInfo m = _batt_it_0->ptr[_batt_i_0];
            if (batt_m_batt_lang__checker_ModuleId_eq(arena, &m.home, id)) {
                _batt_call_fn_batt_m_builder_fn_mark_header(arena, prog, m.id, used, __FILE__, __LINE__);
            }
        }
    }
}

static void batt_m_builder_fn_mark_headers(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog, batt_slice_m_batt_lang__checker_ModuleId ids, batt_mut_slice_bool used) {
    {
        batt_slice_m_batt_lang__checker_ModuleId _batt_it_0 = ids;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__checker_ModuleId id = _batt_it_0->ptr[_batt_i_0];
            _batt_call_fn_batt_m_builder_fn_mark_header(arena, prog, id, used, __FILE__, __LINE__);
        }
    }
}

static batt_m_builder_HashState batt_m_builder_fn_hash_headers(batt_arena *arena, batt_m_batt_lang__checker_CheckedProgram prog, batt_m_batt_lang__checker_ModuleId id, batt_slice_text codes, batt_m_builder_HashState base) {
    batt_mut_slice_bool used = _batt_new_slice_fill_bool(arena, false, batt_m_batt_lang__checker_Modules_len(arena, &prog.modules), __FILE__, __LINE__);
    if (batt_m_batt_lang__checker_ModuleId_is_none(arena, &id)) {
        _batt_call_fn_batt_m_builder_fn_mark_headers(arena, prog, prog.main_uses, used, __FILE__, __LINE__);
    }
    {
        batt_slice_m_batt_lang__checker_ModuleInfo _batt_it_0 = prog.modules.list;
        for (size_t _batt_i_0 = 0; _batt_i_0 < _batt_it_0->len; _batt_i_0++) {
            batt_m_batt_lang__checker_ModuleInfo m = _batt_it_0->ptr[_batt_i_0];
            if (batt_m_batt_lang__checker_ModuleId_eq(arena, &m.home, id)) {
                _batt_call_fn_batt_m_builder_fn_mark_header(arena, prog, m.id, used, __FILE__, __LINE__);
                _batt_call_fn_batt_m_builder_fn_mark_headers(arena, prog, m.file_uses, used, __FILE__, __LINE__);
            }
        }
    }
    batt_m_builder_HashState h = base;
    {
        batt_mut_slice_bool _batt_it_1 = used;
        for (size_t _batt_i_1 = 0; _batt_i_1 < _batt_it_1->len; _batt_i_1++) {
            int64_t i = (int64_t)_batt_i_1;
            bool is_used = _batt_it_1->ptr[_batt_i_1];
            if (is_used) {
                batt_m_builder_HashState_update_text(arena, &h, _batt_slice_get_text(codes, i, __FILE__, __LINE__));
            }
        }
    }
    return h;
}
