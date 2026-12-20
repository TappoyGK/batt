#include "eff_cli.h"

#include <stdio.h>
#include <stdlib.h>

struct batt_cli_Cli {
    int argc;
    char **argv;
};

batt_cli_Cli *batt_cli_create(int argc, char **argv) {
    batt_cli_Cli *cli = (batt_cli_Cli *)malloc(sizeof(batt_cli_Cli));
    if (cli == nullptr) {
        abort();
    }
    cli->argc = argc;
    cli->argv = argv;
    return cli;
}

void batt_cli_destroy(batt_cli_Cli *cli) {
    free(cli);
}

// Effect operations take a non-const receiver; this one only reads it.
// cppcheck-suppress constParameterPointer
batt_text batt_cli_Cli_program_name(batt_arena *, batt_cli_Cli *self) {
    if (self->argc <= 0 || self->argv[0] == nullptr) {
        return BATT_TEXT("");
    }
    return batt_text_from_cstr(self->argv[0]);
}

// Effect operations take a non-const receiver; this one only reads it.
// cppcheck-suppress constParameterPointer
int64_t batt_cli_Cli_arg_count(batt_arena *, batt_cli_Cli *self) {
    return self->argc > 1 ? (int64_t)(self->argc - 1) : 0;
}

batt_text batt_cli_Cli_arg(batt_arena *, batt_cli_Cli *self, int64_t index) {
    if (index < 0 || index >= batt_cli_Cli_arg_count(nullptr, self)) {
        return BATT_TEXT("");
    }
    return batt_text_from_cstr(self->argv[index + 1]);
}

void batt_cli_Cli_print(batt_arena *, batt_cli_Cli *, batt_text value) {
    if (value.len > 0) {
        fwrite(value.ptr, 1, value.len, stdout);
    }
}

void batt_cli_Cli_println(batt_arena *, batt_cli_Cli *, batt_text line) {
    if (line.len > 0) {
        fwrite(line.ptr, 1, line.len, stdout);
    }
    fputc('\n', stdout);
}

void batt_cli_Cli_eprint(batt_arena *, batt_cli_Cli *, batt_text value) {
    if (value.len > 0) {
        fwrite(value.ptr, 1, value.len, stderr);
    }
}

void batt_cli_Cli_eprintln(batt_arena *, batt_cli_Cli *, batt_text line) {
    if (line.len > 0) {
        fwrite(line.ptr, 1, line.len, stderr);
    }
    fputc('\n', stderr);
}
