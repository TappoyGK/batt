
// The part of a program made by 'search' that does not depend on the source. The inputs of the
// function are numbered from 0, each of them once, so that every one has its turn.
// 'wh_try' runs the input with a number, or returns false for one outside the types.
#include <inttypes.h>

static bool wh_trying;

// Every count-th bit of n, from the one at 'from'. For from = 0, ..., count - 1 together, these take
// every row of numbers once.
[[maybe_unused]] static uint64_t wh_share(uint64_t n, int count, int from) {
    uint64_t out = 0;
    for (int i = from, to = 0; i < 64; i += count, to++) out |= (n >> i & 1) << to;
    return out;
}

[[maybe_unused]] static bool wh_rank_bool(uint64_t n) { return n != 0; }

// 0, 1, -1, 2, -2, ...
[[maybe_unused]] static wh_int wh_rank_int(uint64_t n) {
    int64_t half = (int64_t)(n / 2);
    return n % 2 == 1 ? wh_add(wh_small(half), wh_small(1)) : wh_small(-half);
}

[[maybe_unused]] static wh_char wh_rank_char(uint64_t n) { return (wh_char)(n < 0xD800 ? n : n + 0x800); }

[[maybe_unused]] static wh_entity wh_rank_entity(uint64_t n) { return (wh_entity){ .id = (int64_t)(n & INT64_MAX) }; }

typedef struct { bool finite, large; uint64_t size; } wh_domain;
#define WH_ENDLESS (wh_domain){ .finite = false }
#define WH_LARGE (wh_domain){ .finite = true, .large = true }
#define WH_FINITE(n) (wh_domain){ .finite = true, .size = n }

static struct { uint64_t at, checked, excluded; } wh_done;

static void wh_report(const char *status) {
    printf("%s %" PRIu64 " %" PRIu64 " %" PRIu64 "\n", status, wh_done.at, wh_done.checked, wh_done.excluded);
}

static uint64_t wh_number(const char *s) {
    char *end;
    errno = 0;
    uint64_t n = strtoull(s, &end, 10);
    if (errno != 0 || *s < '0' || *s > '9' || *end != 0) wh_stop("not a number");
    return n;
}

#define WH_SEARCH(DOMAIN) \
    static void wh_found(void) { \
        if (!wh_trying) return; \
        wh_report("counterexample"); \
        wh_show(wh_done.at); \
    } \
    int main(int argc, char **argv) { \
        if (argc != 4) wh_stop("usage: <first> <inputs> <candidates>"); \
        wh_domain all = DOMAIN; \
        uint64_t inputs = wh_number(argv[2]), candidates = wh_number(argv[3]); \
        wh_done.at = wh_number(argv[1]); \
        wh_broken = wh_found; \
        for (uint64_t tried = 0;; tried++, wh_done.at++) { \
            if (all.finite && !all.large && wh_done.at >= all.size) return wh_report("exhaustive"), 0; \
            if (wh_done.checked == inputs || tried == candidates || wh_done.at == UINT64_MAX) break; \
            if (wh_try(wh_done.at)) wh_done.checked++; \
            else wh_done.excluded++; \
        } \
        return wh_report(all.finite ? "incomplete" : "sampled"), 0; \
    }
