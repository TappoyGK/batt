#pragma once
#include "_batt_runtime.h"
#include "eff_cli.h"
#include "eff_fs.h"
#include "eff_proc.h"
#include "eff_env.h"

int64_t batt_app_main(batt_arena *arena, batt_cli_Cli *c, batt_fs_Fs *f, batt_proc_Proc *p, batt_env_Env *e);
