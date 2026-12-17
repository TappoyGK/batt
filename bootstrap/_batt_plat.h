#pragma once
#include "sys.h"

static inline int64_t _batt_call_Cli_arg_count(batt_arena *arena, const batt_Cli *self, const char *_batt_file, int _batt_line) {
    (void)_batt_file;
    (void)_batt_line;
    int64_t _batt_result = batt_Cli_arg_count(arena, self);
#ifndef BATT_NO_CONTRACTS
    _BATT_CONTRACT_AT((_batt_result >= INT64_C(0)), "ensures failed: Cli.arg_count", _batt_file, _batt_line);
#endif
    return _batt_result;
}

static inline batt_text _batt_call_Cli_arg(batt_arena *arena, const batt_Cli *self, int64_t index, const char *_batt_file, int _batt_line) {
    (void)_batt_file;
    (void)_batt_line;
#ifndef BATT_NO_CONTRACTS
    _BATT_CONTRACT_AT((index >= INT64_C(0)), "requires failed: Cli.arg", _batt_file, _batt_line);
#endif
    batt_text _batt_result = batt_Cli_arg(arena, self, index);
    return _batt_result;
}

static inline batt_ProcOutput _batt_call_Proc_exec(batt_arena *arena, batt_Proc *self, batt_slice_text argv, const char *_batt_file, int _batt_line) {
    (void)_batt_file;
    (void)_batt_line;
#ifndef BATT_NO_CONTRACTS
    _BATT_CONTRACT_AT((((int64_t)(argv).len) > INT64_C(0)), "requires failed: Proc.exec", _batt_file, _batt_line);
#endif
    batt_ProcOutput _batt_result = batt_Proc_exec(arena, self, argv);
    return _batt_result;
}

static inline int64_t _batt_call_Proc_run_passthrough(batt_arena *arena, batt_Proc *self, batt_slice_text argv, const char *_batt_file, int _batt_line) {
    (void)_batt_file;
    (void)_batt_line;
#ifndef BATT_NO_CONTRACTS
    _BATT_CONTRACT_AT((((int64_t)(argv).len) > INT64_C(0)), "requires failed: Proc.run_passthrough", _batt_file, _batt_line);
#endif
    int64_t _batt_result = batt_Proc_run_passthrough(arena, self, argv);
    return _batt_result;
}

