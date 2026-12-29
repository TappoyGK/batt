"""対戦ゲームを C のプラットフォームから動かし、設計側の Python モデルと比べる。

    python3 -B wheel/wheel1/check_game.py <wheel1 の実行ファイル>

- 取得順: 四手の対戦で、各手の音声の取得を 0〜2 回とする 81 通りと、無作為な操作の列（更新、描画、取得、合成、再戦）。
  取得した後に更新しても、取得した状態と発音の列は変わらない。呼び出しごとに別の領域を渡し、使う値がなくなり次第捨てる。
- 規則: HP 0〜30 の左右の組と入力 16 通りの、15,376 通り。個体は番号でなく、同じか違うかだけを比べる。
- 入口: 食い違う 11 例の拒否、同じプラットフォームを使う別のアプリ、宣言に合わない引数での停止。
- 並行: 更新と、描画、合成を別々のスレッドで行う。
- SDL3 があれば、設計側の play.py --check を、モデルの代わりに翻訳したゲームで行う。

最適化の有無と、Clang の設定を変えて試す。環境変数 SEED で無作為な列を変える。
"""
from amount import many, ways
from concurrent.futures import ThreadPoolExecutor
import ctypes
from itertools import product
import os
from pathlib import Path
import random
import subprocess
import sys
import tempfile

from check_effects import CC, HERE, SAFE, asked, need, write

GAME = HERE.parent / "design" / "examples" / "game"
sys.path.insert(0, str(GAME))
import model
import play

WAYS = ways([([], ["-O2"]), (["--direct"], ["-O0"]), ([], SAFE), (["--direct"], SAFE)])
BUTTONS = ("Idle", "A", "B", "C")
SCRIPTS = many(60)

# 標準入力の一行が一つの操作。同じ領域の値を使う者を数え、いなくなれば捨てる。
HOST = r"""
#include "arcade.platform.h"
#include "platform.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct { Wheel_Allocator *of; int users; } room;
static room *enter(void) { room *r = malloc(sizeof *r); *r = (room){ Wheel_Allocator__create(), 1 }; return r; }
static void leave(room *r) { if (r != nullptr && --r->users == 0) Wheel_Allocator__destroy(r->of), free(r); }
enum { MANY = 4096 };
typedef struct { room *home; Wheel_arcade_S state; size_t len; Wheel_arcade_E events[MANY]; room *homes[MANY]; } view;
static view now, held;
static void drop(view *v) {
    leave(v->home);
    for (size_t i = 0; i < v->len; i++) leave(v->homes[i]);
    *v = (view){};
}
static void need(bool ok) { if (!ok) fprintf(stderr, "bad exit\n"), exit(9); }
static Wheel_port_Button button(char c) { return (Wheel_port_Button){ c == 'I' ? Wheel_port_Button__Case_Idle : c == 'A' ? Wheel_port_Button__Case_A : c == 'B' ? Wheel_port_Button__Case_B : Wheel_port_Button__Case_C }; }
static void start(void) {
    drop(&now);
    now.home = enter();
    auto e = Wheel_arcade__Entry_init(now.home->of);
    need(e.defined && !e.failed);
    now.state = e.value;
}
static void step(char left, char right) {
    room *r = enter();
    auto e = Wheel_arcade__Entry_update(r->of, now.state, (Wheel_port_Input){ .left = button(left), .right = button(right) });
    need(e.defined && !e.failed && now.len + e.value.sounds.len <= MANY);
    leave(now.home);
    now.home = r, now.state = e.value.state;
    for (size_t i = 0; i < e.value.sounds.len; i++) {
        now.events[now.len] = e.value.sounds.items[i];
        now.homes[now.len++] = r, r->users++;
    }
}
static const char *inks[] = { "Paper", "Muted", "Blue", "Red", "Gold", "Slate", "Indigo", "Rose" };
static long long whole(Wheel_Int n) { need(n.large == nullptr); return n.small; }
static void words(Wheel_Text t) { printf(" '%.*s'", (int)t.bytes, (const char *)t.data); }
static void draw(void) {
    room *r = enter();
    auto e = Wheel_arcade__Entry_draw(r->of, now.state);
    need(e.defined && !e.failed);
    for (size_t i = 0; i < e.value.len; i++) {
        Wheel_port_Draw d = e.value.items[i];
        switch (d.tag) {
            case Wheel_port_Draw__Case_Box:
                printf("Box %lld %lld %lld %lld %s; ", whole(d.as_Box.p0), whole(d.as_Box.p1), whole(d.as_Box.p2), whole(d.as_Box.p3), inks[d.as_Box.p4.tag]);
                break;
            case Wheel_port_Draw__Case_Label:
                printf("Label %lld %lld", whole(d.as_Label.p0), whole(d.as_Label.p1)), words(d.as_Label.p2), printf(" %s; ", inks[d.as_Label.p3.tag]);
                break;
            case Wheel_port_Draw__Case_Restart:
                printf("Restart %lld %lld %lld %lld", whole(d.as_Restart.p0), whole(d.as_Restart.p1), whole(d.as_Restart.p2), whole(d.as_Restart.p3)), words(d.as_Restart.p4), printf("; ");
        }
    }
    printf("\n");
    leave(r);
}
static void acquire(void) {
    drop(&held);
    held = now;
    if (now.home != nullptr) now.home->users++;
    now.len = 0;
}
static void mix(char *s) {
    Wheel_Int block[64];
    size_t n = 0;
    for (char *p = strtok(s, " \n"); p != nullptr; p = strtok(nullptr, " \n")) block[n++].small = atoll(p), block[n - 1].large = nullptr;
    room *r = enter();
    auto e = Wheel_arcade__Entry_mix(r->of, held.state, (Wheel__Seq_arcade_E){ held.len, held.events }, (Wheel__Seq__Int){ n, block });
    need(e.defined && !e.failed && e.value.len == n);
    for (size_t i = 0; i < n; i++) printf("%lld ", whole(e.value.items[i]));
    printf("\n");
    leave(r);
}
int main(void) {
    static char s[4096];
    start();
    while (fgets(s, sizeof s, stdin) != nullptr)
        switch (*s) {
            case 'n': start(); break;
            case 'u': for (int k = atoi(s + 3); k > 0; k--) step(s[1], s[2]); break;
            case 'd': draw(); break;
            case 'a': acquire(); break;
            case 'm': mix(s + 1); break;
            default: return 8;
        }
    drop(&now), drop(&held);
    return 0;
}
"""

