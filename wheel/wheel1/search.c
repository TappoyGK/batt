
// The part of a program made by 'search' that does not depend on the source. The inputs of the
// function are numbered from 0, each of them once, so that every one has its turn.
// 'wh_try' runs the input with a number, or returns false for one outside the types.
#include <inttypes.h>
#include <setjmp.h>

static bool wh_trying;

// The number tried stands for no value of some type.
static bool wh_nothing;

// The highest number of an individual in the values made so far. The ones born later get higher ones.
static int64_t wh_highest;

// Among the answers of an operation, the individuals from this one down come first, so that a new one is soon tried.
static int64_t wh_around;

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

// 0, 1, -1, 1/2, -1/2, 2, -2, 1/3, ...: a walk down the tree of all fractions, by the bits of the number.
[[maybe_unused]] static wh_ratio wh_rank_ratio(uint64_t n) {
    if (n == 0) return wh_ratio_of(wh_small(0));
    uint64_t at = (n + 1) / 2;
    int64_t top = 1, bottom = 1;
    for (int bit = 62 - __builtin_clzll(at); bit >= 0; bit--) {
        if (at >> bit & 1) top += bottom;
        else bottom += top;
    }
    return (wh_ratio){ wh_small(n % 2 == 1 ? top : -top), wh_small(bottom) };
}

[[maybe_unused]] static wh_char wh_rank_char(uint64_t n) { return (wh_char)(n < 0xD800 ? n : n + 0x800); }

[[maybe_unused]] static wh_entity wh_rank_entity(uint64_t n) {
    int64_t id = (int64_t)(n & INT64_MAX);
    wh_entity a = { .id = id <= wh_around ? wh_around - id : id };
    if (a.id > wh_highest) wh_highest = a.id;
    return a;
}

// The answers of the operations on one path: 'left' is what is left of the number they are chosen by, and
// 'ways' the product of the numbers of answers there were to choose from, or UINT64_MAX if that is no number.
// 'reach' is the largest product so far. Say that all numbers below some s were tried with an input, and that no
// product was above s. Then no path is missing: from the number of such a path, take off the last answer that is not
// the first one, until it is below s. That path was tried, and its product is above the number of the missing one.
static struct { uint64_t left, ways, reach; } wh_path;
[[maybe_unused]] static jmp_buf wh_refused;

// The number of the answer to a request with 'count' answers, or without an end if 0.
[[maybe_unused]] static uint64_t wh_choose(uint64_t count) {
    uint64_t n = wh_path.left;
    if (count == 0) {
        wh_path.left = wh_share(n, 2, 1);
        wh_path.ways = UINT64_MAX;
        return wh_share(n, 2, 0);
    }
    wh_path.left = n / count;
    if (__builtin_mul_overflow(wh_path.ways, count, &wh_path.ways)) wh_path.ways = UINT64_MAX;
    return n % count;
}

// A function chosen by the search. What it answers is chosen when it is called, and 'fit' tells if its type allows that.
typedef struct { void (*run)(void); const void *env; } wh_fit;
typedef struct wh_function {
    wh_env env;
    struct wh_function *before;
    uint64_t number;
    wh_fit fit;
    bool bound, absent, failing, acts, limited;
} wh_function;
static wh_function *wh_functions;
[[maybe_unused]] static void *wh_function_new(size_t size) {
    wh_function *f = wh_alloc(size);
    *f = (wh_function){ .env = { size, nullptr }, .before = wh_functions, .number = wh_functions == nullptr ? 0 : wh_functions->number + 1 };
    return wh_functions = f;
}
static wh_function *wh_function_at(const void *env) {
    wh_function *f = wh_functions;
    while (f != nullptr && f != env) f = f->before;
    return f;
}
// The first type a function is received as is the one it was chosen for. Others are functions of the program.
[[maybe_unused]] static bool wh_binds(const void *env, wh_fit fit, bool absent, bool failing, bool acts, bool limited) {
    wh_function *f = wh_function_at(env);
    if (f == nullptr || f->bound) return true;
    f->fit = fit, f->bound = true, f->absent = absent, f->failing = failing, f->acts = acts, f->limited = limited;
    return true;
}
[[maybe_unused]] static void wh_say_function(const void *env) {
    const wh_function *f = wh_function_at(env);
    if (f == nullptr) printf("fn");
    else printf("fn%" PRIu64, f->number);
}

typedef enum { WH_CHECKED, WH_EXCLUDED, WH_REPEATED } wh_tried;

