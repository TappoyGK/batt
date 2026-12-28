// The part of every generated program that does not depend on the source.
#include <errno.h>
#include <stdckdint.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// The conditions are those of the source, where 'p = p' is nothing to warn about, and
// every one is in parentheses.
#pragma clang diagnostic ignored "-Wtautological-compare"
#pragma clang diagnostic ignored "-Wparentheses-equality"

// An integer without bounds. One that fits in int64_t is always held in 'small', with
// 'big' null, so equal numbers have one form. Nothing is freed: values are immutable and
// shared, and the program is short-lived.
enum { WH_BASE = 1000000000, WH_DIGITS = 9 };

typedef struct {
    bool negative;
    size_t len;
    uint32_t limb[]; // the lowest first, without zeros at the high end
} wh_big;

typedef struct {
    int64_t small;
    const wh_big *big;
} wh_int;

typedef struct { bool failed, defined; wh_int value; } wh_exit_int;
typedef struct { bool failed, defined; bool value; } wh_exit_bool;

typedef uint32_t wh_char;
typedef struct { bool failed, defined; wh_char value; } wh_exit_char;

// An individual of a kind declared with 'entity'. The number only tells them apart.
typedef struct { int64_t id; } wh_entity;
typedef struct { bool failed, defined; wh_entity value; } wh_exit_entity;

// Room for the items of a sequence. Sequences that start with the same items share it: the
// one that uses all that is in use can grow in place, unseen by the others.
typedef struct { size_t used, size; } wh_room;

// That of a set or a map, which finds its items by 'slots', a table of the first 'indexed' items
// that is made when it is first needed. A slot is a position from 1, or 0. All of the items differ.
typedef struct { wh_room room; size_t indexed, mask; uint32_t *slots; } wh_table;

// With WHEEL_APP, the program is called by a platform written in C: what it has to say goes to stderr,
// and its memory is that of the call.
#ifdef WHEEL_APP
#include "platform.h"
[[noreturn]] static void wh_stop(const char *message) {
    fprintf(stderr, "%s\n", message);
    abort();
}
[[noreturn, maybe_unused]] static void wh_violation(const char *what, const char *file, long long byte) {
    fprintf(stderr, "violation %s %s %lld\n", what, file, byte);
    abort();
}
#else
[[noreturn]] static void wh_stop(const char *message) {
    fflush(stdout);
    fprintf(stderr, "%s\n", message);
    exit(4);
}

// What else to print about a violation. Only a search sets it.
static void (*wh_broken)(void);

[[noreturn, maybe_unused]] static void wh_violation(const char *what, const char *file, long long byte) {
    printf("violation %s %s %lld\n", what, file, byte);
    if (wh_broken != nullptr) wh_broken();
    fflush(stdout);
    exit(1);
}
#endif

// With WH_COUNT, a program prints what each phase of it did, to stderr: a line for every kind of
// work, with the number of times and the sum of the sizes. Otherwise nothing of this is there.
#ifdef WH_COUNT
static struct { const char *what; unsigned long long times, size; } wh_seen[1024];
static void wh_see(const char *what, size_t size) {
    size_t i = 0;
    while (wh_seen[i].what != nullptr && strcmp(wh_seen[i].what, what) != 0)
        if (++i == 1024) wh_stop("too many kinds of work");
    wh_seen[i].what = what;
    wh_seen[i].times++;
    wh_seen[i].size += size;
}
[[maybe_unused]] static void wh_phase(const char *name) {
    for (size_t i = 0; i < 1024 && wh_seen[i].what != nullptr; i++)
        fprintf(stderr, "%s\t%s\t%llu\t%llu\n", name, wh_seen[i].what, wh_seen[i].times, wh_seen[i].size);
    memset(wh_seen, 0, sizeof wh_seen);
}
#define WH_SEE(what, size) wh_see(what, size)
#define WH_PHASE(name) wh_phase(name)
#else
#define WH_SEE(what, size) ((void)0)
#define WH_PHASE(name) ((void)0)
#endif

