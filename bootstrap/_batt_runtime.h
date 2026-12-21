#pragma once

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static inline void batt_assert_fail(const char *file, int line, const char *msg, size_t msg_len) {
    if (msg_len > 0) {
        fprintf(stderr, "%s:%d: assertion failed: %.*s\n", file, line, (int)msg_len, msg);
    } else {
        fprintf(stderr, "%s:%d: assertion failed\n", file, line);
    }
    abort();
}

#ifdef BATT_UNCHECKED
#ifndef BATT_NO_CONTRACTS
#define BATT_NO_CONTRACTS
#endif
#define _BATT_ASSERT(cond, msg) do {} while (0)
#define _BATT_ASSERT_AT(cond, msg, file, line) do {} while (0)
#else
static inline void _batt_fail(const char *file, int line, const char *msg) {
    fprintf(stderr, "%s:%d: %s\n", file, line, msg);
    abort();
}
#define _BATT_ASSERT(cond, msg) do { if (!(cond)) { _batt_fail(__FILE__, __LINE__, (msg)); } } while (0)
#define _BATT_ASSERT_AT(cond, msg, file, line) do { if (!(cond)) { _batt_fail((file), (line), (msg)); } } while (0)
#endif

#ifdef BATT_NO_CONTRACTS
#define _BATT_CONTRACT(cond, msg) do {} while (0)
#define _BATT_CONTRACT_AT(cond, msg, file, line) do {} while (0)
#else
#define _BATT_CONTRACT(cond, msg) _BATT_ASSERT((cond), (msg))
#define _BATT_CONTRACT_AT(cond, msg, file, line) _BATT_ASSERT_AT((cond), (msg), (file), (line))
#endif

#ifdef BATT_UNCHECKED
static inline int64_t batt_add_i64(int64_t a, int64_t b) { return a + b; }
static inline int64_t batt_sub_i64(int64_t a, int64_t b) { return a - b; }
static inline int64_t batt_mul_i64(int64_t a, int64_t b) { return a * b; }
static inline int64_t batt_neg_i64(int64_t a) { return -a; }
static inline int64_t batt_div_i64(int64_t a, int64_t b) { return a / b; }
static inline int64_t batt_mod_i64(int64_t a, int64_t b) { return a % b; }
static inline uint8_t batt_add_u8(uint8_t a, uint8_t b) { return (uint8_t)(a + b); }
static inline uint8_t batt_sub_u8(uint8_t a, uint8_t b) { return (uint8_t)(a - b); }
static inline uint8_t batt_mul_u8(uint8_t a, uint8_t b) { return (uint8_t)(a * b); }
static inline uint8_t batt_div_u8(uint8_t a, uint8_t b) { return (uint8_t)(a / b); }
static inline uint8_t batt_mod_u8(uint8_t a, uint8_t b) { return (uint8_t)(a % b); }
#else
static inline int64_t _batt_add_i64_at(int64_t a, int64_t b, const char *file, int line) {
    int64_t r = 0;
    _BATT_ASSERT_AT(!__builtin_add_overflow(a, b, &r), "i64 addition overflow", file, line);
    return r;
}
#define batt_add_i64(a, b) _batt_add_i64_at((a), (b), __FILE__, __LINE__)

static inline int64_t _batt_sub_i64_at(int64_t a, int64_t b, const char *file, int line) {
    int64_t r = 0;
    _BATT_ASSERT_AT(!__builtin_sub_overflow(a, b, &r), "i64 subtraction overflow", file, line);
    return r;
}
#define batt_sub_i64(a, b) _batt_sub_i64_at((a), (b), __FILE__, __LINE__)

static inline int64_t _batt_mul_i64_at(int64_t a, int64_t b, const char *file, int line) {
    int64_t r = 0;
    _BATT_ASSERT_AT(!__builtin_mul_overflow(a, b, &r), "i64 multiplication overflow", file, line);
    return r;
}
#define batt_mul_i64(a, b) _batt_mul_i64_at((a), (b), __FILE__, __LINE__)

static inline int64_t _batt_neg_i64_at(int64_t a, const char *file, int line) {
    _BATT_ASSERT_AT(a != INT64_MIN, "i64 negation overflow", file, line);
    return -a;
}
#define batt_neg_i64(a) _batt_neg_i64_at((a), __FILE__, __LINE__)

static inline int64_t _batt_div_i64_at(int64_t a, int64_t b, const char *file, int line) {
    _BATT_ASSERT_AT(b != 0, "division by zero", file, line);
    _BATT_ASSERT_AT(!(a == INT64_MIN && b == -1), "i64 division overflow", file, line);
    return a / b;
}
#define batt_div_i64(a, b) _batt_div_i64_at((a), (b), __FILE__, __LINE__)

static inline int64_t _batt_mod_i64_at(int64_t a, int64_t b, const char *file, int line) {
    _BATT_ASSERT_AT(b != 0, "division by zero", file, line);
    _BATT_ASSERT_AT(!(a == INT64_MIN && b == -1), "i64 remainder overflow", file, line);
    return a % b;
}
#define batt_mod_i64(a, b) _batt_mod_i64_at((a), (b), __FILE__, __LINE__)

static inline uint8_t _batt_add_u8_at(uint8_t a, uint8_t b, const char *file, int line) {
    uint8_t r = 0;
    _BATT_ASSERT_AT(!__builtin_add_overflow(a, b, &r), "u8 addition overflow", file, line);
    return r;
}
#define batt_add_u8(a, b) _batt_add_u8_at((a), (b), __FILE__, __LINE__)

static inline uint8_t _batt_sub_u8_at(uint8_t a, uint8_t b, const char *file, int line) {
    uint8_t r = 0;
    _BATT_ASSERT_AT(!__builtin_sub_overflow(a, b, &r), "u8 subtraction overflow", file, line);
    return r;
}
#define batt_sub_u8(a, b) _batt_sub_u8_at((a), (b), __FILE__, __LINE__)

