// 生成版の接続部。wheel1 が作ったヘッダーだけを通して、ゲームの入口を呼ぶ。
// 状態と発音は、それを作った呼び出しの領域に置いたまま持ち、使う者がいなくなれば領域を捨てる。
#include "arcade.platform.h"
#include "platform.h"
#include "game.h"
#include <stdlib.h>

typedef struct { Wheel_Allocator *of; int users; } Room;
typedef struct { Room *home; Wheel_arcade_S state; size_t len, space; Wheel_arcade_E *events; Room **homes; } View;

static View now, held;

static void *grown(void *old, size_t count, size_t used, size_t size) {
    void *p = malloc(count * size);
    if (p == nullptr) abort();
    for (size_t i = 0; i < used * size; i++) ((unsigned char *)p)[i] = ((unsigned char *)old)[i];
    free(old);
    return p;
}

static Room *enter(void) {
    Room *r = grown(nullptr, 1, 0, sizeof *r);
    *r = (Room){ Wheel_Allocator__create(), 1 };
    return r;
}

static void leave(Room *r) {
    if (r == nullptr || --r->users > 0) return;
    Wheel_Allocator__destroy(r->of);
    free(r);
}

static void drop(View *v) {
    leave(v->home);
    for (size_t i = 0; i < v->len; i++) leave(v->homes[i]);
    v->home = nullptr, v->len = 0;
}

void begin(void) {
    drop(&now);
    now.home = enter();
    auto e = Wheel_arcade__Entry_init(now.home->of);
    if (e.failed || !e.defined) abort();
    now.state = e.value;
}

void update(int left, int right) {
    Room *r = enter();
    auto e = Wheel_arcade__Entry_update(r->of, now.state, (Wheel_port_Input){ { (Wheel_port_Button__Tag)left }, { (Wheel_port_Button__Tag)right } });
    if (e.failed || !e.defined) abort();
    leave(now.home);
    now.home = r, now.state = e.value.state;
    size_t more = e.value.sounds.len;
    if (now.len + more > now.space) {
        size_t space = 2 * (now.len + more);
        now.events = grown(now.events, space, now.len, sizeof *now.events);
        now.homes = grown(now.homes, space, now.len, sizeof *now.homes);
        now.space = space;
    }
    for (size_t i = 0; i < more; i++) now.events[now.len] = e.value.sounds.items[i], now.homes[now.len++] = r;
    r->users += (int)more;
}

void take(void) {
    drop(&held);
    View spare = held;
    held = now;
    now = (View){ now.home, now.state, 0, spare.space, spare.events, spare.homes };
    now.home->users++;
}

#ifdef RANGED
void mix(const Sample *block, size_t n, Mixed *out) {
    Wheel_Allocator *own = Wheel_Allocator__create();
    auto e = Wheel_arcade__Entry_mix(own, held.state, (Wheel__Seq_arcade_E){ held.len, held.events }, (Wheel__Seq__Int16){ n, block });
    if (e.failed || !e.defined || e.value.len != n) abort();
    for (size_t i = 0; i < n; i++) out[i] = e.value.items[i];
    Wheel_Allocator__destroy(own);
}

static int64_t small(uint16_t n) { return n; }
#else
void mix(const Sample *block, size_t n, Mixed *out) {
    Wheel_Allocator *own = Wheel_Allocator__create();
    Wheel_Int *given = Wheel_Allocator__alloc(own, n, sizeof *given);
    for (size_t i = 0; i < n; i++) given[i] = (Wheel_Int){ block[i], nullptr };
    auto e = Wheel_arcade__Entry_mix(own, held.state, (Wheel__Seq_arcade_E){ held.len, held.events }, (Wheel__Seq__Int){ n, given });
    if (e.failed || !e.defined || e.value.len != n) abort();
    const void *large = nullptr;
    for (size_t i = 0; i < n; i++) {
        out[i] = e.value.items[i].small;
        if (e.value.items[i].large != nullptr) large = e.value.items[i].large;
    }
    if (large != nullptr) abort();
    Wheel_Allocator__destroy(own);
}

static int64_t small(Wheel_Int n) {
    if (n.large != nullptr) abort();
    return n.small;
}
#endif

static_assert(PAPER == (int)Wheel_port_Ink__Case_Paper && ROSE == (int)Wheel_port_Ink__Case_Rose && C == (int)Wheel_port_Button__Case_C);

void draw(void) {
    Wheel_Allocator *own = Wheel_Allocator__create();
    auto e = Wheel_arcade__Entry_draw(own, now.state);
    if (e.failed || !e.defined) abort();
    for (size_t i = 0; i < e.value.len; i++) {
        const Wheel_port_Draw *d = &e.value.items[i];
        switch (d->tag) {
            case Wheel_port_Draw__Case_Box:
                box(small(d->as_Box.p0), small(d->as_Box.p1), small(d->as_Box.p2), small(d->as_Box.p3), (int)d->as_Box.p4.tag);
                break;
            case Wheel_port_Draw__Case_Label:
                label(small(d->as_Label.p0), small(d->as_Label.p1), (const char *)d->as_Label.p2.data, d->as_Label.p2.bytes, (int)d->as_Label.p3.tag);
                break;
            case Wheel_port_Draw__Case_Restart:
                restart(small(d->as_Restart.p0), small(d->as_Restart.p1), small(d->as_Restart.p2), small(d->as_Restart.p3), (const char *)d->as_Restart.p4.data, d->as_Restart.p4.bytes);
        }
    }
    Wheel_Allocator__destroy(own);
}

void end(void) {
    for (View *v = &now; v != nullptr; v = v == &now ? &held : nullptr) {
        drop(v);
        free(v->events), free(v->homes);
        *v = (View){};
    }
}
