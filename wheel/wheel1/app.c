
// The part of a program made by 'app' that does not depend on the source. Between the program and C, a
// text is UTF-8; inside, it is a sequence of characters.

// Every call of an entry has memory of its own, which is gone when it returns.
[[maybe_unused]] static wh_memory wh_enter(void) {
    wh_memory before = wh_here;
    wh_here = (wh_memory){ .from = Wheel_Allocator__create() };
    return before;
}

[[maybe_unused]] static void wh_leave(wh_memory before) {
    Wheel_Allocator__destroy(wh_here.from);
    wh_here = before;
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
[[maybe_unused]] static wh_int wh_in_int(Wheel_Int a) {
    if (a.large == nullptr) return a.small >= WH_LEAST ? wh_small(a.small) : wh_sub(wh_small(WH_LEAST), wh_small(WH_LEAST - a.small));
    wh_big *b = wh_new(a.large->len);
    b->negative = a.large->negative;
    for (size_t i = 0; i < b->len; i++) {
        if (a.large->digits[i] >= WH_BASE) wh_stop("a number from C has a digit that is too large");
        b->limb[i] = a.large->digits[i];
    }
    return wh_normal(b);
}

[[maybe_unused]] static wh_int wh_in_natural(Wheel_Int a) {
    wh_int n = wh_in_int(a);
    if (!wh_is_natural(n)) wh_stop("a number from C is negative, but it is declared as ℕ");
    return n;
}

[[maybe_unused]] static Wheel_Int wh_out_int(wh_int a) {
    if (!wh_is_big(a)) return (Wheel_Int){ .small = a.small };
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
#endif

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
        size_t len = wh_decode(a, nullptr); \
        wh_room *room; \
        wh_char *items = wh_items_##N(len, len, &room); \
        wh_decode(a, items); \
        return (wh_t##N){ len, items, room }; \
    } \
    [[maybe_unused]] static Wheel_Text wh_out_##N(wh_t##N a) { return wh_encode(a.items, a.len); }
