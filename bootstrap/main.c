#include "_batt_plat.h"
#include "mod_cmd.h"

static void batt_fn_print_usage(batt_arena *arena, batt_cli_Cli *cli);

static void batt_fn_print_usage(batt_arena *arena, batt_cli_Cli *cli) {
    batt_cli_Cli_eprintln(arena, cli, BATT_TEXT(
        "usage: batt <command> [options] [dir|batt.toml]\n"
        "\n"
        "commands:\n"
        "  check    type-check and validate a batt package\n"
        "  build    compile a batt app package to an executable\n"
        "  run      compile and run a batt app package\n"
        "  test     compile and run unit tests (*.test.bt) in a batt package\n"
        "  emit     emit generated C23 sources (-o <dir>) or platform header\n"
        "  version  print batt version"
    ));
}

int64_t batt_app_main(batt_arena *arena, batt_cli_Cli *cli, batt_fs_Fs *fs, batt_proc_Proc *proc, batt_env_Env *env) {
    int64_t argc = _batt_call_e_cli_Cli_arg_count(arena, cli, __FILE__, __LINE__);
    if (argc == INT64_C(0)) {
        batt_fn_print_usage(arena, cli);
        return INT64_C(2);
    }
    batt_text name = _batt_call_e_cli_Cli_arg(arena, cli, INT64_C(0), __FILE__, __LINE__);
    if ((batt_text_eq(name, BATT_TEXT("version")) || batt_text_eq(name, BATT_TEXT("--version"))) || batt_text_eq(name, BATT_TEXT("-v"))) {
        batt_cli_Cli_println(arena, cli, BATT_TEXT("batt 0.3.2"));
        return INT64_C(0);
    }
    if ((batt_text_eq(name, BATT_TEXT("help")) || batt_text_eq(name, BATT_TEXT("--help"))) || batt_text_eq(name, BATT_TEXT("-h"))) {
        batt_fn_print_usage(arena, cli);
        return INT64_C(0);
    }
    if (batt_text_eq(name, BATT_TEXT("dump-toml"))) {
        return _batt_call_fn_batt_m_cmd_dump_toml(arena, cli, fs, argc, __FILE__, __LINE__);
    }
    if (batt_text_eq(name, BATT_TEXT("parse"))) {
        return _batt_call_fn_batt_m_cmd_parse(arena, cli, fs, argc, __FILE__, __LINE__);
    }
    if (batt_text_eq(name, BATT_TEXT("load"))) {
        return _batt_call_fn_batt_m_cmd_load(arena, cli, fs, argc, __FILE__, __LINE__);
    }
    if (batt_text_eq(name, BATT_TEXT("check"))) {
        return _batt_call_fn_batt_m_cmd_check(arena, cli, fs, argc, __FILE__, __LINE__);
    }
    if (batt_text_eq(name, BATT_TEXT("emit"))) {
        return _batt_call_fn_batt_m_cmd_emit(arena, cli, fs, argc, __FILE__, __LINE__);
    }
    if (batt_text_eq(name, BATT_TEXT("build"))) {
        return _batt_call_fn_batt_m_cmd_build(arena, cli, fs, proc, env, argc, __FILE__, __LINE__);
    }
    if (batt_text_eq(name, BATT_TEXT("run"))) {
        return _batt_call_fn_batt_m_cmd_run(arena, cli, fs, proc, env, argc, __FILE__, __LINE__);
    }
    if (batt_text_eq(name, BATT_TEXT("test"))) {
        return _batt_call_fn_batt_m_cmd_test_cmd(arena, cli, fs, proc, env, argc, __FILE__, __LINE__);
    }
    batt_cli_Cli_eprintln(arena, cli, batt_text_join(arena, (const batt_text[]){ BATT_TEXT("error: unknown command '"), name, BATT_TEXT("'") }, 3));
    batt_fn_print_usage(arena, cli);
    return INT64_C(2);
}
