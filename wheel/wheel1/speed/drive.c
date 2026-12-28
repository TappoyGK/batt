// 両方の版に同じ入力を渡し、結果を照合するか、時間とメモリを測る共通のホスト。
//   check                                    8 条件と、並びや値を変えた入力の答えを、独立の計算と照合する
//   time <呼び出し> <人数> <行き先> <反復>   反復の全体にかかったナノ秒
//   peak <呼び出し> <人数> <行き先> <反復>   プロセスの最大常駐バイト数
#include "impact.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/resource.h>
#include <time.h>

static uint64_t total;
static struct { Row *hp; int64_t *alive; size_t players, count; } seen[2];
static int worlds;
static bool keeps;

// 測るときは和だけを取る。照合するときは写しておく。
void consume(const Row *hp, size_t players, const int64_t *alive, size_t count) {
    uint64_t t = count;
    for (size_t i = 0; i < players; i++) t += (uint64_t)hp[i].key * 3 + (uint64_t)hp[i].value;
    for (size_t i = 0; i < count; i++) t += (uint64_t)alive[i] * 5;
    total = total * 31 + t;
    if (!keeps) return;
    if (worlds == 2) abort();
    typeof(&seen[0]) s = &seen[worlds++];
    s->hp = memcpy(realloc(s->hp, (players + 1) * sizeof(Row)), hp, players * sizeof(Row));
    s->alive = memcpy(realloc(s->alive, (count + 1) * sizeof(int64_t)), alive, count * sizeof(int64_t));
    s->players = players, s->count = count;
}

typedef struct { Input in; Row *start; } Case;

static void *room(size_t count, size_t size) {
    void *p = malloc((count + 1) * size);
    if (p == nullptr) abort();
    return p;
}

static Case made(size_t players, bool even) {
    size_t hits = 4 * players;
    int64_t *player = room(players, sizeof *player), *hit = room(hits, sizeof *hit);
    Row *start = room(players, sizeof(Row)), *hp = room(players, sizeof(Row)), *target = room(hits, sizeof(Row)), *power = room(hits, sizeof(Row));
    for (size_t i = 0; i < players; i++) player[i] = (int64_t)i, start[i] = (Row){ (int64_t)i, 100 };
    for (size_t i = 0; i < hits; i++) {
        hit[i] = (int64_t)i;
        target[i] = (Row){ (int64_t)i, even ? (int64_t)(i % players) : 0 };
        power[i] = (Row){ (int64_t)i, 1 + (int64_t)(i % 7) };
    }
    return (Case){ { players, players, hits, hits, hits, player, hp, hit, target, power }, start };
}

static bool run(const Case *c, bool both) {
    memcpy(c->in.hp, c->start, c->in.hps * sizeof(Row));
    return (both ? replay : advance)(&c->in);
}

// 照合。ここでは二重のループで素直に計算する。

static const Row *found(const Row *rows, size_t n, int64_t key) {
    for (size_t i = 0; i < n; i++)
        if (rows[i].key == key) return &rows[i];
    return nullptr;
}

static bool fits(const Input *in, const Row *hp) {
    if (in->hps != in->players || in->targets != in->hits || in->powers != in->hits) return false;
    for (size_t i = 0; i < in->players; i++) {
        const Row *h = found(hp, in->hps, in->player[i]);
        if (h == nullptr || h->value < 0) return false;
    }
    for (size_t i = 0; i < in->hits; i++) {
        const Row *t = found(in->target, in->targets, in->hit[i]), *p = found(in->power, in->powers, in->hit[i]);
        if (t == nullptr || p == nullptr || p->value < 0) return false;
        const Row *h = found(hp, in->hps, t->value);
        if (h == nullptr || h->value == 0) return false;
    }
    return true;
}

static void same(const Case *c, int world, bool updated, const char *name) {
    const Input *in = &c->in;
    if (seen[world].players != in->players) goto wrong;
    size_t alive = 0;
    for (size_t i = 0; i < in->players; i++) {
        int64_t key = in->player[i], left = found(c->start, in->players, key)->value;
        for (size_t k = 0; updated && k < in->hits; k++)
            if (found(in->target, in->hits, in->hit[k])->value == key) {
                int64_t a = found(in->power, in->hits, in->hit[k])->value;
                left = left < a ? 0 : left - a;
            }
        const Row *h = found(seen[world].hp, in->players, key);
        if (h == nullptr || h->value != left) goto wrong;
        bool lives = false;
        for (size_t k = 0; k < seen[world].count; k++) lives |= seen[world].alive[k] == key;
        if (lives != (left > 0)) goto wrong;
        alive += left > 0;
    }
    if (alive == seen[world].count) return;
wrong:
    fprintf(stderr, "wrong answer: %s\n", name);
    exit(1);
}

