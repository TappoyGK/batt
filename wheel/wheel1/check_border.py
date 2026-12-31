"""C 境界の受け渡しを、C のプラットフォームと外部の操作をつないで動かして確かめる。

    python3 -B wheel/wheel1/check_border.py <wheel1 の実行ファイル>

wheel/design/spec/c-interface.md の型ごとに、C から入口へ、入口から操作へ、操作の結果、入口の結果の四つの向きを通す。
- 往復: 文字、幅のある整数とその端、集合、写像、組、個体、空のレコード、自分を含む型（ポインタ、列、写像、組を通るもの、共有するもの）。
- 集合の重なりは一つにし、写像の同じキー、足りないキー、範囲の外、所属違反、NULL、自分に戻る値では止まる。
- アロケーターを捨てるまで結果を使える。住所の検査（ASan）付きでも動かす。
"""
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import subprocess
import sys
import tempfile

from check_effects import CC, HERE, SAFE, asked, need, write
from check_transactions import headers

DATA = """entity Player
type Even ≔ 2 × ℤ
type Tree ≔ Leaf(ℕ) | Fork(Tree, Tree) | Many(Seq[Tree]) | Pairs(Seq[(ℕ, Tree)]) | Keyed(ℕ ⇀ Tree)
type A ≔ End | More(B)
type B ≔ Link(A)
record Node {
    label: Text
    next: Rest
}
type Rest ≔ Stop | Go(Node)
record Wide {
    low: { n ∈ ℤ | −9223372036854775808 ≤ n ∧ n ≤ 9223372036854775807 }
    tiny: { n ∈ ℤ | −128 ≤ n ∧ n ≤ 127 }
    even: { n ∈ Even | 0 ≤ n ∧ n ≤ 300 }
}
"""
PORT = """use d

effect Io
fn Io!echo(t: d.Tree): d.Tree
fn Io!wide(xs: Seq[d.Wide]): d.Wide
fn Io!small(n: ℕ): { k ∈ ℕ | k ≤ 5 ∧ k ≠ 3 }
fn Io!group(ps: Set[d.Player], m: (ps → Char)): (ps → ℕ)
fn Io!count(m: (ℚ ⇀ Seq[Char])): (Set[ℚ], ℕ)
"""
PLATFORM = """use d
use port

entry fn born(n: ℕ): Seq[d.Player] !{fresh d.Player}
entry fn score(players: Set[d.Player], scores: (players → ℕ)): (Set[Char], ℕ)
entry fn round(io: port.Io; t: d.Tree): d.Tree !{io!echo}
entry fn chain(a: d.A, n: d.Node): (d.A, d.Node)
entry fn wide(io: port.Io; xs: Seq[d.Wide]): d.Wide !{io!wide}
entry fn small(io: port.Io; n: ℕ): ℕ !{io!small}
entry fn cut(n: ℕ, m: { k ∈ ℕ | k ≤ n ∧ k ≤ 30 }): { k ∈ ℤ | −31 ≤ k ∧ k < 1 }
entry fn group(io: port.Io; ps: Set[d.Player], p: ps): (ps → ℕ) !{io!group}
entry fn rate(io: port.Io; m: (ℚ ⇀ Seq[Char])): (Set[ℚ], ℕ) !{io!count}
entry fn flags(m: (Bool → { k ∈ ℕ | k ≤ 9 })): (Bool ⇀ ℕ)
entry fn letter(c: Char): Char
"""
MAIN = """on host
use d

impl fn born(n: ℕ): Seq[d.Player] !{fresh d.Player} {
    let a: d.Player ≔ fresh d.Player
    let b: d.Player ≔ fresh d.Player
    [a, b]
}
impl fn score(players: Set[d.Player], scores: (players → ℕ)): (Set[Char], ℕ) {
    ({"é"[0], "é"[0], "x"[0]}, ∑(p ∈ players) scores[p])
}
impl fn round(io: port.Io; t: d.Tree): d.Tree !{io!echo} { io!echo(d.Fork(t, d.Leaf(7))) }
impl fn chain(a: d.A, n: d.Node): (d.A, d.Node) { (d.More(d.Link(a)), d.Node { label ≔ n.label ++ "!", next ≔ d.Go(n) }) }
impl fn wide(io: port.Io; xs: Seq[d.Wide]): d.Wide !{io!wide} { io!wide(xs) }
impl fn small(io: port.Io; n: ℕ): ℕ !{io!small} { io!small(n) }
impl fn cut(n: ℕ, m: { k ∈ ℕ | k ≤ n ∧ k ≤ 30 }): { k ∈ ℤ | −31 ≤ k ∧ k < 1 } { −m }
impl fn group(io: port.Io; ps: Set[d.Player], p: ps): (ps → ℕ) !{io!group} { io!group(ps, { q ↦ (if q = p then "p"[0] else "🌐"[0]) | q ∈ ps }) }
impl fn rate(io: port.Io; m: (ℚ ⇀ Seq[Char])): (Set[ℚ], ℕ) !{io!count} { io!count(m) }
impl fn flags(m: (Bool → { k ∈ ℕ | k ≤ 9 })): (Bool ⇀ ℕ) { { true ↦ m[true] + m[false] } }
impl fn letter(c: Char): Char { c }
"""
FILES = {"d.spec.wh": DATA, "port.effect.wh": PORT, "host.platform.wh": PLATFORM, "main.entry.wh": MAIN}

