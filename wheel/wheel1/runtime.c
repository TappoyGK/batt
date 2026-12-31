// The part of every generated program that does not depend on the source.
#include <ctype.h>
#include <errno.h>
#include <stdckdint.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// The conditions are those of the source, where 'p = p' is nothing to warn about, and
// every one is in parentheses.
#pragma clang diagnostic ignored "-Wtautological-compare"
#pragma clang diagnostic ignored "-Wparentheses-equality"

// A program in several files has one of each variable, in the file with 'main'. The others have WHEEL_PART.
#ifdef WHEEL_PARTS
#ifdef WHEEL_PART
#define WH_STATE extern
#else
#define WH_STATE
#endif
#else
#define WH_STATE static
#endif

// An integer without bounds, in one word. From WH_LEAST up, 'small' is the number itself. The words
// below that are the addresses of the numbers that do not fit, so equal numbers that fit have one form.
// Nothing is freed on its own: values are immutable and shared, and the program is short-lived.
enum { WH_BASE = 1000000000, WH_DIGITS = 9 };
#define WH_LEAST (INT64_MIN + ((int64_t)1 << 48))

typedef struct {
    bool negative;
    size_t len;
    uint32_t limb[]; // the lowest first, without zeros at the high end
} wh_big;

typedef struct { int64_t small; } wh_int;

// A rational number: without a common divisor, and 'bottom' is positive. Equal numbers have one form.
typedef struct { wh_int top, bottom; } wh_ratio;

typedef struct { bool failed, defined; wh_int value; } wh_exit_int;
typedef struct { bool failed, defined; wh_ratio value; } wh_exit_ratio;
typedef struct { bool failed, defined; bool value; } wh_exit_bool;

typedef uint32_t wh_char;
typedef struct { bool failed, defined; wh_char value; } wh_exit_char;

// An individual of a kind declared with 'entity'. The number only tells them apart.
typedef struct { int64_t id; } wh_entity;

// Numbers go up, so an individual is born after a point in time if its number is higher than the last one then.
// All threads take their numbers from here.
[[maybe_unused]] WH_STATE _Atomic int64_t wh_last_born;
typedef struct { bool failed, defined; wh_entity value; } wh_exit_entity;
[[maybe_unused]] static wh_entity wh_bear(void) { return (wh_entity){ ++wh_last_born }; }

// Room for the items of a sequence. Sequences that start with the same items share it: the
// one that uses all that is in use can grow in place, unseen by the others.
// 'at' is the number of the piece of memory that was in use when it was last written to, or WH_LAST until all of the
// items are there: what they point to can be newer than the room.
typedef struct { size_t used; uint64_t size : 36, at : 28; } wh_room;

// That of a set or a map, which finds its items by 'slots', a table of the first 'indexed' items
// that is made when it is first needed. A slot is a position from 1, or 0. All of the items differ.
// The keys of the first 'run' items are numbers or individuals that count up by one, so that a key
// tells its position. The keys of the first 'likes' items of a map are those of the set that starts
// at 'like', in the same order. None of the first 'leasts' values of a map is less than 'least'.
typedef struct { wh_room room; size_t indexed, mask; uint32_t *slots; size_t run; const void *like; size_t likes; int64_t least; size_t leasts; } wh_table;

// With WHEEL_APP, the program is called by a platform written in C: what it has to say goes to stderr,
// and its memory is that of the call.
#ifdef WHEEL_APP
#include "platform.h"

// The transaction this thread is in, if 'wh_undo' is set. A program that stops asks for it to be rolled back.
WH_STATE thread_local void *wh_live;
WH_STATE thread_local void (*wh_undo)(void *);

[[noreturn]] static void wh_abandon(void) {
    void (*undo)(void *) = wh_undo;
    wh_undo = nullptr;
    if (undo != nullptr) undo(wh_live);
    abort();
}
[[noreturn]] static void wh_stop(const char *message) {
    fprintf(stderr, "%s\n", message);
    wh_abandon();
}
[[noreturn, maybe_unused]] static void wh_violation(const char *what, const char *file, long long byte) {
    fprintf(stderr, "violation %s %s %lld\n", what, file, byte);
    wh_abandon();
}
[[maybe_unused]] static void wh_ended(bool confirmed, const char *message) {
    if (!confirmed) wh_stop(message);
}
#else
[[noreturn]] static void wh_stop(const char *message) {
    fflush(stdout);
    fprintf(stderr, "%s\n", message);
    exit(4);
}

// What to do about a violation instead of printing it. Only a search sets it.
static void (*wh_broken)(const char *what, const char *file, long long byte);

[[noreturn, maybe_unused]] static void wh_violation(const char *what, const char *file, long long byte) {
    if (wh_broken != nullptr) wh_broken(what, file, byte);
    else printf("violation %s %s %lld\n", what, file, byte);
    fflush(stdout);
    exit(1);
}
#endif

// With WH_COUNT, a program prints what each phase of it did, to stderr: a line for every kind of
// work, with the number of times and the sum of the sizes. Otherwise nothing of this is there.
#ifdef WH_COUNT
WH_STATE struct { const char *what; unsigned long long times, size; } wh_seen[1024];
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

// Memory is taken from the end of a piece. wh_raw gives it as it is, and wh_alloc zeroed.
//
// A function notes how much memory is in use when it starts. If it has used a lot since then when it returns, or when
// it starts over, what its result reaches is moved to new pieces, and those that came after the start are given back.
// Whatever was there at the start stays where it is. It can hold what is new only in the room at the end of
// a sequence, which 'at' tells, and in the tables of 'late'.
#ifndef WH_LIMIT
#define WH_LIMIT ((size_t)1 << 25)
#endif
#ifndef WH_PIECES
#define WH_PIECES (1 << 16)
#endif
enum { WH_FIRST = 1 << 12, WH_PIECE = WH_PIECES, WH_ALIGN = 16, WH_LAST = (1 << 28) - 1 };
static inline size_t wh_rounded(size_t size) {
    if (size > PTRDIFF_MAX) wh_stop("out of memory");
    return (size + WH_ALIGN - 1) / WH_ALIGN * WH_ALIGN;
}
// 'size' is what is in use of a piece that is not the last, 'taken' the size of all pieces up to this one, and 'late'
// the number of late tables when it was made.
typedef struct wh_part { struct wh_part *before; size_t size, whole, taken, late, number; } wh_part;
// When memory was last given back, 'moved' was kept of what came after 'since'. 'at' is the number of the last piece
// and 'born' the highest number so far. With 'from', all memory is that of an allocator.
typedef struct {
    char *next;
    size_t left, piece, first, taken, since, moved, at, born;
    wh_part *parts;
    wh_table **late;
    size_t lates, room;
#ifdef WHEEL_APP
    Wheel_Allocator *from, *lent;
#endif
} wh_memory;
#ifdef WHEEL_APP
WH_STATE thread_local wh_memory wh_here;
#else
WH_STATE wh_memory wh_here;
#endif
static void *wh_kept(void *p) {
    if (p == nullptr) wh_stop("out of memory");
    return p;
}
[[gnu::noinline]] static void wh_more(size_t size) {
    size_t piece = wh_here.piece == 0 ? (wh_here.first != 0 ? wh_here.first : WH_FIRST) : wh_here.piece < WH_PIECE ? 2 * wh_here.piece : WH_PIECE;
    if (piece < size) piece = wh_rounded(size + size / 16); // and for what goes with it
    else wh_here.piece = piece;
#ifdef WHEEL_APP
    if (wh_here.from != nullptr) {
        wh_here.next = Wheel_Allocator__alloc(wh_here.from, 1, piece);
        wh_here.left = piece;
        return;
    }
#endif
    static_assert(sizeof(wh_part) % WH_ALIGN == 0);
    wh_part *p = wh_kept(malloc(sizeof *p + piece));
    if (wh_here.parts != nullptr) wh_here.parts->size -= wh_here.left;
    wh_here.taken += piece;
    if (wh_here.born < WH_LAST) wh_here.born++;
    wh_here.at = wh_here.born;
    *p = (wh_part){ wh_here.parts, piece, piece, wh_here.taken, wh_here.lates, wh_here.at };
    wh_here.parts = p;
    wh_here.next = (char *)(p + 1);
    wh_here.left = piece;
}
// For a host that is done with every value: all of the memory is given back. The next first piece will
// be as large as what was in use, so that the same work takes one piece.
[[maybe_unused]] static void wh_release(void) {
    size_t used = 0;
    if (wh_here.parts != nullptr) wh_here.parts->size -= wh_here.left;
    for (wh_part *p = wh_here.parts, *before; p != nullptr; p = before) {
        before = p->before;
        used += p->size;
        free(p);
    }
    free(wh_here.late);
    wh_here = (wh_memory){ .first = used < WH_LIMIT ? used : WH_LIMIT };
}
static void *wh_raw(size_t size) {
    WH_SEE("allocate", size);
    size = wh_rounded(size);
    if (size > wh_here.left) wh_more(size);
    void *p = wh_here.next;
    wh_here.next += size;
    wh_here.left -= size;
    return p;
}
[[maybe_unused]] static void *wh_alloc(size_t size) {
    return memset(wh_raw(size), 0, size);
}
// What was allocated last can change its size where it is, if there is room.
[[maybe_unused]] static bool wh_resize(const void *p, size_t old, size_t size) {
    old = wh_rounded(old), size = wh_rounded(size);
    if ((const char *)p + old != wh_here.next || size > wh_here.left + old) return false;
    if (size > old) WH_SEE("extend", size - old);
    wh_here.next += (ptrdiff_t)(size - old);
    wh_here.left -= size - old;
    return true;
}