// Zeroed. Small pieces come from a larger one.
#ifdef WHEEL_APP
typedef struct { Wheel_Allocator *from; char *next; size_t left, piece; } wh_memory;
static thread_local wh_memory wh_here;
static void *wh_alloc(size_t size) {
    enum { FIRST = 1 << 12, PIECE = 1 << 20, ALIGN = 16 };
    WH_SEE("allocate", size);
    if (size > PIECE / 4) return memset(Wheel_Allocator__alloc(wh_here.from, 1, size), 0, size);
    size = (size + ALIGN - 1) / ALIGN * ALIGN;
    if (size > wh_here.left) {
        size_t piece = wh_here.piece == 0 ? FIRST : wh_here.piece < PIECE ? 2 * wh_here.piece : PIECE;
        while (piece < size) piece *= 2;
        wh_here.next = memset(Wheel_Allocator__alloc(wh_here.from, 1, piece), 0, piece);
        wh_here.left = wh_here.piece = piece;
    }
    void *p = wh_here.next;
    wh_here.next += size;
    wh_here.left -= size;
    return p;
}
#else
static void *wh_alloc(size_t size) {
    static char *next;
    static size_t left;
    enum { PIECE = 1 << 20, ALIGN = 16 };
    WH_SEE("allocate", size);
    if (size > PIECE / 4) {
        void *p = calloc(1, size);
        if (p == nullptr) wh_stop("out of memory");
        return p;
    }
    size = (size + ALIGN - 1) / ALIGN * ALIGN;
    if (size > left) {
        next = calloc(1, PIECE);
        if (next == nullptr) wh_stop("out of memory");
        left = PIECE;
    }
    void *p = next;
    next += size;
    left -= size;
    return p;
}
#endif

static wh_big *wh_new(size_t len) {
    size_t size;
    if (ckd_mul(&size, len, sizeof(uint32_t)) || ckd_add(&size, size, sizeof(wh_big))) wh_stop("out of memory");
    wh_big *b = wh_alloc(size);
    b->len = len;
    return b;
}

static inline wh_int wh_small(int64_t n) { return (wh_int){ .small = n }; }

static wh_int wh_normal(wh_big *b) {
    while (b->len > 0 && b->limb[b->len - 1] == 0) b->len--;
    // Built up as a negative number, because INT64_MIN has no positive one.
    int64_t n = 0;
    bool fits = b->len <= 3;
    for (size_t i = b->len; fits && i-- > 0;)
        fits = !ckd_mul(&n, n, (int64_t)WH_BASE) && !ckd_sub(&n, n, (int64_t)b->limb[i]);
    if (fits && !b->negative) fits = !ckd_sub(&n, (int64_t)0, n);
    return fits ? wh_small(n) : (wh_int){ .big = b };
}

static const wh_big *wh_widen(wh_int a) {
    if (a.big != nullptr) return a.big;
    wh_big *b = wh_new(3);
    b->negative = a.small < 0;
    uint64_t m = b->negative ? 0 - (uint64_t)a.small : (uint64_t)a.small;
    for (size_t i = 0; i < 3; i++, m /= WH_BASE) b->limb[i] = (uint32_t)(m % WH_BASE);
    while (b->len > 0 && b->limb[b->len - 1] == 0) b->len--;
    return b;
}

static int wh_compare_size(const wh_big *a, const wh_big *b) {
    if (a->len != b->len) return a->len < b->len ? -1 : 1;
    for (size_t i = a->len; i-- > 0;)
        if (a->limb[i] != b->limb[i]) return a->limb[i] < b->limb[i] ? -1 : 1;
    return 0;
}

[[maybe_unused]] static int wh_compare(wh_int a, wh_int b) {
    if (a.big == nullptr && b.big == nullptr) return (a.small > b.small) - (a.small < b.small);
    const wh_big *x = wh_widen(a), *y = wh_widen(b);
    if (x->negative != y->negative) return x->negative ? -1 : 1;
    return x->negative ? -wh_compare_size(x, y) : wh_compare_size(x, y);
}

