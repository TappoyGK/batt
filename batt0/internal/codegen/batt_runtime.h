#pragma once

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    const uint8_t *ptr;
    size_t len;
} batt_text;

#define BATT_TEXT(lit) ((batt_text){ .ptr = (const uint8_t *)(lit), .len = sizeof(lit) - 1 })

static inline batt_text batt_text_from_cstr(const char *s) {
    if (s == NULL) {
        return (batt_text){ .ptr = NULL, .len = 0 };
    }
    return (batt_text){ .ptr = (const uint8_t *)s, .len = strlen(s) };
}

static inline batt_text batt_text_from_bytes(const void *ptr, size_t len) {
    return (batt_text){ .ptr = (const uint8_t *)ptr, .len = len };
}

static inline int64_t batt_text_len(batt_text s) {
    return (int64_t)s.len;
}

static inline uint8_t batt_text_byte(batt_text s, int64_t index) {
#ifdef __CPROVER__
    __CPROVER_assert(index >= 0 && (size_t)index < s.len, "text.byte index out of bounds");
#endif
    return s.ptr[index];
}

static inline bool batt_text_eq(batt_text a, batt_text b) {
    if (a.len != b.len) { return false; }
    for (size_t i = 0; i < a.len; i++) {
        if (a.ptr[i] != b.ptr[i]) { return false; }
    }
    return true;
}

static inline bool batt_text_starts_with(batt_text s, batt_text prefix) {
    if (prefix.len > s.len) { return false; }
    for (size_t i = 0; i < prefix.len; i++) {
        if (s.ptr[i] != prefix.ptr[i]) { return false; }
    }
    return true;
}

static inline bool batt_text_ends_with(batt_text s, batt_text suffix) {
    if (suffix.len > s.len) { return false; }
    size_t off = s.len - suffix.len;
    for (size_t i = 0; i < suffix.len; i++) {
        if (s.ptr[off + i] != suffix.ptr[i]) { return false; }
    }
    return true;
}

typedef struct batt_arena_chunk {
    struct batt_arena_chunk *next;
    uint8_t *base;
    size_t cap;
    size_t pos;
} batt_arena_chunk;

typedef struct batt_arena_lane {
    uint8_t *fixed_base;
    size_t fixed_cap;
    size_t fixed_pos;
    batt_arena_chunk *head;
    batt_arena_chunk *cur;
} batt_arena_lane;

typedef struct batt_arena {
    batt_arena_lane lanes[2];
    int active;
    bool growable;
    size_t chunk_size;
} batt_arena;

typedef struct batt_arena_mark {
    int prev_active;
    batt_arena_chunk *cur;
    size_t pos;
} batt_arena_mark;

static inline batt_arena batt_arena_init_fixed(void *buf, size_t size) {
    size_t half = size / 2;
    uint8_t *raw = (uint8_t *)buf;
    batt_arena a = {0};
    a.lanes[0].fixed_base = raw;
    a.lanes[0].fixed_cap = half;
    a.lanes[1].fixed_base = raw + half;
    a.lanes[1].fixed_cap = size - half;
    a.active = 0;
    a.growable = false;
    return a;
}

static inline batt_arena batt_arena_init_growable(size_t initial_chunk_size) {
    batt_arena a = {0};
    a.active = 0;
    a.growable = true;
    a.chunk_size = initial_chunk_size > 0 ? initial_chunk_size : 4096;
    return a;
}

static inline void batt_arena_destroy(batt_arena *arena) {
    if (!arena->growable) { return; }
    for (int i = 0; i < 2; i++) {
        batt_arena_chunk *c = arena->lanes[i].head;
        while (c != NULL) {
            batt_arena_chunk *next = c->next;
            free(c->base);
            free(c);
            c = next;
        }
        arena->lanes[i].head = NULL;
        arena->lanes[i].cur = NULL;
    }
}

