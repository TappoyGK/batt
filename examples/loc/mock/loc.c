#include "loc.h"

#include <stddef.h>

extern int64_t nondet_int64_t(void);
extern int32_t nondet_int32_t(void);
extern uint8_t nondet_uint8_t(void);

#ifdef BATT_VERIFY_CI
#define LOC_MAX_ARGS 2
#define LOC_MAX_FILES 2
#define LOC_MAX_BUF 4
#else
#define LOC_MAX_ARGS 1
#define LOC_MAX_FILES 1
#define LOC_MAX_BUF 2
#endif

struct batt_Cli {
    int64_t argc;
};

struct batt_Fs {
    int64_t collected;
    uint8_t buf[LOC_MAX_BUF];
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

void batt_Cli_print_header(batt_Cli *cli) {
    (void)cli;
}

void batt_Cli_print_stats(batt_Cli *cli, batt_text label, batt_FileCount files, batt_FileStats stats) {
    (void)cli;
    check_text(label);
    __CPROVER_assert(files >= 0, "file count must be non-negative");
    __CPROVER_assert(stats.code >= 0 && stats.blank >= 0 && stats.comment >= 0, "stats must be non-negative");
}

void batt_Cli_eprintln(batt_Cli *cli, batt_text line) {
    (void)cli;
    check_text(line);
}

batt_FileCount batt_Fs_collect(batt_Fs *fs, batt_text path) {
    check_text(path);
    int64_t n = nondet_int64_t();
    __CPROVER_assume(n >= 0 && n <= LOC_MAX_FILES);
    fs->collected = n;
    return n;
}

batt_text batt_Fs_collected_path(const batt_Fs *fs, batt_ArgIndex index) {
    __CPROVER_assert(index >= 0 && index < fs->collected, "collected index out of bounds");
    static const uint8_t p1[] = "a.bt";
    static const uint8_t p2[] = "b.md";
    if (index == 0) {
        return (batt_text){ .ptr = p1, .len = sizeof(p1) - 1 };
    }
    return (batt_text){ .ptr = p2, .len = sizeof(p2) - 1 };
}

batt_ReadResult batt_Fs_read_file(batt_Fs *fs, batt_text path) {
    check_text(path);
    int32_t tag = nondet_int32_t();
    __CPROVER_assume(tag == batt_ReadResult_tag_Ok ||
                     tag == batt_ReadResult_tag_NotFound ||
                     tag == batt_ReadResult_tag_IoError);
    if (tag != batt_ReadResult_tag_Ok) {
        return (batt_ReadResult){ .tag = (batt_ReadResult_tag)tag };
    }
    int64_t len = nondet_int64_t();
    __CPROVER_assume(len >= 0 && len <= LOC_MAX_BUF);
    for (int64_t i = 0; i < LOC_MAX_BUF; i++) {
        fs->buf[i] = nondet_uint8_t();
    }
    return (batt_ReadResult){
        .tag = batt_ReadResult_tag_Ok,
        .data = { .Ok = { .ptr = fs->buf, .len = (size_t)len } },
    };
}

int main(void) {
    int64_t argc = nondet_int64_t();
    __CPROVER_assume(argc >= 0 && argc <= LOC_MAX_ARGS);
    batt_Cli cli = { .argc = argc };
    batt_Fs fs = {0};
    batt_LocStatus status = batt_loc_main(&cli, &fs);
    (void)status;
    return 0;
}
