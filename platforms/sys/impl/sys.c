#include "sys.h"

int main(int argc, char **argv) {
    batt_arena arena = batt_arena_init_growable((size_t)256 * (size_t)1024);
    batt_cli_Cli *cli = batt_cli_create(argc, argv);
    batt_fs_Fs *fs = batt_fs_create();
    batt_proc_Proc *proc = batt_proc_create();
    batt_env_Env *env = batt_env_create();
    int64_t code = batt_app_main(&arena, cli, fs, proc, env);
    batt_env_destroy(env);
    batt_proc_destroy(proc);
    batt_fs_destroy(fs);
    batt_cli_destroy(cli);
    batt_arena_destroy(&arena);
    return (int)code;
}
