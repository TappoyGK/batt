#pragma once
#include "_batt_runtime.h"

typedef struct batt_proc_Proc batt_proc_Proc;
typedef struct batt_proc_ProcOutput batt_proc_ProcOutput;
typedef struct batt_proc_WaitResult batt_proc_WaitResult;
BATT_DECLARE_SLICE(e_proc_ProcOutput, batt_proc_ProcOutput)
BATT_DECLARE_SLICE(e_proc_WaitResult, batt_proc_WaitResult)
struct batt_proc_ProcOutput {
    int64_t exit_code;
    batt_text out;
    batt_text err;
};
struct batt_proc_WaitResult {
    int64_t handle;
    batt_proc_ProcOutput output;
};
BATT_DEFINE_SLICE_OPS(e_proc_ProcOutput, batt_proc_ProcOutput)
BATT_DEFINE_SLICE_OPS(e_proc_WaitResult, batt_proc_WaitResult)

batt_proc_ProcOutput batt_proc_Proc_exec(batt_arena *arena, batt_proc_Proc *self, batt_slice_text argv);
batt_proc_ProcOutput batt_proc_Proc_exec_env(batt_arena *arena, batt_proc_Proc *self, batt_slice_text argv, batt_slice_text envs);
batt_opt_e_proc_ProcOutput batt_proc_Proc_exec_within(batt_arena *arena, batt_proc_Proc *self, batt_slice_text argv, int64_t seconds);
int64_t batt_proc_Proc_run_passthrough(batt_arena *arena, batt_proc_Proc *self, batt_slice_text argv);
int64_t batt_proc_Proc_cpu_count(batt_arena *arena, batt_proc_Proc *self);
int64_t batt_proc_Proc_pid(batt_arena *arena, batt_proc_Proc *self);
int64_t batt_proc_Proc_spawn(batt_arena *arena, batt_proc_Proc *self, batt_slice_text argv);
int64_t batt_proc_Proc_spawn_env(batt_arena *arena, batt_proc_Proc *self, batt_slice_text argv, batt_slice_text envs);
batt_proc_ProcOutput batt_proc_Proc_wait(batt_arena *arena, batt_proc_Proc *self, int64_t handle);
batt_proc_WaitResult batt_proc_Proc_wait_any(batt_arena *arena, batt_proc_Proc *self);

batt_proc_Proc *batt_proc_create();
    void batt_proc_destroy(batt_proc_Proc *proc);