static inline uint8_t _batt_mul_u8_at(uint8_t a, uint8_t b, const char *file, int line) {
    uint8_t r = 0;
    _BATT_ASSERT_AT(!__builtin_mul_overflow(a, b, &r), "u8 multiplication overflow", file, line);
    return r;
}
#define batt_mul_u8(a, b) _batt_mul_u8_at((a), (b), __FILE__, __LINE__)

static inline uint8_t _batt_div_u8_at(uint8_t a, uint8_t b, const char *file, int line) {
    _BATT_ASSERT_AT(b != 0, "division by zero", file, line);
    return (uint8_t)(a / b);
}
#define batt_div_u8(a, b) _batt_div_u8_at((a), (b), __FILE__, __LINE__)

static inline uint8_t _batt_mod_u8_at(uint8_t a, uint8_t b, const char *file, int line) {
    _BATT_ASSERT_AT(b != 0, "division by zero", file, line);
    return (uint8_t)(a % b);
}
#define batt_mod_u8(a, b) _batt_mod_u8_at((a), (b), __FILE__, __LINE__)
#endif

typedef struct {
    const uint8_t *ptr;
    size_t len;
} batt_text;

#define BATT_TEXT(lit) ((batt_text){ .ptr = (const uint8_t *)(lit), .len = sizeof(lit) - 1 })

static inline batt_text batt_text_from_cstr(const char *s) {
    if (s == nullptr) {
        return (batt_text){ .ptr = nullptr, .len = 0 };
    }
    return (batt_text){ .ptr = (const uint8_t *)s, .len = strlen(s) };
}

static inline batt_text batt_text_from_bytes(const void *ptr, size_t len) {
    return (batt_text){ .ptr = (const uint8_t *)ptr, .len = len };
}

static inline int64_t batt_text_len(batt_text s) {
    return (int64_t)s.len;
}

#ifdef BATT_UNCHECKED
static inline uint8_t batt_text_byte(batt_text s, int64_t index) {
    return s.ptr[index];
}
#else
static inline uint8_t _batt_text_byte_at(batt_text s, int64_t index, const char *file, int line) {
    _BATT_ASSERT_AT(index >= 0 && (size_t)index < s.len, "text.byte index out of bounds", file, line);
    return s.ptr[index];
}
#define batt_text_byte(s, index) _batt_text_byte_at((s), (index), __FILE__, __LINE__)
#endif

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

static inline bool batt_text_is_empty(batt_text s) {
    return s.len == 0;
}

static inline int64_t batt_u8_to_i64(uint8_t b) {
    return (int64_t)b;
}

#ifdef BATT_UNCHECKED
static inline uint8_t batt_i64_to_u8(int64_t n) {
    return (uint8_t)n;
}

static inline batt_text batt_text_sub(batt_text s, int64_t lo, bool has_hi, int64_t hi) {
    int64_t end = has_hi ? hi : (int64_t)s.len;
    size_t n = (size_t)(end - lo);
    return (batt_text){ .ptr = n == 0 ? s.ptr : s.ptr + (size_t)lo, .len = n };
}
#else
static inline uint8_t _batt_i64_to_u8_at(int64_t n, const char *file, int line) {
    _BATT_ASSERT_AT(n >= 0 && n <= 255, "i64.to_u8 out of range", file, line);
    return (uint8_t)n;
}
#define batt_i64_to_u8(n) _batt_i64_to_u8_at((n), __FILE__, __LINE__)

static inline batt_text _batt_text_sub_at(batt_text s, int64_t lo, bool has_hi, int64_t hi, const char *file, int line) {
    int64_t end = has_hi ? hi : (int64_t)s.len;
    _BATT_ASSERT_AT(lo >= 0 && lo <= end && (size_t)end <= s.len, "slice bounds out of range", file, line);
    size_t n = (size_t)(end - lo);
    return (batt_text){ .ptr = n == 0 ? s.ptr : s.ptr + (size_t)lo, .len = n };
}
#define batt_text_sub(s, lo, has_hi, hi) _batt_text_sub_at((s), (lo), (has_hi), (hi), __FILE__, __LINE__)
#endif

typedef struct batt_arena_chunk {
    struct batt_arena_chunk *next;
    uint8_t *base;
    size_t cap;
    size_t pos;
} batt_arena_chunk;

typedef struct batt_slice_span {
    struct batt_slice_span *prev;
    const void *base;
    size_t size;
} batt_slice_span;

typedef struct batt_arena_lane {
    uint8_t *fixed_base;
    size_t fixed_cap;
    size_t fixed_pos;
    batt_arena_chunk *head;
    batt_arena_chunk *cur;
    batt_slice_span *span_head;
} batt_arena_lane;

typedef struct batt_arena {
    batt_arena_lane lanes[2];
    int active;
    bool growable;
    size_t chunk_size;
    batt_arena_chunk *active_start_cur;
    size_t active_start_pos;
    batt_slice_span *active_start_span;
} batt_arena;

typedef struct batt_arena_mark {
    batt_arena_chunk *cur;
    size_t pos;
    batt_arena_chunk *prev_start_cur;
    size_t prev_start_pos;
    batt_slice_span *span_head;
    batt_slice_span *prev_start_span;
    int prev_active;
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
        while (c != nullptr) {
            batt_arena_chunk *next = c->next;
            free(c->base);
            free(c);
            c = next;
        }
        arena->lanes[i].head = nullptr;
        arena->lanes[i].cur = nullptr;
        arena->lanes[i].span_head = nullptr;
    }
}

