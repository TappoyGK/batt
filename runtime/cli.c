#include <batt_cli.h>
#include <stdio.h>
#include <string.h>

struct BattCli {
    FILE *out;
    FILE *err;
};

int batt_cli_start(BattCtx *ctx, int argc, char **argv) {
    BattCli io = {stdout, stderr};
    size_t len = argc > 1 ? (size_t)(argc - 1) : 0;
    BattText *args = batt_alloc(ctx, len, sizeof(BattText));
    for (size_t i = 0; i < len; i++) {
        const char *arg = argv[i + 1];
        args[i] = (BattText){(const uint8_t *)arg, strlen(arg)};
        if (!batt_utf8_check(args[i].data, args[i].len)) {
            fputs("batt: argument is not valid UTF-8\n", io.err);
            return 1;
        }
    }
    return batt_main(ctx, &io, (BattArgs){args, len});
}