static void wh_begin(void) {
    wh_nothing = false;
    wh_highest = 0;
    wh_around = 0;
    wh_path.left = 0;
    wh_path.ways = 1;
    wh_functions = nullptr;
}
[[maybe_unused]] static void wh_gather(void) { wh_gathers = true, wh_release(); }

// A path that did not use all of its number was already taken with a lower one.
static wh_tried wh_ended(bool allowed) {
    wh_trying = false;
    if (wh_path.reach < wh_path.ways) wh_path.reach = wh_path.ways;
    return wh_path.left != 0 ? WH_REPEATED : allowed ? WH_CHECKED : WH_EXCLUDED;
}

// What the entities of the function are here: marks that only tell them apart.
[[maybe_unused]] static char wh_marks[256];
[[maybe_unused]] static void *wh_lent(int i) { return &wh_marks[i]; }

// The path to a violation runs again to tell its operations.
static bool wh_telling;
[[maybe_unused]] static void wh_say_call(const char *name) { printf("call %s\n", name); }
[[maybe_unused]] static void wh_say_lent(const void *a) { printf("on %d\n", (int)((const char *)a - wh_marks)); }

// Whether a function with a condition on its answers has one for every argument is not known. It is only asked for some.
[[maybe_unused]] static void wh_say_answer(wh_function *f) {
    if (f->limited) printf("assumed fn%" PRIu64 " answers all arguments\n", f->number), f->limited = false;
    printf("call fn%" PRIu64 "\n", f->number);
}

typedef struct { bool finite, large; uint64_t size; } wh_domain;
#define WH_ENDLESS (wh_domain){ .finite = false }
#define WH_LARGE (wh_domain){ .finite = true, .large = true }
#define WH_FINITE(n) (wh_domain){ .finite = true, .size = n }

static struct { uint64_t at, checked, excluded, repeated; } wh_done;

static void wh_report(const char *status) {
    printf("%s %" PRIu64 " %" PRIu64 " %" PRIu64 " %" PRIu64 " %" PRIu64 "\n",
        status, wh_done.at, wh_done.checked, wh_done.excluded, wh_done.repeated, wh_path.reach);
}

static void wh_show(uint64_t n);
static wh_tried wh_try(uint64_t n);

// Ends the program with the input that is being tried.
[[noreturn]] static void wh_tell(const char *status) {
    if (!wh_telling) {
        wh_report(status);
        wh_around = 0;
        wh_show(wh_done.at);
        wh_telling = true;
        wh_try(wh_done.at);
    }
    fflush(stdout);
    exit(1);
}

[[maybe_unused]] static void wh_found(const char *what, const char *file, long long byte) {
    if (!wh_telling) printf("violation %s %s %lld\n", what, file, byte);
    if (wh_trying) wh_tell("counterexample");
}

// No answer to a request fits the declaration of the operation.
[[noreturn, maybe_unused]] static void wh_unanswered(void) { wh_tell("unanswered"); }

static uint64_t wh_number(const char *s) {
    char *end;
    errno = 0;
    uint64_t n = strtoull(s, &end, 10);
    if (errno != 0 || *s < '0' || *s > '9' || *end != 0) wh_stop("not a number");
    return n;
}

#define WH_SEARCH(DOMAIN) \
    int main(int argc, char **argv) { \
        if (argc != 4 && argc != 5) wh_stop("usage: <first> <inputs> <candidates> [<reach>]"); \
        wh_domain all = DOMAIN; \
        uint64_t inputs = wh_number(argv[2]), candidates = wh_number(argv[3]); \
        wh_done.at = wh_number(argv[1]); \
        wh_path.reach = argc == 5 ? wh_number(argv[4]) : wh_done.at == 0 ? 1 : UINT64_MAX; \
        wh_broken = wh_found; \
        for (uint64_t tried = 0;; tried++, wh_done.at++) { \
            if (all.finite && !all.large && (all.size == 0 || wh_done.at / all.size >= wh_path.reach)) return wh_report("exhaustive"), 0; \
            if (wh_done.checked == inputs || tried == candidates || wh_done.at == UINT64_MAX) break; \
            switch (wh_try(wh_done.at)) { \
                case WH_CHECKED: wh_done.checked++; break; \
                case WH_EXCLUDED: wh_done.excluded++; break; \
                case WH_REPEATED: wh_done.repeated++; break; \
            } \
        } \
        return wh_report(all.finite && wh_path.reach < UINT64_MAX ? "incomplete" : "sampled"), 0; \
    }