# 任意の状態から一手進める入口
PROBE = {
    "seen.spec.wh": """use port
record Seen {
    left: ℕ
    right: ℕ
    wait: ℕ
    held: port.Input
    sounds: Seq[ℕ]
    kept: Bool
    apart: Bool
}
""",
    "probe.platform.wh": """use duel
use port
use seen
entry fn act(left: ℕ, right: ℕ, input: port.Input): seen.Seen !{fresh duel.Player, fresh duel.Bullet}
    failed ⇔ false
""",
    "main.entry.wh": """on probe
use duel
use port
use seen
impl fn act(left: ℕ, right: ℕ, input: port.Input): seen.Seen !{fresh duel.Player, fresh duel.Bullet} {
    let a: duel.Player ≔ fresh duel.Player
    let b: duel.Player ≔ fresh duel.Player
    let old: duel.State ≔ duel.State {
        left ≔ duel.Fighter { who ≔ a, hp ≔ left }, right ≔ duel.Fighter { who ≔ b, hp ≔ right }, wait ≔ 0, held ≔ input
    }
    let next: port.Update[duel.State, ℕ] ≔ duel.step!(old, input)
    seen.Seen {
        left ≔ next.state.left.hp, right ≔ next.state.right.hp, wait ≔ next.state.wait, held ≔ next.state.held, sounds ≔ next.sounds
        kept ≔ next.state.left.who = a ∧ next.state.right.who = b, apart ≔ next.state.left.who ≠ next.state.right.who
    }
}
""",
}
PROBING = r"""
#include "probe.platform.h"
#include "platform.h"
#include <stdio.h>
int main(void) {
    for (int l = 0; l <= 30; l++) for (int r = 0; r <= 30; r++) for (unsigned a = 0; a < 4; a++) for (unsigned b = 0; b < 4; b++) {
        Wheel_Allocator *home = Wheel_Allocator__create();
        auto e = Wheel_probe__Entry_act(home, (Wheel_Int){ .small = l }, (Wheel_Int){ .small = r }, (Wheel_port_Input){ { a }, { b } });
        printf("%lld %lld %lld %u %u %d %d %d", (long long)e.value.left.small, (long long)e.value.right.small, (long long)e.value.wait.small,
            e.value.held.left.tag, e.value.held.right.tag, e.value.kept, e.value.apart, e.failed || !e.defined);
        for (size_t i = 0; i < e.value.sounds.len; i++) printf(" %lld", (long long)e.value.sounds.items[i].small);
        printf("\n");
        Wheel_Allocator__destroy(home);
    }
}
"""

