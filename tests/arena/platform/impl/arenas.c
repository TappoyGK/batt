#include "arenas.h"

#include <stdio.h>
#include <string.h>

int main(int argc, char **argv) {
    alignas(16) static uint8_t buf[64 * 1024];
    if (argc < 2) {
        fputs("usage: arenas fixed|growable [args]\n", stderr);
        return 64;
    }
    bool fixed = strcmp(argv[1], "fixed") == 0;
    // Small chunks, so that a test uses several of them.
    batt_arena arena = fixed ? batt_arena_init_fixed(buf, sizeof(buf)) : batt_arena_init_growable(4096);
    batt_cli_Cli *cli = batt_cli_create(argc - 1, argv + 1);
    batt_raw_Raw *raw = batt_raw_create();
    int64_t code = batt_app_main(&arena, cli, raw);
    batt_raw_destroy(raw);
    batt_cli_destroy(cli);
    batt_arena_destroy(&arena);
    return (int)code;
}
