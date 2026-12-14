/* 入力検証、アリーナ、出力、ハッシュは生成版と同じ共通 C を使う。 */
#include <batt_cli.h>
#include <inttypes.h>
#include <stdio.h>
#include <string.h>

static uint64_t scan(const uint8_t *p, size_t len) {
    uint64_t sum = 0;
    bool inside = false;
    for (size_t i = 0; i < len; ++i) {
        if (p[i] == ' ') inside = false;
        else if (!inside) {
            ++sum;
            inside = true;
        }
    }
    return sum;
}

static uint64_t lookup(const uint8_t *p, size_t len) {
    static const BattText keys[] = {
        {(const uint8_t*)"abc",3}, {(const uint8_t*)"abcdefgh",8},
        {(const uint8_t*)"geh",3}, {(const uint8_t*)"dbfa",4},
        {(const uint8_t*)"eabcdef",7}, {(const uint8_t*)"f",1},
        {(const uint8_t*)"abcde",5}, {(const uint8_t*)"h",1},
    };
    uint64_t sum = 0;
    size_t start = 0;
    for (size_t pos = 0; pos < len; ++pos) {
        if (p[pos] != ' ') continue;
        if (!batt_boundary((BattText){p,len},start)
                || !batt_boundary((BattText){p,len},pos)) return 0;
        BattText word = {p+start,pos-start};
        for (size_t i = 0; i < sizeof(keys)/sizeof(*keys); ++i) {
            if (batt_compare(word, keys[i]) == 0) {
                sum += i;
                break;
            }
        }
        start = pos+1;
    }
    return sum;
}

static uint64_t build(BattCtx *ctx, const uint8_t *p, size_t len) {
    BattBuffer out = batt_buffer(ctx, 0, (BattText){0});
    for (size_t i = 0; i < len; ++i) {
        if (p[i] == ' ') batt_append(ctx, &out, ";\n", 2, 1);
        else batt_append(ctx, &out, "x", 1, 1);
    }
    return batt_hash((BattText){out.data, out.len});
}

uint8_t batt_main(BattCtx *ctx, BattCli *io, BattArgs args) {
    if (args.len != 2) return 2;
    BattText *a = args.data;
    BattSlice input;
    if (batt_read(ctx, io, a[1], true, &input)) return 1;
    uint64_t result;
    if (batt_compare(a[0], (BattText){(const uint8_t*)"scan",4}) == 0)
        result = scan(input.data, input.len);
    else if (batt_compare(a[0], (BattText){(const uint8_t*)"lookup",6}) == 0)
        result = lookup(input.data, input.len);
    else result = build(ctx, input.data, input.len);
    printf("%" PRIu64 "\n", result);
    return 0;
}
