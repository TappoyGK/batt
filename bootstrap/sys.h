#pragma once

#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#ifdef BATT_UNCHECKED
#ifndef BATT_NO_CONTRACTS
#define BATT_NO_CONTRACTS
#endif
#define _BATT_ASSERT(cond, msg) do {} while (0)
#define _BATT_ASSERT_AT(cond, msg, file, line) do {} while (0)
#else
#include <stdio.h>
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
        while (c != nullptr) {
            batt_arena_chunk *next = c->next;
            free(c->base);
            free(c);
            c = next;
        }
        arena->lanes[i].head = nullptr;
        arena->lanes[i].cur = nullptr;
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

#define BATT_ARENA_NEW(arena, T) ((T *)batt_arena_alloc((arena), sizeof(T), alignof(T)))
#define BATT_ARENA_KEEP_NEW(arena, T) ((T *)batt_arena_keep_alloc((arena), sizeof(T), alignof(T)))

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
    if (!arena->growable) {
        m.pos = lane->fixed_pos;
    } else if (lane->cur != nullptr) {
        m.pos = lane->cur->pos;
    } else {
        m.pos = 0;
    }
    arena->active = next;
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
    arena->active = mark.prev_active;
}

#define BATT_DECLARE_SLICE(Name, ElemC) \
    typedef struct { const ElemC *ptr; size_t len; } batt_slice_##Name; \
    typedef struct { ElemC *ptr; size_t len; } batt_mut_slice_##Name;

#define BATT_DEFINE_SLICE_AS_RO(Name, ElemC) \
    static inline batt_slice_##Name _batt_as_ro_slice_##Name(batt_mut_slice_##Name s) { \
        return (batt_slice_##Name){ .ptr = s.ptr, .len = s.len }; \
    }
#ifdef BATT_UNCHECKED
#define BATT_DEFINE_SLICE_GET(Name, ElemC) \
    static inline ElemC _batt_slice_get_##Name(batt_slice_##Name s, int64_t idx, const char *, int) { \
        return s.ptr[idx]; \
    }
#define BATT_DEFINE_MUT_SLICE_GET(Name, ElemC) \
    static inline ElemC _batt_mut_slice_get_##Name(batt_mut_slice_##Name s, int64_t idx, const char *, int) { \
        return s.ptr[idx]; \
    }
#define BATT_DEFINE_MUT_SLICE_SET(Name, ElemC) \
    static inline void _batt_mut_slice_set_##Name(batt_mut_slice_##Name s, int64_t idx, ElemC val, const char *, int) { \
        s.ptr[idx] = val; \
    }
#define BATT_DEFINE_SLICE_SUB(Name, ElemC) \
    static inline batt_slice_##Name _batt_slice_sub_##Name(batt_slice_##Name s, int64_t lo, bool has_hi, int64_t hi, const char *, int) { \
        int64_t end = has_hi ? hi : (int64_t)s.len; \
        size_t n = (size_t)(end - lo); \
        return (batt_slice_##Name){ .ptr = n == 0 ? s.ptr : s.ptr + (size_t)lo, .len = n }; \
    }
#define BATT_DEFINE_MUT_SLICE_SUB(Name, ElemC) \
    static inline batt_mut_slice_##Name _batt_mut_slice_sub_##Name(batt_mut_slice_##Name s, int64_t lo, bool has_hi, int64_t hi, const char *, int) { \
        int64_t end = has_hi ? hi : (int64_t)s.len; \
        size_t n = (size_t)(end - lo); \
        return (batt_mut_slice_##Name){ .ptr = n == 0 ? s.ptr : s.ptr + (size_t)lo, .len = n }; \
    }
#define BATT_DEFINE_NEW_SLICE_FILL(Name, ElemC) \
    static inline batt_mut_slice_##Name _batt_new_slice_fill_##Name(batt_arena *arena, ElemC init, int64_t len, const char *, int) { \
        if (len <= 0) { return (batt_mut_slice_##Name){ .ptr = nullptr, .len = 0 }; } \
        ElemC *p = (ElemC *)batt_arena_alloc(arena, (size_t)len * sizeof(ElemC), alignof(ElemC)); \
        for (int64_t i = 0; i < len; i++) { p[i] = init; } \
        return (batt_mut_slice_##Name){ .ptr = p, .len = (size_t)len }; \
    }
#else
#define BATT_DEFINE_SLICE_GET(Name, ElemC) \
    static inline ElemC _batt_slice_get_##Name(batt_slice_##Name s, int64_t idx, const char *file, int line) { \
        _BATT_ASSERT_AT(idx >= 0 && (size_t)idx < s.len, "slice index out of bounds", file, line); \
        return s.ptr[idx]; \
    }
#define BATT_DEFINE_MUT_SLICE_GET(Name, ElemC) \
    static inline ElemC _batt_mut_slice_get_##Name(batt_mut_slice_##Name s, int64_t idx, const char *file, int line) { \
        _BATT_ASSERT_AT(idx >= 0 && (size_t)idx < s.len, "slice index out of bounds", file, line); \
        return s.ptr[idx]; \
    }
