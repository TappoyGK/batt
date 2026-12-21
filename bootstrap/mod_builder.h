#pragma once
#include "_batt_plat.h"

typedef struct batt_m_builder_BuildOpts batt_m_builder_BuildOpts;
typedef struct batt_m_builder_ParseBuildOptsResult batt_m_builder_ParseBuildOptsResult;
typedef struct batt_m_builder_TestCompileResult batt_m_builder_TestCompileResult;
BATT_DECLARE_SLICE(m_builder_BuildOpts, batt_m_builder_BuildOpts)
BATT_DECLARE_SLICE(m_builder_ParseBuildOptsResult, batt_m_builder_ParseBuildOptsResult)
BATT_DECLARE_SLICE(m_builder_TestCompileResult, batt_m_builder_TestCompileResult)
struct batt_m_builder_BuildOpts {
    batt_text target;
    batt_text output;
    bool no_contracts;
    bool unchecked;
    int64_t jobs;
    batt_slice_text run_args;
};
typedef enum batt_m_builder_ParseBuildOptsResult_tag : int32_t {
    batt_m_builder_ParseBuildOptsResult_tag_Ok = 0,
    batt_m_builder_ParseBuildOptsResult_tag_Err = 1,
} batt_m_builder_ParseBuildOptsResult_tag;
struct batt_m_builder_ParseBuildOptsResult {
    batt_m_builder_ParseBuildOptsResult_tag tag;
    union {
        batt_m_builder_BuildOpts Ok;
        batt_text Err;
    } data;
};
typedef enum batt_m_builder_TestCompileResult_tag : int32_t {
    batt_m_builder_TestCompileResult_tag_Ok = 0,
    batt_m_builder_TestCompileResult_tag_Empty = 1,
    batt_m_builder_TestCompileResult_tag_Err = 2,
} batt_m_builder_TestCompileResult_tag;
struct batt_m_builder_TestCompileResult {
    batt_m_builder_TestCompileResult_tag tag;
};
BATT_DEFINE_SLICE_OPS(m_builder_BuildOpts, batt_m_builder_BuildOpts)
BATT_DEFINE_SLICE_OPS(m_builder_ParseBuildOptsResult, batt_m_builder_ParseBuildOptsResult)
BATT_DEFINE_SLICE_OPS(m_builder_TestCompileResult, batt_m_builder_TestCompileResult)

extern batt_m_builder_ParseBuildOptsResult batt_m_builder_parse_build_opts(batt_arena *arena, batt_cli_Cli *cli, int64_t start_idx, int64_t argc, bool allow_output);
extern int64_t batt_m_builder_compile_to_binary(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, batt_proc_Proc *proc, batt_env_Env *env, batt_m_builder_BuildOpts opts, batt_text out_path_in, batt_text tmp_dir);
extern batt_m_builder_TestCompileResult batt_m_builder_compile_tests_to_binary(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, batt_proc_Proc *proc, batt_env_Env *env, batt_m_builder_BuildOpts opts, batt_text out_path, batt_text tmp_dir);
extern void batt_m_builder_cleanup_tmp_dir(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, batt_text tmp_dir);

#ifdef BATT_NO_CONTRACTS
static inline batt_m_builder_ParseBuildOptsResult _batt_call_fn_batt_m_builder_parse_build_opts(batt_arena *arena, batt_cli_Cli *cli, int64_t start_idx, int64_t argc, bool allow_output, const char *, int) {
    return batt_m_builder_parse_build_opts(arena, cli, start_idx, argc, allow_output);
}
#else
static inline batt_m_builder_ParseBuildOptsResult _batt_call_fn_batt_m_builder_parse_build_opts(batt_arena *arena, batt_cli_Cli *cli, int64_t start_idx, int64_t argc, bool allow_output, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(((start_idx >= INT64_C(0)) && (start_idx <= argc)), "requires failed: parse_build_opts", _batt_file, _batt_line);
    _BATT_CONTRACT_AT(((start_idx >= INT64_C(0)) && (start_idx <= argc)), "requires failed: parse_build_opts", _batt_file, _batt_line);
    return batt_m_builder_parse_build_opts(arena, cli, start_idx, argc, allow_output);
}
#endif