static wh_int wh_add_big(const wh_big *x, const wh_big *y, bool flip) {
    bool y_negative = y->negative != flip;
    if (x->negative == y_negative) {
        size_t n = x->len > y->len ? x->len : y->len;
        wh_big *r = wh_new(n + 1);
        r->negative = x->negative;
        uint32_t carry = 0;
        for (size_t i = 0; i <= n; i++) {
            uint32_t s = carry + (i < x->len ? x->limb[i] : 0) + (i < y->len ? y->limb[i] : 0);
            carry = s >= WH_BASE;
            r->limb[i] = carry ? s - WH_BASE : s;
        }
        return wh_normal(r);
    }
    bool swap = wh_compare_size(x, y) < 0;
    const wh_big *high = swap ? y : x, *low = swap ? x : y;
    wh_big *r = wh_new(high->len);
    r->negative = swap ? y_negative : x->negative;
    int64_t borrow = 0;
    for (size_t i = 0; i < high->len; i++) {
        int64_t d = (int64_t)high->limb[i] - borrow - (i < low->len ? low->limb[i] : 0);
        borrow = d < 0;
        r->limb[i] = (uint32_t)(borrow ? d + WH_BASE : d);
    }
    return wh_normal(r);
}

[[maybe_unused]] static wh_int wh_add(wh_int a, wh_int b) {
    int64_t n;
    if (a.big == nullptr && b.big == nullptr && !ckd_add(&n, a.small, b.small)) return wh_small(n);
    return wh_add_big(wh_widen(a), wh_widen(b), false);
}

[[maybe_unused]] static wh_int wh_sub(wh_int a, wh_int b) {
    int64_t n;
    if (a.big == nullptr && b.big == nullptr && !ckd_sub(&n, a.small, b.small)) return wh_small(n);
    return wh_add_big(wh_widen(a), wh_widen(b), true);
}

[[maybe_unused]] static wh_int wh_mul(wh_int a, wh_int b) {
    int64_t n;
    if (a.big == nullptr && b.big == nullptr && !ckd_mul(&n, a.small, b.small)) return wh_small(n);
    const wh_big *x = wh_widen(a), *y = wh_widen(b);
    wh_big *r = wh_new(x->len + y->len);
    r->negative = x->negative != y->negative;
    for (size_t i = 0; i < x->len; i++) {
        uint64_t carry = 0;
        for (size_t j = 0; j < y->len || carry > 0; j++) {
            uint64_t s = r->limb[i + j] + carry + (j < y->len ? (uint64_t)x->limb[i] * y->limb[j] : 0);
            r->limb[i + j] = (uint32_t)(s % WH_BASE);
            carry = s / WH_BASE;
        }
    }
    return wh_normal(r);
}

[[maybe_unused]] static bool wh_is_negative(wh_int a) { return a.big != nullptr ? a.big->negative : a.small < 0; }

[[maybe_unused]] static bool wh_is_natural(wh_int a) { return !wh_is_negative(a); }

[[maybe_unused]] static bool wh_is_index(wh_int i, size_t len) {
    return i.big == nullptr && i.small >= 0 && (uint64_t)i.small < len;
}

[[maybe_unused]] static bool wh_equal_int(wh_int a, wh_int b) { return wh_compare(a, b) == 0; }
[[maybe_unused]] static bool wh_equal_bool(bool a, bool b) { return a == b; }
[[maybe_unused]] static bool wh_equal_entity(wh_entity a, wh_entity b) { return a.id == b.id; }
// At least 0: the difference, or 0. It is not taken when it would be less.
[[maybe_unused]] static wh_int wh_less(wh_int a, wh_int b) { return wh_compare(b, a) >= 0 ? wh_small(0) : wh_sub(a, b); }

static inline uint64_t wh_mix(uint64_t h, uint64_t x) {
    h = (h ^ x) * 0x9E3779B97F4A7C15u;
    return h ^ h >> 32;
}
[[maybe_unused]] static uint64_t wh_hash_int(wh_int a) {
    uint64_t h = wh_mix(0, (uint64_t)a.small);
    if (a.big != nullptr)
        for (size_t i = 0; i < a.big->len; i++) h = wh_mix(h, a.big->limb[i]);
    return h;
}
[[maybe_unused]] static uint64_t wh_hash_bool(bool a) { return a; }
[[maybe_unused]] static uint64_t wh_hash_char(wh_char a) { return wh_mix(0, a); }
[[maybe_unused]] static uint64_t wh_hash_entity(wh_entity a) { return wh_mix(0, (uint64_t)a.id); }

[[maybe_unused]] static bool wh_equal_char(wh_char a, wh_char b) { return a == b; }

