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

[[noreturn]] static void wh_stop(const char *message) {
    fflush(stdout);
    fprintf(stderr, "%s\n", message);
    exit(4);
}

[[noreturn, maybe_unused]] static void wh_violation(const char *what, const char *file, long long byte) {
    printf("violation %s %s %lld\n", what, file, byte);
    fflush(stdout);
    exit(1);
}

static wh_big *wh_new(size_t len) {
    size_t size;
    if (ckd_mul(&size, len, sizeof(uint32_t)) || ckd_add(&size, size, sizeof(wh_big))) wh_stop("out of memory");
    wh_big *b = calloc(1, size);
    if (b == nullptr) wh_stop("out of memory");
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
