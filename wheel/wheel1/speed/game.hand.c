// 手書きの比較実装。個体は、規則の結果に現れない弾を省き、参加者は構造体の場所で表す。確保はしない。
#include "game.h"
#include <stdlib.h>

typedef struct { int hp[2], wait, held[2]; } State;

static State now, held;
static uint32_t pending, taken;      // 発音の列は、和だけが音声に現れる。

static const int twice[] = { 1, 2, 1, 1 }, power[] = { 0, 4, 7, 3 };

static bool over(const State *s) { return s->hp[0] == 0 || s->hp[1] == 0; }

static int hurt(int hp, int attack, int guard) {
    int each = power[attack] - (guard == C ? 3 : 0);
    if (each <= 0) return hp;
    int loss = each * twice[attack];
    return hp < loss ? 0 : hp - loss;
}

void begin(void) {
    now = (State){ { 30, 30 }, 59, { IDLE, IDLE } };
    pending = 0;
}

void update(int left, int right) {
    if (over(&now)) return;
    now.held[0] = left, now.held[1] = right;
    if (now.wait > 0) {
        now.wait--;
        return;
    }
    now.hp[0] = hurt(now.hp[0], right, left);
    now.hp[1] = hurt(now.hp[1], left, right);
    now.wait = 59;
    if (__builtin_add_overflow(pending, (uint32_t)(power[left] * twice[left] + power[right] * twice[right]), &pending)) abort();
}

void take(void) {
    held = now;
    taken = pending;
    pending = 0;
}

void mix(const Sample *block, size_t n, Mixed *out) {
    if (n == 0) abort();
    bool low = held.hp[0] <= 8 || held.hp[1] <= 8;
    // 発音の和は、取得せずに 2 億回以上続けて撃たない限り 31 ビットに収まる。
    if (taken >= INT32_MAX) abort();
    int32_t gain = (int32_t)taken + (low && !over(&held));
#ifdef RANGED
    // 65535 で飽和するので、積は 32 ビットに収まる。
    if (gain > 65535) gain = 65535;
#endif
    for (size_t i = 0; i < n; i++) out[i] = (Mixed)gain * block[i];
}

#define LABEL(x, y, text, ink) label(x, y, text, sizeof text - 1, ink)

static void ship(int x, int ink, bool right) {
    // 左右は、中心の線で折り返した形になる。
    #define AT(dx, w) (right ? x - (dx) - (w) : x + (dx))
    box(AT(0, 72), 119, 72, 3, MUTED);
    box(AT(13, 42), 80, 42, 32, ink);
    box(AT(19, 30), 74, 30, 6, ink);
    box(AT(5, 8), 68, 8, 28, ink);
    box(AT(9, 8), 82, 8, 20, ink);
    box(AT(25, 34), 91, 34, 14, SLATE);
    box(AT(42, 14), 94, 14, 5, PAPER);
    box(AT(21, 15), 78, 15, 4, PAPER);
    box(AT(14, 10), 112, 10, 6, ink);
    box(AT(40, 10), 112, 10, 6, ink);
    box(AT(61, 10), 104, 10, 8, ink);
    #undef AT
}

void draw(void) {
    const State *s = &now;
    int l = s->hp[0], r = s->hp[1];
    LABEL(16, 16, "01 / BLUE", BLUE);
    LABEL(392, 16, "02 / RED", RED);
    box(16, 34, 180, 8, MUTED);
    box(284, 34, 180, 8, MUTED);
    box(16, 34, 6 * l, 8, BLUE);
    box(284, 34, 6 * r, 8, RED);
    LABEL(196, 16, "DOUBLE BEAT", PAPER);
    LABEL(208, 34, "/  VS  /", GOLD);
    box(30, 55, 420, 2, MUTED);
    box(30, 55, 7 * s->wait, 2, GOLD);
    if (!over(s)) LABEL(200, 112, "HOLD A KEY", GOLD);
    else if (l == r) LABEL(200, 112, "DOUBLE KO", GOLD);
    else if (l > 0) LABEL(200, 112, "BLUE WINS", GOLD);
    else LABEL(200, 112, "RED WINS", GOLD);
    ship(47, BLUE, false);
    box(16, 141, 162, 22, s->held[0] == A ? INDIGO : SLATE);
    LABEL(27, 148, "A   TWIN    4+4", PAPER);
    box(16, 168, 162, 22, s->held[0] == B ? INDIGO : SLATE);
    LABEL(27, 175, "S   HEAVY     7", PAPER);
    box(16, 195, 162, 22, s->held[0] == C ? INDIGO : SLATE);
    LABEL(27, 202, "D   GUARD   3/3", PAPER);
    ship(433, RED, true);
    box(302, 141, 162, 22, s->held[1] == A ? ROSE : SLATE);
    LABEL(314, 148, "TWIN    4+4   J", PAPER);
    box(302, 168, 162, 22, s->held[1] == B ? ROSE : SLATE);
    LABEL(314, 175, "HEAVY     7   K", PAPER);
    box(302, 195, 162, 22, s->held[1] == C ? ROSE : SLATE);
    LABEL(314, 202, "GUARD   3/3   L", PAPER);
    LABEL(187, 240, "ESC   /   QUIT", PAPER);
    if (over(s)) restart(184, 154, 112, 32, "PLAY AGAIN", sizeof "PLAY AGAIN" - 1);
}

void end(void) {}