static inline void *_batt_arena_alloc_lane(batt_arena *arena, int lane_idx, size_t size, size_t align) {
    if (align == 0) { align = 1; }
    batt_arena_lane *lane = &arena->lanes[lane_idx];
    if (!arena->growable) {
        size_t off = (lane->fixed_pos + (align - 1)) & ~(align - 1);
        bool ok = (off >= lane->fixed_pos) && (size <= lane->fixed_cap) && (off <= lane->fixed_cap - size);
#ifdef BATT_UNCHECKED
        if (!ok) { abort(); }
#else
        if (!ok) { _batt_fail(__FILE__, __LINE__, "arena out of memory"); }
#endif
        void *p = lane->fixed_base + off;
        lane->fixed_pos = off + size;
        return p;
    }
    while (lane->cur != nullptr) {
        size_t off = (lane->cur->pos + (align - 1)) & ~(align - 1);
        if (off >= lane->cur->pos && size <= lane->cur->cap && off <= lane->cur->cap - size) {
            void *p = lane->cur->base + off;
            lane->cur->pos = off + size;
            return p;
        }
        if (lane->cur->next == nullptr) {
            break;
        }
        lane->cur = lane->cur->next;
    }
    size_t cap = arena->chunk_size;
    if (size + align > cap) { cap = size + align; }
    batt_arena_chunk *chunk = (batt_arena_chunk *)malloc(sizeof(batt_arena_chunk));
    uint8_t *base = (uint8_t *)malloc(cap);
#ifdef BATT_UNCHECKED
    if (chunk == nullptr || base == nullptr) { abort(); }
#else
    if (chunk == nullptr || base == nullptr) { _batt_fail(__FILE__, __LINE__, "arena out of memory"); }
#endif
    chunk->next = nullptr;
    chunk->base = base;
    chunk->cap = cap;
    chunk->pos = size;
    if (lane->head == nullptr || lane->cur == nullptr) {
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

static inline void _batt_arena_record_slice_span_lane(batt_arena *arena, int lane_idx, const void *base, size_t size) {
    batt_slice_span *sp = (batt_slice_span *)_batt_arena_alloc_lane(arena, lane_idx, sizeof(batt_slice_span), alignof(batt_slice_span));
    sp->prev = arena->lanes[lane_idx].span_head;
    sp->base = base;
    sp->size = size;
    arena->lanes[lane_idx].span_head = sp;
}

static inline void batt_arena_record_slice_span(batt_arena *arena, const void *base, size_t size) {
    _batt_arena_record_slice_span_lane(arena, arena->active, base, size);
}

static inline void batt_arena_record_keep_slice_span(batt_arena *arena, const void *base, size_t size) {
    _batt_arena_record_slice_span_lane(arena, 1 - arena->active, base, size);
}

static inline const batt_slice_span *batt_arena_find_slice_span(const batt_arena *arena, const void *ptr) {
    uintptr_t p = (uintptr_t)ptr;
    const batt_slice_span *sp = arena->lanes[arena->active].span_head;
    while (sp != arena->active_start_span && sp != nullptr) {
        uintptr_t lo = (uintptr_t)sp->base;
        if (p >= lo && p < lo + sp->size) {
            return sp;
        }
        sp = sp->prev;
    }
    return nullptr;
}

#define BATT_ARENA_NEW(arena, T) ((T *)batt_arena_alloc((arena), sizeof(T), alignof(T)))
#define BATT_ARENA_KEEP_NEW(arena, T) ((T *)batt_arena_keep_alloc((arena), sizeof(T), alignof(T)))

static inline batt_text batt_arena_copy_text(batt_arena *arena, const void *src, size_t len) {
    if (len == 0) { return BATT_TEXT(""); }
    uint8_t *dst = (uint8_t *)batt_arena_alloc(arena, len, 1);
    memcpy(dst, src, len);
    return (batt_text){ .ptr = dst, .len = len };
}

static inline bool batt_arena_in_active_lane(const batt_arena *arena, const void *ptr) {
    if (ptr == nullptr) { return false; }
    uintptr_t p = (uintptr_t)ptr;
    const batt_arena_lane *lane = &arena->lanes[arena->active];
    if (!arena->growable) {
        uintptr_t lo = (uintptr_t)(lane->fixed_base + arena->active_start_pos);
        uintptr_t hi = (uintptr_t)(lane->fixed_base + lane->fixed_pos);
        return p >= lo && p < hi;
    }
    const batt_arena_chunk *c = arena->active_start_cur != nullptr ? arena->active_start_cur : lane->head;
    while (c != nullptr) {
        size_t start_off = (c == arena->active_start_cur) ? arena->active_start_pos : 0;
        if (c->pos > start_off) {
            uintptr_t lo = (uintptr_t)(c->base + start_off);
            uintptr_t hi = (uintptr_t)(c->base + c->pos);
            if (p >= lo && p < hi) { return true; }
        }
        if (c == lane->cur) { break; }
        c = c->next;
    }
    return false;
}

typedef struct batt_keep_entry {
    const void *old_ptr;
    size_t tag;
    void *new_ptr;
} batt_keep_entry;

typedef struct batt_keep_map {
    batt_keep_entry *entries;
    size_t cap;
    size_t len;
} batt_keep_map;

static inline size_t batt_keep_ptr_tag(size_t type_id) {
    return ((size_t)1 << 62U) | type_id;
}

static inline size_t _batt_keep_hash(const void *old_ptr, size_t tag, size_t mask) {
    size_t h = ((size_t)(uintptr_t)old_ptr >> 3U) ^ (tag * (size_t)0x9e3779b97f4a7c15ULL);
    return h & mask;
}

static inline void *batt_keep_map_get(const batt_keep_map *map, const void *old_ptr, size_t tag) {
    if (map->cap == 0 || map->entries == nullptr) { return nullptr; }
    size_t mask = map->cap - 1;
    size_t h = _batt_keep_hash(old_ptr, tag, mask);
    while (map->entries[h].old_ptr != nullptr) {
        if (map->entries[h].old_ptr == old_ptr && map->entries[h].tag == tag) {
            return map->entries[h].new_ptr;
        }
        h = (h + 1) & mask;
    }
    return nullptr;
}

static inline void batt_keep_map_put(batt_arena *arena, batt_keep_map *map, const void *old_ptr, size_t tag, void *new_ptr) {
    if (map->len * 2 >= map->cap) {
        size_t new_cap = map->cap == 0 ? 16 : map->cap * 2;
        batt_keep_entry *ne = (batt_keep_entry *)batt_arena_alloc(arena, new_cap * sizeof(batt_keep_entry), alignof(batt_keep_entry));
        memset(ne, 0, new_cap * sizeof(batt_keep_entry));
        size_t nmask = new_cap - 1;
        if (map->entries != nullptr) {
            for (size_t i = 0; i < map->cap; i++) {
                if (map->entries[i].old_ptr != nullptr) {
                    size_t h = _batt_keep_hash(map->entries[i].old_ptr, map->entries[i].tag, nmask);
                    while (ne[h].old_ptr != nullptr) { h = (h + 1) & nmask; }
                    ne[h] = map->entries[i];
                }
            }
        }
        map->entries = ne;
        map->cap = new_cap;
    }
    size_t mask = map->cap - 1;
    size_t h = _batt_keep_hash(old_ptr, tag, mask);
    while (map->entries[h].old_ptr != nullptr) {
        if (map->entries[h].old_ptr == old_ptr && map->entries[h].tag == tag) {
            map->entries[h].new_ptr = new_ptr;
            return;
        }
        h = (h + 1) & mask;
    }
    map->entries[h] = (batt_keep_entry){ .old_ptr = old_ptr, .tag = tag, .new_ptr = new_ptr };
    map->len++;
}

static inline batt_text batt_arena_keep_text(batt_arena *arena, const void *src, size_t len) {
    if (len == 0) { return BATT_TEXT(""); }
    uint8_t *dst = (uint8_t *)batt_arena_keep_alloc(arena, len, 1);
    memcpy(dst, src, len);
    return (batt_text){ .ptr = dst, .len = len };
}

static inline batt_text batt_arena_keep_text_mapped(batt_arena *arena, batt_keep_map *map, batt_text s) {
    if (s.len == 0 || !batt_arena_in_active_lane(arena, s.ptr)) { return s; }
    const void *existing = batt_keep_map_get(map, s.ptr, s.len);
    if (existing != nullptr) { return (batt_text){ .ptr = (const uint8_t *)existing, .len = s.len }; }
    uint8_t *dst = (uint8_t *)batt_arena_keep_alloc(arena, s.len, 1);
    memcpy(dst, s.ptr, s.len);
    batt_keep_map_put(arena, map, s.ptr, s.len, dst);
    return (batt_text){ .ptr = dst, .len = s.len };
}

static inline batt_arena_mark batt_arena_enter(batt_arena *arena) {
    int prev = arena->active;
    int next = 1 - prev;
    batt_arena_lane *lane = &arena->lanes[next];
    batt_arena_mark m;
    m.prev_active = prev;
    m.cur = lane->cur;
    m.prev_start_cur = arena->active_start_cur;
    m.prev_start_pos = arena->active_start_pos;
    m.span_head = lane->span_head;
    m.prev_start_span = arena->active_start_span;
    if (!arena->growable) {
        m.pos = lane->fixed_pos;
    } else if (lane->cur != nullptr) {
        m.pos = lane->cur->pos;
    } else {
        m.pos = 0;
    }
    arena->active = next;
    arena->active_start_cur = lane->cur;
    arena->active_start_pos = m.pos;
    arena->active_start_span = lane->span_head;
    return m;
}

static inline void batt_arena_leave(batt_arena *arena, batt_arena_mark mark) {
    batt_arena_lane *lane = &arena->lanes[arena->active];
    if (!arena->growable) {
        lane->fixed_pos = mark.pos;
    } else {
        if (mark.cur != nullptr) {
            lane->cur = mark.cur;
            lane->cur->pos = mark.pos;
            for (batt_arena_chunk *c = lane->cur->next; c != nullptr; c = c->next) {
                c->pos = 0;
            }
        } else {
            for (batt_arena_chunk *c = lane->head; c != nullptr; c = c->next) {
                c->pos = 0;
            }
            lane->cur = lane->head;
        }
    }
    lane->span_head = mark.span_head;
    arena->active = mark.prev_active;
    arena->active_start_cur = mark.prev_start_cur;
    arena->active_start_pos = mark.prev_start_pos;
    arena->active_start_span = mark.prev_start_span;
}

#define BATT_DECLARE_SLICE(Name, ElemC) \
    typedef struct batt_slice_hdr_##Name { ElemC *ptr; size_t len; size_t cap; } batt_slice_hdr_##Name; \
    typedef const batt_slice_hdr_##Name *batt_slice_##Name; \
    typedef batt_slice_hdr_##Name *batt_mut_slice_##Name;

#define BATT_DEFINE_SLICE_AS_RO(Name, ElemC) \
    static inline batt_slice_##Name _batt_as_ro_slice_##Name(batt_mut_slice_##Name s) { \
        return s; \
    }
#define BATT_DEFINE_NEW_SLICE_EMPTY(Name, ElemC) \
    static inline batt_mut_slice_##Name _batt_new_slice_empty_##Name(batt_arena *arena) { \
        batt_slice_hdr_##Name *h = BATT_ARENA_NEW(arena, batt_slice_hdr_##Name); \
        *h = (batt_slice_hdr_##Name){ .ptr = nullptr, .len = 0, .cap = 0 }; \
        return h; \
    }
#ifdef BATT_UNCHECKED
#define BATT_DEFINE_SLICE_GET(Name, ElemC) \
    static inline ElemC _batt_slice_get_##Name(batt_slice_##Name s, int64_t idx, const char *, int) { \
        return s->ptr[idx]; \
    }