// A table whose slots or 'like' may be newer than itself.
static void wh_later(wh_table *r) {
#ifdef WHEEL_APP
    if (wh_here.from != nullptr) return;
#endif
    if (wh_here.lates == wh_here.room) {
        wh_here.room = 2 * wh_here.room + 64;
        wh_here.late = wh_kept(realloc(wh_here.late, wh_here.room * sizeof *wh_here.late));
    }
    wh_here.late[wh_here.lates++] = r;
}

// How much memory is in use when a function starts, and how much of what it made was kept when it last started over.
typedef struct { size_t taken, kept; } wh_start;
[[maybe_unused]] static inline wh_start wh_mark(void) {
#ifdef WH_STRESS
    if (wh_here.parts == nullptr || wh_here.left < wh_here.parts->whole) wh_more(1);
#endif
    return (wh_start){ .taken = wh_here.taken };
}
// Is it worth it? Not if there is little in the pieces, or if most of it was moved just before, by a function that this
// one called.
#ifndef WHEEL_APP
// A search that chooses functions keeps all memory while it tries one input, because the answers so far are used again.
static bool wh_gathers;
#else
enum { wh_gathers = false };
#endif
[[gnu::noinline, maybe_unused]] static bool wh_is_ripe(wh_start from, size_t least) {
    if (wh_gathers) return false;
    const size_t made = wh_here.taken - from.taken - wh_here.left;
    if (made <= least || made / 2 < from.kept || wh_here.born == WH_LAST) return false;
    return wh_here.since < from.taken || wh_here.moved < made / 2;
}
[[maybe_unused]] static inline bool wh_is_full(wh_start from) {
    const size_t made = wh_here.taken - from.taken;
#ifdef WH_STRESS
    return made > 0 && !wh_gathers;
#else
    return __builtin_expect(made > WH_LIMIT, false) && wh_is_ripe(from, WH_LIMIT);
#endif
}

// Changes the pointers in 'count' values in a row to where their targets are now.
typedef void (*wh_mover)(void *at, size_t count);
// What was found so far. 'seen' of the items at 'key' are now at 'to', after 'room'.
typedef struct { const void *key; void *to; size_t seen; wh_room *room; } wh_place;
typedef struct { void *at; size_t count; wh_mover how; } wh_work;
#ifdef WHEEL_APP
WH_STATE thread_local
#else
WH_STATE
#endif
struct {
    wh_part *old, *kept;     // the pieces before, the last of which are given back after 'kept'
    wh_part **parts;         // those, by their addresses
    size_t count, late;
    uint32_t *slots;         // of places, from 1
    size_t mask, places, place_room, works, work_room;
    wh_place *place;
    wh_work *work;
} wh_sweep;

static int wh_by_address(const void *a, const void *b) {
    const wh_part *p = *(wh_part *const *)a, *q = *(wh_part *const *)b;
    return (p > q) - (p < q);
}
// Is this in a piece that will be given back?
static bool wh_is_going(const void *p) {
    size_t low = 0, high = wh_sweep.count;
    while (low < high) {
        const size_t middle = (low + high) / 2;
        if ((const void *)wh_sweep.parts[middle] < p) low = middle + 1;
        else high = middle;
    }
    return low > 0 && (const char *)p <= (const char *)(wh_sweep.parts[low - 1] + 1) + wh_sweep.parts[low - 1]->whole;
}
static size_t wh_spot(const void *key) {
    size_t h = ((uintptr_t)key >> 3) * 0x9E3779B97F4A7C15u;
    h = (h ^ h >> 32) & wh_sweep.mask;
    while (wh_sweep.slots[h] != 0 && wh_sweep.place[wh_sweep.slots[h] - 1].key != key) h = (h + 1) & wh_sweep.mask;
    return h;
}
// The place of the key. Its 'to' is nullptr if it is a new one.
static wh_place *wh_place_of(const void *key) {
    if (2 * (wh_sweep.places + 1) > wh_sweep.mask) {
        free(wh_sweep.slots);
        wh_sweep.mask = 4 * wh_sweep.mask + 1023;
        while ((wh_sweep.mask & (wh_sweep.mask + 1)) != 0) wh_sweep.mask |= wh_sweep.mask >> 1;
        wh_sweep.slots = wh_kept(calloc(wh_sweep.mask + 1, sizeof *wh_sweep.slots));
        for (size_t i = 0; i < wh_sweep.places; i++) wh_sweep.slots[wh_spot(wh_sweep.place[i].key)] = (uint32_t)i + 1;
    }
    const size_t h = wh_spot(key);
    if (wh_sweep.slots[h] != 0) return &wh_sweep.place[wh_sweep.slots[h] - 1];
    if (wh_sweep.places == wh_sweep.place_room) {
        wh_sweep.place_room = 2 * wh_sweep.place_room + 1024;
        wh_sweep.place = wh_kept(realloc(wh_sweep.place, wh_sweep.place_room * sizeof *wh_sweep.place));
    }
    if (wh_sweep.places >= UINT32_MAX - 1) wh_stop("out of memory");
    wh_sweep.place[wh_sweep.places++] = (wh_place){ .key = key };
    wh_sweep.slots[h] = (uint32_t)wh_sweep.places;
    return &wh_sweep.place[wh_sweep.places - 1];
}
static void wh_push_work(void *at, size_t count, wh_mover how) {
    if (how == nullptr) return;
    if (wh_sweep.works == wh_sweep.work_room) {
        wh_sweep.work_room = 2 * wh_sweep.work_room + 1024;
        wh_sweep.work = wh_kept(realloc(wh_sweep.work, wh_sweep.work_room * sizeof *wh_sweep.work));
    }
    wh_sweep.work[wh_sweep.works++] = (wh_work){ at, count, how };
}
// Where the one thing at p is now.
[[maybe_unused]] static const void *wh_move_one(const void *p, size_t size, wh_mover how) {
    if (!wh_is_going(p)) return p;
    wh_place *x = wh_place_of(p);
    if (x->to == nullptr) {
        x->to = wh_raw(size);
        memcpy(x->to, p, size);
        wh_push_work(x->to, 1, how);
    }
    return x->to;
}
// The slots hold positions, which stay the same. Without them, every key would be hashed again.
static void wh_carry(wh_table *to, const wh_table *from) {
    const size_t bytes = (from->mask + 1) * sizeof(uint32_t);
    to->slots = memcpy(wh_raw(bytes), from->slots, bytes);
    to->mask = from->mask;
    to->indexed = from->indexed;
}
// Where the len items are now. Sequences that share their items still do.
[[maybe_unused]] static const void *wh_move_items(const void *items, wh_room **room, size_t len, size_t size, bool table, wh_mover how) {
    if (!wh_is_going(items) && (*room == nullptr || !wh_is_going(*room))) {
        if (table && *room != nullptr) {
            wh_table *r = (wh_table *)*room;
            if (r->slots != nullptr && wh_is_going(r->slots)) wh_carry(r, r);
        }
        if (how == nullptr || *room == nullptr || (*room)->at <= (wh_sweep.kept != nullptr ? wh_sweep.kept->number : 0)) return items;
        wh_place *x = wh_place_of(items);
        x->to = (void *)items;
        if (x->seen < len) {
            wh_push_work((char *)x->to + x->seen * size, len - x->seen, how);
            x->seen = len;
        }
        return items;
    }
    wh_place *x = wh_place_of(items);
    if (x->to == nullptr) {
        const size_t start = wh_rounded(table ? sizeof(wh_table) : sizeof(wh_room));
        // The room to grow stays, or else the next item would need a copy that is twice as large.
        size_t count = len;
        if (*room != nullptr) {
            if (count < (*room)->size) count = (*room)->size < 2 * len ? (*room)->size : 2 * len;
            if (count < (*room)->used) count = (*room)->used;
        }
        char *to = wh_raw(start + count * size);
        x->room = (wh_room *)to;
        if (table) {
            const wh_table *r = (const wh_table *)*room;
            *(wh_table *)to = (wh_table){ .run = r->run, .least = r->least, .leasts = r->leasts };
        }
        *x->room = (wh_room){ .size = count, .at = wh_here.at };
        x->to = to + start;
    }
    if (x->seen < len) {
        char *to = (char *)x->to + x->seen * size;
        memcpy(to, (const char *)items + x->seen * size, (len - x->seen) * size);
        wh_push_work(to, len - x->seen, how);
        x->room->used = x->seen = len;
        if (table) {
            wh_table *r = (wh_table *)x->room;
            const wh_table *old = (const wh_table *)*room;
            r->run = old->run < len ? old->run : len;
            r->least = old->least;
            r->leasts = old->leasts < len ? old->leasts : len;
            if (r->slots == nullptr && old->slots != nullptr && old->indexed <= len) {
                wh_carry(r, old);
                wh_later(r);
            }
        }
    }
    *room = x->room;
    return x->to;
}