METER = """on arcade
use port
impl[ℕ, port.Button, !{}, !{}]
impl fn init(): ℕ { 9223372036854775806 }
impl fn update(state: ℕ, input: port.Input): port.Update[ℕ, port.Button] {
    port.Update { state ≔ state + 1, sounds ≔ [input.left] }
}
impl fn draw(state: ℕ): Seq[port.Draw] { [port.Restart(state, 0, 0, 0, "é\\0")] }
impl fn mix(state: ℕ, events: Seq[port.Button], block: Seq[ℤ]): (indices(block) → ℤ) {
    { i ↦ state × block[i] + ∑(j ∈ indices(events)) (if events[j] = port.B then 1 else 0) | i ∈ indices(block) }
}
"""
METERING = r"""
#include "arcade.platform.h"
#include "platform.h"
#include <stdio.h>
static void show(Wheel_Int n) {
    if (n.large == nullptr) { printf("%lld\n", (long long)n.small); return; }
    printf("%s%u", n.large->negative ? "-" : "", n.large->digits[n.large->len - 1]);
    for (size_t i = n.large->len - 1; i-- > 0;) printf("%09u", n.large->digits[i]);
    printf("\n");
}
int main(void) {
    // 毎回、前の領域を捨てる。64 ビットに収まらない数も、次の状態に残る。
    Wheel_Allocator *home = Wheel_Allocator__create();
    Wheel_arcade_S state = Wheel_arcade__Entry_init(home).value;
    Wheel_Allocator *kept = Wheel_Allocator__create();
    Wheel_arcade_E events[4];
    for (int i = 0; i < 4; i++) {
        Wheel_Allocator *next = Wheel_Allocator__create();
        auto e = Wheel_arcade__Entry_update(next, state, (Wheel_port_Input){ { Wheel_port_Button__Case_B }, { Wheel_port_Button__Case_A } });
        events[i] = Wheel_arcade__Entry_update(kept, state, (Wheel_port_Input){ { (Wheel_port_Button__Tag)(i % 2 + 1) }, {} }).value.sounds.items[0];
        Wheel_Allocator__destroy(home);
        home = next, state = e.value.state;
        auto d = Wheel_arcade__Entry_draw(home, state).value.items[0].as_Restart;
        show(d.p0);
        printf("%zu %d\n", d.p4.bytes, d.p4.data[2]);
    }
    uint32_t digits[] = { 1, 0, 999999999 };
    Wheel_Digits large = { true, 3, digits };
    Wheel_Int block[] = { { .small = 1 }, { .small = INT64_MIN }, { .large = &large }, { .small = -1 } };
    auto m = Wheel_arcade__Entry_mix(home, state, (Wheel__Seq_arcade_E){ 4, events }, (Wheel__Seq__Int){ 4, block });
    for (size_t i = 0; i < m.value.len; i++) show(m.value.items[i]);
    // 64 個ずつ運ぶ列の途中にだけ、収まらない数を置く。
    Wheel_Int many[200];
    for (int i = 0; i < 200; i++) many[i] = (Wheel_Int){ .small = i % 2 };
    many[130].small = 3, many[70] = (Wheel_Int){ .large = &large }, many[199].small = INT64_MIN + 1;
    Wheel_Allocator *fresh = Wheel_Allocator__create();
    m = Wheel_arcade__Entry_mix(fresh, Wheel_arcade__Entry_init(fresh).value, (Wheel__Seq_arcade_E){}, (Wheel__Seq__Int){ 200, many });
    for (size_t i = 0; i < m.value.len; i++) show(m.value.items[i]);
    Wheel_Allocator__destroy(home), Wheel_Allocator__destroy(kept), Wheel_Allocator__destroy(fresh);
}
"""

