#include "loc.h"

int main(int argc, char **argv) {
    batt_arena arena = batt_arena_init_growable((size_t)64 * (size_t)1024);
    batt_loc_io_Cli *cli = batt_loc_io_cli_create(argc, argv);
    batt_loc_io_Fs *fs = batt_loc_io_fs_create();
    batt_loc_io_LocStatus status = batt_loc_main(&arena, cli, fs);
    batt_loc_io_fs_destroy(fs);
    batt_loc_io_cli_destroy(cli);
    batt_arena_destroy(&arena);
    return (int)status;
}
