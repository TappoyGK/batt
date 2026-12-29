
// The part of a program made by 'app' that does not depend on the source. Between the program and C, a
// text is UTF-8; inside, it is a sequence of characters.

// Every call of an entry has memory of its own, which is gone when it returns.
[[maybe_unused]] static wh_memory wh_enter(void) {
    wh_memory before = wh_here;
    wh_here = (wh_memory){};
    return before;
}

[[maybe_unused]] static void wh_leave(wh_memory before) {
    if (wh_here.lent != nullptr) Wheel_Allocator__destroy(wh_here.lent);
    wh_release();
    wh_here = before;
}

// The memory for what an operation gives. It is gone when that has been copied.
[[maybe_unused]] static Wheel_Allocator *wh_own(void) {
    if (wh_here.lent == nullptr) wh_here.lent = Wheel_Allocator__create();
    return wh_here.lent;
}
[[maybe_unused]] static void wh_taken(void) {
    if (wh_here.lent == nullptr) return;
    Wheel_Allocator__destroy(wh_here.lent);
    wh_here.lent = nullptr;
}

// What a call gives is made in the memory of its caller, in small pieces.
[[maybe_unused]] static wh_memory wh_give(Wheel_Allocator *to) {
    wh_memory own = wh_here;
    wh_here = (wh_memory){ .from = to, .piece = 64 };
    return own;
}

[[maybe_unused]] static void *wh_many(size_t count, size_t size) {
    size_t bytes;
    if (ckd_mul(&bytes, count, size)) wh_stop("out of memory");
    return wh_raw(bytes);
}

#if __has_include("numbers.h")
#include "numbers.h"
[[gnu::noinline]] static wh_int wh_in_big(Wheel_Int a) {
    if (a.large == nullptr) return wh_sub(wh_small(WH_LEAST), wh_small(WH_LEAST - a.small));
    if (a.large->len > 0 && a.large->digits == nullptr) wh_stop("a number from C has no digits");
    wh_big *b = wh_new(a.large->len);
    b->negative = a.large->negative;
    for (size_t i = 0; i < b->len; i++) {
        if (a.large->digits[i] >= WH_BASE) wh_stop("a number from C has a digit that is too large");
        b->limb[i] = a.large->digits[i];
    }
    return wh_normal(b);
}

[[maybe_unused]] static inline wh_int wh_in_int(Wheel_Int a) {
    return a.large == nullptr && a.small >= WH_LEAST ? wh_small(a.small) : wh_in_big(a);
}

[[maybe_unused]] static inline wh_int wh_in_word(int64_t a) { return wh_in_int((Wheel_Int){ .small = a }); }

[[maybe_unused]] static wh_int wh_in_natural(Wheel_Int a) {
    wh_int n = wh_in_int(a);
    if (!wh_is_natural(n)) wh_stop("a number from C is negative, but it is declared as ℕ");
    return n;
}

[[gnu::noinline]] static Wheel_Int wh_out_big(wh_int a) {
    const wh_big *b = wh_big_of(a);
    int64_t n = 0;
    bool fits = b->len <= 3;
    for (size_t i = b->len; fits && i-- > 0;)
        fits = !ckd_mul(&n, n, (int64_t)WH_BASE) && !ckd_sub(&n, n, (int64_t)b->limb[i]);
    if (fits && !b->negative) fits = !ckd_sub(&n, (int64_t)0, n);
    if (fits) return (Wheel_Int){ .small = n };
    uint32_t *digits = wh_many(b->len, sizeof *digits);
    memcpy(digits, b->limb, b->len * sizeof *digits);
    Wheel_Digits *large = wh_raw(sizeof *large);
    *large = (Wheel_Digits){ b->negative, b->len, digits };
    return (Wheel_Int){ .large = large };
}
[[maybe_unused]] static inline Wheel_Int wh_out_int(wh_int a) { return wh_is_big(a) ? wh_out_big(a) : (Wheel_Int){ .small = a.small }; }

[[maybe_unused]] static wh_ratio wh_in_ratio(Wheel_Rational a) {
    const wh_int top = wh_in_int(a.numerator), bottom = wh_in_int(a.denominator);
    if (wh_equal_int(bottom, wh_small(0))) wh_stop("a rational number from C has a denominator of zero");
    return wh_ratio_from(top, bottom);
}
[[maybe_unused]] static Wheel_Rational wh_out_ratio(wh_ratio a) { return (Wheel_Rational){ wh_out_int(a.top), wh_out_int(a.bottom) }; }

[[maybe_unused]] static wh_char wh_in_char(uint32_t a) {
    if (a > 0x10FFFF || (a >= 0xD800 && a < 0xE000)) wh_stop("a character from C is not a Unicode scalar value");
    return a;
}
[[maybe_unused]] static uint32_t wh_out_char(wh_char a) { return a; }

