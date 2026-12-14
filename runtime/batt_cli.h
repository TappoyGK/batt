#ifndef BATT_CLI_H
#define BATT_CLI_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/* Decode low bits without an out-of-range conversion to a signed type. */
static inline int8_t batt_i8(uint8_t bits) {
    if (bits <= INT8_MAX) return (int8_t)bits;
    return (int8_t)(-1 - (int8_t)(UINT8_MAX - bits));
}
static inline int16_t batt_i16(uint16_t bits) {
    if (bits <= INT16_MAX) return (int16_t)bits;
    return (int16_t)(-1 - (int16_t)(UINT16_MAX - bits));
}
static inline int32_t batt_i32(uint32_t bits) {
    if (bits <= INT32_MAX) return (int32_t)bits;
    return (int32_t)(-1 - (int32_t)(UINT32_MAX - bits));
}
static inline int64_t batt_i64(uint64_t bits) {
    if (bits <= INT64_MAX) return (int64_t)bits;
    return (int64_t)(-1 - (int64_t)(UINT64_MAX - bits));
}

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
