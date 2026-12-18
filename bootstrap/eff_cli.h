#pragma once
#include "_batt_runtime.h"

typedef struct batt_cli_Cli batt_cli_Cli;
batt_text batt_cli_Cli_program_name(batt_arena *arena, const batt_cli_Cli *self);
int64_t batt_cli_Cli_arg_count(batt_arena *arena, const batt_cli_Cli *self);
batt_text batt_cli_Cli_arg(batt_arena *arena, const batt_cli_Cli *self, int64_t index);
void batt_cli_Cli_print(batt_arena *arena, batt_cli_Cli *self, batt_text value);
void batt_cli_Cli_println(batt_arena *arena, batt_cli_Cli *self, batt_text line);
void batt_cli_Cli_eprint(batt_arena *arena, batt_cli_Cli *self, batt_text value);
void batt_cli_Cli_eprintln(batt_arena *arena, batt_cli_Cli *self, batt_text line);

batt_cli_Cli *batt_cli_create(int argc, char **argv);
    void batt_cli_destroy(batt_cli_Cli *cli);