# 状態に列、集合、写像、再帰する型を持ち、同じ状態から二通りに更新するアプリ。draw は状態の全体を数に直す。
KEEPER = """on arcade
use port
use store
impl[store.State, store.Tree, !{fresh store.Item}, !{fresh store.Item}]
impl fn init(): store.State !{fresh store.Item} { store.start!() }
impl fn update(state: store.State, input: port.Input): port.Update[store.State, store.Tree] !{fresh store.Item} { store.step!(state, input.left = port.A) }
impl fn draw(state: store.State): Seq[port.Draw] {
    [port.Restart(store.total(state), store.size(state.tree), 0, 0, "")]
}
impl fn mix(state: store.State, events: Seq[store.Tree], block: Seq[ℤ]): (indices(block) → ℤ) {
    { i ↦ block[i] × ∑(j ∈ indices(events)) store.size(events[j]) | i ∈ indices(block) }
}
"""
STORE = {
    "store.spec.wh": """use port
entity Item
type Tree ≔ Tip | Fork(Tree, ℕ, Tree)
record State {
    log: Seq[ℕ]
    items: Set[Item]
    price: (items → ℕ)
    tree: Tree
}
fn start(): State !{fresh Item}
    failed ⇔ false
fn step(s: State, big: Bool): port.Update[State, Tree] !{fresh Item}
    failed ⇔ false
fn total(s: State): ℕ
    failed ⇔ false
fn size(t: Tree): ℕ
    failed ⇔ false
""",
    "store.wh": """use port
impl fn start(): State !{fresh Item} {
    let a: Item ≔ fresh Item
    let items: Set[Item] ≔ {a}
    State { log ≔ [], items ≔ items, price ≔ { i ↦ 1 | i ∈ items }, tree ≔ Tip }
}
impl fn step(s: State, big: Bool): port.Update[State, Tree] !{fresh Item} {
    let n: ℕ ≔ if big then 1000000000000000000000 else 1
    let a: Item ≔ fresh Item
    let items: Set[Item] ≔ s.items ∪ {a}
    let tree: Tree ≔ Fork(s.tree, n, Tip)
    let price: (items → ℕ) ≔ { i ↦ if i ∈ s.items then s.price[i] + 1 else n | i ∈ items }
    port.Update { state ≔ State { log ≔ s.log ++ [n], items ≔ items, price ≔ price, tree ≔ tree }, sounds ≔ [tree, Tip] }
}
impl fn total(s: State): ℕ {
    (∑(i ∈ indices(s.log)) s.log[i]) + ∑(i ∈ s.items) s.price[i]
}
impl fn size(t: Tree): ℕ {
    match t {
        Tip ↦ 1
        Fork(a, n, b) ↦ size(a) + n + size(b)
    }
}
""",
}
KEEPING = METERING.split("int main(void)")[0] + r"""
static void see(Wheel_arcade_S s) {
    Wheel_Allocator *own = Wheel_Allocator__create();
    auto d = Wheel_arcade__Entry_draw(own, s).value.items[0].as_Restart;
    show(d.p0), show(d.p1);
    Wheel_Allocator__destroy(own);
}
int main(void) {
    Wheel_Allocator *home = Wheel_Allocator__create();
    Wheel_arcade_S state = Wheel_arcade__Entry_init(home).value;
    for (int i = 0; i < 40; i++) {
        Wheel_Allocator *next = Wheel_Allocator__create(), *other = Wheel_Allocator__create();
        auto a = Wheel_arcade__Entry_update(next, state, (Wheel_port_Input){}).value;
        auto b = Wheel_arcade__Entry_update(other, state, (Wheel_port_Input){ { Wheel_port_Button__Case_A }, {} }).value;
        Wheel_Allocator__destroy(home);
        see(a.state), see(b.state);
        Wheel_Int one[] = { { .small = -1 } };
        show(Wheel_arcade__Entry_mix(other, a.state, b.sounds, (Wheel__Seq__Int){ 1, one }).value.items[0]);
        bool left = i % 3 != 0;
        home = left ? next : other, state = left ? a.state : b.state;
        Wheel_Allocator__destroy(left ? other : next);
        see(state);
    }
    Wheel_Allocator__destroy(home);
}
"""


def kept():
    """KEEPING の出力。log の和、price の値の列、tree の大きさで計算する。"""
    log, price, size = 0, [1], 1
    for i in range(40):
        a, b = ((log + n, [p + 1 for p in price] + [n], size + n + 1) for n in (1, 10**21))
        def seen(s):
            return [s[0] + sum(s[1]), s[2]]
        log, price, size = a if i % 3 != 0 else b
        yield from [*seen(a), *seen(b), -(b[2] + 1), *seen((log, price, size))]


# 更新と、描画、合成を別々に行う。値の受け渡しだけに錠を使う。
THREADS = r"""
#include "arcade.platform.h"
#include "platform.h"
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
static pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
static Wheel_Allocator *home;
static Wheel_arcade_S state;
static Wheel_arcade_E events[1 << 16];
static size_t len, from;
static bool over;
static void *drawing(void *) {
    for (bool last = false; !last;) {
        pthread_mutex_lock(&lock);
        Wheel_arcade_S now = state;
        last = over;
        pthread_mutex_unlock(&lock);
        Wheel_Allocator *own = Wheel_Allocator__create();
        if (Wheel_arcade__Entry_draw(own, now).value.len < 12) abort();
        Wheel_Allocator__destroy(own);
    }
    return nullptr;
}
static void *mixing(void *sum) {
    for (bool last = false; !last;) {
        pthread_mutex_lock(&lock);
        Wheel_arcade_S now = state;
        size_t start = from, end = len;
        from = len, last = over;
        pthread_mutex_unlock(&lock);
        Wheel_Allocator *own = Wheel_Allocator__create();
        Wheel_Int one[] = { { .small = 1000 } };
        auto r = Wheel_arcade__Entry_mix(own, now, (Wheel__Seq_arcade_E){ end - start, events + start }, (Wheel__Seq__Int){ 1, one });
        // 発音は四つずつ。残りは、取得の回数で変わる警告音
        *(long long *)sum += r.value.items[0].small / 1000 / 4 * 4;
        Wheel_Allocator__destroy(own);
    }
    return nullptr;
}
int main(void) {
    Wheel_Allocator *all[2048];
    size_t used = 0;
    long long sum = 0;
    home = all[used++] = Wheel_Allocator__create();
    state = Wheel_arcade__Entry_init(home).value;
    pthread_t a, b;
    pthread_create(&a, nullptr, drawing, nullptr);
    pthread_create(&b, nullptr, mixing, &sum);
    for (int i = 0; i < 1200; i++) {
        Wheel_Allocator *next = all[used++] = Wheel_Allocator__create();
        auto e = i % 300 == 299 ? (typeof(Wheel_arcade__Entry_update(next, state, (Wheel_port_Input){}))){ .value.state = Wheel_arcade__Entry_init(next).value }
            : Wheel_arcade__Entry_update(next, state, (Wheel_port_Input){ { Wheel_port_Button__Case_A }, { Wheel_port_Button__Case_A } });
        pthread_mutex_lock(&lock);
        state = e.value.state;
        for (size_t k = 0; k < e.value.sounds.len; k++) events[len++] = e.value.sounds.items[k];
        over = i == 1199;
        pthread_mutex_unlock(&lock);
    }
    pthread_join(a, nullptr), pthread_join(b, nullptr);
    printf("%lld %zu\n", sum, len);
    while (used > 0) Wheel_Allocator__destroy(all[--used]);
}
"""