C = r"""
#include "host.platform.h"
#include "platform.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct Wheel_port_Io { int mode; };
typedef Wheel_d_Tree Tree;
#define LEAF(n) (Tree){ .tag = Wheel_d_Tree__Case_Leaf, .as_Leaf = { .small = n } }
static void show(const Tree *t) {
    switch (t->tag) {
        case Wheel_d_Tree__Case_Leaf: printf("%lld", (long long)t->as_Leaf.small); break;
        case Wheel_d_Tree__Case_Fork: printf("("), show(t->as_Fork.p0), printf(" "), show(t->as_Fork.p1), printf(")"); break;
        case Wheel_d_Tree__Case_Many:
            printf("[");
            for (size_t i = 0; i < t->as_Many.len; i++) printf(" "), show(&t->as_Many.items[i]);
            printf("]");
            break;
        case Wheel_d_Tree__Case_Pairs:
            printf("<");
            for (size_t i = 0; i < t->as_Pairs.len; i++) printf(" %lld:", (long long)t->as_Pairs.items[i].p0.small), show(&t->as_Pairs.items[i].p1);
            printf(">");
            break;
        case Wheel_d_Tree__Case_Keyed:
            printf("{");
            for (size_t i = 0; i < t->as_Keyed.len; i++) printf(" %lld=", (long long)t->as_Keyed.items[i].key.small), show(&t->as_Keyed.items[i].value);
            printf("}");
    }
}
Wheel_d_Tree__Exit Wheel_port_Io_echo(Wheel_Allocator *a, Wheel_port_Io *io, Tree t) {
    // What comes back must be in the memory of this call: the parts are copied one level down.
    assert(t.tag == Wheel_d_Tree__Case_Fork);
    Tree *kept = Wheel_Allocator__alloc(a, 3, sizeof *kept);
    kept[0] = LEAF(1), kept[1] = LEAF(2);
    kept[2] = (Tree){ .tag = Wheel_d_Tree__Case_Fork, .as_Fork = { &kept[0], io->mode == 1 ? nullptr : io->mode == 2 ? &kept[2] : &kept[0] } };
    show(&t), printf(" ");
    return (Wheel_d_Tree__Exit){ false, true, kept[2] };
}
Wheel_d_Wide__Exit Wheel_port_Io_wide(Wheel_Allocator *, Wheel_port_Io *io, Wheel__Seq_d_Wide xs) {
    static_assert(sizeof xs.items[0].low == 8 && sizeof xs.items[0].tiny == 1 && sizeof xs.items[0].even == 2);
    for (size_t i = 0; i < xs.len; i++) printf("%lld,%d,%d ", (long long)xs.items[i].low, xs.items[i].tiny, xs.items[i].even);
    return (Wheel_d_Wide__Exit){ false, true, { .low = INT64_MIN, .tiny = -128, .even = (uint16_t)(io->mode == 1 ? 3 : io->mode == 2 ? 302 : 300) } };
}
Wheel_UInt8__Exit Wheel_port_Io_small(Wheel_Allocator *, Wheel_port_Io *, Wheel_Int n) { return (Wheel_UInt8__Exit){ false, true, (uint8_t)n.small }; }
Wheel__Map_d_Player__Int__Exit Wheel_port_Io_group(Wheel_Allocator *a, Wheel_port_Io *io, Wheel__Set_d_Player ps, Wheel__Map_d_Player__Char m) {
    assert(ps.len == m.len);
    unsigned long long sum = 0;
    for (size_t i = 0; i < m.len; i++) sum += m.items[i].value;
    printf("%llu ", sum);
    Wheel__Map_d_Player__Int__Pair *to = Wheel_Allocator__alloc(a, ps.len + 1, sizeof *to);
    for (size_t i = 0; i < ps.len; i++) to[i] = (Wheel__Map_d_Player__Int__Pair){ ps.items[i], { .small = (int64_t)i + 5 } };
    if (io->mode == 2) to[ps.len] = to[0];
    return (Wheel__Map_d_Player__Int__Exit){ false, true, { io->mode == 1 ? ps.len - 1 : io->mode == 2 ? ps.len + 1 : ps.len, to } };
}
Wheel__Tuple2__Set__Rational__Int__Exit Wheel_port_Io_count(Wheel_Allocator *a, Wheel_port_Io *, Wheel__Map__Rational__Text m) {
    Wheel_Rational *to = Wheel_Allocator__alloc(a, 2 * m.len, sizeof *to);
    for (size_t i = 0; i < m.len; i++) {
        Wheel_Rational r = m.items[i].key;
        printf("%lld/%lld=%.*s ", (long long)r.numerator.small, (long long)r.denominator.small, (int)m.items[i].value.bytes, m.items[i].value.data);
        to[2 * i] = r, to[2 * i + 1] = (Wheel_Rational){ { .small = -3 * r.numerator.small }, { .small = -3 * r.denominator.small } };
    }
    return (Wheel__Tuple2__Set__Rational__Int__Exit){ false, true, { { 2 * m.len, to }, { .small = (int64_t)m.len } } };
}
int main(int, char **argv) {
    const char *what = argv[1];
    Wheel_port_Io io = { atoi(argv[2]) };
    const int bad = io.mode;
    Wheel_Allocator *first = Wheel_Allocator__create(), *a = Wheel_Allocator__create();
    Wheel__Seq_d_Player two = Wheel_host__Entry_born(first, (Wheel_Int){}).value;
    assert(two.len == 2);
    Wheel_d_Player p = two.items[0], q = two.items[1];
    Wheel_Allocator__destroy(first);  // a handle outlives the memory it came with
    if (strcmp(what, "show") == 0) {
        Wheel_d_Player players[] = { p, p, q };
        Wheel__Map_d_Player__Int__Pair pairs[] = { { q, { .small = 2 } }, { p, { .small = 7 } }, { p, { .small = 7 } } };
        if (bad == 4) players[1] = (Wheel_d_Player){};
        Wheel__Tuple2__Set__Char__Int t = Wheel_host__Entry_score(a, (Wheel__Set_d_Player){ 3, bad == 3 ? nullptr : players },
            (Wheel__Map_d_Player__Int){ bad == 1 ? 1 : bad == 2 ? 3 : 2, pairs }).value;
        uint32_t sum = 0;
        for (size_t i = 0; i < t.p0.len; i++) sum += t.p0.items[i];
        printf("%zu %u %lld", t.p0.len, sum, (long long)t.p1.small);
    } else if (strcmp(what, "tree") == 0) {
        Tree leaf = LEAF(3), fork = { .tag = Wheel_d_Tree__Case_Fork, .as_Fork = { &leaf, &leaf } };
        Tree both[] = { fork, leaf };
        Wheel__Tuple2__Int_d_Tree pairs[] = { { { .small = 9 }, fork } };
        Wheel__Map__Int_d_Tree__Pair keyed[] = { { { .small = 8 }, leaf }, { { .small = 6 }, leaf } };
        Tree all[] = { { .tag = Wheel_d_Tree__Case_Many, .as_Many = { 2, both } }, { .tag = Wheel_d_Tree__Case_Pairs, .as_Pairs = { 1, pairs } },
                       { .tag = Wheel_d_Tree__Case_Keyed, .as_Keyed = { 2, keyed } }, { .tag = Wheel_d_Tree__Case_Many } };
        Tree whole = { .tag = Wheel_d_Tree__Case_Many, .as_Many = { 4, all } };
        if (bad == 3) all[3].as_Many = (Wheel__Seq_d_Tree){ 4, all };          // back to itself through a sequence
        if (bad == 4) fork.as_Fork.p1 = &fork, all[3] = fork;                   // and through a pointer
        if (bad == 5) keyed[1].key.small = 8;
        if (bad == 6) all[3].tag = 9;
        if (bad == 7) all[3] = (Tree){ .tag = Wheel_d_Tree__Case_Leaf, .as_Leaf = { .small = -1 } };
        Tree t = Wheel_host__Entry_round(a, &io, whole).value;
        show(&t);
    } else if (strcmp(what, "deep") == 0) {
        enum { DEPTH = 1000 };
        static Tree chain[DEPTH];
        chain[0] = LEAF(1);
        for (int i = 1; i < DEPTH; i++) chain[i] = (Tree){ .tag = Wheel_d_Tree__Case_Fork, .as_Fork = { &chain[i - 1], &chain[0] } };
        if (bad == 3) chain[0] = (Tree){ .tag = Wheel_d_Tree__Case_Fork, .as_Fork = { &chain[DEPTH - 1], &chain[0] } };
        freopen("/dev/null", "w", stdout);
        Wheel_host__Entry_round(a, &io, chain[DEPTH - 1]);
        return 0;
    } else if (strcmp(what, "chain") == 0) {
        Wheel_d_A end = { .tag = Wheel_d_A__Case_End };
        Wheel_d_Rest stop = { .tag = Wheel_d_Rest__Case_Stop };
        Wheel_d_Node last = { .label = { 1, (const unsigned char *)"n" }, .next = &stop };
        Wheel_d_Rest go = { .tag = Wheel_d_Rest__Case_Go, .as_Go = &last };
        Wheel_d_Node node = { .label = { 1, (const unsigned char *)"m" }, .next = &go };
        Wheel__Tuple2_d_A_d_Node t = Wheel_host__Entry_chain(a, end, node).value;
        assert(t.p0.tag == Wheel_d_A__Case_More && t.p0.as_More->as_Link->tag == Wheel_d_A__Case_End);
        for (const Wheel_d_Node *n = &t.p1; n != nullptr; n = n->next->tag == Wheel_d_Rest__Case_Go ? n->next->as_Go : nullptr)
            printf("%.*s ", (int)n->label.bytes, n->label.data);
    } else if (strcmp(what, "wide") == 0) {
        Wheel_d_Wide xs[] = { { INT64_MIN, 127, 0 }, { INT64_MAX, -1, 256 }, { INT64_MIN + ((int64_t)1 << 48) - 1, 0, 2 } };
        if (bad == 3) xs[1].even = 5;
        Wheel_d_Wide t = Wheel_host__Entry_wide(a, &io, (Wheel__Seq_d_Wide){ 3, xs }).value;
        printf("%lld %d %d", (long long)t.low, t.tiny, t.even);
    } else if (strcmp(what, "small") == 0) {
        printf("%lld", (long long)Wheel_host__Entry_small(a, &io, (Wheel_Int){ .small = bad }).value.small);
    } else if (strcmp(what, "cut") == 0) {
        printf("%d", Wheel_host__Entry_cut(a, (Wheel_Int){ .small = 10 }, (uint8_t)bad).value);
    } else if (strcmp(what, "group") == 0) {
        Wheel_d_Player players[] = { p, q };
        Wheel__Map_d_Player__Int t = Wheel_host__Entry_group(a, &io, (Wheel__Set_d_Player){ bad == 3 ? 1 : 2, players }, q).value;
        printf("%zu %lld", t.len, (long long)(t.items[0].value.small + t.items[1].value.small));
    } else if (strcmp(what, "rate") == 0) {
        Wheel__Map__Rational__Text__Pair pairs[] = { { { { .small = 2 }, { .small = -4 } }, { 1, (const unsigned char *)"h" } }, { { { .small = bad == 3 ? -1 : 1 }, { .small = bad == 4 ? 0 : 2 } }, { 0, nullptr } } };
        Wheel__Tuple2__Set__Rational__Int t = Wheel_host__Entry_rate(a, &io, (Wheel__Map__Rational__Text){ 2, pairs }).value;
        printf("%zu %lld", t.p0.len, (long long)t.p1.small);
    } else if (strcmp(what, "flags") == 0) {
        Wheel__Map__Bool__UInt8__Pair pairs[] = { { true, 4 }, { false, bad == 3 ? 10 : 5 } };
        Wheel__Map__Bool__Int t = Wheel_host__Entry_flags(a, (Wheel__Map__Bool__UInt8){ bad == 1 ? 1 : 2, pairs }).value;
        printf("%zu %d %lld", t.len, t.items[0].key, (long long)t.items[0].value.small);
    } else {
        printf("%X", Wheel_host__Entry_letter(a, (uint32_t)strtoul(argv[2], nullptr, 16)).value);
    }
    printf("\n");
    Wheel_Allocator__destroy(a);
}
"""
DEEP = "([ [ (3 3) 3] < 9:(3 3)> { 8=3 6=3} []] 7) (1 1)"
WIDE = "-9223372036854775808,127,0 9223372036854775807,-1,256 -9223090561878065153,0,2 -9223372036854775808 -128 300"
RUNS = [  # 引数、標準出力。None なら止まる
    ("show 0", "2 353 9"), ("show 1", None), ("show 2", None), ("show 3", None), ("show 4", None),
    ("tree 0", DEEP), ("tree 1", None), ("tree 2", None), ("tree 3", None), ("tree 4", None), ("tree 5", None), ("tree 6", None), ("tree 7", None),
    ("deep 0", ""), ("deep 3", None), ("chain 0", "m! m n"),
    ("wide 0", WIDE), ("wide 1", None), ("wide 2", None), ("wide 3", None),
    ("small 5", "5"), ("small 3", None), ("small 6", None), ("cut 10", "-10"), ("cut 11", None), ("cut 31", None),
    ("group 0", "127872 2 11"), ("group 1", None), ("group 2", None), ("group 3", None),
    ("rate 0", "-1/2=h 1/2= 2 2"), ("rate 3", None), ("rate 4", None),
    ("flags 0", "1 1 9"), ("flags 1", None), ("flags 3", None),
    ("letter 10FFFF", "10FFFF"), ("letter D7FF", "D7FF"), ("letter D800", None), ("letter 110000", None),
]