// Everything made since 'from' is about to go, except for what is moved before wh_close.
[[maybe_unused]] static inline bool wh_is_heavy(wh_start from) {
    const size_t made = wh_here.taken - from.taken;
#ifdef WH_STRESS
    return made > 0 && !wh_gathers;
#else
    return __builtin_expect(made > WH_LIMIT / 256, false) && wh_is_ripe(from, WH_LIMIT / 256);
#endif
}
[[maybe_unused, gnu::noinline]] static void wh_open(wh_start start) {
    const size_t from = start.taken;
    WH_SEE("move", wh_here.taken - from);
    wh_here.parts->size -= wh_here.left;
    wh_sweep.old = wh_here.parts;
    size_t count = 0;
    wh_part *p = wh_here.parts;
    for (; p != nullptr && p->taken > from; p = p->before) count++, wh_sweep.late = p->late;
    wh_sweep.kept = p;
    wh_sweep.parts = wh_kept(malloc(count * sizeof *wh_sweep.parts));
    wh_sweep.count = 0;
    for (p = wh_here.parts; p != wh_sweep.kept; p = p->before) wh_sweep.parts[wh_sweep.count++] = p;
    qsort(wh_sweep.parts, count, sizeof *wh_sweep.parts, wh_by_address);
    wh_here.parts = nullptr;
    wh_here.next = nullptr;
    wh_here.left = 0;
    wh_here.taken = wh_here.since = from;
}
[[maybe_unused, gnu::noinline]] static void wh_close(void) {
    while (wh_sweep.works > 0) {
        const wh_work x = wh_sweep.work[--wh_sweep.works];
        x.how(x.at, x.count);
    }
    // The tables that stay forget what goes. The slots are made again when they are needed.
    size_t kept = wh_sweep.late;
    for (size_t i = wh_sweep.late; i < wh_here.lates; i++) {
        wh_table *r = wh_here.late[i];
        if (wh_is_going(r)) continue;
        if (r->slots != nullptr && wh_is_going(r->slots)) r->slots = nullptr, r->indexed = r->mask = 0;
        if (r->like != nullptr && wh_is_going(r->like)) r->like = nullptr, r->likes = 0;
        if (r->slots != nullptr || r->like != nullptr) wh_here.late[kept++] = r;
    }
    wh_here.lates = kept;
    for (size_t i = 0; i < wh_sweep.count; i++) {
#ifdef WH_STRESS
        memset(wh_sweep.parts[i], 0xA5, sizeof(wh_part) + wh_sweep.parts[i]->whole);
#endif
        free(wh_sweep.parts[i]);
    }
    free(wh_sweep.parts);
    wh_part *first = nullptr;
    for (wh_part *p = wh_here.parts; p != nullptr; p = p->before) first = p, p->late = wh_sweep.late;
    if (first != nullptr) first->before = wh_sweep.kept;
    else if ((wh_here.parts = wh_sweep.kept) != nullptr) {
        // Nothing was moved, so the last piece is what it was.
        wh_part *p = wh_sweep.kept;
        wh_here.next = (char *)(p + 1) + p->size;
        wh_here.left = p->whole - p->size;
        p->size = p->whole;
        wh_here.at = p->number;
    }
    wh_here.moved = first == nullptr ? 0 : wh_here.taken - wh_here.since - wh_here.left;
    free(wh_sweep.slots);
    free(wh_sweep.place);
    free(wh_sweep.work);
    wh_sweep = (typeof(wh_sweep)){};
}
// At a return of the exit e, whose type ends in N. What is rare is apart, so that a small function stays small.
#define WH_GIVE(e, N) do { \
        if (wh_is_full(wh_from)) return wh_given_##N(wh_from, e); \
        return e; \
    } while (false)
#define WH_GIVEN(N) \
    [[maybe_unused, gnu::cold, gnu::noinline]] static wh_exit_##N wh_given_##N(wh_start from, wh_exit_##N e) { \
        wh_open(from); \
        if (e.defined) wh_move_##N(&e.value); \
        wh_close(); \
        return e; \
    }
// Before starting over with the parameters that MOVES moves.
// Before a call that is not the last thing to do. MOVES moves what is used after it. What this function no longer needs
// would stay until the call returns, once for each level of a recursion, so less of it is enough.
#define WH_CLEAR(MOVES) do { \
        if (!wh_is_heavy(wh_from)) break; \
        wh_open(wh_from); \
        MOVES \
        wh_close(); \
        wh_from.kept = wh_here.moved; \
    } while (false)
#define WH_MOVED_EXIT(N, e) if (e.defined) WH_MOVED(N, e.value)
// The address of x itself is not taken, so that it can stay in a register. Without optimization, each copy would only
// make the frame larger.
#ifdef __OPTIMIZE__
#define WH_MOVED(N, x) { auto wh_x = (x); wh_move_##N(&wh_x); (x) = wh_x; }
#else
#define WH_MOVED(N, x) wh_move_##N(&(x));
#endif
#define WH_AGAIN(MOVES) do { \
        if (!wh_is_full(wh_from)) break; \
        wh_open(wh_from); \
        MOVES \
        wh_close(); \
        wh_from.kept = wh_here.moved; \
    } while (false)