def built(wheel, folder, platform, out, options, flags):
    """使うヘッダー、プログラム、プラットフォームから、実行ファイルか共有ライブラリを作る。"""
    include = out / "include"
    include.mkdir(parents=True)
    for file in [*folder.glob("port.spec.wh"), *folder.glob("seen.spec.wh"), *folder.glob("*.platform.wh")]:
        code, text, error = asked(wheel, "header", file.name, folder)
        need(code == 0, f"no header of {file}", error)
        (include / file.with_suffix(".h").name).write_text(text)
    code, text, error = asked(wheel, "app", *options, folder)
    need(code == 0, f"no program of {folder}", text, error)
    (out / "app.c").write_text(text)
    sources = [out / "app.c", HERE / "allocator.c"]
    if platform:
        (out / "host.c").write_text(platform)
        sources.append(out / "host.c")
    done = asked(*CC, *flags, "-I", include, "-I", HERE / "include", "-o", out / "app", *sources)
    need(done[0] == 0, f"{out}: clang", done[2])
    return out / "app"


def fed(program, script):
    done = subprocess.run([str(program)], input=script, capture_output=True, text=True)
    return done.returncode, done.stdout, done.stderr


def shown(commands):
    def one(x, quoted):
        return f"'{x}'" if quoted else str(x)
    at = {"Label": 3, "Restart": 5}
    return "".join(" ".join(one(x, at.get(c[0]) == i) for i, x in enumerate(c)) + "; " for c in commands)


class Script:
    """操作の列と、モデルが答える出力"""

    def __init__(self):
        self.host, self.held, self.lines, self.answers = model.Arcade(model.Duel()), None, [], []

    def update(self, pair, times=1):
        self.lines.append("u" + "".join(b[0] for b in pair) + str(times))
        for _ in range(times):
            self.host.update(pair)

    def draw(self):
        self.lines.append("d")
        self.answers.append(shown(self.host.draw()))

    def acquire(self):
        self.lines.append("a")
        self.held = self.host.acquire((0,))[:2]

    def mix(self, block):
        self.lines.append("m " + " ".join(map(str, block)))
        self.answers.append("".join(f"{n} " for n in self.host.app.mix(*self.held, block)))

    def restart(self):
        self.lines.append("n")
        self.host.restart()

    def over(self):
        return self.host.state.over

    def text(self):
        return "\n".join(self.lines) + "\n"


def schedules():
    for times in product(range(3), repeat=4):
        s = Script()
        s.acquire()
        s.mix((1,))
        for repeats in times:
            s.update(("A", "A"), 60)
            for _ in range(2 - repeats):
                s.draw()
            for _ in range(repeats):
                s.acquire()
                s.mix((1, -2, 0))
        s.acquire()
        s.mix((1,))
        s.draw()
        yield s


def delayed():
    # 三手後に取得し、四手目を終えてから合成する。
    s = Script()
    s.update(("A", "A"), 180)
    s.acquire()
    s.update(("A", "A"), 60)
    s.mix((1, -1))
    need(s.answers == ["49 -49 "], "the model does not agree with the design")
    s.acquire()
    s.mix((1,))
    yield s


def random_scripts(rng, size=2**31):
    for _ in range(SCRIPTS):
        s = Script()
        s.acquire()
        for _ in range(rng.randrange(10, 60)):
            kind = rng.random()
            if kind < 0.6:
                s.update((rng.choice(BUTTONS), rng.choice(BUTTONS)), rng.choice([1, 2, 59, 60, 61]))
            elif kind < 0.7:
                s.draw()
            elif kind < 0.8:
                s.acquire()
            elif kind < 0.95 or not s.over():
                s.mix(tuple(rng.randrange(-size, size) for _ in range(rng.randrange(1, 9))))
            else:
                s.restart()
        s.draw()
        yield s


