#pragma once
#include "sys.h"

#ifdef BATT_NO_CONTRACTS
static inline int64_t _batt_call_e_cli_Cli_arg_count(batt_arena *arena, batt_cli_Cli *self, const char *, int) {
    return batt_cli_Cli_arg_count(arena, self);
}
#else
static inline int64_t _batt_call_e_cli_Cli_arg_count(batt_arena *arena, batt_cli_Cli *self, const char *_batt_file, int _batt_line) {
    int64_t _batt_result = batt_cli_Cli_arg_count(arena, self);
    _BATT_CONTRACT_AT((_batt_result >= INT64_C(0)), "ensures failed: Cli.arg_count", _batt_file, _batt_line);
    return _batt_result;
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline batt_text _batt_call_e_cli_Cli_arg(batt_arena *arena, batt_cli_Cli *self, int64_t index, const char *, int) {
    return batt_cli_Cli_arg(arena, self, index);
}
#else
static inline batt_text _batt_call_e_cli_Cli_arg(batt_arena *arena, batt_cli_Cli *self, int64_t index, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT((index >= INT64_C(0)), "requires failed: Cli.arg", _batt_file, _batt_line);
    batt_text _batt_result = batt_cli_Cli_arg(arena, self, index);
    return _batt_result;
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline batt_fs_IoStatus _batt_call_e_fs_Fs_rename(batt_arena *arena, batt_fs_Fs *self, batt_text src, batt_text dst, const char *, int) {
    return batt_fs_Fs_rename(arena, self, src, dst);
}
#else
static inline batt_fs_IoStatus _batt_call_e_fs_Fs_rename(batt_arena *arena, batt_fs_Fs *self, batt_text src, batt_text dst, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(((batt_text_len(src) > INT64_C(0)) && (batt_text_len(dst) > INT64_C(0))), "requires failed: Fs.rename", _batt_file, _batt_line);
    batt_fs_IoStatus _batt_result = batt_fs_Fs_rename(arena, self, src, dst);
    return _batt_result;
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline batt_proc_ProcOutput _batt_call_e_proc_Proc_exec(batt_arena *arena, batt_proc_Proc *self, batt_slice_text argv, const char *, int) {
    return batt_proc_Proc_exec(arena, self, argv);
}
#else
static inline batt_proc_ProcOutput _batt_call_e_proc_Proc_exec(batt_arena *arena, batt_proc_Proc *self, batt_slice_text argv, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(((int64_t)argv->len > INT64_C(0)), "requires failed: Proc.exec", _batt_file, _batt_line);
    batt_proc_ProcOutput _batt_result = batt_proc_Proc_exec(arena, self, argv);
    return _batt_result;
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline batt_proc_ProcOutput _batt_call_e_proc_Proc_exec_env(batt_arena *arena, batt_proc_Proc *self, batt_slice_text argv, batt_slice_text envs, const char *, int) {
    return batt_proc_Proc_exec_env(arena, self, argv, envs);
}
#else
static inline batt_proc_ProcOutput _batt_call_e_proc_Proc_exec_env(batt_arena *arena, batt_proc_Proc *self, batt_slice_text argv, batt_slice_text envs, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(((int64_t)argv->len > INT64_C(0)), "requires failed: Proc.exec_env", _batt_file, _batt_line);
    batt_proc_ProcOutput _batt_result = batt_proc_Proc_exec_env(arena, self, argv, envs);
    return _batt_result;
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline batt_opt_e_proc_ProcOutput _batt_call_e_proc_Proc_exec_within(batt_arena *arena, batt_proc_Proc *self, batt_slice_text argv, int64_t seconds, const char *, int) {
    return batt_proc_Proc_exec_within(arena, self, argv, seconds);
}
#else
static inline batt_opt_e_proc_ProcOutput _batt_call_e_proc_Proc_exec_within(batt_arena *arena, batt_proc_Proc *self, batt_slice_text argv, int64_t seconds, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(((int64_t)argv->len > INT64_C(0)), "requires failed: Proc.exec_within", _batt_file, _batt_line);
    _BATT_CONTRACT_AT((seconds > INT64_C(0)), "requires failed: Proc.exec_within", _batt_file, _batt_line);
    return batt_proc_Proc_exec_within(arena, self, argv, seconds);
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline int64_t _batt_call_e_proc_Proc_run_passthrough(batt_arena *arena, batt_proc_Proc *self, batt_slice_text argv, const char *, int) {
    return batt_proc_Proc_run_passthrough(arena, self, argv);
}
#else
static inline int64_t _batt_call_e_proc_Proc_run_passthrough(batt_arena *arena, batt_proc_Proc *self, batt_slice_text argv, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(((int64_t)argv->len > INT64_C(0)), "requires failed: Proc.run_passthrough", _batt_file, _batt_line);
    int64_t _batt_result = batt_proc_Proc_run_passthrough(arena, self, argv);
    return _batt_result;
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline int64_t _batt_call_e_proc_Proc_cpu_count(batt_arena *arena, batt_proc_Proc *self, const char *, int) {
    return batt_proc_Proc_cpu_count(arena, self);
}
#else
static inline int64_t _batt_call_e_proc_Proc_cpu_count(batt_arena *arena, batt_proc_Proc *self, const char *_batt_file, int _batt_line) {
    int64_t _batt_result = batt_proc_Proc_cpu_count(arena, self);
    _BATT_CONTRACT_AT((_batt_result >= INT64_C(1)), "ensures failed: Proc.cpu_count", _batt_file, _batt_line);
    return _batt_result;
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline int64_t _batt_call_e_proc_Proc_pid(batt_arena *arena, batt_proc_Proc *self, const char *, int) {
    return batt_proc_Proc_pid(arena, self);
}
#else
static inline int64_t _batt_call_e_proc_Proc_pid(batt_arena *arena, batt_proc_Proc *self, const char *_batt_file, int _batt_line) {
    int64_t _batt_result = batt_proc_Proc_pid(arena, self);
    _BATT_CONTRACT_AT((_batt_result > INT64_C(0)), "ensures failed: Proc.pid", _batt_file, _batt_line);
    return _batt_result;
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline int64_t _batt_call_e_proc_Proc_spawn(batt_arena *arena, batt_proc_Proc *self, batt_slice_text argv, const char *, int) {
    return batt_proc_Proc_spawn(arena, self, argv);
}
#else
static inline int64_t _batt_call_e_proc_Proc_spawn(batt_arena *arena, batt_proc_Proc *self, batt_slice_text argv, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(((int64_t)argv->len > INT64_C(0)), "requires failed: Proc.spawn", _batt_file, _batt_line);
    int64_t _batt_result = batt_proc_Proc_spawn(arena, self, argv);
    return _batt_result;
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline int64_t _batt_call_e_proc_Proc_spawn_env(batt_arena *arena, batt_proc_Proc *self, batt_slice_text argv, batt_slice_text envs, const char *, int) {
    return batt_proc_Proc_spawn_env(arena, self, argv, envs);
}
#else
static inline int64_t _batt_call_e_proc_Proc_spawn_env(batt_arena *arena, batt_proc_Proc *self, batt_slice_text argv, batt_slice_text envs, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT(((int64_t)argv->len > INT64_C(0)), "requires failed: Proc.spawn_env", _batt_file, _batt_line);
    int64_t _batt_result = batt_proc_Proc_spawn_env(arena, self, argv, envs);
    return _batt_result;
}
#endif

#ifdef BATT_NO_CONTRACTS
static inline batt_proc_ProcOutput _batt_call_e_proc_Proc_wait(batt_arena *arena, batt_proc_Proc *self, int64_t handle, const char *, int) {
    return batt_proc_Proc_wait(arena, self, handle);
}
#else
static inline batt_proc_ProcOutput _batt_call_e_proc_Proc_wait(batt_arena *arena, batt_proc_Proc *self, int64_t handle, const char *_batt_file, int _batt_line) {
    _BATT_CONTRACT_AT((handle >= INT64_C(0)), "requires failed: Proc.wait", _batt_file, _batt_line);
    batt_proc_ProcOutput _batt_result = batt_proc_Proc_wait(arena, self, handle);
    return _batt_result;
}
#endif