[[maybe_unused]] static wh_entity wh_in_being(uint64_t a) {
    if (a == 0 || a > (uint64_t)wh_last_born) wh_stop("an individual from C was never given to it");
    return (wh_entity){ (int64_t)a };
}

// The numbers of a sequence. A block of them is carried at once, and again one by one if some do not fit in a word.
enum { WH_BLOCK = 64 };
[[maybe_unused]] static void wh_in_ints(wh_int *items, const Wheel_Int *a, size_t len, bool natural) {
    const int64_t least = natural ? 0 : WH_LEAST;
    for (size_t i = 0; i < len;) {
        const size_t start = i, end = len - i < WH_BLOCK ? len : i + WH_BLOCK;
        bool odd = false;
        for (; i < end; i++) {
            odd |= (a[i].large != nullptr) | (a[i].small < least);
            items[i] = wh_small(a[i].small);
        }
        for (size_t k = start; odd && k < end; k++) items[k] = natural ? wh_in_natural(a[k]) : wh_in_int(a[k]);
    }
}
[[maybe_unused]] static void wh_out_ints(Wheel_Int *items, const wh_int *a, size_t len) {
    for (size_t i = 0; i < len;) {
        const size_t start = i, end = len - i < WH_BLOCK ? len : i + WH_BLOCK;
        bool odd = false;
        for (; i < end; i++) {
            odd |= wh_is_big(a[i]);
            items[i] = (Wheel_Int){ .small = a[i].small };
        }
        for (size_t k = start; odd && k < end; k++) items[k] = wh_out_int(a[k]);
    }
}
// Numbers with declared bounds, which have a C type of their own.
#define WH_OUTSIDE(n, low, high) ((n) < (int64_t)(low) || (n) > (int64_t)(high))
[[maybe_unused, noreturn, gnu::cold, gnu::noinline]] static void wh_outside(void) { wh_stop("a number from C is outside the bounds it is declared with"); }
#define WH_IN_RANGED(to, a, low, high) \
    do { \
        bool odd = false; \
        for (size_t i = 0; i < a.len; i++) { \
            const int64_t n = a.items[i]; \
            odd |= (n < (int64_t)(low)) | (n > (int64_t)(high)); \
            to[i] = wh_small(n); \
        } \
        if (odd) wh_outside(); \
    } while (false);
#define WH_OUT_PLACED_RANGED(to, a) \
    do { \
        bool odd = false; \
        for (size_t i = 0; i < a.len; i++) { \
            odd |= a.items[i].key.small != (int64_t)i; \
            to[i] = (typeof(*to))a.items[i].value.small; \
        } \
        for (size_t i = 0; odd && i < a.len; i++) { \
            if (!wh_is_index(a.items[i].key, a.len)) wh_stop("a result for C has a key that is no position"); \
            to[a.items[i].key.small] = (typeof(*to))a.items[i].value.small; \
        } \
    } while (false);

// Those of a map whose keys are the positions, which are in order as a rule.
#define WH_OUT_PLACED(items, a) \
    for (size_t i = 0; i < a.len;) { \
        const size_t end = a.len - i < WH_BLOCK ? a.len : i + WH_BLOCK; \
        bool odd = false; \
        for (; i < end; i++) { \
            odd |= wh_is_big(a.items[i].value) | (a.items[i].key.small != (int64_t)i); \
            items[i] = (Wheel_Int){ .small = a.items[i].value.small }; \
        } \
        if (!odd) continue; \
        /* A key can be anywhere, so all of them are done again. */ \
        for (size_t k = 0; k < a.len; k++) { \
            if (!wh_is_index(a.items[k].key, a.len)) wh_stop("a result for C has a key that is no position"); \
            items[a.items[k].key.small] = wh_out_int(a.items[k].value); \
        } \
        break; \
    }
#endif

#define WH_ITEMS_FROM_C(a) if ((a).len > 0 && (a).items == nullptr) wh_stop("a value from C has no items, but it is not empty")

// Values that can hold values of their own type are pointers in C. The way down to one is followed until it comes
// back to where it was: a mark is left at the depths 1, 2, 4 and so on, and a way that never ends meets it.
typedef struct { const void *at; int type; size_t depth, next; } wh_way;
static thread_local wh_way wh_down;
[[maybe_unused]] static wh_way wh_step(const void *at, int type) {
    const wh_way before = wh_down;
    if (at == nullptr) wh_stop("a value from C has no part where there must be one");
    if (wh_down.at == at && wh_down.type == type) wh_stop("a value from C is a part of itself");
    if (++wh_down.depth > wh_down.next) wh_down = (wh_way){ at, type, wh_down.depth, 2 * wh_down.depth };
    return before;
}
#define WH_DEEP(N, T, V) \
    [[maybe_unused]] static V wh_in_p##N(const T *a) { \
        const wh_way before = wh_step(a, N); \
        const V value = wh_in_b##N(*a); \
        wh_down = before; \
        return value; \
    } \
    [[maybe_unused]] static const T *wh_out_p##N(V a) { \
        T *to = wh_raw(sizeof *to); \
        *to = wh_out_b##N(a); \
        return to; \
    }