def check_play(wheel, home, scripts):
    def one(way):
        k, (options, flags) = way
        program = built(wheel, GAME, HOST, home / f"play{k}", options, flags)
        for s in scripts:
            code, out, error = fed(program, s.text())
            need(code == 0 and out.splitlines() == s.answers, f"way {k}: a play differs from the model", s.text(), out, "expected", "\n".join(s.answers), error)
        code, out, error = fed(program, "a\nm\n")
        need(code != 0 and out == "" and "violation pre arcade.platform.wh" in error, f"way {k}: an empty block is accepted", code, out, error)
    with ThreadPoolExecutor() as pool:
        list(pool.map(one, enumerate(WAYS)))
    print(f"play: {len(scripts)} scripts agree with the model, {len(WAYS)} ways")


def sources():
    return {p.name: p.read_text() for p in GAME.glob("*.wh")}


def check_rules(wheel, home):
    files = {k: v for k, v in sources().items() if k in ("port.spec.wh", "duel.spec.wh", "duel.wh")}
    folder = write(home / "probe", files | PROBE)
    game, expected = model.Duel(), []
    for l, r, a, b in product(range(31), range(31), BUTTONS, BUTTONS):
        p, q = model.Player(), model.Player()
        x = game.update(model.State(model.Fighter(p, l), model.Fighter(q, r), 0, (a, b)), (a, b))
        ids = [BUTTONS.index(n) for n in x.state.held]
        expected.append(" ".join(map(str, [x.state.left.hp, x.state.right.hp, x.state.wait, *ids, 1, 1, 0, *x.sounds])))
    def one(way):
        k, (options, flags) = way
        code, out, error = fed(built(wheel, folder, PROBING, home / f"probe{k}", options, flags), "")
        need(code == 0 and out.splitlines() == expected, f"way {k}: a rule differs from the model", error,
             next(((a, b) for a, b in zip(out.splitlines(), expected) if a != b), None))
        # 負の HP は ℕ でない。
        bad = built(wheel, folder, PROBING.replace("int l = 0", "int l = -1"), home / f"bad{k}", options, flags)
        code, out, error = fed(bad, "")
        need(code != 0 and out == "" and "negative" in error, f"way {k}: a negative number is taken as ℕ", code, error)
    with ThreadPoolExecutor() as pool:
        list(pool.map(one, enumerate(WAYS)))
    print(f"rules: {len(expected)} steps agree with the model, {len(WAYS)} ways")


def check_entries(wheel, home):
    files = sources()
    app = files["main.entry.wh"]
    wrong = [
        app.replace("impl[duel.State, ℕ,", "impl[ℕ,"),
        app + "\nimpl[ℕ, ℕ, !{}, !{}]\n",
        app.replace("init(): duel.State", "init(): ℕ"),
        app.replace("update(state: duel.State", "update(state: ℕ"),
        app.replace("Update[duel.State, ℕ]", "Update[ℕ, ℕ]"),
        app.replace("draw(state: duel.State", "draw(state: ℕ"),
        app.replace("mix(state: duel.State", "mix(state: ℕ"),
        app.replace("events: Seq[ℕ]", "events: Seq[port.Button]"),
        app.replace("!{fresh duel.Bullet} {", "!{fresh duel.Player} {"),
        app.replace("→ ℤ) {", "→ ℤ) !{fresh duel.Player} {"),
        app.replace("impl fn draw", "fn draw"),
    ]
    for i, text in enumerate(wrong):
        need(text != app, f"mutation {i} changes nothing")
        code, out, error = asked(wheel, "check", write(home / f"wrong{i}", files | {"main.entry.wh": text}))
        need(code == 1, f"mutation {i} is not rejected", code, out, error)
    # 宣言した保証を破る実装は、作るときか、動かしたときに分かる。
    weak = write(home / "weak", files | {"duel.wh": files["duel.wh"].replace("port.C then 3", "port.C then 2")})
    code, out, error = asked(wheel, "check", weak)
    if code == 0:
        code, out, error = fed(built(wheel, weak, HOST, home / "weakly", [], ["-O1"]), "uAC60\nd\n")
        need(code != 0 and "violation post duel.spec.wh" in error, "a weaker guard goes unseen", code, out, error)
    else:
        need(code == 1, "a weaker guard is unsupported", out, error)
    folder = write(home / "meter", {"arcade.platform.wh": files["arcade.platform.wh"], "port.spec.wh": files["port.spec.wh"], "main.entry.wh": METER})
    first = 2**63 - 2
    answers = [x for i in range(1, 5) for x in (str(first + i), "3 0")]
    answers += [str((first + 4) * n + 2) for n in (1, -2**63, -(999999999 * 10**18 + 1), -1)]
    many = {130: 3, 70: -(999999999 * 10**18 + 1), 199: -2**63 + 1}
    answers += [str(first * many.get(i, i % 2)) for i in range(200)]
    for k, (options, flags) in enumerate(WAYS):
        code, out, error = fed(built(wheel, folder, METERING, home / f"meter{k}", options, flags), "")
        need(code == 0 and out.splitlines() == answers, f"way {k}: the other app differs", out, "expected", "\n".join(answers), error)
    keeper = write(home / "keeper", {"arcade.platform.wh": files["arcade.platform.wh"], "port.spec.wh": files["port.spec.wh"], "main.entry.wh": KEEPER} | STORE)
    answers = list(map(str, kept()))
    for k, (options, flags) in enumerate(WAYS):
        code, out, error = fed(built(wheel, keeper, KEEPING, home / f"keeper{k}", options, flags), "")
        need(code == 0 and out.splitlines() == answers, f"way {k}: a state with sequences and maps differs", error, out[:300], "expected", answers[:12])
    print(f"entries: {len(wrong)} mutations rejected, a broken promise seen, two other apps agree")