// Of a sequence, a set or a map. HOW is for the items, or nullptr if they have no pointers.
#define WH_MOVE_ITEMS(N, T, TABLE, HOW) \
    [[maybe_unused]] static void wh_move_##N(wh_t##N *a) { \
        if (a->len == 0) *a = (wh_t##N){ .len = 0 }; \
        else a->items = wh_move_items(a->items, &a->room, a->len, sizeof(T), TABLE, HOW); \
    }
// Of len values in a row, from that of one of them.
#define WH_MOVES(N, T) \
    [[maybe_unused]] static void wh_moves_##N(void *at, size_t count) { \
        for (T *x = at; count-- > 0; x++) wh_move_##N(x); \
    }
// What a function holds starts with this.
typedef struct { size_t size; wh_mover how; } wh_env;
#define WH_MOVE_RUN(N) \
    [[maybe_unused]] static void wh_move_##N(wh_t##N *a) { \
        if (a->env != nullptr) a->env = wh_move_one(a->env, ((const wh_env *)a->env)->size, ((const wh_env *)a->env)->how); \
    }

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
    if (fits && n >= WH_LEAST) return wh_small(n);
    if ((uintptr_t)b >> 48 != 0) wh_stop("an address does not fit in a number");
    return wh_small(INT64_MIN + (int64_t)(uintptr_t)b);
}

static inline bool wh_is_big(wh_int a) { return a.small < WH_LEAST; }
static inline const wh_big *wh_big_of(wh_int a) { return (const wh_big *)(uintptr_t)((uint64_t)a.small & (((uint64_t)1 << 48) - 1)); }

[[maybe_unused]] static void wh_move_bool(bool *) {}
[[maybe_unused]] static void wh_move_char(wh_char *) {}
[[maybe_unused]] static void wh_move_entity(wh_entity *) {}
[[maybe_unused]] static void wh_move_int(wh_int *a) {
    if (!wh_is_big(*a)) return;
    const wh_big *b = wh_big_of(*a);
    b = wh_move_one(b, sizeof *b + b->len * sizeof *b->limb, nullptr);
    *a = wh_small(INT64_MIN + (int64_t)(uintptr_t)b);
}
WH_MOVES(int, wh_int)
[[maybe_unused]] static void wh_move_ratio(wh_ratio *a) { wh_move_int(&a->top), wh_move_int(&a->bottom); }
WH_MOVES(ratio, wh_ratio)
WH_GIVEN(bool)
WH_GIVEN(char)
WH_GIVEN(entity)
WH_GIVEN(int)
WH_GIVEN(ratio)