// A copy with nothing in common with the value, for what outlives a call. C can hold it for as long as it
// likes, and give it to several calls at a time.
[[maybe_unused]] static bool wh_clone_bool(bool a) { return a; }
[[maybe_unused]] static wh_char wh_clone_char(wh_char a) { return a; }
[[maybe_unused]] static wh_entity wh_clone_entity(wh_entity a) { return a; }
[[maybe_unused]] static wh_int wh_clone_int(wh_int a) {
    if (!wh_is_big(a)) return a;
    const wh_big *from = wh_big_of(a);
    wh_big *b = wh_new(from->len);
    b->negative = from->negative;
    memcpy(b->limb, from->limb, b->len * sizeof *b->limb);
    return wh_normal(b);
}
[[maybe_unused]] static wh_ratio wh_clone_ratio(wh_ratio a) { return (wh_ratio){ wh_clone_int(a.top), wh_clone_int(a.bottom) }; }

// Of a sequence or a set.
#define WH_CLONE(N, T, K) \
    static wh_t##N wh_clone_##N(wh_t##N a) { \
        if (a.len == 0) return (wh_t##N){ .len = 0 }; \
        wh_room *room; \
        T *items = wh_items_##N(a.len, a.len, &room); \
        for (size_t i = 0; i < a.len; i++) items[i] = wh_clone_##K(a.items[i]); \
        return (wh_t##N){ a.len, items, room }; \
    }
#define WH_CLONE_MAP(N, KK, VK) \
    static wh_t##N wh_clone_##N(wh_t##N a) { \
        if (a.len == 0) return (wh_t##N){ .len = 0 }; \
        wh_room *room; \
        wh_p##N *items = wh_items_##N(a.len, a.len, &room); \
        for (size_t i = 0; i < a.len; i++) items[i] = (wh_p##N){ wh_clone_##KK(a.items[i].key), wh_clone_##VK(a.items[i].value) }; \
        return (wh_t##N){ a.len, items, room }; \
    }

// The number of characters. A text from C that is not UTF-8 breaks the rules of the boundary.
[[maybe_unused]] static size_t wh_decode(Wheel_Text a, wh_char *out) {
    static const wh_char least[] = { 0, 0x80, 0x800, 0x10000 };
    size_t len = 0;
    for (size_t i = 0; i < a.bytes; len++) {
        wh_char c = a.data[i++];
        size_t more = c < 0x80 ? 0 : c < 0xC0 ? 4 : c < 0xE0 ? 1 : c < 0xF0 ? 2 : c < 0xF8 ? 3 : 4;
        if (more == 4 || a.bytes - i < more) wh_stop("a text from C is not UTF-8");
        if (more > 0) c &= 0x3Fu >> more;
        for (size_t k = 0; k < more; k++) {
            if ((a.data[i] & 0xC0) != 0x80) wh_stop("a text from C is not UTF-8");
            c = c << 6 | (a.data[i++] & 0x3F);
        }
        if (c < least[more] || c > 0x10FFFF || (c >= 0xD800 && c < 0xE000)) wh_stop("a text from C is not UTF-8");
        if (out != nullptr) out[len] = c;
    }
    return len;
}

[[maybe_unused]] static Wheel_Text wh_encode(const wh_char *s, size_t len) {
    size_t bytes = 0;
    for (size_t i = 0; i < len; i++) bytes += s[i] < 0x80 ? 1 : s[i] < 0x800 ? 2 : s[i] < 0x10000 ? 3 : 4;
    unsigned char *data = wh_raw(bytes), *p = data;
    for (size_t i = 0; i < len; i++) {
        wh_char c = s[i];
        int more = c < 0x80 ? 0 : c < 0x800 ? 1 : c < 0x10000 ? 2 : 3;
        *p++ = (unsigned char)(more == 0 ? c : (0xFF00u >> (more + 1) & 0xFF) | c >> 6 * more);
        while (more-- > 0) *p++ = (unsigned char)(0x80 | (c >> 6 * more & 0x3F));
    }
    return (Wheel_Text){ bytes, data };
}

#define WH_CARRY_TEXT(N) \
    [[maybe_unused]] static wh_t##N wh_in_##N(Wheel_Text a) { \
        if (a.bytes > 0 && a.data == nullptr) wh_stop("a text from C has no bytes, but it is not empty"); \
        size_t len = wh_decode(a, nullptr); \
        wh_room *room; \
        wh_char *items = wh_items_##N(len, len, &room); \
        wh_decode(a, items); \
        return (wh_t##N){ len, items, room }; \
    } \
    [[maybe_unused]] static Wheel_Text wh_out_##N(wh_t##N a) { return wh_encode(a.items, a.len); }