// "-" and digits. Returns false for anything else.
[[maybe_unused]] static bool wh_read_int(const char *s, wh_int *out) {
    bool negative = *s == '-';
    if (negative) s++;
    size_t n = strlen(s);
    if (n == 0 || strspn(s, "0123456789") != n) return false;
    wh_big *b = wh_new((n + WH_DIGITS - 1) / WH_DIGITS);
    b->negative = negative;
    for (size_t i = 0; i < n; i++) {
        uint32_t *limb = &b->limb[(n - 1 - i) / WH_DIGITS];
        *limb = *limb * 10 + (uint32_t)(s[i] - '0');
    }
    *out = wh_normal(b);
    return true;
}

// The start of *s, after spaces, is the token: go past it.
[[maybe_unused]] static bool wh_token(const char **s, const char *token) {
    const char *p = *s + strspn(*s, " ");
    size_t n = strlen(token);
    if (strncmp(p, token, n) != 0) return false;
    *s = p + n;
    return true;
}

[[maybe_unused]] static bool wh_parse_int(const char **s, wh_int *out) {
    const char *p = *s + strspn(*s, " ");
    size_t n = (*p == '-') + strspn(p + (*p == '-'), "0123456789");
    char *digits = wh_alloc(n + 1);
    memcpy(digits, p, n);
    *s = p + n;
    return wh_read_int(digits, out);
}

[[maybe_unused]] static bool wh_parse_bool(const char **s, bool *out) {
    *out = wh_token(s, "true");
    return *out || wh_token(s, "false");
}

[[maybe_unused]] static bool wh_parse_entity(const char **s, wh_entity *out) {
    wh_int n;
    if (!wh_token(s, "#") || !wh_parse_int(s, &n) || n.big != nullptr) return false;
    *out = (wh_entity){ n.small };
    return true;
}

// All of the argument.
#define WH_READ(N, T) \
    [[maybe_unused]] static bool wh_read_##N(const char *s, T *out) { \
        return wh_parse_##N(&s, out) && s[strspn(s, " ")] == 0; \
    }
WH_READ(entity, wh_entity)

[[maybe_unused]] static wh_int wh_literal(const char *s) {
    wh_int n;
    if (!wh_read_int(s, &n)) wh_stop("bad literal");
    return n;
}

[[maybe_unused]] static bool wh_read_bool(const char *s, bool *out) {
    *out = strcmp(s, "true") == 0;
    return *out || strcmp(s, "false") == 0;
}

[[maybe_unused]] static void wh_print_int(wh_int a) {
    if (a.big == nullptr) {
        printf("%lld", (long long)a.small);
        return;
    }
    printf("%s%u", a.big->negative ? "-" : "", (unsigned)a.big->limb[a.big->len - 1]);
    for (size_t i = a.big->len - 1; i-- > 0;) printf("%09u", (unsigned)a.big->limb[i]);
}

[[maybe_unused]] static void wh_print_bool(bool b) { printf("%s", b ? "true" : "false"); }
[[maybe_unused]] static void wh_print_entity(wh_entity a) { printf("#%lld", (long long)a.id); }
[[maybe_unused]] static void wh_print_char(wh_char c) { printf("Code(%u)", (unsigned)c); }

static void wh_put_char(FILE *f, wh_char c) {
    if (c < 0x80) fputc((int)c, f);
    else if (c < 0x800) fprintf(f, "%c%c", (int)(0xC0 | c >> 6), (int)(0x80 | (c & 63)));
    else if (c < 0x10000) fprintf(f, "%c%c%c", (int)(0xE0 | c >> 12), (int)(0x80 | (c >> 6 & 63)), (int)(0x80 | (c & 63)));
    else fprintf(f, "%c%c%c%c", (int)(0xF0 | c >> 18), (int)(0x80 | (c >> 12 & 63)), (int)(0x80 | (c >> 6 & 63)), (int)(0x80 | (c & 63)));
}

// As it is, for a host.
[[maybe_unused]] static void wh_write_text(FILE *f, const wh_char *s, size_t len) {
    for (size_t i = 0; i < len; i++) wh_put_char(f, s[i]);
}