static const wh_big *wh_widen(wh_int a) {
    if (wh_is_big(a)) return wh_big_of(a);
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

[[gnu::noinline]] static int wh_compare_big(wh_int a, wh_int b) {
    const wh_big *x = wh_widen(a), *y = wh_widen(b);
    if (x->negative != y->negative) return x->negative ? -1 : 1;
    return x->negative ? -wh_compare_size(x, y) : wh_compare_size(x, y);
}

[[maybe_unused]] static inline int wh_compare(wh_int a, wh_int b) {
    if (wh_is_big(a) || wh_is_big(b)) return wh_compare_big(a, b);
    return (a.small > b.small) - (a.small < b.small);
}

[[gnu::noinline]] static wh_int wh_add_big(const wh_big *x, const wh_big *y, bool flip) {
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
    if (!wh_is_big(a) && !wh_is_big(b) && !ckd_add(&n, a.small, b.small) && n >= WH_LEAST) return wh_small(n);
    return wh_add_big(wh_widen(a), wh_widen(b), false);
}

[[maybe_unused]] static wh_int wh_sub(wh_int a, wh_int b) {
    int64_t n;
    if (!wh_is_big(a) && !wh_is_big(b) && !ckd_sub(&n, a.small, b.small) && n >= WH_LEAST) return wh_small(n);
    return wh_add_big(wh_widen(a), wh_widen(b), true);
}

[[gnu::noinline]] static wh_int wh_mul_big(wh_int a, wh_int b) {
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

[[maybe_unused]] static wh_int wh_mul(wh_int a, wh_int b) {
    int64_t n;
    if (!wh_is_big(a) && !wh_is_big(b) && !ckd_mul(&n, a.small, b.small) && n >= WH_LEAST) return wh_small(n);
    return wh_mul_big(a, b);
}

// The quotient, rounded towards 0, and the rest, which has the sign of 'a'. 'b' is not 0.
[[gnu::noinline]] static wh_int wh_divide_big(wh_int a, wh_int b, wh_int *rest) {
    const wh_big *x = wh_widen(a), *y = wh_widen(b);
    if (wh_compare_size(x, y) < 0) return *rest = a, wh_small(0);
    wh_big *q = wh_new(x->len), *r = wh_new(x->len + 1);
    q->negative = x->negative != y->negative;
    r->negative = x->negative;
    if (y->len == 1) {
        uint64_t left = 0;
        for (size_t i = x->len; i-- > 0;) {
            left = left * WH_BASE + x->limb[i];
            q->limb[i] = (uint32_t)(left / y->limb[0]);
            left %= y->limb[0];
        }
        r->limb[0] = (uint32_t)left;
    } else {
        // Long division, with the highest limb of the divisor made at least half of the base.
        size_t n = y->len;
        uint64_t scale = WH_BASE / ((uint64_t)y->limb[n - 1] + 1), carry = 0;
        for (size_t i = 0; i < x->len; i++) {
            uint64_t s = x->limb[i] * scale + carry;
            r->limb[i] = (uint32_t)(s % WH_BASE);
            carry = s / WH_BASE;
        }
        r->limb[x->len] = (uint32_t)carry;
        wh_big *d = wh_new(n);
        carry = 0;
        for (size_t i = 0; i < n; i++) {
            uint64_t s = y->limb[i] * scale + carry;
            d->limb[i] = (uint32_t)(s % WH_BASE);
            carry = s / WH_BASE;
        }
        for (size_t j = x->len - n + 1; j-- > 0;) {
            uint64_t high = (uint64_t)r->limb[j + n] * WH_BASE + r->limb[j + n - 1];
            uint64_t guess = high / d->limb[n - 1], over = high % d->limb[n - 1];
            while (guess >= WH_BASE || (over < WH_BASE && guess * d->limb[n - 2] > over * WH_BASE + r->limb[j + n - 2])) guess--, over += d->limb[n - 1];
            uint64_t taken = 0;
            for (size_t i = 0; i < n; i++) {
                taken += guess * d->limb[i];
                int64_t s = (int64_t)r->limb[i + j] - (int64_t)(taken % WH_BASE);
                taken = taken / WH_BASE + (s < 0);
                r->limb[i + j] = (uint32_t)(s < 0 ? s + WH_BASE : s);
            }
            int64_t top = (int64_t)r->limb[j + n] - (int64_t)taken;
            r->limb[j + n] = (uint32_t)(top < 0 ? 0 : top);
            if (top < 0) { // one too many
                guess--;
                uint32_t up = 0;
                for (size_t i = 0; i < n; i++) {
                    uint32_t s = r->limb[i + j] + d->limb[i] + up;
                    up = s >= WH_BASE;
                    r->limb[i + j] = up ? s - WH_BASE : s;
                }
            }
            q->limb[j] = (uint32_t)guess;
        }
        uint64_t left = 0;
        for (size_t i = n; i-- > 0;) {
            left = left * WH_BASE + r->limb[i];
            r->limb[i] = (uint32_t)(left / scale);
            left %= scale;
        }
    }
    *rest = wh_normal(r);
    return wh_normal(q);
}
[[maybe_unused]] static wh_int wh_divide(wh_int a, wh_int b, wh_int *rest) {
    if (wh_is_big(a) || wh_is_big(b)) return wh_divide_big(a, b, rest);
    *rest = wh_small(a.small % b.small);
    return wh_small(a.small / b.small);
}
[[maybe_unused]] static bool wh_divides(wh_int step, wh_int a) {
    wh_int rest;
    wh_divide(a, step, &rest);
    return rest.small == 0;
}

static wh_int wh_minus(wh_int a) { return wh_sub(wh_small(0), a); }
static bool wh_is_negative(wh_int a) { return wh_is_big(a) ? wh_big_of(a)->negative : a.small < 0; }
static wh_int wh_common_divisor(wh_int a, wh_int b) {
    for (wh_int rest; b.small != 0; a = b, b = rest) wh_divide(a, b, &rest);
    return wh_is_negative(a) ? wh_minus(a) : a;
}
// 'bottom' is not 0.
static wh_ratio wh_ratio_from(wh_int top, wh_int bottom) {
    wh_int g = wh_common_divisor(top, bottom), rest;
    if (wh_is_negative(bottom)) g = wh_minus(g);
    if (g.small == 1) return (wh_ratio){ top, bottom };
    return (wh_ratio){ wh_divide(top, g, &rest), wh_divide(bottom, g, &rest) };
}
[[maybe_unused]] static wh_ratio wh_ratio_of(wh_int a) { return (wh_ratio){ a, wh_small(1) }; }
[[maybe_unused]] static wh_ratio wh_add_ratio(wh_ratio a, wh_ratio b) {
    return wh_ratio_from(wh_add(wh_mul(a.top, b.bottom), wh_mul(b.top, a.bottom)), wh_mul(a.bottom, b.bottom));
}
[[maybe_unused]] static wh_ratio wh_sub_ratio(wh_ratio a, wh_ratio b) {
    return wh_ratio_from(wh_sub(wh_mul(a.top, b.bottom), wh_mul(b.top, a.bottom)), wh_mul(a.bottom, b.bottom));
}
[[maybe_unused]] static wh_ratio wh_mul_ratio(wh_ratio a, wh_ratio b) { return wh_ratio_from(wh_mul(a.top, b.top), wh_mul(a.bottom, b.bottom)); }
[[maybe_unused]] static wh_ratio wh_div_ratio(wh_ratio a, wh_ratio b) { return wh_ratio_from(wh_mul(a.top, b.bottom), wh_mul(a.bottom, b.top)); }
[[maybe_unused]] static int wh_compare_ratio(wh_ratio a, wh_ratio b) { return wh_compare(wh_mul(a.top, b.bottom), wh_mul(b.top, a.bottom)); }
[[maybe_unused]] static bool wh_is_multiple(wh_ratio a, wh_int top, wh_int bottom) { return wh_divides(wh_mul(a.bottom, top), wh_mul(a.top, bottom)); }

[[maybe_unused]] static inline bool wh_is_natural(wh_int a) { return a.small >= 0 || (wh_is_big(a) && !wh_big_of(a)->negative); }

// Of a number from outside. A host that has int64_t gives them as they are, from WH_LEAST up.
[[maybe_unused]] static inline bool wh_natural_from(bool raw, wh_int a) { return a.small >= 0 || (!raw && wh_is_natural(a)); }

[[maybe_unused]] static bool wh_is_index(wh_int i, size_t len) {
    return (uint64_t)i.small < len; // the others are at least 2^63
}

[[maybe_unused]] static inline bool wh_equal_int(wh_int a, wh_int b) {
    return a.small == b.small || (wh_is_big(a) && wh_is_big(b) && wh_compare_big(a, b) == 0);
}
[[maybe_unused]] static bool wh_equal_ratio(wh_ratio a, wh_ratio b) { return wh_equal_int(a.top, b.top) && wh_equal_int(a.bottom, b.bottom); }
[[maybe_unused]] static bool wh_equal_bool(bool a, bool b) { return a == b; }
[[maybe_unused]] static bool wh_equal_entity(wh_entity a, wh_entity b) { return a.id == b.id; }
// At least 0: the difference, or 0. It is not taken when it would be less.
[[gnu::noinline]] static wh_int wh_less_big(wh_int a, wh_int b) { return wh_compare(b, a) >= 0 ? wh_small(0) : wh_sub(a, b); }
[[maybe_unused]] static inline wh_int wh_less(wh_int a, wh_int b) {
    if ((a.small | b.small) < 0) return wh_less_big(a, b);
    int64_t n = a.small - b.small;
    return wh_small(n < 0 ? 0 : n);
}

static inline uint64_t wh_mix(uint64_t h, uint64_t x) {
    h = (h ^ x) * 0x9E3779B97F4A7C15u;
    return h ^ h >> 32;
}
[[maybe_unused]] static uint64_t wh_hash_int(wh_int a) {
    if (!wh_is_big(a)) return wh_mix(0, (uint64_t)a.small);
    const wh_big *b = wh_big_of(a);
    uint64_t h = b->negative;
    for (size_t i = 0; i < b->len; i++) h = wh_mix(h, b->limb[i]);
    return h;
}
[[maybe_unused]] static uint64_t wh_hash_ratio(wh_ratio a) { return wh_mix(wh_hash_int(a.top), wh_hash_int(a.bottom)); }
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

// The same for a name, which does not go on after the token.
[[maybe_unused]] static bool wh_word(const char **s, const char *name) {
    const char *start = *s;
    if (wh_token(s, name) && !isalnum((unsigned char)**s) && **s != '_') return true;
    *s = start;
    return false;
}

[[maybe_unused]] static bool wh_parse_int(const char **s, wh_int *out) {
    const char *p = *s + strspn(*s, " ");
    size_t n = (*p == '-') + strspn(p + (*p == '-'), "0123456789");
    char *digits = wh_alloc(n + 1);
    memcpy(digits, p, n);
    *s = p + n;
    return wh_read_int(digits, out);
}

// A decimal, or two integers with "÷" between them.
[[maybe_unused]] static bool wh_parse_ratio(const char **s, wh_ratio *out) {
    const char *p = *s + strspn(*s, " ");
    size_t sign = *p == '-', n = strspn(p + sign, "0123456789"), m = 0;
    if (n == 0) return false;
    if (p[sign + n] == '.') {
        m = strspn(p + sign + n + 1, "0123456789");
        if (m == 0) return false;
        char *top = wh_alloc(sign + n + m + 1), *bottom = wh_alloc(m + 2);
        memcpy(top, p, sign + n);
        memcpy(top + sign + n, p + sign + n + 1, m);
        memset(bottom, '0', m + 1);
        bottom[0] = '1';
        *s = p + sign + n + 1 + m;
        wh_int a, b;
        if (!wh_read_int(top, &a) || !wh_read_int(bottom, &b)) return false;
        *out = wh_ratio_from(a, b);
        return true;
    }
    wh_int a, b;
    if (!wh_parse_int(s, &a) || !wh_token(s, "÷") || !wh_parse_int(s, &b) || b.small == 0) return false;
    *out = wh_ratio_from(a, b);
    return true;
}

[[maybe_unused]] static bool wh_parse_bool(const char **s, bool *out) {
    *out = wh_word(s, "true");
    return *out || wh_word(s, "false");
}

[[maybe_unused]] static bool wh_parse_entity(const char **s, wh_entity *out) {
    wh_int n;
    if (!wh_token(s, "#") || !wh_parse_int(s, &n) || wh_is_big(n)) return false;
    *out = (wh_entity){ n.small };
    if (n.small > wh_last_born) wh_last_born = n.small;
    return true;
}

// All of the argument.
#define WH_READ(N, T) \
    [[maybe_unused]] static bool wh_read_##N(const char *s, T *out) { \
        return wh_parse_##N(&s, out) && s[strspn(s, " ")] == 0; \
    }
// A name that starts with '@' is that of a file.
#define WH_READ_FILE(N, T) \
    [[maybe_unused]] static bool wh_read_##N(const char *s, T *out) { \
        return *s == '@' ? wh_load_##N(s, out) : wh_parse_##N(&s, out) && s[strspn(s, " ")] == 0; \
    }