#define BATT_DEFINE_MUT_SLICE_GET(Name, ElemC) \
    static inline ElemC _batt_mut_slice_get_##Name(batt_mut_slice_##Name s, int64_t idx, const char *, int) { \
        return s->ptr[idx]; \
    }
#define BATT_DEFINE_MUT_SLICE_SET(Name, ElemC) \
    static inline void _batt_mut_slice_set_##Name(batt_mut_slice_##Name s, int64_t idx, ElemC val, const char *, int) { \
        s->ptr[idx] = val; \
    }
#define BATT_DEFINE_SLICE_PTR(Name, ElemC) \
    static inline const ElemC *_batt_slice_ptr_##Name(batt_slice_##Name s, int64_t idx, const char *, int) { \
        return &s->ptr[idx]; \
    }
#define BATT_DEFINE_MUT_SLICE_PTR(Name, ElemC) \
    static inline ElemC *_batt_mut_slice_ptr_##Name(batt_mut_slice_##Name s, int64_t idx, const char *, int) { \
        return &s->ptr[idx]; \
    }
#define BATT_DEFINE_MUT_SLICE_PUSH(Name, ElemC) \
    static inline void _batt_mut_slice_push_##Name(batt_mut_slice_##Name s, ElemC val, const char *, int) { \
        s->ptr[s->len] = val; \
        s->len++; \
    }