[[maybe_unused]] static bool wh_print_text(const wh_char *s, size_t len) {
    putchar('"');
    for (size_t i = 0; i < len; i++) {
        wh_char c = s[i];
        const char *plain = "\n\r\t\"\\", *at = c != 0 && c < 128 ? strchr(plain, (int)c) : nullptr;
        if (c == 0) printf("\\0");
        else if (at != nullptr) printf("\\%c", "nrt\"\\"[at - plain]);
        else wh_put_char(stdout, c);
    }
    putchar('"');
    return true;
}

// Room for the items of the type wh_t##N, which are of type T. wh_push adds one. ROOM is wh_room,
// or wh_table, which starts with one.
#define WH_ITEMS(N, T, ROOM) \
    static T *wh_items_##N(size_t used, size_t size, wh_room **room) { \
        size_t bytes; \
        if (ckd_mul(&bytes, size, sizeof(T))) wh_stop("out of memory"); \
        *room = wh_alloc(sizeof(ROOM)); \
        **room = (wh_room){ used, size }; \
        return wh_alloc(bytes); \
    } \
    [[maybe_unused]] static wh_t##N wh_push_##N(wh_t##N a, T x) { \
        if (a.room == nullptr || a.room->used != a.len || a.room->size == a.len) { \
            wh_room *room; \
            T *items = wh_items_##N(a.len, a.len < 8 ? 16 : 2 * a.len, &room); \
            if (a.len > 0) memcpy(items, a.items, a.len * sizeof(T)); \
            a = (wh_t##N){ a.len, items, room }; \
        } \
        ((T *)a.items)[a.len] = x; \
        a.room->used = ++a.len; \
        return a; \
    }

// The functions of a sequence type. Those of its items end in K.
#define WH_SEQ(N, T, K) \
    WH_ITEMS(N, T, wh_room) \
    [[maybe_unused]] static wh_t##N wh_seq_##N(size_t len, const T *from) { \
        wh_room *room; \
        T *items = wh_items_##N(len, len, &room); \
        memcpy(items, from, len * sizeof(T)); \
        return (wh_t##N){ len, items, room }; \
    } \
    [[maybe_unused]] static wh_t##N wh_join_##N(wh_t##N a, wh_t##N b) { \
        if (b.len == 0) return a; \
        if (a.len == 0) return b; \
        size_t len = a.len + b.len; \
        if (a.room == nullptr || a.room->used != a.len || a.room->size < len) { \
            wh_room *room; \
            T *items = wh_items_##N(a.len, len < 8 ? 16 : 2 * len, &room); \
            memcpy(items, a.items, a.len * sizeof(T)); \
            a = (wh_t##N){ a.len, items, room }; \
        } \
        memcpy((T *)a.items + a.len, b.items, b.len * sizeof(T)); \
        a.room->used = len; \
        return (wh_t##N){ len, a.items, a.room }; \
    } \
    [[maybe_unused]] static bool wh_equal_##N(wh_t##N a, wh_t##N b) { \
        if (a.len != b.len) return false; \
        for (size_t i = 0; i < a.len; i++) \
            if (!wh_equal_##K(a.items[i], b.items[i])) return false; \
        return true; \
    } \
    [[maybe_unused]] static void wh_print_##N(wh_t##N a) { \
        if (_Generic((T){ 0 }, wh_char: wh_print_text((const void *)a.items, a.len), default: false)) return; \
        printf("["); \
        for (size_t i = 0; i < a.len; i++) { \
            if (i > 0) printf(", "); \
            wh_print_##K(a.items[i]); \
        } \
        printf("]"); \
    }

// The hash of a sequence, and that of a set or a map, whose items are in any order.
#define WH_HASH_SEQ(N, K) \
    [[maybe_unused]] static uint64_t wh_hash_##N(wh_t##N a) { \
        uint64_t h = wh_mix(0, a.len); \
        for (size_t i = 0; i < a.len; i++) h = wh_mix(h, wh_hash_##K(a.items[i])); \
        return h; \
    }
#define WH_HASH_SET(N, K) \
    [[maybe_unused]] static uint64_t wh_hash_##N(wh_t##N a) { \
        uint64_t h = a.len; \
        for (size_t i = 0; i < a.len; i++) h += wh_mix(1, wh_hash_##K(a.items[i])); \
        return h; \
    }