// One letter of a text, as wh_print_text writes it.
[[maybe_unused]] static bool wh_parse_letter(const char **s, wh_char *out) {
    const unsigned char *p = (const unsigned char *)*s;
    if (*p == '\\') {
        const char *from = "0nrt\"\\", *at = p[1] != 0 ? strchr(from, p[1]) : nullptr;
        if (at == nullptr) return false;
        *out = (wh_char)"\0\n\r\t\"\\"[at - from];
        *s += 2;
        return true;
    }
    size_t more = *p < 0x80 ? 0 : *p >= 0xC2 && *p < 0xE0 ? 1 : *p >= 0xE0 && *p < 0xF0 ? 2 : *p >= 0xF0 && *p < 0xF5 ? 3 : 4;
    if (*p == 0 || more == 4) return false;
    wh_char c = more == 0 ? *p : *p & (0x3Fu >> more);
    for (size_t i = 1; i <= more; i++) {
        if ((p[i] & 0xC0) != 0x80) return false;
        c = c << 6 | (p[i] & 0x3F);
    }
    if ((more == 2 && c < 0x800) || (more == 3 && c < 0x10000) || c > 0x10FFFF || (c >= 0xD800 && c < 0xE000)) return false;
    *out = c;
    *s += more + 1;
    return true;
}

[[maybe_unused]] static bool wh_parse_char(const char **s, wh_char *out) {
    wh_int n;
    if (!wh_word(s, "Code") || !wh_token(s, "(") || !wh_parse_int(s, &n) || !wh_token(s, ")") || wh_is_big(n)) return false;
    if (n.small < 0 || n.small > 0x10FFFF || (n.small >= 0xD800 && n.small < 0xE000)) return false;
    *out = (wh_char)n.small;
    return true;
}

WH_READ(char, wh_char)
WH_READ(entity, wh_entity)
WH_READ(ratio, wh_ratio)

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
    if (!wh_is_big(a)) {
        printf("%lld", (long long)a.small);
        return;
    }
    const wh_big *b = wh_big_of(a);
    printf("%s%u", b->negative ? "-" : "", (unsigned)b->limb[b->len - 1]);
    for (size_t i = b->len - 1; i-- > 0;) printf("%09u", (unsigned)b->limb[i]);
}

// A decimal if there is one that is exact, and otherwise the two integers.
[[maybe_unused]] static void wh_print_ratio(wh_ratio a) {
    wh_int left = a.bottom, rest;
    for (wh_int next; next = wh_divide(left, wh_small(2), &rest), rest.small == 0;) left = next;
    for (wh_int next; next = wh_divide(left, wh_small(5), &rest), rest.small == 0;) left = next;
    if (left.small != 1) {
        wh_print_int(a.top);
        printf(" ÷ ");
        wh_print_int(a.bottom);
        return;
    }
    if (wh_is_negative(a.top)) printf("-");
    wh_print_int(wh_divide(wh_is_negative(a.top) ? wh_minus(a.top) : a.top, a.bottom, &rest));
    printf(".");
    if (rest.small == 0) printf("0");
    while (rest.small != 0) wh_print_int(wh_divide(wh_mul(rest, wh_small(10)), a.bottom, &rest));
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

// The room for a sequence that has got len items one by one. Most are short.
[[maybe_unused]] static inline size_t wh_wide(size_t len) { return len < 2 ? 1 + 3 * len : 2 * len; }

// Room for the items of the type wh_t##N, which are of type T. wh_push adds one. ROOM is wh_room,
// or wh_table, which starts with one.
#define WH_ITEMS(N, T, ROOM) \
    static T *wh_items_##N(size_t used, size_t size, wh_room **room) { \
        size_t bytes; \
        if (ckd_mul(&bytes, size, sizeof(T))) wh_stop("out of memory"); \
        size_t start = wh_rounded(sizeof(ROOM)); \
        if (ckd_add(&bytes, bytes, start)) wh_stop("out of memory"); \
        ROOM *r = wh_raw(bytes); \
        *r = (ROOM){}; \
        *room = (wh_room *)r; \
        if (size >> 36 != 0) wh_stop("out of memory"); \
        **room = (wh_room){ .used = used, .size = size, .at = WH_LAST }; \
        return (T *)((char *)r + start); \
    } \
    /* Room for size items after those of a, which are at the end of its own: where they are, or else in a copy. */ \
    [[gnu::noinline]] static wh_t##N wh_wider_##N(wh_t##N a, size_t size) { \
        size_t bytes; \
        if (ckd_mul(&bytes, size, sizeof(T))) wh_stop("out of memory"); \
        if (a.room != nullptr && a.room->used == a.len && wh_resize(a.items, a.room->size * sizeof(T), bytes)) { \
            a.room->size = size; \
            a.room->at = wh_here.at; \
            return a; \
        } \
        wh_room *room; \
        T *items = wh_items_##N(a.len, size, &room); \
        if (a.len > 0) memcpy(items, a.items, a.len * sizeof(T)); \
        room->at = wh_here.at; \
        return (wh_t##N){ a.len, items, room }; \
    } \
    [[maybe_unused]] static wh_t##N wh_push_##N(wh_t##N a, T x) { \
        if (a.room == nullptr || a.room->used != a.len || a.room->size == a.len) a = wh_wider_##N(a, wh_wide(a.len)); \
        ((T *)a.items)[a.len] = x; \
        a.room->used = ++a.len; \
        a.room->at = wh_here.at; \
        return a; \
    }

// The functions of a sequence type. Those of its items end in K.
#define WH_SEQ(N, T, K) \
    WH_ITEMS(N, T, wh_room) \
    [[maybe_unused]] static wh_t##N wh_seq_##N(size_t len, const T *from) { \
        wh_room *room; \
        T *items = wh_items_##N(len, len, &room); \
        memcpy(items, from, len * sizeof(T)); \
        room->at = wh_here.at; \
        return (wh_t##N){ len, items, room }; \
    } \
    [[maybe_unused]] static wh_t##N wh_join_##N(wh_t##N a, wh_t##N b) { \
        if (b.len == 0) return a; \
        if (a.len == 0) return b; \
        size_t len = a.len + b.len; \
        if (a.room == nullptr || a.room->used != a.len || a.room->size < len) a = wh_wider_##N(a, len < 8 ? 8 : 2 * len); \
        memcpy((T *)a.items + a.len, b.items, b.len * sizeof(T)); \
        a.room->used = len; \
        a.room->at = wh_here.at; \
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

// A key that can count up by one, as a number. Only the types that have one are asked for it.
#define WH_NUMBERS(T) _Generic((T){}, wh_int: true, default: false)
#define WH_COUNTS(KT) _Generic((KT){}, wh_int: true, wh_entity: true, default: false)
[[maybe_unused]] static inline uint64_t wh_code(const void *key) { return (uint64_t)*(const int64_t *)key; }

// Are the first len keys of a map with this room the items of the set, in order? A map that is the set counts too.
[[maybe_unused]] static inline bool wh_is_like(const wh_room *room, const void *set, const void *items, size_t len) {
    const wh_table *r = (const wh_table *)room;
    return items == set || (r != nullptr && r->like == set && r->likes >= len);
}

// Notes that they are.
[[maybe_unused]] static inline void wh_alike(wh_room *room, const void *set, size_t len) {
    wh_table *r = (wh_table *)room;
    if (r->like != set) {
        r->like = set;
        if (set != nullptr) wh_later(r);
    }
    r->likes = len;
}

// What none of the values of a map with this room and len items is less than, as far as that is known.
[[maybe_unused]] static inline int64_t wh_lowest(const wh_room *room, size_t len) {
    const wh_table *r = (const wh_table *)room;
    return r != nullptr && r->leasts >= len ? r->least : INT64_MIN;
}
// The values of the only map with this room are about to change in place.
[[maybe_unused]] static inline void wh_change(wh_room *room) { if (room != nullptr) ((wh_table *)room)->leasts = 0, room->at = WH_LAST; }
// All of the items are there.
[[maybe_unused]] static inline void wh_filled(wh_room *room) { if (room != nullptr) room->at = wh_here.at; }

