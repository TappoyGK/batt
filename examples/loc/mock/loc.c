#include "loc.h"

#include <stddef.h>

extern int64_t nondet_int64_t(void);
extern int32_t nondet_int32_t(void);
extern uint8_t nondet_uint8_t(void);

struct batt_Cli {
    int64_t argc;
};

struct batt_Fs {
    uint8_t buf[4];
    batt_FsStatus status;
};

static void check_text(batt_text value) {
    if (value.len > 0) {
        __CPROVER_assert(value.ptr != NULL, "text ptr must not be NULL when len > 0");
        __CPROVER_assert(__CPROVER_r_ok(value.ptr, value.len), "text slice must be readable");
    }
}

batt_ArgCount batt_Cli_arg_count(const batt_Cli *cli) {
    return cli->argc;
}

batt_text batt_Cli_arg(const batt_Cli *cli, batt_ArgIndex index) {
    __CPROVER_assert(index >= 0 && index < cli->argc, "arg index out of bounds");
    static const uint8_t name[] = "a.bt";
    return (batt_text){ .ptr = name, .len = sizeof(name) - 1 };
}

void batt_Cli_print_line_count(batt_Cli *cli, batt_LineCount count, batt_text label) {
    (void)cli;
    __CPROVER_assert(count >= 0, "line count must be non-negative");
    check_text(label);
}

void batt_Cli_eprintln(batt_Cli *cli, batt_text line) {
    (void)cli;
    check_text(line);
}

batt_text batt_Fs_read_file(batt_Fs *fs, batt_text path) {
    check_text(path);
    int32_t st = nondet_int32_t();
    __CPROVER_assume(st == batt_FsStatus_Ok || st == batt_FsStatus_NotFound || st == batt_FsStatus_IoError);
    fs->status = (batt_FsStatus)st;
    if (fs->status != batt_FsStatus_Ok) {
        return (batt_text){ .ptr = NULL, .len = 0 };
    }
    int64_t len = nondet_int64_t();
    __CPROVER_assume(len >= 0 && len <= 4);
    for (int64_t i = 0; i < 4; i++) {
        fs->buf[i] = nondet_uint8_t();
    }
    return (batt_text){ .ptr = fs->buf, .len = (size_t)len };
}

batt_FsStatus batt_Fs_status(const batt_Fs *fs) {
    return fs->status;
}

int main(void) {
    int64_t argc = nondet_int64_t();
    __CPROVER_assume(argc >= 0 && argc <= 2);
    batt_Cli cli = { .argc = argc };
    batt_Fs fs = { .status = batt_FsStatus_Ok };
    batt_LocStatus status = batt_loc_main(&cli, &fs);
    (void)status;
    return 0;
}