#define BATT_DEFINE_MUT_SLICE_SET(Name, ElemC) \
    static inline void _batt_mut_slice_set_##Name(batt_mut_slice_##Name s, int64_t idx, ElemC val, const char *file, int line) { \
        _BATT_ASSERT_AT(idx >= 0 && (size_t)idx < s.len, "slice index out of bounds", file, line); \
        s.ptr[idx] = val; \
    }
#define BATT_DEFINE_SLICE_SUB(Name, ElemC) \
    static inline batt_slice_##Name _batt_slice_sub_##Name(batt_slice_##Name s, int64_t lo, bool has_hi, int64_t hi, const char *file, int line) { \
        int64_t end = has_hi ? hi : (int64_t)s.len; \
        _BATT_ASSERT_AT(lo >= 0 && lo <= end && (size_t)end <= s.len, "slice bounds out of range", file, line); \
        size_t n = (size_t)(end - lo); \
        return (batt_slice_##Name){ .ptr = n == 0 ? s.ptr : s.ptr + (size_t)lo, .len = n }; \
    }
#define BATT_DEFINE_MUT_SLICE_SUB(Name, ElemC) \
    static inline batt_mut_slice_##Name _batt_mut_slice_sub_##Name(batt_mut_slice_##Name s, int64_t lo, bool has_hi, int64_t hi, const char *file, int line) { \
        int64_t end = has_hi ? hi : (int64_t)s.len; \
        _BATT_ASSERT_AT(lo >= 0 && lo <= end && (size_t)end <= s.len, "slice bounds out of range", file, line); \
        size_t n = (size_t)(end - lo); \
        return (batt_mut_slice_##Name){ .ptr = n == 0 ? s.ptr : s.ptr + (size_t)lo, .len = n }; \
    }