# 整数の列を受け取り、そのまま返す入口。ns に負の数があれば止まる。
LISTS = {
    "list.platform.wh": """entry fn both(xs: Seq[ℤ], ns: Seq[ℕ]): Seq[ℤ]
    failed ⇔ false
""",
    "main.entry.wh": """on list
impl fn both(xs: Seq[ℤ], ns: Seq[ℕ]): Seq[ℤ] { xs ++ ns }
""",
}
LISTING = METERING.split("int main(void)")[0].replace("arcade", "list") + r"""
int main(int argc, char **) {
    uint32_t digits[] = { 5, 0, 0, 7 };
    Wheel_Digits large = { false, 4, digits }, below = { true, 4, digits };
    Wheel_Int xs[150], ns[150];
    for (int i = 0; i < 150; i++) xs[i] = (Wheel_Int){ .small = -i }, ns[i] = (Wheel_Int){ .small = i };
    xs[70] = (Wheel_Int){ .large = &below }, xs[71].small = INT64_MIN, xs[149].small = INT64_MAX;
    ns[3] = (Wheel_Int){ .large = &large }, ns[140].small = INT64_MAX;
    if (argc > 1) ns[100].small = -1;
    Wheel_Allocator *own = Wheel_Allocator__create();
    auto e = Wheel_list__Entry_both(own, (Wheel__Seq__Int){ 150, xs }, (Wheel__Seq__Int){ 150, ns });
    for (size_t i = 0; i < e.value.len; i++) show(e.value.items[i]);
    Wheel_Allocator__destroy(own);
}
"""


def check_lists(wheel, home):
    folder, large = write(home / "list", LISTS), 7 * 10**27 + 5
    xs = [{70: -large, 71: -2**63, 149: 2**63 - 1}.get(i, -i) for i in range(150)]
    ns = [{3: large, 140: 2**63 - 1}.get(i, i) for i in range(150)]
    for k, (options, flags) in enumerate(WAYS):
        program = built(wheel, folder, LISTING, home / f"list{k}", options, flags)
        code, out, error = fed(program, "")
        need(code == 0 and out.split() == list(map(str, xs + ns)), f"way {k}: a sequence of numbers differs", out, error)
        done = asked(program, "negative")
        need(done[0] != 0 and done[1] == "" and "negative" in done[2], f"way {k}: a negative number in a sequence is taken as ℕ", done)
    print("lists: large and small numbers in one sequence agree")


def check_threads(wheel, home):
    for k, flags in enumerate([["-O2"], ["-O1", "-g", "-fsanitize=thread"]]):
        code, out, error = fed(built(wheel, GAME, THREADS, home / f"threads{k}", [], flags), "")
        need(code == 0 and out == "256 64\n", f"threads {k}", out, error)
    print("threads: updating, drawing and mixing at the same time agree")


# 設計側の play.py から使う形。値は、それを作った呼び出しの領域を持ち続ける。

class Int(ctypes.Structure):
    _fields_ = [("small", ctypes.c_int64), ("large", ctypes.c_void_p)]


class Text(ctypes.Structure):
    _fields_ = [("bytes", ctypes.c_size_t), ("data", ctypes.c_void_p)]


class Items(ctypes.Structure):
    _fields_ = [("len", ctypes.c_size_t), ("items", ctypes.c_void_p)]


class Input(ctypes.Structure):
    _fields_ = [("left", ctypes.c_int), ("right", ctypes.c_int)]


class Box(ctypes.Structure):
    _fields_ = [("n", Int * 4), ("ink", ctypes.c_int)]