#define BATT_DEFINE_SLICE_SUB(Name, ElemC) \
    static inline batt_slice_##Name _batt_slice_sub_##Name(batt_arena *arena, batt_slice_##Name s, int64_t lo, bool has_hi, int64_t hi, const char *, int) { \
        int64_t end = has_hi ? hi : (int64_t)s->len; \
        size_t n = (size_t)(end - lo); \
        batt_slice_hdr_##Name *h = BATT_ARENA_NEW(arena, batt_slice_hdr_##Name); \
        *h = (batt_slice_hdr_##Name){ .ptr = n == 0 ? nullptr : s->ptr + (size_t)lo, .len = n, .cap = n }; \
        return h; \
    }
#define BATT_DEFINE_MUT_SLICE_SUB(Name, ElemC) \
    static inline batt_mut_slice_##Name _batt_mut_slice_sub_##Name(batt_arena *arena, batt_mut_slice_##Name s, int64_t lo, bool has_hi, int64_t hi, const char *, int) { \
        int64_t end = has_hi ? hi : (int64_t)s->len; \
        size_t n = (size_t)(end - lo); \
        batt_slice_hdr_##Name *h = BATT_ARENA_NEW(arena, batt_slice_hdr_##Name); \
        *h = (batt_slice_hdr_##Name){ .ptr = n == 0 ? nullptr : s->ptr + (size_t)lo, .len = n, .cap = n }; \
        return h; \
    }
#define BATT_DEFINE_NEW_SLICE_CAP(Name, ElemC) \
    static inline batt_mut_slice_##Name _batt_new_slice_cap_##Name(batt_arena *arena, int64_t cap, const char *, int) { \
        batt_slice_hdr_##Name *h = BATT_ARENA_NEW(arena, batt_slice_hdr_##Name); \
        if (cap <= 0) { \
            *h = (batt_slice_hdr_##Name){ .ptr = nullptr, .len = 0, .cap = 0 }; \
            return h; \
        } \
        size_t bytes = (size_t)cap * sizeof(ElemC); \
        ElemC *p = (ElemC *)batt_arena_alloc(arena, bytes, alignof(ElemC)); \
        memset(p, 0, bytes); \
        batt_arena_record_slice_span(arena, p, bytes); \
        *h = (batt_slice_hdr_##Name){ .ptr = p, .len = 0, .cap = (size_t)cap }; \
        return h; \
    }
#define BATT_DEFINE_NEW_SLICE_FILL(Name, ElemC) \
    static inline batt_mut_slice_##Name _batt_new_slice_fill_##Name(batt_arena *arena, ElemC init, int64_t len, const char *, int) { \
        batt_slice_hdr_##Name *h = BATT_ARENA_NEW(arena, batt_slice_hdr_##Name); \
        if (len <= 0) { \
            *h = (batt_slice_hdr_##Name){ .ptr = nullptr, .len = 0, .cap = 0 }; \
            return h; \
        } \
        ElemC *p = (ElemC *)batt_arena_alloc(arena, (size_t)len * sizeof(ElemC), alignof(ElemC)); \
        for (int64_t i = 0; i < len; i++) { p[i] = init; } \
        batt_arena_record_slice_span(arena, p, (size_t)len * sizeof(ElemC)); \
        *h = (batt_slice_hdr_##Name){ .ptr = p, .len = (size_t)len, .cap = (size_t)len }; \
        return h; \
    }
#else
#define BATT_DEFINE_SLICE_GET(Name, ElemC) \
    static inline ElemC _batt_slice_get_##Name(batt_slice_##Name s, int64_t idx, const char *file, int line) { \
        _BATT_ASSERT_AT(idx >= 0 && (size_t)idx < s->len, "slice index out of bounds", file, line); \
        return s->ptr[idx]; \
    }
#define BATT_DEFINE_MUT_SLICE_GET(Name, ElemC) \
    static inline ElemC _batt_mut_slice_get_##Name(batt_mut_slice_##Name s, int64_t idx, const char *file, int line) { \
        _BATT_ASSERT_AT(idx >= 0 && (size_t)idx < s->len, "slice index out of bounds", file, line); \
        return s->ptr[idx]; \
    }
#define BATT_DEFINE_MUT_SLICE_SET(Name, ElemC) \
    static inline void _batt_mut_slice_set_##Name(batt_mut_slice_##Name s, int64_t idx, ElemC val, const char *file, int line) { \
        _BATT_ASSERT_AT(idx >= 0 && (size_t)idx < s->len, "slice index out of bounds", file, line); \
        s->ptr[idx] = val; \
    }
