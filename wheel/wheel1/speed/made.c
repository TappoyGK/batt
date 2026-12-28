// 生成版の接続部。wheel1 が命中処理から作った C を -include で先に読み込む。
// 番号と数は両方の版で同じ int64_t なので、入力の並びを写さずに、集合と写像として渡す。
#include "impact.h"

static_assert(sizeof(Row) == sizeof(wh_p2) && sizeof(Row) == sizeof(wh_p4) && sizeof(Row) == sizeof(wh_p5));

typedef struct { wh_t0 w; wh_t3 hits; wh_t4 target; wh_t5 power; } Given;

static Given given(const Input *in) {
    return (Given){
        { wh_view_1((const wh_entity *)in->player, in->players), wh_view_2((const wh_p2 *)in->hp, in->hps) },
        wh_view_3((const wh_entity *)in->hit, in->hits), wh_view_4((const wh_p4 *)in->target, in->targets), wh_view_5((const wh_p5 *)in->power, in->powers)
    };
}

static void show(wh_t0 w) {
    wh_t1 alive = d0(w);
    consume((const Row *)w.p1.items, w.p1.len, (const int64_t *)alive.items, alive.len);
}

bool advance(const Input *in) {
    Given g = given(in);
    wh_exit_0 e;
    bool ok = h0(true, g.w, g.hits, g.target, g.power, &e);
    if (ok) show(e.value);
    wh_release();
    return ok;
}

bool replay(const Input *in) {
    Given g = given(in);
    wh_exit_6 e;
    bool ok = h1(true, g.w, g.hits, g.target, g.power, &e);
    if (ok) show(e.value.p0), show(e.value.p1);
    wh_release();
    return ok;
}
