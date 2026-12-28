// 手書きの比較実装。並びが揃った入力と通し番号の個体には表を使わず、それ以外はハッシュ表で対応を付ける。
#include "impact.h"
#include <stdlib.h>
#include <string.h>

// キーから行を引く表。0 は空で、ほかは行番号に 1 を足したもの。
typedef struct { size_t mask; uint32_t *slot; } Index;

static size_t spread(int64_t key) {
    uint64_t h = (uint64_t)key * 0x9E3779B97F4A7C15u;
    return (size_t)(h ^ h >> 32);
}

static void *take(size_t count, size_t size) {
    void *p = calloc(count == 0 ? 1 : count, size);
    if (p == nullptr) abort();
    return p;
}

static Index indexRows(const Row *rows, size_t n) {
    size_t size = 16;
    while (size < 2 * n) size *= 2;
    Index x = { size - 1, take(size, sizeof(uint32_t)) };
    for (size_t i = 0; i < n; i++) {
        size_t h = spread(rows[i].key) & x.mask;
        while (x.slot[h] != 0) h = (h + 1) & x.mask;
        x.slot[h] = (uint32_t)i + 1;
    }
    return x;
}

static size_t find(const Index *x, const Row *rows, int64_t key) {
    for (size_t h = spread(key) & x->mask;; h = (h + 1) & x->mask) {
        if (x->slot[h] == 0) return SIZE_MAX;
        if (rows[x->slot[h] - 1].key == key) return x->slot[h] - 1;
    }
}

// 並びが違う入力。先に全部の条件を調べてから更新する。
static bool general(const Input *in, Row *hp) {
    bool ok = true;
    Index players = indexRows(in->hp, in->players), targets = indexRows(in->target, in->hits), powers = indexRows(in->power, in->hits);
    uint32_t *slot = take(in->hits, sizeof *slot);
    int64_t *amount = take(in->hits, sizeof *amount);
    for (size_t i = 0; ok && i < in->players; i++) ok = in->hp[i].value >= 0 && find(&players, in->hp, in->player[i]) != SIZE_MAX;
    for (size_t i = 0; ok && i < in->hits; i++) {
        size_t t = find(&targets, in->target, in->hit[i]), p = find(&powers, in->power, in->hit[i]);
        ok = t != SIZE_MAX && p != SIZE_MAX && in->power[p].value >= 0;
        if (!ok) break;
        size_t s = find(&players, in->hp, in->target[t].value);
        ok = s != SIZE_MAX && in->hp[s].value > 0;
        if (!ok) break;
        slot[i] = (uint32_t)s;
        amount[i] = in->power[p].value;
    }
    if (ok) {
        if (hp != in->hp) memcpy(hp, in->hp, in->players * sizeof *hp);
        for (size_t i = 0; i < in->hits; i++) {
            int64_t left = hp[slot[i]].value - amount[i];
            hp[slot[i]].value = left < 0 ? 0 : left;
        }
    }
    free(players.slot), free(targets.slot), free(powers.slot), free(slot), free(amount);
    return ok;
}

// from 発目から先は並びが違う。それまでの更新は済んでいて、人は通し番号で、初めは全員が生きていた。
static bool rest(const Input *in, Row *hp, size_t from) {
    bool ok = true;
    Index targets = indexRows(in->target, in->hits), powers = indexRows(in->power, in->hits);
    for (size_t i = from; ok && i < in->hits; i++) {
        size_t t = find(&targets, in->target, in->hit[i]), p = find(&powers, in->power, in->hit[i]);
        ok = t != SIZE_MAX && p != SIZE_MAX && in->power[p].value >= 0;
        if (!ok) break;
        size_t s = (size_t)((uint64_t)in->target[t].value - (uint64_t)in->player[0]);
        ok = s < in->players;
        if (!ok) break;
        int64_t left = hp[s].value - in->power[p].value;
        hp[s].value = left < 0 ? 0 : left;
    }
    free(targets.slot), free(powers.slot);
    return ok;
}

// 結果を hp に書く。hp は入力の hp と同じでもよい。条件の検査と更新を、弾の一つのループで行う。
static bool impact(const Input *in, Row *hp) {
    if (in->hps != in->players || in->targets != in->hits || in->powers != in->hits) return false;
    const Row *old = in->hp, *target = in->target, *power = in->power;
    const int64_t *player = in->player, *hit = in->hit;
    size_t n = in->players, hits = in->hits;
    if (n == 0) return hits == 0;
    uint64_t first = (uint64_t)player[0], differ = 0;
    int64_t low = INT64_MAX;
    for (size_t i = 0; i < n; i++) {
        differ |= (uint64_t)(old[i].key ^ player[i]) | ((uint64_t)player[i] ^ (first + i));
        low = old[i].value < low ? old[i].value : low;
    }
    if (low < 0) return false;
    // 初めから HP が 0 の人がいれば、更新後の HP からは区別できない。
    if (differ != 0 || low == 0) return general(in, hp);
    if (hp != old) memcpy(hp, old, n * sizeof *hp);
    for (size_t i = 0; i < hits; i++) {
        size_t s = (size_t)((uint64_t)target[i].value - first);
        if (((target[i].key ^ hit[i]) | (power[i].key ^ hit[i])) != 0) return rest(in, hp, i);
        if (power[i].value < 0 || s >= n) return false;
        int64_t left = hp[s].value - power[i].value;
        hp[s].value = left < 0 ? 0 : left;
    }
    return true;
}

static void show(const Row *hp, size_t n) {
    int64_t *alive = malloc((n == 0 ? 1 : n) * sizeof *alive);
    if (alive == nullptr) abort();
    size_t count = 0;
    for (size_t i = 0; i < n; i++) {
        alive[count] = hp[i].key;
        count += hp[i].value > 0;
    }
    consume(hp, n, alive, count);
    free(alive);
}

bool advance(const Input *in) {
    if (!impact(in, in->hp)) return false;
    show(in->hp, in->players);
    return true;
}

bool replay(const Input *in) {
    Row *hp = malloc((in->players == 0 ? 1 : in->players) * sizeof *hp);
    if (hp == nullptr) abort();
    bool ok = impact(in, hp);
    if (ok) {
        show(in->hp, in->players);
        show(hp, in->players);
    }
    free(hp);
    return ok;
}