#define BATT_DEFINE_SLICE_PTR(Name, ElemC) \
    static inline const ElemC *_batt_slice_ptr_##Name(batt_slice_##Name s, int64_t idx, const char *file, int line) { \
        _BATT_ASSERT_AT(idx >= 0 && (size_t)idx < s->len, "slice index out of bounds", file, line); \
        return &s->ptr[idx]; \
    }
#define BATT_DEFINE_MUT_SLICE_PTR(Name, ElemC) \
    static inline ElemC *_batt_mut_slice_ptr_##Name(batt_mut_slice_##Name s, int64_t idx, const char *file, int line) { \
        _BATT_ASSERT_AT(idx >= 0 && (size_t)idx < s->len, "slice index out of bounds", file, line); \
        return &s->ptr[idx]; \
    }
#define BATT_DEFINE_MUT_SLICE_PUSH(Name, ElemC) \
    static inline void _batt_mut_slice_push_##Name(batt_mut_slice_##Name s, ElemC val, const char *file, int line) { \
        _BATT_ASSERT_AT(s->len < s->cap, "slice push exceeds capacity", file, line); \
        s->ptr[s->len] = val; \
        s->len++; \
    }
#define BATT_DEFINE_SLICE_SUB(Name, ElemC) \
    static inline batt_slice_##Name _batt_slice_sub_##Name(batt_arena *arena, batt_slice_##Name s, int64_t lo, bool has_hi, int64_t hi, const char *file, int line) { \
        int64_t end = has_hi ? hi : (int64_t)s->len; \
        _BATT_ASSERT_AT(lo >= 0 && lo <= end && (size_t)end <= s->len, "slice bounds out of range", file, line); \
        size_t n = (size_t)(end - lo); \
        batt_slice_hdr_##Name *h = BATT_ARENA_NEW(arena, batt_slice_hdr_##Name); \
        *h = (batt_slice_hdr_##Name){ .ptr = n == 0 ? nullptr : s->ptr + (size_t)lo, .len = n, .cap = n }; \
        return h; \
    }
#define BATT_DEFINE_MUT_SLICE_SUB(Name, ElemC) \
    static inline batt_mut_slice_##Name _batt_mut_slice_sub_##Name(batt_arena *arena, batt_mut_slice_##Name s, int64_t lo, bool has_hi, int64_t hi, const char *file, int line) { \
        int64_t end = has_hi ? hi : (int64_t)s->len; \
        _BATT_ASSERT_AT(lo >= 0 && lo <= end && (size_t)end <= s->len, "slice bounds out of range", file, line); \
        size_t n = (size_t)(end - lo); \
        batt_slice_hdr_##Name *h = BATT_ARENA_NEW(arena, batt_slice_hdr_##Name); \
        *h = (batt_slice_hdr_##Name){ .ptr = n == 0 ? nullptr : s->ptr + (size_t)lo, .len = n, .cap = n }; \
        return h; \
    }