static void compare(const Case *c, const char *name) {
    for (int both = 0; both < 2; both++) {
        worlds = 0;
        bool want = fits(&c->in, c->start), got = run(c, both);
        if (got != want || worlds != (want ? 1 + both : 0)) {
            fprintf(stderr, "%s: %s, wanted %s\n", name, got ? "accepted" : "refused", want ? "accepted" : "refused");
            exit(1);
        }
        if (!want) continue;
        if (both) same(c, 0, false, name);
        same(c, both, true, name);
    }
}

static uint32_t state = 1;
static size_t draw(size_t n) { return (state = state * 1664525u + 1013904223u) / 7 % n; }

static void shuffle(void *items, size_t n, size_t size) {
    unsigned char *p = items, t[16];
    for (size_t i = n; i > 1; i--) {
        size_t k = draw(i);
        memcpy(t, p + (i - 1) * size, size), memcpy(p + (i - 1) * size, p + k * size, size), memcpy(p + k * size, t, size);
    }
}

static void dropped(Case *c) {
    free((void *)c->in.player), free(c->in.hp), free((void *)c->in.hit), free((void *)c->in.target), free((void *)c->in.power), free(c->start);
}

// 番号の付け方、並び、死亡者、条件の破れを変える。
static size_t varied(void) {
    size_t count = 0;
    for (int round = 0; round < 4000; round++, count++) {
        Case c = made(draw(4) == 0 ? draw(3) : draw(40), draw(2));
        Input *in = &c.in;
        int64_t *player = (int64_t *)in->player, *hit = (int64_t *)in->hit;
        Row *target = (Row *)in->target, *power = (Row *)in->power;
        size_t n = in->players, hits = in->hits;
        int64_t base = draw(2) ? 0 : (int64_t)draw(1000) - 500, step = draw(3) ? 1 : 1 + (int64_t)draw(900);
        for (size_t i = 0; i < n; i++) player[i] = c.start[i].key = base + (int64_t)i * step, c.start[i].value = draw(6) ? (int64_t)draw(40) + 1 : 1;
        for (size_t i = 0; i < hits; i++) target[i].value = base + (int64_t)draw(n) * step, power[i].value = draw(9) ? (int64_t)draw(12) : INT64_MAX - (int64_t)draw(3);
        if (n > 0 && draw(3) == 0) c.start[draw(n)].value = 0;
        if (n > 0 && draw(4) == 0) c.start[draw(n)].value = INT64_MAX;
        if (draw(4) == 0) shuffle(player, n, sizeof *player);
        if (draw(4) == 0) shuffle(c.start, n, sizeof(Row));
        if (draw(4) == 0) shuffle(hit, hits, sizeof *hit);
        if (draw(4) == 0) shuffle(target, hits, sizeof(Row));
        if (draw(4) == 0) shuffle(power, hits, sizeof(Row));
        if (hits > 0 && draw(4) == 0) {
            size_t k = draw(hits);
            switch (draw(9)) {
                case 0: power[k].value = -1; break;
                case 1: power[k].value = INT64_MIN; break;
                case 2: power[k].key = (int64_t)hits + 5; break;
                case 3: target[k].key = -1; break;
                case 4: target[k].value = base + (int64_t)n * step; break;
                case 5: c.start[draw(n)].value = draw(2) ? -1 : INT64_MIN + 5; break;
                case 6: c.start[draw(n)].key = base - 1; break;
                case 7: in->powers--; break;
                default: in->hps--; break;
            }
        }
        char name[32];
        snprintf(name, sizeof name, "input %d", round);
        compare(&c, name);
        dropped(&c);
    }
    return count;
}

int main(int argc, char **argv) {
    if (argc == 2 && strcmp(argv[1], "check") == 0) {
        keeps = true;
        size_t count = varied();
        for (int k = 0; k < 4; k++, count++) {
            Case c = made(k / 2 ? 1024 : 64, k % 2);
            compare(&c, "a condition");
            dropped(&c);
        }
        printf("matched %zu\n", count);
        return 0;
    }
    if (argc != 6) return 2;
    bool both = strcmp(argv[2], "replay") == 0;
    size_t times = strtoull(argv[5], nullptr, 10);
    Case c = made(strtoull(argv[3], nullptr, 10), strcmp(argv[4], "even") == 0);
    if (!run(&c, both)) return 1;
    uint64_t start = clock_gettime_nsec_np(CLOCK_UPTIME_RAW);
    for (size_t i = 0; i < times; i++)
        if (!run(&c, both)) return 1;
    uint64_t taken = clock_gettime_nsec_np(CLOCK_UPTIME_RAW) - start;
    struct rusage use;
    if (getrusage(RUSAGE_SELF, &use) != 0) return 1;
    printf("%llu %llu\n", strcmp(argv[1], "time") == 0 ? taken : (unsigned long long)use.ru_maxrss, (unsigned long long)total);
    return 0;
}