// The start of the items of a set or a map whose keys count up from 'first'. A loop takes it once.
typedef struct { uint64_t first, len; } wh_run;

[[maybe_unused]] static inline size_t wh_least(size_t a, size_t b) { return a < b ? a : b; }
// What is in both. The keys of a run do not go past the end of the numbers.
[[maybe_unused]] static inline wh_run wh_common(wh_run a, wh_run b) {
    if (b.first - a.first < a.len) return (wh_run){ b.first, wh_least(b.len, a.len - (size_t)(b.first - a.first)) };
    if (a.first - b.first < b.len) return (wh_run){ a.first, wh_least(a.len, b.len - (size_t)(a.first - b.first)) };
    return (wh_run){};
}

// The position of the item of the set or the map a whose key is x, or a.len. KEY takes the key
// from an item. A key in the run at the start tells its position, a few items are compared one by one,
// and the others are found by their hashes.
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
            wh_later(r); \
        } \
        WH_SEE("index", a.len - r->indexed); \
        for (; r->indexed < a.len; r->indexed++) { \
            size_t h = wh_hash_##KK(a.items[r->indexed]KEY) & r->mask; \
            while (r->slots[h] != 0) h = (h + 1) & r->mask; \
            r->slots[h] = (uint32_t)r->indexed + 1; \
        } \
    } \
    /* The run at the start, as far as it goes. */ \
    [[maybe_unused]] static wh_run wh_run_##N(wh_t##N a) { \
        if (!WH_COUNTS(KT) || a.len == 0) return (wh_run){}; \
        wh_table *r = (wh_table *)a.room; \
        uint64_t first = wh_code(&a.items[0]KEY); \
        size_t run = r->run; \
        while (run + 64 <= a.len) { \
            uint64_t differ = 0; \
            for (size_t i = run; i < run + 64; i++) differ |= wh_code(&a.items[i]KEY) ^ (first + i); \
            if (differ != 0) break; \
            run += 64; \
        } \
        while (run < a.len && wh_code(&a.items[run]KEY) == first + run) run++; \
        r->run = run; \
        return (wh_run){ first, run < a.len ? run : a.len }; \
    } \
    [[gnu::noinline]] static size_t wh_seek_##N(wh_t##N a, KT x) { \
        if (WH_COUNTS(KT) && a.len > 0) { \
            wh_run r = wh_run_##N(a); \
            if (wh_code(&x) - r.first < r.len) return wh_code(&x) - r.first; \
        } \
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
            /* an item after the last one of a may be gone */ \
            if (at <= a.len && wh_equal_##KK(a.items[at - 1]KEY, x)) return at - 1; \
        } \
    } \
    /* r is the run at the start of a. */ \
    [[maybe_unused]] static inline size_t wh_within_run_##N(wh_run r, wh_t##N a, KT x) { \
        if (WH_COUNTS(KT) && wh_code(&x) - r.first < r.len) return wh_code(&x) - r.first; \
        return wh_seek_##N(a, x); \
    } \
    [[maybe_unused]] static inline size_t wh_row_##N(wh_t##N a, KT x) { \
        if (a.len == 0) return 0; \
        if (WH_COUNTS(KT)) { \
            uint64_t at = wh_code(&x) - wh_code(&a.items[0]KEY); \
            if (at < ((const wh_table *)a.room)->run && at < a.len) return at; \
        } \
        return wh_seek_##N(a, x); \
    } \
    /* The key is likely to be that of the item i. */ \
    [[maybe_unused]] static inline size_t wh_near_##N(wh_t##N a, KT x, size_t i) { \
        return i < a.len && wh_equal_##KK(a.items[i]KEY, x) ? i : wh_row_##N(a, x); \
    }
#define WH_ITSELF
#define WH_KEY .key

// In the inner loop for the rows that are as usual. What is not leaves that loop by 'break', before
// anything of the row is done, and the row is done again in the other way.
#define WH_QUICK_NEAR(a, x, i, KEY) ({ if (wh_code(&(a).items[i]KEY) != wh_code(&(x))) break; (i); })
// 'some' is a part of the run r.
#define WH_QUICK_RUN(r, some, x) ({ const auto wh_x = (x); if (wh_code(&wh_x) - (some).first >= (some).len) break; (size_t)(wh_code(&wh_x) - (r).first); })
#define WH_QUICK_NATURAL(x) ({ if ((x).small < 0) break; true; })
#define WH_QUICK_LESS(x, y) ({ const wh_int wh_x = (x), wh_y = (y); if ((wh_x.small | wh_y.small) < 0) break; \
    const int64_t wh_n = wh_x.small - wh_y.small; wh_small(wh_n < 0 ? 0 : wh_n); })
#define WH_QUICK(f, x, y) ({ const wh_int wh_x = (x), wh_y = (y); int64_t wh_n; \
    if (wh_is_big(wh_x) || wh_is_big(wh_y) || f(&wh_n, wh_x.small, wh_y.small) || wh_n < WH_LEAST) break; wh_small(wh_n); })
#define WH_QUICK_COMPARE(x, OP, y) ({ const wh_int wh_x = (x), wh_y = (y); if (wh_is_big(wh_x) || wh_is_big(wh_y)) break; wh_x.small OP wh_y.small; })
// Where the items of a whole block are looked at before it is known whether all of them are as usual.
#define WH_FLAT_COMPARE(x, OP, y) ({ const wh_int wh_x = (x), wh_y = (y); wh_odd |= wh_is_big(wh_x) | wh_is_big(wh_y); wh_x.small OP wh_y.small; })

