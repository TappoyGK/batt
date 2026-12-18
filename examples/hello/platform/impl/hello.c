#include "hello.h"

int main(int argc, char **argv) {
    batt_arena arena = batt_arena_init_growable(4096);
    batt_cli_Cli *cli = batt_cli_create(argc, argv);
    int64_t code = batt_cli_main(&arena, cli);
    batt_cli_destroy(cli);
    batt_arena_destroy(&arena);
    return (int)code;
}