#define WH_HASH_MAP(N, KK, VK) \
    [[maybe_unused]] static uint64_t wh_hash_##N(wh_t##N a) { \
        uint64_t h = a.len; \
        for (size_t i = 0; i < a.len; i++) h += wh_mix(wh_hash_##KK(a.items[i].key), wh_hash_##VK(a.items[i].value)); \
        return h; \
    }

// The position of the item of the set or the map a whose key is x, or a.len. KEY takes the key
// from an item. A few items are compared one by one.
#define WH_ROW(N, KT, KK, KEY) \
    static void wh_index_##N(wh_t##N a) { \
        wh_table *r = (wh_table *)a.room; \
        if (r->slots == nullptr || r->mask + 1 < 2 * a.len) { \
            size_t size = 32, bytes; \
            while (size < 4 * a.len) size *= 2; \
            if (a.len >= UINT32_MAX || ckd_mul(&bytes, size, sizeof(uint32_t))) wh_stop("out of memory"); \
            r->slots = wh_alloc(bytes); \
            r->mask = size - 1; \
            r->indexed = 0; \
        } \
        WH_SEE("index", a.len - r->indexed); \
        for (; r->indexed < a.len; r->indexed++) { \
            size_t h = wh_hash_##KK(a.items[r->indexed]KEY) & r->mask; \
            while (r->slots[h] != 0) h = (h + 1) & r->mask; \
            r->slots[h] = (uint32_t)r->indexed + 1; \
        } \
    } \
    [[maybe_unused]] static size_t wh_row_##N(wh_t##N a, KT x) { \
        if (a.len <= 8) { \
            size_t i = 0; \
            while (i < a.len && !wh_equal_##KK(a.items[i]KEY, x)) i++; \
            return i; \
        } \
        const wh_table *r = (const wh_table *)a.room; \
        if (r->indexed < a.len) wh_index_##N(a); \
        for (size_t h = wh_hash_##KK(x);; h++) { \
            size_t at = r->slots[h & r->mask]; \
            if (at == 0) return a.len; \
            if (wh_equal_##KK(a.items[at - 1]KEY, x)) return at <= a.len ? at - 1 : a.len; \
        } \
    }
#define WH_ITSELF
#define WH_KEY .key

// A set holds each item once, in an order that has no meaning.
#define WH_SET(N, T, K) \
    WH_ITEMS(N, T, wh_table) \
    WH_ROW(N, T, K, WH_ITSELF) \
    [[maybe_unused]] static bool wh_has_##N(wh_t##N a, T x) { return wh_row_##N(a, x) < a.len; } \
    [[maybe_unused]] static wh_t##N wh_and_##N(wh_t##N a, T x) { return wh_has_##N(a, x) ? a : wh_push_##N(a, x); } \
    [[maybe_unused]] static wh_t##N wh_set_##N(size_t len, const T *from) { \
        wh_t##N a = { .len = 0 }; \
        for (size_t i = 0; i < len; i++) a = wh_and_##N(a, from[i]); \
        return a; \
    } \
    [[maybe_unused]] static wh_t##N wh_union_##N(wh_t##N a, wh_t##N b) { \
        for (size_t i = 0; i < b.len; i++) a = wh_and_##N(a, b.items[i]); \
        return a; \
    } \
    /* The items of a that b has, or those that it does not have. */ \
    [[maybe_unused]] static wh_t##N wh_common_##N(wh_t##N a, wh_t##N b, bool has) { \
        wh_t##N c = { .len = 0 }; \
        for (size_t i = 0; i < a.len; i++) \
            if (wh_has_##N(b, a.items[i]) == has) c = wh_push_##N(c, a.items[i]); \
        return c; \
    } \
    [[maybe_unused]] static wh_t##N wh_differ_##N(wh_t##N a, wh_t##N b) { \
        return wh_union_##N(wh_common_##N(a, b, false), wh_common_##N(b, a, false)); \
    } \
    [[maybe_unused]] static bool wh_within_##N(wh_t##N a, wh_t##N b) { \
        for (size_t i = 0; i < a.len; i++) \
            if (!wh_has_##N(b, a.items[i])) return false; \
        return true; \
    } \
    [[maybe_unused]] static bool wh_equal_##N(wh_t##N a, wh_t##N b) { return a.len == b.len && wh_within_##N(a, b); } \
    [[maybe_unused]] static void wh_print_##N(wh_t##N a) { \
        printf("{"); \
        for (size_t i = 0; i < a.len; i++) { \
            if (i > 0) printf(", "); \
            wh_print_##K(a.items[i]); \
        } \
        printf("}"); \
    }