#define BATT_DEFINE_NEW_SLICE_CAP(Name, ElemC) \
    static inline batt_mut_slice_##Name _batt_new_slice_cap_##Name(batt_arena *arena, int64_t cap, const char *file, int line) { \
        _BATT_ASSERT_AT(cap >= 0, "slice capacity must be non-negative", file, line); \
        _BATT_ASSERT_AT((size_t)cap <= SIZE_MAX / sizeof(ElemC), "slice capacity overflow", file, line); \
        batt_slice_hdr_##Name *h = BATT_ARENA_NEW(arena, batt_slice_hdr_##Name); \
        if (cap <= 0) { \
            *h = (batt_slice_hdr_##Name){ .ptr = nullptr, .len = 0, .cap = 0 }; \
            return h; \
        } \
        size_t bytes = (size_t)cap * sizeof(ElemC); \
        ElemC *p = (ElemC *)batt_arena_alloc(arena, bytes, alignof(ElemC)); \
        memset(p, 0, bytes); \
        batt_arena_record_slice_span(arena, p, bytes); \
        *h = (batt_slice_hdr_##Name){ .ptr = p, .len = 0, .cap = (size_t)cap }; \
        return h; \
    }
#define BATT_DEFINE_NEW_SLICE_FILL(Name, ElemC) \
    static inline batt_mut_slice_##Name _batt_new_slice_fill_##Name(batt_arena *arena, ElemC init, int64_t len, const char *file, int line) { \
        _BATT_ASSERT_AT(len >= 0, "slice length must be non-negative", file, line); \
        _BATT_ASSERT_AT((size_t)len <= SIZE_MAX / sizeof(ElemC), "slice length overflow", file, line); \
        batt_slice_hdr_##Name *h = BATT_ARENA_NEW(arena, batt_slice_hdr_##Name); \
        if (len <= 0) { \
            *h = (batt_slice_hdr_##Name){ .ptr = nullptr, .len = 0, .cap = 0 }; \
            return h; \
        } \
        ElemC *p = (ElemC *)batt_arena_alloc(arena, (size_t)len * sizeof(ElemC), alignof(ElemC)); \
        for (int64_t i = 0; i < len; i++) { p[i] = init; } \
        batt_arena_record_slice_span(arena, p, (size_t)len * sizeof(ElemC)); \
        *h = (batt_slice_hdr_##Name){ .ptr = p, .len = (size_t)len, .cap = (size_t)len }; \
        return h; \
    }
#endif
#define BATT_DEFINE_NEW_SLICE_COPY(Name, ElemC) \
    static inline batt_mut_slice_##Name _batt_new_slice_copy_##Name(batt_arena *arena, const ElemC *src, size_t len) { \
        batt_slice_hdr_##Name *h = BATT_ARENA_NEW(arena, batt_slice_hdr_##Name); \
        if (len == 0) { \
            *h = (batt_slice_hdr_##Name){ .ptr = nullptr, .len = 0, .cap = 0 }; \
            return h; \
        } \
        ElemC *p = (ElemC *)batt_arena_alloc(arena, len * sizeof(ElemC), alignof(ElemC)); \
        memcpy(p, src, len * sizeof(ElemC)); \
        batt_arena_record_slice_span(arena, p, len * sizeof(ElemC)); \
        *h = (batt_slice_hdr_##Name){ .ptr = p, .len = len, .cap = len }; \
        return h; \
    }

#define BATT_DEFINE_OPT(Name, ElemC) \
    typedef struct batt_opt_##Name { bool ok; ElemC value; } batt_opt_##Name;

#define BATT_DEFINE_SLICE_FIRST(Name, ElemC) \
    static inline batt_opt_##Name _batt_slice_first_##Name(batt_slice_##Name s) { \
        if (s->len == 0) { return (batt_opt_##Name){ .ok = false }; } \
        return (batt_opt_##Name){ .ok = true, .value = s->ptr[0] }; \
    }
#define BATT_DEFINE_SLICE_LAST(Name, ElemC) \
    static inline batt_opt_##Name _batt_slice_last_##Name(batt_slice_##Name s) { \
        if (s->len == 0) { return (batt_opt_##Name){ .ok = false }; } \
        return (batt_opt_##Name){ .ok = true, .value = s->ptr[s->len - 1] }; \
    }
#define BATT_DEFINE_MUT_SLICE_FIRST(Name, ElemC) \
    static inline batt_opt_##Name _batt_mut_slice_first_##Name(batt_mut_slice_##Name s) { \
        if (s->len == 0) { return (batt_opt_##Name){ .ok = false }; } \
        return (batt_opt_##Name){ .ok = true, .value = s->ptr[0] }; \
    }
#define BATT_DEFINE_MUT_SLICE_LAST(Name, ElemC) \
    static inline batt_opt_##Name _batt_mut_slice_last_##Name(batt_mut_slice_##Name s) { \
        if (s->len == 0) { return (batt_opt_##Name){ .ok = false }; } \
        return (batt_opt_##Name){ .ok = true, .value = s->ptr[s->len - 1] }; \
    }
#define BATT_DEFINE_MUT_SLICE_POP(Name, ElemC) \
    static inline batt_opt_##Name _batt_mut_slice_pop_##Name(batt_mut_slice_##Name s) { \
        if (s->len == 0) { return (batt_opt_##Name){ .ok = false }; } \
        s->len--; \
        ElemC v = s->ptr[s->len]; \
        memset(&s->ptr[s->len], 0, sizeof(ElemC)); \
        return (batt_opt_##Name){ .ok = true, .value = v }; \
    }

#define BATT_DEFINE_SLICE_OPT_OPS(Name, ElemC) \
    BATT_DEFINE_SLICE_FIRST(Name, ElemC) \
    BATT_DEFINE_SLICE_LAST(Name, ElemC) \
    BATT_DEFINE_MUT_SLICE_FIRST(Name, ElemC) \
    BATT_DEFINE_MUT_SLICE_LAST(Name, ElemC) \
    BATT_DEFINE_MUT_SLICE_POP(Name, ElemC)

#define BATT_DEFINE_SLICE_OPS(Name, ElemC) \
    BATT_DEFINE_OPT(Name, ElemC) \
    BATT_DEFINE_SLICE_AS_RO(Name, ElemC) \
    BATT_DEFINE_NEW_SLICE_EMPTY(Name, ElemC) \
    BATT_DEFINE_SLICE_GET(Name, ElemC) \
    BATT_DEFINE_MUT_SLICE_GET(Name, ElemC) \
    BATT_DEFINE_MUT_SLICE_SET(Name, ElemC) \
    BATT_DEFINE_SLICE_PTR(Name, ElemC) \
    BATT_DEFINE_MUT_SLICE_PTR(Name, ElemC) \
    BATT_DEFINE_MUT_SLICE_PUSH(Name, ElemC) \
    BATT_DEFINE_SLICE_SUB(Name, ElemC) \
    BATT_DEFINE_MUT_SLICE_SUB(Name, ElemC) \
    BATT_DEFINE_NEW_SLICE_CAP(Name, ElemC) \
    BATT_DEFINE_NEW_SLICE_FILL(Name, ElemC) \
    BATT_DEFINE_NEW_SLICE_COPY(Name, ElemC) \
    BATT_DEFINE_SLICE_OPT_OPS(Name, ElemC)

#define BATT_DEFINE_SLICE(Name, ElemC) \
    BATT_DECLARE_SLICE(Name, ElemC) \
    BATT_DEFINE_SLICE_OPS(Name, ElemC)

BATT_DEFINE_SLICE(bool, bool)
BATT_DEFINE_SLICE(u8, uint8_t)
BATT_DEFINE_SLICE(i64, int64_t)
BATT_DEFINE_SLICE(text, batt_text)

static inline batt_opt_i64 batt_text_index_of(batt_text s, batt_text sub) {
    if (sub.len == 0) { return (batt_opt_i64){ .ok = true, .value = 0 }; }
    if (sub.len > s.len) { return (batt_opt_i64){ .ok = false, .value = 0 }; }
    size_t limit = s.len - sub.len;
    for (size_t i = 0; i <= limit; i++) {
        if (memcmp(s.ptr + i, sub.ptr, sub.len) == 0) {
            return (batt_opt_i64){ .ok = true, .value = (int64_t)i };
        }
    }
    return (batt_opt_i64){ .ok = false, .value = 0 };
}

static inline bool batt_text_contains(batt_text s, batt_text sub) {
    return batt_text_index_of(s, sub).ok;
}

static inline batt_opt_i64 batt_text_last_index_of(batt_text s, batt_text sub) {
    if (sub.len == 0) { return (batt_opt_i64){ .ok = true, .value = (int64_t)s.len }; }
    if (sub.len > s.len) { return (batt_opt_i64){ .ok = false, .value = 0 }; }
    for (size_t i = s.len - sub.len + 1; i-- > 0; ) {
        if (memcmp(s.ptr + i, sub.ptr, sub.len) == 0) {
            return (batt_opt_i64){ .ok = true, .value = (int64_t)i };
        }
    }
    return (batt_opt_i64){ .ok = false, .value = 0 };
}

static inline batt_opt_i64 batt_text_index_byte(batt_text s, uint8_t b) {
    for (size_t i = 0; i < s.len; i++) {
        if (s.ptr[i] == b) {
            return (batt_opt_i64){ .ok = true, .value = (int64_t)i };
        }
    }
    return (batt_opt_i64){ .ok = false, .value = 0 };
}

static inline batt_opt_i64 batt_text_last_index_byte(batt_text s, uint8_t b) {
    for (size_t i = s.len; i-- > 0; ) {
        if (s.ptr[i] == b) {
            return (batt_opt_i64){ .ok = true, .value = (int64_t)i };
        }
    }
    return (batt_opt_i64){ .ok = false, .value = 0 };
}

#ifdef BATT_UNCHECKED
static inline batt_text batt_text_concat(batt_arena *arena, batt_text a, batt_text b) {
    if (a.len == 0 && b.len == 0) { return BATT_TEXT(""); }
    size_t total = a.len + b.len;
    uint8_t *dst = (uint8_t *)batt_arena_alloc(arena, total, 1);
    if (a.len > 0) { memcpy(dst, a.ptr, a.len); }
    if (b.len > 0) { memcpy(dst + a.len, b.ptr, b.len); }
    return (batt_text){ .ptr = dst, .len = total };
}
#else
static inline batt_text _batt_text_concat_at(batt_arena *arena, batt_text a, batt_text b, const char *file, int line) {
    if (a.len == 0 && b.len == 0) { return BATT_TEXT(""); }
    _BATT_ASSERT_AT(a.len <= SIZE_MAX - b.len, "text.concat length overflow", file, line);
    size_t total = a.len + b.len;
    uint8_t *dst = (uint8_t *)batt_arena_alloc(arena, total, 1);
    if (a.len > 0) { memcpy(dst, a.ptr, a.len); }
    if (b.len > 0) { memcpy(dst + a.len, b.ptr, b.len); }
    return (batt_text){ .ptr = dst, .len = total };
}
#define batt_text_concat(arena, a, b) _batt_text_concat_at((arena), (a), (b), __FILE__, __LINE__)
#endif

static inline batt_text batt_u8_slice_to_text(batt_arena *arena, batt_slice_u8 s) {
    return batt_arena_copy_text(arena, s->ptr, s->len);
}

static inline batt_text batt_mut_u8_slice_to_text(batt_arena *arena, batt_mut_slice_u8 s) {
    return batt_arena_copy_text(arena, s->ptr, s->len);
}

static inline batt_slice_u8 batt_empty_u8_slice() {
    static const batt_slice_hdr_u8 h = { .ptr = nullptr, .len = 0, .cap = 0 };
    return &h;
}

static inline batt_text batt_bool_to_text(bool v) {
    return v ? BATT_TEXT("true") : BATT_TEXT("false");
}

static inline batt_text batt_u8_to_text(batt_arena *arena, uint8_t v) {
    uint8_t buf[4];
    size_t i = 4;
    do {
        buf[--i] = (uint8_t)('0' + (v % 10));
        v = (uint8_t)(v / 10);
    } while (v > 0);
    return batt_arena_copy_text(arena, buf + i, 4 - i);
}

static inline batt_text batt_i64_to_text(batt_arena *arena, int64_t v) {
    uint8_t buf[24];
    size_t i = 24;
    bool neg = v < 0;
    uint64_t uv = neg ? (uint64_t)(-(v + 1)) + 1U : (uint64_t)v;
    do {
        buf[--i] = (uint8_t)('0' + (uv % 10U));
        uv /= 10U;
    } while (uv > 0);
    if (neg) { buf[--i] = '-'; }
    return batt_arena_copy_text(arena, buf + i, 24 - i);
}

static inline batt_text batt_text_to_text(batt_text s) {
    return s;
}

static inline batt_text batt_text_join(batt_arena *arena, const batt_text *parts, size_t count) {
    size_t total = 0;
    for (size_t i = 0; i < count; i++) {
        total += parts[i].len;
    }
    if (total == 0) { return BATT_TEXT(""); }
    uint8_t *dst = (uint8_t *)batt_arena_alloc(arena, total, 1);
    size_t off = 0;
    for (size_t i = 0; i < count; i++) {
        if (parts[i].len > 0) {
            memcpy(dst + off, parts[i].ptr, parts[i].len);
            off += parts[i].len;
        }
    }
    return (batt_text){ .ptr = dst, .len = total };
}

static inline batt_text batt_inspect_text(batt_arena *arena, batt_text s) {
    size_t total = 2;
    for (size_t i = 0; i < s.len; i++) {
        uint8_t c = s.ptr[i];
        if (c == 10 || c == 13 || c == 9 || c == 92 || c == 34 || c == 0) {
            total += 2;
        } else {
            total += 1;
        }
    }
    uint8_t *dst = (uint8_t *)batt_arena_alloc(arena, total, 1);
    size_t pos = 0;
    dst[pos++] = 34;
    for (size_t i = 0; i < s.len; i++) {
        uint8_t c = s.ptr[i];
        if (c == 10) { dst[pos++] = 92; dst[pos++] = 'n'; }
        else if (c == 13) { dst[pos++] = 92; dst[pos++] = 'r'; }
        else if (c == 9) { dst[pos++] = 92; dst[pos++] = 't'; }
        else if (c == 92) { dst[pos++] = 92; dst[pos++] = 92; }
        else if (c == 34) { dst[pos++] = 92; dst[pos++] = 34; }
        else if (c == 0) { dst[pos++] = 92; dst[pos++] = '0'; }
        else { dst[pos++] = c; }
    }
    dst[pos++] = 34;
    return (batt_text){ .ptr = dst, .len = pos };
}
