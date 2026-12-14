#ifndef BATT_CLI_H
#define BATT_CLI_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct BattCtx BattCtx;
typedef struct BattCli BattCli;

typedef struct {
    const uint8_t *data;
    size_t len;
} BattText;

typedef struct {
    const BattText *data;
    size_t len;
} BattArgs;

void *batt_alloc(BattCtx *ctx, size_t count, size_t size);
bool batt_utf8_check(const uint8_t *data, size_t len);
int batt_cli_start(BattCtx *ctx, int argc, char **argv);

/* Only successful returns are expressible in the initial compiler. */
uint8_t batt_main(BattCtx *ctx, BattCli *io, BattArgs args);

#endif
