#pragma once
#include "_batt_runtime.h"

typedef struct batt_proc_Proc batt_proc_Proc;
typedef struct batt_proc_ProcOutput {
    int64_t exit_code;
    batt_text out;
    batt_text err;
} batt_proc_ProcOutput;
BATT_DEFINE_SLICE(e_proc_ProcOutput, batt_proc_ProcOutput)
batt_proc_ProcOutput batt_proc_Proc_exec(batt_arena *arena, batt_proc_Proc *self, batt_slice_text argv);
int64_t batt_proc_Proc_run_passthrough(batt_arena *arena, batt_proc_Proc *self, batt_slice_text argv);

batt_proc_Proc *batt_proc_create();
    void batt_proc_destroy(batt_proc_Proc *proc);