class Label(ctypes.Structure):
    _fields_ = [("n", Int * 2), ("text", Text), ("ink", ctypes.c_int)]


class Restart(ctypes.Structure):
    _fields_ = [("n", Int * 4), ("text", Text)]


class Either(ctypes.Union):
    _fields_ = [("box", Box), ("label", Label), ("restart", Restart)]


class Draw(ctypes.Structure):
    _fields_ = [("tag", ctypes.c_int), ("of", Either)]


class Update(ctypes.Structure):
    _fields_ = [("state", ctypes.c_void_p), ("sounds", Items)]


def exit_of(value):
    return type("Exit", (ctypes.Structure,), {"_fields_": [("failed", ctypes.c_bool), ("defined", ctypes.c_bool), ("value", value)]})


INKS = ("Paper", "Muted", "Blue", "Red", "Gold", "Slate", "Indigo", "Rose")


def translated(library):
    lib = ctypes.CDLL(str(library))
    lib.Wheel_Allocator__create.restype = ctypes.c_void_p
    lib.Wheel_Allocator__destroy.argtypes = [ctypes.c_void_p]
    def bound(name, result, *args):
        f = getattr(lib, "Wheel_arcade__Entry_" + name)
        f.restype, f.argtypes = exit_of(result), [ctypes.c_void_p, *args]
        return f
    init, update = bound("init", ctypes.c_void_p), bound("update", Update, ctypes.c_void_p, Input)
    draw, mix = bound("draw", Items, ctypes.c_void_p), bound("mix", Items, ctypes.c_void_p, Items, Items)

    class Home:
        def __init__(self):
            self.at = lib.Wheel_Allocator__create()

        def __del__(self):
            lib.Wheel_Allocator__destroy(self.at)

    class Held:
        def __init__(self, home, at):
            self.home, self.at = home, at

        @property
        def right(self):
            # 状態の中身は見えない。play.py が読む HP は、体力の帯の幅から求める。
            k = next(i for i, c in enumerate(model.Duel().commands) if "6 × r" in c)
            return model.Fighter(None, Game().draw(self)[k][3] // 6)

    def items(ty, xs):
        return (ty * xs.len).from_address(xs.items) if xs.len else ()

    def text(t):
        return ctypes.string_at(t.data, t.bytes).decode()

    def command(d):
        x = [d.of.box, d.of.label, d.of.restart][d.tag]
        n = tuple(i.small for i in x.n)
        return [lambda: ("Box", *n, INKS[x.ink]), lambda: ("Label", *n, text(x.text), INKS[x.ink]), lambda: ("Restart", *n, text(x.text))][d.tag]()

    class Game:
        def init(self):
            home = Home()
            return Held(home, init(home.at).value)

        def update(self, state, buttons):
            home = Home()
            x = update(home.at, state.at, Input(*map(BUTTONS.index, buttons))).value
            return model.Update(Held(home, x.state), tuple(Held(home, e) for e in items(ctypes.c_void_p, x.sounds)))

        def draw(self, state):
            home = Home()
            return tuple(command(d) for d in items(Draw, draw(home.at, state.at).value))

        def mix(self, state, events, block):
            home = Home()
            given = (ctypes.c_void_p * len(events))(*(e.at for e in events))
            samples = (Int * len(block))(*(Int(n, None) for n in block))
            r = mix(home.at, state.at, Items(len(events), ctypes.addressof(given)), Items(len(block), ctypes.addressof(samples)))
            return tuple(n.small for n in items(Int, r.value))
    return Game


def check_sdl(wheel, home):
    if not play.find_library("SDL3"):
        print("play.py: skipped, there is no SDL3")
        return
    play.Duel = translated(built(wheel, GAME, None, home / "library", [], ["-O2", "-fPIC", "-shared"]))
    os.environ.update(SDL_VIDEO_DRIVER="dummy", SDL_AUDIO_DRIVER="dummy")
    old, sys.argv = sys.argv, ["play.py", "--check"]
    play.main()
    sys.argv = old
    print("play.py: --check passes with the translated game")


def main():
    if len(sys.argv) != 2:
        raise SystemExit(__doc__)
    wheel = Path(sys.argv[1]).resolve()
    seed = int(os.environ.get("SEED", "0"))
    scripts = [*schedules(), *delayed(), *random_scripts(random.Random(seed))]
    with tempfile.TemporaryDirectory() as folder:
        home = Path(folder)
        with ThreadPoolExecutor() as pool:
            jobs = [pool.submit(check_play, wheel, home, scripts)]
            jobs += [pool.submit(f, wheel, home) for f in (check_rules, check_entries, check_lists, check_threads, check_sdl)]
            for job in jobs:
                job.result()
    print(f"seed {seed}: the game agrees")


if __name__ == "__main__":
    main()
