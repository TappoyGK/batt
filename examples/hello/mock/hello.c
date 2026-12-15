#include "hello.h"

#include <stddef.h>

extern bool nondet_bool(void);

struct batt_Cli {
    batt_CliStatus status;
};

static void check_text(batt_text value) {
    if (value.len > 0) {
        __CPROVER_assert(value.ptr != NULL, "text ptr must not be NULL when len > 0");
        __CPROVER_assert(__CPROVER_r_ok(value.ptr, value.len), "text slice must be readable");
    }
}

static void model_io(batt_Cli *cli) {
    if (nondet_bool()) {
        cli->status = batt_CliStatus_IoError;
    }
}

batt_text batt_Cli_program_name(const batt_Cli *cli) {
    (void)cli;
    static const uint8_t name[] = "hello";
    return (batt_text){
        .ptr = name,
        .len = sizeof(name) - 1,
    };
}

void batt_Cli_print(batt_Cli *cli, batt_text value) {
    check_text(value);
    model_io(cli);
}

void batt_Cli_println(batt_Cli *cli, batt_text line) {
    check_text(line);
    model_io(cli);
}

void batt_Cli_eprint(batt_Cli *cli, batt_text value) {
    check_text(value);
    model_io(cli);
}

void batt_Cli_eprintln(batt_Cli *cli, batt_text line) {
    check_text(line);
    model_io(cli);
}

void batt_Cli_flush(batt_Cli *cli) {
    model_io(cli);
}

batt_CliStatus batt_Cli_output_status(const batt_Cli *cli) {
    return cli->status;
}

int main(void) {
    batt_Cli cli = {
        .status = batt_CliStatus_Ok,
    };
    batt_CliStatus status = batt_cli_main(&cli);
    (void)status;
    return 0;
}