REJECTED = [
    ("a function", "record C { f: fn(ℕ): ℕ }\n", "d.C", "at .f"),
    ("types without end", "type Nest[T] ≔ End | More(Nest[Seq[T]])\n", "d.Nest[ℕ]", "shared with C"),
]


def refused(wheel, root, i):
    name, data, ty, wanted = REJECTED[i]
    folder = write(root / f"no{i}", {"d.spec.wh": data, "p.platform.wh": f"use d\nentry fn go(x: {ty}): Bool\n"})
    code, _, error = asked(wheel, "header", "p.platform.wh", folder)
    need(code != 0 and wanted in error, name, code, error)


def runs(wheel, root, name, options, flags):
    folder, out = write(root / f"{name}-src", FILES), root / name
    include = headers(wheel, folder, out)
    code, text, error = asked(wheel, "header", "d.spec.wh", folder)
    need(code == 0, "no header of d", error)
    (out / "include" / "d.spec.h").write_text(text)
    code, text, error = asked(wheel, "app", *options, folder)
    need(code == 0, "no program", error)
    (out / "app.c").write_text(text)
    (out / "platform.c").write_text(C)
    done = asked(*CC, *flags, *include, "-o", out / "app", out / "app.c", out / "platform.c", HERE / "allocator.c")
    need(done[0] == 0, f"{name}: clang", done[2])
    wrong = []
    for given, wanted in RUNS:
        got = subprocess.run([out / "app", *given.split()], capture_output=True, text=True)
        ok = got.returncode == 0 and got.stdout.strip() == wanted if wanted is not None else got.returncode == -6 and "AddressSanitizer" not in got.stderr
        if not ok:
            wrong.append(f"{name}: {given}: {got.returncode} {got.stdout[-300:]} {got.stderr[-600:]} expected {wanted}")
    need(not wrong, *wrong)


def main():
    wheel = Path(sys.argv[1]).resolve()
    with tempfile.TemporaryDirectory() as where, ThreadPoolExecutor(5) as pool:
        jobs = [pool.submit(runs, wheel, Path(where), *x) for x in [("fast", [], ["-O2"]), ("direct", ["--direct"], ["-O0"]), ("safe", [], SAFE)]]
        jobs += [pool.submit(refused, wheel, Path(where), i) for i in range(len(REJECTED))]
        wrong = [str(x.exception()) for x in jobs if x.exception() is not None]
        need(not wrong, *wrong)
    print(f"border: {len(RUNS)} calls in 3 builds, {len(REJECTED)} types that cannot be shared")


if __name__ == "__main__":
    main()