#define BATT_DEFINE_NEW_SLICE_FILL(Name, ElemC) \
    static inline batt_mut_slice_##Name _batt_new_slice_fill_##Name(batt_arena *arena, ElemC init, int64_t len, const char *file, int line) { \
        _BATT_ASSERT_AT(len >= 0, "slice length must be non-negative", file, line); \
        if (len <= 0) { return (batt_mut_slice_##Name){ .ptr = nullptr, .len = 0 }; } \
        ElemC *p = (ElemC *)batt_arena_alloc(arena, (size_t)len * sizeof(ElemC), alignof(ElemC)); \
        for (int64_t i = 0; i < len; i++) { p[i] = init; } \
        return (batt_mut_slice_##Name){ .ptr = p, .len = (size_t)len }; \
    }
#endif
#define BATT_DEFINE_NEW_SLICE_COPY(Name, ElemC) \
    static inline batt_mut_slice_##Name _batt_new_slice_copy_##Name(batt_arena *arena, const ElemC *src, size_t len) { \
        if (len == 0) { return (batt_mut_slice_##Name){ .ptr = nullptr, .len = 0 }; } \
        ElemC *p = (ElemC *)batt_arena_alloc(arena, len * sizeof(ElemC), alignof(ElemC)); \
        memcpy(p, src, len * sizeof(ElemC)); \
        return (batt_mut_slice_##Name){ .ptr = p, .len = len }; \
    }

#define BATT_DEFINE_SLICE_OPS(Name, ElemC) \
    BATT_DEFINE_SLICE_AS_RO(Name, ElemC) \
    BATT_DEFINE_SLICE_GET(Name, ElemC) \
    BATT_DEFINE_MUT_SLICE_GET(Name, ElemC) \
    BATT_DEFINE_MUT_SLICE_SET(Name, ElemC) \
    BATT_DEFINE_SLICE_SUB(Name, ElemC) \
    BATT_DEFINE_MUT_SLICE_SUB(Name, ElemC) \
    BATT_DEFINE_NEW_SLICE_FILL(Name, ElemC) \
    BATT_DEFINE_NEW_SLICE_COPY(Name, ElemC)

#define BATT_DEFINE_SLICE(Name, ElemC) \
    BATT_DECLARE_SLICE(Name, ElemC) \
    BATT_DEFINE_SLICE_OPS(Name, ElemC)

BATT_DEFINE_SLICE(bool, bool)
BATT_DEFINE_SLICE(u8, uint8_t)
BATT_DEFINE_SLICE(i64, int64_t)
BATT_DEFINE_SLICE(text, batt_text)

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
    return batt_arena_copy_text(arena, s.ptr, s.len);
}

static inline batt_text batt_mut_u8_slice_to_text(batt_arena *arena, batt_mut_slice_u8 s) {
    return batt_arena_copy_text(arena, s.ptr, s.len);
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

typedef struct batt_Cli batt_Cli;
typedef struct batt_Fs batt_Fs;
typedef struct batt_Proc batt_Proc;
typedef struct batt_Env batt_Env;
typedef enum batt_PathKind : int32_t {
    batt_PathKind_Missing = 0,
    batt_PathKind_File = 1,
    batt_PathKind_Dir = 2,
    batt_PathKind_Other = 3,
} batt_PathKind;
BATT_DEFINE_SLICE(PathKind, batt_PathKind)
typedef enum batt_IoStatus : int32_t {
    batt_IoStatus_Ok = 0,
    batt_IoStatus_Err = 1,
} batt_IoStatus;
BATT_DEFINE_SLICE(IoStatus, batt_IoStatus)
typedef enum batt_ReadResult_tag : int32_t {
    batt_ReadResult_tag_Ok = 0,
    batt_ReadResult_tag_NotFound = 1,
    batt_ReadResult_tag_IoError = 2,
} batt_ReadResult_tag;
typedef struct batt_ReadResult {
    batt_ReadResult_tag tag;
    union {
        batt_text Ok;
    } data;
} batt_ReadResult;
BATT_DEFINE_SLICE(ReadResult, batt_ReadResult)
typedef enum batt_DirListResult_tag : int32_t {
    batt_DirListResult_tag_Ok = 0,
    batt_DirListResult_tag_NotFound = 1,
    batt_DirListResult_tag_IoError = 2,
} batt_DirListResult_tag;
typedef struct batt_DirListResult {
    batt_DirListResult_tag tag;
    union {
        batt_slice_text Ok;
    } data;
} batt_DirListResult;
BATT_DEFINE_SLICE(DirListResult, batt_DirListResult)
typedef enum batt_PathResult_tag : int32_t {
    batt_PathResult_tag_Ok = 0,
    batt_PathResult_tag_IoError = 1,
} batt_PathResult_tag;
typedef struct batt_PathResult {
    batt_PathResult_tag tag;
    union {
        batt_text Ok;
    } data;
} batt_PathResult;
BATT_DEFINE_SLICE(PathResult, batt_PathResult)
typedef enum batt_EnvResult_tag : int32_t {
    batt_EnvResult_tag_Found = 0,
    batt_EnvResult_tag_NotFound = 1,
} batt_EnvResult_tag;
typedef struct batt_EnvResult {
    batt_EnvResult_tag tag;
    union {
        batt_text Found;
    } data;
} batt_EnvResult;
BATT_DEFINE_SLICE(EnvResult, batt_EnvResult)
typedef struct batt_ProcOutput {
    int64_t exit_code;
    batt_text out;
    batt_text err;
} batt_ProcOutput;
BATT_DEFINE_SLICE(ProcOutput, batt_ProcOutput)

int64_t batt_app_main(batt_arena *arena, batt_Cli *cli, batt_Fs *fs, batt_Proc *proc, batt_Env *env);
batt_text batt_Cli_program_name(batt_arena *arena, const batt_Cli *self);
int64_t batt_Cli_arg_count(batt_arena *arena, const batt_Cli *self);
batt_text batt_Cli_arg(batt_arena *arena, const batt_Cli *self, int64_t index);
void batt_Cli_print(batt_arena *arena, batt_Cli *self, batt_text value);
void batt_Cli_println(batt_arena *arena, batt_Cli *self, batt_text line);
void batt_Cli_eprint(batt_arena *arena, batt_Cli *self, batt_text value);
void batt_Cli_eprintln(batt_arena *arena, batt_Cli *self, batt_text line);
batt_PathKind batt_Fs_stat(batt_arena *arena, const batt_Fs *self, batt_text path);
batt_ReadResult batt_Fs_read_file(batt_arena *arena, batt_Fs *self, batt_text path);
batt_IoStatus batt_Fs_write_file(batt_arena *arena, batt_Fs *self, batt_text path, batt_text content);
batt_DirListResult batt_Fs_list_dir(batt_arena *arena, batt_Fs *self, batt_text path);
batt_IoStatus batt_Fs_mkdir_all(batt_arena *arena, batt_Fs *self, batt_text path);
batt_PathResult batt_Fs_mkdir_temp(batt_arena *arena, batt_Fs *self, batt_text prefix);
batt_IoStatus batt_Fs_remove_all(batt_arena *arena, batt_Fs *self, batt_text path);
batt_PathResult batt_Fs_cwd(batt_arena *arena, const batt_Fs *self);
batt_PathResult batt_Fs_abs_path(batt_arena *arena, const batt_Fs *self, batt_text path);
batt_ProcOutput batt_Proc_exec(batt_arena *arena, batt_Proc *self, batt_slice_text argv);
int64_t batt_Proc_run_passthrough(batt_arena *arena, batt_Proc *self, batt_slice_text argv);
batt_EnvResult batt_Env_get(batt_arena *arena, const batt_Env *self, batt_text name);
batt_text batt_Env_os_name(batt_arena *arena, const batt_Env *self);