// The positions of a sequence, from the first.
#define WH_INDICES(N) \
    [[maybe_unused]] static wh_t##N wh_indices_##N(size_t len) { \
        wh_t##N a = { .len = 0 }; \
        for (size_t i = 0; i < len; i++) a = wh_push_##N(a, wh_small((int64_t)i)); \
        return a; \
    }

// A map from KT to VT is its pairs, with each key once. Its keys are the set wh_t##S.
#define WH_MAP(N, KT, KK, VT, VK, S) \
    WH_ITEMS(N, wh_p##N, wh_table) \
    WH_ROW(N, KT, KK, WH_KEY) \
    [[maybe_unused]] static const wh_p##N *wh_find_##N(wh_t##N a, KT key) { \
        size_t i = wh_row_##N(a, key); \
        return i < a.len ? &a.items[i] : nullptr; \
    } \
    /* The place of the value of a key that is there. The storage of a is not used by any other value. */ \
    [[maybe_unused]] static VT *wh_place_##N(wh_t##N a, wh_t##N rows, KT key) { \
        size_t i = wh_row_##N(rows, key); \
        if (i == rows.len) wh_stop("a key that was proved to be in a map is not there"); \
        return &((wh_p##N *)a.items)[i].value; \
    } \
    [[maybe_unused]] static wh_t##N wh_copy_##N(wh_t##N a) { \
        if (a.len == 0) return a; \
        WH_SEE("copy", a.len * sizeof(wh_p##N)); \
        wh_room *room; \
        wh_p##N *items = wh_items_##N(a.len, a.len, &room); \
        memcpy(items, a.items, a.len * sizeof(wh_p##N)); \
        return (wh_t##N){ a.len, items, room }; \
    } \
    [[maybe_unused]] static VT wh_at_##N(wh_t##N a, KT key) { \
        const wh_p##N *p = wh_find_##N(a, key); \
        if (p == nullptr) wh_stop("a key that was proved to be in a map is not there"); \
        return p->value; \
    } \
    /* The key is a new one. */ \
    [[maybe_unused]] static wh_t##N wh_put_##N(wh_t##N a, KT key, VT value) { return wh_push_##N(a, (wh_p##N){ key, value }); } \
    [[maybe_unused]] static wh_t##N wh_over_##N(wh_t##N a, wh_t##N b) { \
        wh_t##N c = { .len = 0 }; \
        WH_SEE("copy", a.len * sizeof(wh_p##N)); \
        for (size_t i = 0; i < a.len; i++) { \
            const wh_p##N *p = wh_find_##N(b, a.items[i].key); \
            c = wh_push_##N(c, p != nullptr ? *p : a.items[i]); \
        } \
        return c; \
    } \
    [[maybe_unused]] static wh_t##S wh_keys_##N(wh_t##N a) { \
        wh_t##S keys = { .len = 0 }; \
        WH_SEE("keys", a.len); \
        for (size_t i = 0; i < a.len; i++) keys = wh_push_##S(keys, a.items[i].key); \
        return keys; \
    } \
    [[maybe_unused]] static bool wh_equal_##N(wh_t##N a, wh_t##N b) { \
        if (a.len != b.len) return false; \
        for (size_t i = 0; i < a.len; i++) { \
            const wh_p##N *p = wh_find_##N(b, a.items[i].key); \
            if (p == nullptr || !wh_equal_##VK(a.items[i].value, p->value)) return false; \
        } \
        return true; \
    } \
    [[maybe_unused]] static void wh_print_##N(wh_t##N a) { \
        printf("{"); \
        for (size_t i = 0; i < a.len; i++) { \
            if (i > 0) printf(", "); \
            wh_print_##KK(a.items[i].key); \
            printf(" ↦ "); \
            wh_print_##VK(a.items[i].value); \
        } \
        printf("}"); \
    }

// One row of the sums by key.
#define WH_TALLY(N) \
    [[maybe_unused]] static wh_t##N wh_tally_##N(wh_t##N a, wh_p##N x) { \
        size_t i = wh_row_##N(a, x.key); \
        if (i == a.len) return wh_push_##N(a, x); \
        wh_int *value = &((wh_p##N *)a.items)[i].value; \
        *value = wh_add(*value, x.value); \
        return a; \
    }

// As they are printed. An item or a key that is there twice is an error.
#define WH_PARSE_SET(N, T, K) \
    [[maybe_unused]] static bool wh_parse_##N(const char **s, wh_t##N *out) { \
        *out = (wh_t##N){ .len = 0 }; \
        if (!wh_token(s, "{")) return false; \
        if (wh_token(s, "}")) return true; \
        do { \
            T x; \
            if (!wh_parse_##K(s, &x) || wh_has_##N(*out, x)) return false; \
            *out = wh_push_##N(*out, x); \
        } while (wh_token(s, ",")); \
        return wh_token(s, "}"); \
    }
#define WH_PARSE_MAP(N, KK, VK) \
    [[maybe_unused]] static bool wh_parse_##N(const char **s, wh_t##N *out) { \
        *out = (wh_t##N){ .len = 0 }; \
        if (!wh_token(s, "{")) return false; \
        if (wh_token(s, "}")) return true; \
        do { \
            wh_p##N x; \
            if (!wh_parse_##KK(s, &x.key) || !wh_token(s, "↦") || !wh_parse_##VK(s, &x.value)) return false; \
            if (wh_find_##N(*out, x.key) != nullptr) return false; \
            *out = wh_push_##N(*out, x); \
        } while (wh_token(s, ",")); \
        return wh_token(s, "}"); \
    }

// The bytes of the file that is named after a '@'. A host makes the same from memory.
#define WH_BYTES(N) \
    typedef wh_t##N wh_bytes; \
    [[maybe_unused]] static wh_bytes wh_bytes_from(const unsigned char *s, size_t len) { \
        wh_room *room; \
        wh_int *items = wh_items_##N(len, len, &room); \
        for (size_t i = 0; i < len; i++) items[i] = wh_small(s[i]); \
        return (wh_bytes){ len, items, room }; \
    } \
    [[maybe_unused]] static bool wh_read_##N(const char *s, wh_t##N *out) { \
        *out = (wh_t##N){ .len = 0 }; \
        FILE *f = *s == '@' ? fopen(s + 1, "rb") : nullptr; \
        if (f == nullptr) return false; \
        for (int c; (c = getc(f)) != EOF;) *out = wh_join_##N(*out, wh_seq_##N(1, (wh_int[]){ wh_small(c) })); \
        bool ok = !ferror(f); \
        fclose(f); \
        return ok; \
    }

// Several files, named by the lines of the file s.
#define WH_FILES(N, M) \
    typedef wh_t##N wh_files; \
    [[maybe_unused]] static wh_files wh_files_and(wh_files all, wh_bytes one) { \
        return wh_join_##N(all, wh_seq_##N(1, &one)); \
    } \
    [[maybe_unused]] static bool wh_read_##N(const char *s, wh_t##N *out) { \
        *out = (wh_t##N){ .len = 0 }; \
        FILE *f = *s == '@' ? fopen(s + 1, "rb") : nullptr; \
        if (f == nullptr) return false; \
        char name[4096] = "@"; \
        size_t len = 1; \
        bool ok = true; \
        for (int c = 0; ok && c != EOF;) { \
            c = getc(f); \
            if (c != '\n' && c != EOF) { \
                ok = c != 0 && len + 1 < sizeof name; \
                if (ok) name[len++] = (char)c; \
                continue; \
            } \
            if (c == EOF && len == 1) break; \
            name[len] = 0; \
            wh_t##M bytes; \
            ok = wh_read_##M(name, &bytes); \
            if (ok) *out = wh_join_##N(*out, wh_seq_##N(1, (wh_t##M[]){ bytes })); \
            len = 1; \
        } \
        ok = ok && !ferror(f); \
        fclose(f); \
        return ok; \
    }
