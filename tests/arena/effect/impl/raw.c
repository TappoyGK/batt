#include "eff_raw.h"

#include <stdlib.h>

struct batt_raw_Raw {
    int unused;
};

batt_raw_Raw *batt_raw_create() {
    batt_raw_Raw *raw = (batt_raw_Raw *)calloc(1, sizeof(batt_raw_Raw));
    if (raw == nullptr) {
        abort();
    }
    return raw;
}

void batt_raw_destroy(batt_raw_Raw *raw) {
    free(raw);
}

static batt_mut_slice_i64 slice_of(batt_arena *arena, int64_t *ptr, size_t len) {
    batt_slice_hdr_i64 *h = BATT_ARENA_NEW(arena, batt_slice_hdr_i64);
    *h = (batt_slice_hdr_i64){ .ptr = ptr, .len = len, .cap = len };
    return h;
}

batt_raw_Overlap batt_raw_Raw_overlap(batt_arena *arena, batt_raw_Raw *) {
    int64_t *xs = (int64_t *)batt_arena_alloc(arena, 4 * sizeof(int64_t), alignof(int64_t));
    for (int64_t i = 0; i < 4; i++) {
        xs[i] = 10 + i;
    }
    return (batt_raw_Overlap){ .a = slice_of(arena, xs, 3), .b = slice_of(arena, xs + 1, 3) };
}
