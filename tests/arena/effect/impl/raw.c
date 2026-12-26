#include "eff_raw.h"

#include <stdlib.h>
#include <string.h>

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

static bool within(const uint8_t *p, const uint8_t *base, size_t size) {
    return (uintptr_t)p >= (uintptr_t)base && (uintptr_t)p < (uintptr_t)base + size;
}

bool batt_raw_Raw_in_arena(batt_arena *arena, batt_raw_Raw *, batt_text s) {
    for (int i = 0; i < 2; i++) {
        const batt_arena_lane *lane = &arena->lanes[i];
        if (within(s.ptr, lane->fixed_base, lane->fixed_cap)) { return true; }
        for (const batt_arena_chunk *c = lane->head; c != nullptr; c = c->next) {
            if (within(s.ptr, c->base, c->cap)) { return true; }
        }
    }
    return false;
}

batt_raw_Overlap batt_raw_Raw_overlap(batt_arena *arena, batt_raw_Raw *) {
    int64_t *xs = (int64_t *)batt_arena_alloc(arena, 4 * sizeof(int64_t), alignof(int64_t));
    for (int64_t i = 0; i < 4; i++) {
        xs[i] = 10 + i;
    }
    return (batt_raw_Overlap){ .a = slice_of(arena, xs, 3), .b = slice_of(arena, xs + 1, 3) };
}

static const uint8_t *bytes_of(batt_arena *arena, size_t size, int value) {
    uint8_t *bytes = (uint8_t *)batt_arena_alloc(arena, size, 1);
    memset(bytes, value, size);
    return bytes;
}

int64_t batt_raw_Raw_read_left_arena(batt_arena *arena, batt_raw_Raw *, int64_t size, bool again) {
    batt_arena_mark mark = batt_arena_enter(arena);
    const uint8_t *bytes = bytes_of(arena, (size_t)size, 7);
    batt_arena_leave(arena, mark);
    if (!again) { return bytes[size - 1]; }
    mark = batt_arena_enter(arena);
    (void)bytes_of(arena, (size_t)size, 9);
    int64_t seen = bytes[size - 1];
    batt_arena_leave(arena, mark);
    return seen;
}

static const volatile int64_t *kept;

static void keep_address(const volatile int64_t *p) {
    kept = p;
}

static void end_with_variable() {
    volatile int64_t v = 7;
    keep_address(&v);
}

int64_t batt_raw_Raw_read_ended_variable(batt_arena *, batt_raw_Raw *) {
    end_with_variable();
    return *kept;
}