static inline void *_batt_arena_alloc_lane(batt_arena *arena, int lane_idx, size_t size, size_t align) {
    if (align == 0) { align = 1; }
    batt_arena_lane *lane = &arena->lanes[lane_idx];
    if (!arena->growable) {
        size_t off = (lane->fixed_pos + (align - 1)) & ~(align - 1);
        bool ok = (off >= lane->fixed_pos) && (size <= lane->fixed_cap) && (off <= lane->fixed_cap - size);
#ifdef __CPROVER__
        __CPROVER_assert(ok, "arena out of memory");
#else
        if (!ok) { abort(); }
#endif
        void *p = lane->fixed_base + off;
        lane->fixed_pos = off + size;
        return p;
    }
    while (lane->cur != NULL) {
        size_t off = (lane->cur->pos + (align - 1)) & ~(align - 1);
        if (off >= lane->cur->pos && size <= lane->cur->cap && off <= lane->cur->cap - size) {
            void *p = lane->cur->base + off;
            lane->cur->pos = off + size;
            return p;
        }
        if (lane->cur->next == NULL) {
            break;
        }
        lane->cur = lane->cur->next;
    }
    size_t cap = arena->chunk_size;
    if (size + align > cap) { cap = size + align; }
    batt_arena_chunk *chunk = (batt_arena_chunk *)malloc(sizeof(batt_arena_chunk));
    uint8_t *base = (uint8_t *)malloc(cap);
#ifdef __CPROVER__
    __CPROVER_assert(chunk != NULL && base != NULL, "arena out of memory");
#else
    if (chunk == NULL || base == NULL) { abort(); }
#endif
    chunk->next = NULL;
    chunk->base = base;
    chunk->cap = cap;
    chunk->pos = size;
    if (lane->head == NULL) {
        lane->head = chunk;
    } else {
        lane->cur->next = chunk;
    }
    lane->cur = chunk;
    return base;
}

static inline void *batt_arena_alloc(batt_arena *arena, size_t size, size_t align) {
    return _batt_arena_alloc_lane(arena, arena->active, size, align);
}

static inline void *batt_arena_keep_alloc(batt_arena *arena, size_t size, size_t align) {
    return _batt_arena_alloc_lane(arena, 1 - arena->active, size, align);
}

#define BATT_ARENA_NEW(arena, T) ((T *)batt_arena_alloc((arena), sizeof(T), _Alignof(T)))
#define BATT_ARENA_KEEP_NEW(arena, T) ((T *)batt_arena_keep_alloc((arena), sizeof(T), _Alignof(T)))

static inline batt_text batt_arena_copy_text(batt_arena *arena, const void *src, size_t len) {
    if (len == 0) { return BATT_TEXT(""); }
    uint8_t *dst = (uint8_t *)batt_arena_alloc(arena, len, 1);
    memcpy(dst, src, len);
    return (batt_text){ .ptr = dst, .len = len };
}

static inline batt_text batt_arena_keep_text(batt_arena *arena, const void *src, size_t len) {
    if (len == 0) { return BATT_TEXT(""); }
    uint8_t *dst = (uint8_t *)batt_arena_keep_alloc(arena, len, 1);
    memcpy(dst, src, len);
    return (batt_text){ .ptr = dst, .len = len };
}

static inline batt_arena_mark batt_arena_enter(batt_arena *arena) {
    int prev = arena->active;
    int next = 1 - prev;
    batt_arena_lane *lane = &arena->lanes[next];
    batt_arena_mark m;
    m.prev_active = prev;
    m.cur = lane->cur;
    m.pos = arena->growable ? (lane->cur != NULL ? lane->cur->pos : 0) : lane->fixed_pos;
    arena->active = next;
    return m;
}

static inline void batt_arena_leave(batt_arena *arena, batt_arena_mark mark) {
    batt_arena_lane *lane = &arena->lanes[arena->active];
    if (!arena->growable) {
        lane->fixed_pos = mark.pos;
    } else {
        if (mark.cur != NULL) {
            lane->cur = mark.cur;
            lane->cur->pos = mark.pos;
            for (batt_arena_chunk *c = lane->cur->next; c != NULL; c = c->next) {
                c->pos = 0;
            }
        } else {
            for (batt_arena_chunk *c = lane->head; c != NULL; c = c->next) {
                c->pos = 0;
            }
            lane->cur = lane->head;
        }
    }
    arena->active = mark.prev_active;
}
