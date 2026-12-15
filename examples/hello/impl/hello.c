#include "hello.h"

#include <stdio.h>
#include <string.h>

struct batt_Cli {
    const char *program_name;
    batt_CliStatus status;
};

static void write_stream(batt_Cli *cli, FILE *stream, batt_text value, bool newline) {
    if (value.len > 0 && fwrite(value.ptr, 1, value.len, stream) != value.len) {
        cli->status = batt_CliStatus_IoError;
        return;
    }
    if (newline && fputc('\n', stream) == EOF) {
        cli->status = batt_CliStatus_IoError;
    }
}

batt_text batt_Cli_program_name(batt_arena *arena, const batt_Cli *cli) {
    (void)arena;
    const char *name = cli->program_name != NULL ? cli->program_name : "";
    return (batt_text){
        .ptr = (const uint8_t *)name,
        .len = strlen(name),
    };
}

void batt_Cli_print(batt_arena *arena, batt_Cli *cli, batt_text value) {
    (void)arena;
    write_stream(cli, stdout, value, false);
}

void batt_Cli_println(batt_arena *arena, batt_Cli *cli, batt_text line) {
    (void)arena;
    write_stream(cli, stdout, line, true);
}

void batt_Cli_eprint(batt_arena *arena, batt_Cli *cli, batt_text value) {
    (void)arena;
    write_stream(cli, stderr, value, false);
}

void batt_Cli_eprintln(batt_arena *arena, batt_Cli *cli, batt_text line) {
    (void)arena;
    write_stream(cli, stderr, line, true);
}

void batt_Cli_flush(batt_arena *arena, batt_Cli *cli) {
    (void)arena;
    if (fflush(stdout) == EOF || fflush(stderr) == EOF) {
        cli->status = batt_CliStatus_IoError;
    }
}

batt_CliStatus batt_Cli_output_status(batt_arena *arena, const batt_Cli *cli) {
    (void)arena;
    return cli->status;
}

int main(int argc, char **argv) {
    batt_arena arena = batt_arena_init_growable(64 * 1024);
    batt_Cli cli = {
        .program_name = argc > 0 ? argv[0] : "",
        .status = batt_CliStatus_Ok,
    };
    batt_CliStatus status = batt_cli_main(&arena, &cli);
    batt_arena_destroy(&arena);
    return (int)status;
}