// The number of the subsets of a set.
[[maybe_unused]] static size_t wh_subsets(size_t len) {
    if (len > 62) wh_stop("too many subsets to try");
    return (size_t)1 << len;
}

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
    /* A subset of a, made item by item: a itself until the first item that is left out. Then w has room for the rest. */ \
    [[maybe_unused]] static T *wh_part_##N(wh_t##N a, size_t len) { \
        wh_room *room; \
        T *w = wh_items_##N(a.len, a.len, &room); \
        if (len > 0) memcpy(w, a.items, len * sizeof(T)); \
        return w; \
    } \
    [[maybe_unused]] static wh_t##N wh_parted_##N(wh_t##N a, const T *w, size_t len) { \
        if (w == nullptr) return a; \
        /* the room comes just before the items */ \
        wh_table *r = (wh_table *)((char *)w - wh_rounded(sizeof(wh_table))); \
        r->room.used = len; \
        r->room.at = wh_here.at; \
        if (wh_resize(w, a.len * sizeof(T), len * sizeof(T))) r->room.size = len; \
        return (wh_t##N){ len, w, &r->room }; \
    } \
    /* The items of a that b has, or those that it does not have. */ \
    [[maybe_unused]] static wh_t##N wh_common_##N(wh_t##N a, wh_t##N b, bool has) { \
        wh_t##N c = { .len = 0 }; \
        for (size_t i = 0; i < a.len; i++) \
            if (wh_has_##N(b, a.items[i]) == has) c = wh_push_##N(c, a.items[i]); \
        return c; \
    } \
    /* The subset of a with the items whose bits are 1 in n. */ \
    [[maybe_unused]] static wh_t##N wh_subset_##N(wh_t##N a, uint64_t n) { \
        wh_t##N c = { .len = 0 }; \
        for (size_t i = 0; i < a.len; i++) \
            if (n >> i & 1) c = wh_push_##N(c, a.items[i]); \
        return c; \
    } \
    /* The items that a host made, which all differ. They are not copied. */ \
    [[maybe_unused]] static wh_t##N wh_view_##N(const T *items, size_t len) { \
        wh_table *r = wh_raw(sizeof *r); \
        *r = (wh_table){ .room = { .used = len, .size = len, .at = wh_here.at } }; \
        return (wh_t##N){ len, items, &r->room }; \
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
        if (len == 0) return (wh_t##N){ .len = 0 }; \
        wh_room *room; \
        wh_int *items = wh_items_##N(len, len, &room); \
        for (size_t i = 0; i < len; i++) items[i] = wh_small((int64_t)i); \
        ((wh_table *)room)->run = len; \
        room->at = wh_here.at; \
        return (wh_t##N){ len, items, room }; \
    }

// A map from KT to VT is its pairs, with each key once. Its keys are the set wh_t##S.
#define WH_MAP(N, KT, KK, VT, VK, S) \
    WH_ITEMS(N, wh_p##N, wh_table) \
    WH_ROW(N, KT, KK, WH_KEY) \
    [[maybe_unused]] static const wh_p##N *wh_find_##N(wh_t##N a, KT key) { \
        size_t i = wh_row_##N(a, key); \
        return i < a.len ? &a.items[i] : nullptr; \
    } \
    [[maybe_unused]] static wh_t##N wh_copy_##N(wh_t##N a) { \
        if (a.len == 0) return a; \
        WH_SEE("copy", a.len * sizeof(wh_p##N)); \
        wh_room *room; \
        wh_p##N *items = wh_items_##N(a.len, a.len, &room); \
        memcpy(items, a.items, a.len * sizeof(wh_p##N)); \
        room->at = wh_here.at; \
        const wh_table *r = (const wh_table *)a.room; \
        ((wh_table *)room)->run = wh_least(r->run, a.len); \
        wh_alike(room, r->like, wh_least(r->likes, a.len)); \
        return (wh_t##N){ a.len, items, room }; \
    } \
    [[maybe_unused]] static VT wh_at_##N(wh_t##N a, KT key) { \
        const wh_p##N *p = wh_find_##N(a, key); \
        if (p == nullptr) wh_stop("a key that was proved to be in a map is not there"); \
        return p->value; \
    } \
    [[maybe_unused]] static wh_t##N wh_view_##N(const wh_p##N *items, size_t len) { \
        wh_table *r = wh_raw(sizeof *r); \
        *r = (wh_table){ .room = { .used = len, .size = len, .at = wh_here.at } }; \
        return (wh_t##N){ len, items, &r->room }; \
    } \
    [[maybe_unused]] static inline VT wh_value_##N(wh_t##N a, size_t i) { \
        if (i >= a.len) wh_stop("a key that was proved to be in a map is not there"); \
        return a.items[i].value; \
    } \
    [[maybe_unused]] static inline VT *wh_cell_##N(wh_t##N a, size_t i) { \
        if (i >= a.len) wh_stop("a key that was proved to be in a map is not there"); \
        return &((wh_p##N *)a.items)[i].value; \
    } \
    /* Are the keys just the items of s? They are compared in order, and then one by one. */ \
    [[maybe_unused]] static bool wh_covers_##N(wh_t##N a, wh_t##S s) { \
        if (a.len != s.len) return false; \
        WH_SEE("cover", a.len); \
        if (WH_COUNTS(KT)) { \
            uint64_t differ = 0, runs = 0, first = a.len > 0 ? wh_code(&s.items[0]) : 0; \
            int64_t least = INT64_MAX; \
            for (size_t k = 0; k < a.len; k++) { \
                differ |= wh_code(&a.items[k].key) ^ wh_code(&s.items[k]); \
                runs |= wh_code(&s.items[k]) ^ (first + k); \
                if (WH_NUMBERS(VT)) { \
                    const int64_t one = (int64_t)wh_code(&a.items[k].value); \
                    least = one < least ? one : least; \
                } \
            } \
            if (differ == 0) { \
                if (a.len > 0) { \
                    wh_table *r = (wh_table *)a.room, *q = (wh_table *)s.room; \
                    wh_alike(a.room, s.items, a.len); \
                    if (WH_NUMBERS(VT)) r->least = least, r->leasts = a.len; \
                    if (runs == 0 && r->run < a.len) r->run = a.len; \
                    if (runs == 0 && q->run < a.len) q->run = a.len; \
                } \
                return true; \
            } \
        } \
        for (size_t i = 0; i < s.len; i++) \
            if (wh_near_##N(a, s.items[i], i) == a.len) return false; \
        return true; \
    } \
    /* The key is a new one. */ \
    [[maybe_unused]] static wh_t##N wh_put_##N(wh_t##N a, KT key, VT value) { return wh_push_##N(a, (wh_p##N){ key, value }); } \
    /* The first value of a key stays. */ \
    [[maybe_unused]] static wh_t##N wh_fresh_##N(wh_t##N a, KT key, VT value) { return wh_row_##N(a, key) < a.len ? a : wh_put_##N(a, key, value); } \
    /* No key is in both. */ \
    [[maybe_unused]] static wh_t##N wh_union_##N(wh_t##N a, wh_t##N b) { \
        if (a.len == 0) return b; \
        for (size_t i = 0; i < b.len; i++) a = wh_push_##N(a, b.items[i]); \
        return a; \
    } \
    [[maybe_unused]] static wh_t##N wh_over_##N(wh_t##N a, wh_t##N b) { \
        wh_t##N c = { .len = 0 }; \
        WH_SEE("copy", a.len * sizeof(wh_p##N)); \
        for (size_t i = 0; i < a.len; i++) { \
            const wh_p##N *p = wh_find_##N(b, a.items[i].key); \
            c = wh_push_##N(c, p != nullptr ? *p : a.items[i]); \
        } \
        return c; \
    } \
    /* The same, where a loop holds a. The first change copies it, and then own says that no other value has that room. */ \
    [[maybe_unused]] static wh_t##N wh_write_##N(wh_t##N a, wh_t##N b, bool *own) { \
        for (size_t i = 0; i < b.len; i++) { \
            const size_t k = wh_row_##N(a, b.items[i].key); \
            if (k >= a.len) continue; \
            if (!*own) a = wh_copy_##N(a), *own = true; \
            ((wh_p##N *)a.items)[k].value = b.items[i].value; \
            wh_change(a.room); \
            wh_filled(a.room); \
        } \
        return a; \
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
        a.room->at = wh_here.at; \
        return a; \
    }

// As they are printed. An item or a key that is there twice is an error.
#define WH_PARSE_SEQ(N, T, K) \
    [[maybe_unused]] static bool wh_parse_##N(const char **s, wh_t##N *out) { \
        *out = (wh_t##N){ .len = 0 }; \
        if (!wh_token(s, "[")) return false; \
        if (wh_token(s, "]")) return true; \
        do { \
            T x; \
            if (!wh_parse_##K(s, &x)) return false; \
            *out = wh_push_##N(*out, x); \
        } while (wh_token(s, ",")); \
        return wh_token(s, "]"); \
    }
#define WH_PARSE_TEXT(N) \
    [[maybe_unused]] static bool wh_parse_##N(const char **s, wh_t##N *out) { \
        *out = (wh_t##N){ .len = 0 }; \
        if (!wh_token(s, "\"")) return false; \
        while (**s != '"') { \
            wh_char x; \
            if (!wh_parse_letter(s, &x)) return false; \
            *out = wh_push_##N(*out, x); \
        } \
        ++*s; \
        return true; \
    }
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
        room->at = wh_here.at; \
        return (wh_bytes){ len, items, room }; \
    } \
    [[maybe_unused]] static bool wh_load_##N(const char *s, wh_t##N *out) { \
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
    [[maybe_unused]] static bool wh_load_##N(const char *s, wh_t##N *out) { \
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
            ok = wh_load_##M(name, &bytes); \
            if (ok) *out = wh_join_##N(*out, wh_seq_##N(1, (wh_t##M[]){ bytes })); \
            len = 1; \
        } \
        ok = ok && !ferror(f); \
        fclose(f); \
        return ok; \
    }
