#pragma once
#include "_batt_plat.h"

extern int64_t batt_m_cmd_dump_toml(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, int64_t argc);
extern int64_t batt_m_cmd_parse(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, int64_t argc);
extern int64_t batt_m_cmd_load(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, int64_t argc);
extern int64_t batt_m_cmd_check(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, int64_t argc);
extern int64_t batt_m_cmd_emit(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, int64_t argc);
extern int64_t batt_m_cmd_build(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, batt_proc_Proc *proc, batt_env_Env *env, int64_t argc);
extern int64_t batt_m_cmd_run(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, batt_proc_Proc *proc, batt_env_Env *env, int64_t argc);
extern int64_t batt_m_cmd_test_cmd(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, batt_proc_Proc *proc, batt_env_Env *env, int64_t argc);

#ifdef BATT_NO_CONTRACTS
static inline int64_t _batt_call_fn_batt_m_cmd_dump_toml(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, int64_t argc, const char *, int) {
    return batt_m_cmd_dump_toml(arena, cli, fs, argc);
}
#else
static inline int64_t _batt_call_fn_batt_m_cmd_dump_toml(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, int64_t argc, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT((argc >= INT64_C(1)), "requires failed: dump_toml", _batt_file, _batt_line);
    _BATT_CONTRACT_AT((argc >= INT64_C(1)), "requires failed: dump_toml", _batt_file, _batt_line);
    return batt_m_cmd_dump_toml(arena, cli, fs, argc);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline int64_t _batt_call_fn_batt_m_cmd_parse(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, int64_t argc, const char *, int) {
    return batt_m_cmd_parse(arena, cli, fs, argc);
}
#else
static inline int64_t _batt_call_fn_batt_m_cmd_parse(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, int64_t argc, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT((argc >= INT64_C(1)), "requires failed: parse", _batt_file, _batt_line);
    _BATT_CONTRACT_AT((argc >= INT64_C(1)), "requires failed: parse", _batt_file, _batt_line);
    return batt_m_cmd_parse(arena, cli, fs, argc);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline int64_t _batt_call_fn_batt_m_cmd_load(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, int64_t argc, const char *, int) {
    return batt_m_cmd_load(arena, cli, fs, argc);
}
#else
static inline int64_t _batt_call_fn_batt_m_cmd_load(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, int64_t argc, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT((argc >= INT64_C(1)), "requires failed: load", _batt_file, _batt_line);
    _BATT_CONTRACT_AT((argc >= INT64_C(1)), "requires failed: load", _batt_file, _batt_line);
    return batt_m_cmd_load(arena, cli, fs, argc);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline int64_t _batt_call_fn_batt_m_cmd_check(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, int64_t argc, const char *, int) {
    return batt_m_cmd_check(arena, cli, fs, argc);
}
#else
static inline int64_t _batt_call_fn_batt_m_cmd_check(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, int64_t argc, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT((argc >= INT64_C(1)), "requires failed: check", _batt_file, _batt_line);
    _BATT_CONTRACT_AT((argc >= INT64_C(1)), "requires failed: check", _batt_file, _batt_line);
    return batt_m_cmd_check(arena, cli, fs, argc);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline int64_t _batt_call_fn_batt_m_cmd_emit(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, int64_t argc, const char *, int) {
    return batt_m_cmd_emit(arena, cli, fs, argc);
}
#else
static inline int64_t _batt_call_fn_batt_m_cmd_emit(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, int64_t argc, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT((argc >= INT64_C(1)), "requires failed: emit", _batt_file, _batt_line);
    _BATT_CONTRACT_AT((argc >= INT64_C(1)), "requires failed: emit", _batt_file, _batt_line);
    return batt_m_cmd_emit(arena, cli, fs, argc);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline int64_t _batt_call_fn_batt_m_cmd_build(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, batt_proc_Proc *proc, batt_env_Env *env, int64_t argc, const char *, int) {
    return batt_m_cmd_build(arena, cli, fs, proc, env, argc);
}
#else
static inline int64_t _batt_call_fn_batt_m_cmd_build(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, batt_proc_Proc *proc, batt_env_Env *env, int64_t argc, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT((argc >= INT64_C(1)), "requires failed: build", _batt_file, _batt_line);
    _BATT_CONTRACT_AT((argc >= INT64_C(1)), "requires failed: build", _batt_file, _batt_line);
    return batt_m_cmd_build(arena, cli, fs, proc, env, argc);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline int64_t _batt_call_fn_batt_m_cmd_run(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, batt_proc_Proc *proc, batt_env_Env *env, int64_t argc, const char *, int) {
    return batt_m_cmd_run(arena, cli, fs, proc, env, argc);
}
#else
static inline int64_t _batt_call_fn_batt_m_cmd_run(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, batt_proc_Proc *proc, batt_env_Env *env, int64_t argc, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT((argc >= INT64_C(1)), "requires failed: run", _batt_file, _batt_line);
    _BATT_CONTRACT_AT((argc >= INT64_C(1)), "requires failed: run", _batt_file, _batt_line);
    return batt_m_cmd_run(arena, cli, fs, proc, env, argc);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline int64_t _batt_call_fn_batt_m_cmd_test_cmd(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, batt_proc_Proc *proc, batt_env_Env *env, int64_t argc, const char *, int) {
    return batt_m_cmd_test_cmd(arena, cli, fs, proc, env, argc);
}
#else
static inline int64_t _batt_call_fn_batt_m_cmd_test_cmd(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, batt_proc_Proc *proc, batt_env_Env *env, int64_t argc, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT((argc >= INT64_C(1)), "requires failed: test_cmd", _batt_file, _batt_line);
    _BATT_CONTRACT_AT((argc >= INT64_C(1)), "requires failed: test_cmd", _batt_file, _batt_line);
    return batt_m_cmd_test_cmd(arena, cli, fs, proc, env, argc);
}
#endif

