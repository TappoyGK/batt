"""wheel1 の集合、写像、内包表記、集計、量化、with、計算項目、型引数を、独立に計算した答えと比べる。

    python3 -B wheel/wheel1/check_collections.py <wheel1 の実行ファイル> [<clang の引数>...]

- 下の CASES: 判定、残る検査、呼び出しの結果を、手で決めた答えと比べる。
- 無作為な関数: 集合と写像の式を、このファイルの evaluate で計算する。受理したものは、契約と結果の所属が検査なしで
  約束されていれば、すべての入力で成り立つこと。残した検査は、破られる入力でだけ止まること。拒否したものは、
  破られる入力があること。
- どちらも、命令列を machine.py で動かした結果と、最適化した C と最適化しない C の結果を、同じ答えに比べる。

環境変数 SEED で無作為な入力を、SHOW で表示する食い違いの数を変える。
"""
import amount
from amount import CORES, many, module
from collections import Counter
from concurrent.futures import ProcessPoolExecutor, ThreadPoolExecutor
import itertools
import os
from pathlib import Path
import random
import re
import subprocess
import sys
import tempfile

HERE = Path(__file__).resolve().parent
sys.path[:0] = [str(HERE.parent / "design"), str(HERE)]
from check_meaning import meant  # noqa: E402
from check_types import write  # noqa: E402
from machine import Group, Machine, Record, Stopped  # noqa: E402

PROGRAMS, GROUP, CALLS = many(1500), 50, 6
CC = [os.environ.get("CC", "clang"), "-std=c23", "-Wall", "-Wextra", "-Werror"]

# 公開ヘッダー、--- の後に実装、=== の後に判定、残る検査、呼び出しと結果。違反は型か節の名前だけを書く。
CASES = """
entity P
record W {
    all: Set[P]
    hp: all → ℕ
    alive ≔ { p ∈ all | hp[p] > 0 }
}
fn set(w: W, p: w.all, n: ℕ): W
    failed ⇔ false
    post result.hp[p] = n
fn swap(w: W, p: w.all, q: w.all): W
    failed ⇔ false
fn less(w: W, p: w.alive, n: ℤ): W
    failed ⇔ false
fn grow(w: W, s: Set[w.all], n: ℕ): W
    failed ⇔ false
fn total(w: W): ℕ
    failed ⇔ false
    post result = ∑(p ∈ w.all) w.hp[p]
---
impl fn set(w: W, p: w.all, n: ℕ): W ≔ w with { hp[p] ≔ n }
impl fn swap(w: W, p: w.all, q: w.all): W {
    if p = q then w
    else
        let a: ℕ ≔ w.hp[p]
        let once: W ≔ w with { hp[p] ≔ w.hp[q] }
        once with { hp[q] ≔ a }
}
fn minus(a: ℤ, b: ℤ): ℤ
    failed ⇔ false
≔ a − b
impl fn less(w: W, p: w.alive, n: ℤ): W ≔ w with { hp[p] ≔ minus(w.hp[p], n) }
impl fn grow(w: W, s: Set[w.all], n: ℕ): W ≔ w with { hp[p ∈ s] ≔ w.hp[p] + n }
impl fn total(w: W): ℕ ≔ ∑(p ∈ w.all) w.hp[p]
=== accept; field all→ℕ
set | W { all ≔ {#0, #1}, hp ≔ {#1 ↦ 2, #0 ↦ 0} } | #0 | 7 | ret W { all ≔ {#0, #1}, hp ≔ {#0 ↦ 7, #1 ↦ 2}, alive ≔ {#0, #1} }
set | W { all ≔ {#0, #1}, hp ≔ {#1 ↦ 2, #0 ↦ 5} } | #0 | 0 | ret W { all ≔ {#0, #1}, hp ≔ {#0 ↦ 0, #1 ↦ 2}, alive ≔ {#1} }
swap | W { all ≔ {#0, #1}, hp ≔ {#1 ↦ 2, #0 ↦ 5} } | #0 | #1 | ret W { all ≔ {#0, #1}, hp ≔ {#0 ↦ 2, #1 ↦ 5}, alive ≔ {#0, #1} }
less | W { all ≔ {#0}, hp ≔ {#0 ↦ 5} } | #0 | 5 | ret W { all ≔ {#0}, hp ≔ {#0 ↦ 0}, alive ≔ {} }
less | W { all ≔ {#0}, hp ≔ {#0 ↦ 5} } | #0 | 6 | all→ℕ
grow | W { all ≔ {#0, #3}, hp ≔ {#0 ↦ 5, #3 ↦ 0} } | {#3} | 2 | ret W { all ≔ {#0, #3}, hp ≔ {#0 ↦ 5, #3 ↦ 2}, alive ≔ {#0, #3} }
grow | W { all ≔ {}, hp ≔ {} } | {} | 2 | ret W { all ≔ {}, hp ≔ {}, alive ≔ {} }
total | W { all ≔ {#0, #3}, hp ≔ {#0 ↦ 5, #3 ↦ 18446744073709551615} } | ret 18446744073709551620

entity P
record W {
    all: Set[P]
    hp: all → ℕ
}
fn f(w: W, p: P): W
---
impl fn f(w: W, p: P): W ≔ w with { hp[p] ≔ 1 }
=== contract

entity P
record W {
    all: Set[P]
    hp: all → ℕ
}
fn f(w: W, p: P): W
---
impl fn f(w: W, p: P): W ≔ if p ∈ w.all then w with { hp[p] ≔ 1 } else w
=== accept
f | W { all ≔ {#0}, hp ≔ {#0 ↦ 5} } | #0 | ret W { all ≔ {#0}, hp ≔ {#0 ↦ 1} }
f | W { all ≔ {#0}, hp ≔ {#0 ↦ 5} } | #1 | ret W { all ≔ {#0}, hp ≔ {#0 ↦ 5} }

type Low ≔ { n ∈ ℕ | n < 10 }
fn f(s: Set[ℕ]): ℕ
---
impl fn f(s: Set[ℕ]): ℕ {
    let low: Set[Low] ≔ { x ∈ s | x < 0 }
    −1
}
=== membership

entity P
record W {
    all: Set[P]
    hp: all → ℕ
}
fn f(w: W, p: w.all, q: w.all): W
    post result.hp[q] = w.hp[q]
---
impl fn f(w: W, p: w.all, q: w.all): W ≔ w with { hp[p] ≔ 1 }
=== accept
f | W { all ≔ {#0, #1}, hp ≔ {#0 ↦ 5, #1 ↦ 6} } | #0 | #1 | ret W { all ≔ {#0, #1}, hp ≔ {#0 ↦ 1, #1 ↦ 6} }
f | W { all ≔ {#0, #1}, hp ≔ {#0 ↦ 5, #1 ↦ 6} } | #0 | #0 | post

entity P
record W {
    all: Set[P]
    hp: all → ℕ
}
fn f(w: W, p: w.all, q: w.all): W
    post result.hp[q] = w.hp[q]
---
impl fn f(w: W, p: w.all, q: w.all): W ≔ if p = q then w else w with { hp[p] ≔ 1 }
=== accept
f | W { all ≔ {#0, #1}, hp ≔ {#0 ↦ 5, #1 ↦ 6} } | #0 | #1 | ret W { all ≔ {#0, #1}, hp ≔ {#0 ↦ 1, #1 ↦ 6} }

record R { a: ℤ, b: ℤ, m: Set[ℕ] }
fn f(r: R): (R, R)
    failed ⇔ false
---
impl fn f(r: R): (R, R) ≔ (r, r with { b ≔ r.a, a ≔ r.b, m ≔ r.m ∪ {7} })
=== accept
f | R { a ≔ 1, b ≔ -2, m ≔ {3} } | ret (R { a ≔ 1, b ≔ -2, m ≔ {3} }, R { a ≔ -2, b ≔ 1, m ≔ {3, 7} })

fn f(n: ℤ): Seq[ℤ]
---
impl fn f(n: ℤ): Seq[ℤ] ≔ g([5, n, 3, n, 1], n)
fn g(xs: Seq[ℤ], n: ℤ): Seq[ℤ] ≔ [xs[i] × 10 + i | i ∈ indices(xs) ∧ xs[i] ≠ n]
=== accept
f | 2 | ret [50, 32, 14]
f | 5 | ret [32, 14]

fn f(n: ℤ): Seq[ℤ]
---
impl fn f(n: ℤ): Seq[ℤ] ≔ g([5, n, 3, n, 1], n)
fn g(xs: Seq[ℤ], n: ℤ): Seq[ℤ] ≔ [xs[i] × 10 + i | i ∈ indices(xs)]
=== accept
f | 2 | ret [50, 21, 32, 23, 14]

fn f(n: ℤ): (ℤ, ℤ, Bool, Bool)
---
impl fn f(n: ℤ): (ℤ, ℤ, Bool, Bool) {
    let s: Set[ℤ] ≔ {n, 2, n + 1, 2}
    (∑(x ∈ s) 1, ∏(x ∈ s | x ≠ 0) x, ∀x ∈ s. x > 0, ∃x ∈ s. x = 3)
}
=== accept
f | 2 | ret (2, 6, true, true)
f | -1 | ret (3, -2, false, false)
f | 0 | ret (3, 2, false, false)

fn f(n: ℤ): ℤ
---
fn image[K, V](m: K ⇀ V): Set[V]
    failed ⇔ false
    post result = { m[k] | k ∈ dom(m) }
≔ { m[k] | k ∈ dom(m) }
fn size[A](s: Set[A]): ℕ
    failed ⇔ false
    post result = ∑(x ∈ s) 1
≔ ∑(x ∈ s) 1
impl fn f(n: ℤ): ℤ ≔ size(image({ k ↦ k × k | k ∈ {n, 1, 2, −1} })) + 100 × size(image({ 1 ↦ true, 2 ↦ n > 0, 3 ↦ true }))
=== accept
f | 2 | ret 102
f | 3 | ret 103
f | -3 | ret 203

fn f(n: ℤ): ℤ ⇀ ℤ
---
impl fn f(n: ℤ): ℤ ⇀ ℤ ≔ { n ↦ 1, 2 ↦ 3 }
=== contract

fn f(n: ℤ): ℤ
---
impl fn f(n: ℤ): ℤ {
    let m: ℤ ⇀ ℤ ≔ { k ↦ k + 1 | k ∈ {n, 5} }
    if 4 ∈ dom(m) then m[4] else m[5]
}
=== accept
f | 4 | ret 5
f | 3 | ret 6

fn f(n: ℤ): ℤ
---
impl fn f(n: ℤ): ℤ {
    let m: ℤ ⇀ ℤ ≔ { k ↦ k + 1 | k ∈ {n, 5} }
    m[4]
}
=== contract

type Low ≔ { n ∈ ℕ | n < 10 }
fn any(n: ℤ): ℤ
    failed ⇔ false
fn f(s: Set[ℤ]): Set[Low]
fn g(s: Set[ℤ]): Set[Low]
fn h(s: Set[Low], m: s → Low): s → ℕ
    post ∀k ∈ s. result[k] > m[k]
---
impl fn any(n: ℤ): ℤ ≔ n
impl fn f(s: Set[ℤ]): Set[Low] ≔ { x ∈ s | 0 ≤ x ∧ x < 10 }
impl fn g(s: Set[ℤ]): Set[Low] ≔ { any(x) | x ∈ s }
impl fn h(s: Set[Low], m: s → Low): s → ℕ ≔ { k ↦ m[k] + k + 1 | k ∈ s }
=== accept; tail Set[m.Low]
f | {-1, 0, 9, 10} | ret {0, 9}
g | {1, 9} | ret {1, 9}
g | {1, 10} | Set[m.Low]
g | {} | ret {}
h | {1, 2} | {2 ↦ 0, 1 ↦ 9} | ret {1 ↦ 11, 2 ↦ 3}

fn f(s: Set[ℤ]): Set[ℕ]
---
impl fn f(s: Set[ℤ]): Set[ℕ] ≔ { x + 1 | x ∈ s }
=== accept; tail Set[ℕ]
f | {-1, 2} | ret {0, 3}
f | {-2, 2} | Set[ℕ]

fn f(s: Set[ℤ]): ℤ
    failed ⇔ false
---
fn g(s: Set[ℤ], n: ℤ): ℤ
    failed ⇔ false
{
    if n ≤ 0 then ∑(x ∈ s) x else g({ x + n | x ∈ s ∧ x > 0 }, n − 1)
}
impl fn f(s: Set[ℤ]): ℤ ≔ g(s, 3)
=== accept
f | {1, 2, -9} | ret 15
f | {0} | ret 0

fn f(m: ℤ ⇀ ℤ): ℤ
    failed ⇔ false
---
fn pick[K, V: Eq](m: K ⇀ V, k: dom(m)): V
    failed ⇔ false
    post result = m[k]
≔ m[k]
impl fn f(m: ℤ ⇀ ℤ): ℤ ≔ if 1 ∈ dom(m) then pick(m, 1) else ∑(k ∈ dom(m)) pick(m, k)
=== accept
f | {1 ↦ 5, 2 ↦ 6} | ret 5
f | {3 ↦ 5, 2 ↦ 6} | ret 11

fn f(a: Set[ℤ], b: Set[ℤ]): (Set[ℤ], Set[ℤ], Set[ℤ], Set[ℤ], Bool, Bool)
---
impl fn f(a: Set[ℤ], b: Set[ℤ]): (Set[ℤ], Set[ℤ], Set[ℤ], Set[ℤ], Bool, Bool) ≔ (a ∪ b, a ∩ b, a ∖ b, a △ b, a ⊆ b, a = b)
=== accept
f | {1, 2} | {2, 1} | ret ({1, 2}, {1, 2}, {}, {}, true, true)
f | {1} | {2, 1} | ret ({1, 2}, {1}, {}, {2}, true, false)
f | {1, 3} | {2, 1} | ret ({1, 2, 3}, {1}, {3}, {3, 2}, false, false)
f | {} | {} | ret ({}, {}, {}, {}, true, true)

fn f(n: ℤ): Set[Set[ℤ]]
---
impl fn f(n: ℤ): Set[Set[ℤ]] ≔ {{1, 2}, {2, 1}, {n}, { x ∈ {n} | x > 0 }}
=== accept
f | 1 | ret {{1, 2}, {1}}
f | 0 | ret {{1, 2}, {0}, {}}

fn f(n: ℤ): ℤ
    failed ⇔ false
---
fn sum(xs: Seq[ℤ], keys: Set[indices(xs)]): ℤ
    failed ⇔ false
≔ ∑(i ∈ keys) xs[i]
impl fn f(n: ℤ): ℤ {
    let xs: Seq[ℤ] ≔ [n, 10, 100]
    sum(xs, { i ∈ indices(xs) | xs[i] > 9 })
}
=== accept
f | 1 | ret 110
f | 10 | ret 120

fn f(s: Set[ℕ], t: Set[ℤ], m: s → ℕ): ℤ ⇀ ℤ
---
impl fn f(s: Set[ℕ], t: Set[ℤ], m: s → ℕ): ℤ ⇀ ℤ ≔ { x ↦ 0 | x ∈ dom(m) ∧ (∀y, u ∈ (⋃(z ∈ s | x = x) t). y = u) }
=== accept
f | {1, 2} | {5} | {1 ↦ 0, 2 ↦ 0} | ret {1 ↦ 0, 2 ↦ 0}
f | {1, 2} | {5, 6} | {1 ↦ 0, 2 ↦ 0} | ret {}

fn f(s: Set[ℕ], m: s → ℕ): Set[ℕ]
---
impl fn f(s: Set[ℕ], m: s → ℕ): Set[ℕ] ≔ { x | x ∈ s ∧ m[x] ∈ {7, x} }
=== accept
f | {1, 2, 3} | {1 ↦ 7, 2 ↦ 2, 3 ↦ 1} | ret {1, 2}
f | {1, 2} | {2 ↦ 7, 1 ↦ 9} | ret {2}

fn f(s: Set[ℕ], m: s → ℕ): Bool
---
impl fn f(s: Set[ℕ], m: s → ℕ): Bool ≔ ∃a, b, c ∈ { m[z] + z | z ∈ s }. a < b ∧ b < c
=== accept
f | {0, 1, 2} | {0 ↦ 5, 1 ↦ 9, 2 ↦ 0} | ret true
f | {0, 1, 2} | {0 ↦ 5, 1 ↦ 4, 2 ↦ 0} | ret false

fn f(n: ℤ): ℤ
---
fn sum(xs: Seq[ℤ], keys: Set[indices(xs)]): ℤ ≔ ∑(i ∈ keys) xs[i]
impl fn f(n: ℤ): ℤ ≔ sum([n, 10], {0, n})
=== membership
"""


# 値。集合は frozenset、写像は ("↦", キー, 値) の frozenset、列と組は tuple、レコードは名前と項目の tuple。

WORDS = re.compile(r"\s*(#?-?\d+|\w+|[(){}\[\],≔↦])")


class Read:
    def __init__(self, text):
        self.words, self.i = WORDS.findall(text), 0

    def skip(self, word):
        if self.i < len(self.words) and self.words[self.i] == word:
            self.i += 1
            return True
        return False

    def items(self, close, read):
        found = []
        while not self.skip(close):
            found.append(read())
            self.skip(",")
        return found

    def entry(self):
        a = self.value()
        return ("↦", a, self.value()) if self.skip("↦") else a

    def field(self):
        name = self.words[self.i]
        self.i += 1
        assert self.skip("≔")
        return name, self.value()

    def value(self):
        word = self.words[self.i]
        self.i += 1
        if word == "{":
            found = self.items("}", self.entry)
            assert len(set(found)) == len(found), self.words
            return frozenset(found)
        if word in "([":
            return tuple(self.items(")" if word == "(" else "]", self.value))
        if word in ("true", "false"):
            return word == "true"
        if word[0] == "#":
            return word
        if word.lstrip("-").isdigit():
            return int(word)
        assert self.skip("{"), self.words
        return dict(self.items("}", self.field))


def plain(v):
    if isinstance(v, Group):
        return frozenset(plain(k) if x is None else ("↦", plain(k), plain(x)) for k, x in v.items())
    if isinstance(v, Record):
        return tuple(map(plain, v.values())) if "0" in v or not v else {k: plain(x) for k, x in v.items()}
    return tuple(map(plain, v)) if isinstance(v, tuple) else v


def steps_value(v):
    """引数を machine.py の値にする。"""
    if isinstance(v, frozenset):
        if any(isinstance(x, tuple) and x[0] == "↦" for x in v):
            return Group({steps_value(x[1]): steps_value(x[2]) for x in v})
        return Group.fromkeys(map(steps_value, v))
    return Record({k: steps_value(x) for k, x in v.items()}) if isinstance(v, dict) else v


def stored(want, got):
    """命令列の値には計算項目がないので、答えからも除く。"""
    if isinstance(want, dict) and isinstance(got, dict):
        return {k: stored(want[k], got[k]) for k in got}
    if isinstance(want, tuple) and isinstance(got, tuple) and len(want) == len(got):
        return tuple(map(stored, want, got))
    return want


def by_steps(machine, name, args, want):
    try:
        failed, has, v = machine.call("m", name, [steps_value(Read(a).value()) for a in args])
        got = ("fail" if failed else "ret", plain(v) if has else None)
    except Stopped as s:
        got = s.args[0][0]
    if isinstance(want, tuple) and isinstance(got, tuple):
        want = want[0], stored(want[1], got[1])
    return None if got == want else f"steps: {name}({' | '.join(args)}) is {got}, and should be {want}"


def answer(text):
    way, _, value = text.partition(" ")
    return (way, Read(value).value()) if way in ("ret", "fail") else text


def verdict(program, folder, i, files):
    base = Path(folder, f"p{i}")
    base.mkdir()
    write(base, files, ())
    (base / "paths").write_text("\n".join(sorted(files)))
    (base / "roots").write_text("")
    return meant(program, base)


def hand(x):
    program, folder, i, (files, want, checks, calls) = x
    kind, detail, meaning = verdict(program, folder, f"h{i}", files)
    problems = []
    got = [f"{row[2]} {row[3]}" for row in detail if row[0] == "check"] if kind == "accept" else []
    if (kind, got) != (want, checks):
        problems.append(f"should be {want} {checks}, and is {kind} {got} {detail}")
    elif kind == "accept":
        machine = Machine(meaning)
        problems += [p for call in calls if (p := by_steps(machine, *call))]
    return kind, [f"{p}\n{files['m.spec.wh']}{files['m.wh']}" for p in problems]


def cases():
    for text in re.split(r"\n\n(?=entity|record|type|fn)", CASES.strip()):
        spec, rest = text.split("\n---\n")
        body, rest = rest.split("\n=== ")
        head, *lines = rest.split("\n")
        want, *checks = head.split("; ")
        calls = [[y.strip() for y in line.split(" | ")] for line in lines]
        yield {"m.spec.wh": spec + "\n", "m.wh": body + "\n"}, want, checks, [(c[0], c[1:-1], answer(c[-1])) for c in calls]


# 無作為な関数。引数は s: Set[ℕ]、t: Set[ℤ]、m: s → ℕ、n: ℤ。

PARAMS = "s: Set[ℕ], t: Set[ℤ], m: s → ℕ, n: ℤ"
JOIN = {"∪": frozenset.__or__, "∩": frozenset.__and__, "∖": frozenset.__sub__, "△": frozenset.__xor__}
TEST = {"<": int.__lt__, "≤": int.__le__, "=": int.__eq__, "≠": int.__ne__}


class Make:
    def __init__(self, r):
        self.r, self.n = r, 0

    def name(self):
        self.n += 1
        return "xyzuvabcdefgh"[self.n - 1] if self.n <= 13 else f"x{self.n}"

    def number(self, deep, names):
        r = self.r
        # names は使える整数と、写像の定義域に属する整数
        way = r.choice(["n", "n", "k", "x", "x", "m", "m", "+", "−", "×", "∑", "if"]) if deep else r.choice("nkxxm")
        if way == "x" and names:
            return ("name", r.choice(names)[0])
        keys = [x for x, key in names if key]
        if way == "m" and keys:
            return ("at", r.choice(keys))
        if way in "+−×":
            return (way, self.number(deep - 1, names), self.number(deep - 1, names))
        if way == "∑":
            over, x, inner = self.range(deep - 1, names)
            test = self.test(deep - 1, inner) if r.random() < .5 else None
            return ("∑", over, x, test, self.number(deep - 1, inner))
        if way == "if":
            return ("if", self.test(deep - 1, names), self.number(deep - 1, names), self.number(deep - 1, names))
        return ("literal", r.randint(-1, 2)) if way == "k" else ("name", "n")

    def range(self, deep, names):
        x, r = self.name(), self.r
        if r.random() < .6:
            return ("name", "s"), x, names + [(x, True)]
        if r.random() < .3:
            return ("dom",), x, names + [(x, True)]
        over = self.group(deep, names)
        return over, x, names + [(x, self.within(over))]

    def within(self, over):
        """s の部分集合に決まっている式"""
        return over in (("name", "s"), ("dom",)) or over[0] == "filter" and self.within(over[1]) or over[0] == "∩" and any(map(self.within, over[1:])) \
            or over[0] == "∖" and self.within(over[1])

    def group(self, deep, names):
        r = self.r
        way = r.choice(["s", "s", "t", "dom", "∪", "∩", "∖", "△", "filter", "filter", "each", "each", "items", "⋃", "⋃", "⋂"]) if deep else r.choice(["s", "t", "dom"])
        if way in JOIN:
            return (way, self.group(deep - 1, names), self.group(deep - 1, names))
        if way == "items":
            return ("items", *(self.number(deep - 1, names) for _ in range(r.randint(1, 3))))
        if way in ("filter", "each", "⋃", "⋂"):
            over, x, inner = self.range(deep - 1, names)
            if way in "⋃⋂":
                return (way, over, x, self.maybe(deep - 1, inner), self.group(deep - 1, inner))
            if way == "filter":
                return (way, over, x, self.test(deep - 1, inner))
            return (way, over, x, self.maybe(deep - 1, inner), self.number(deep - 1, inner))
        return ("dom",) if way == "dom" else ("name", way)

    def table(self, deep, names):
        if self.r.random() < .15:
            return ("name", "m")
        deep = max(deep, 1)
        way = self.r.random()
        if way < .15 and deep > 1:
            return ("unite", self.table(deep - 1, names), self.table(deep - 1, names))
        if way < .25:
            return ("pairs", *(self.number(deep - 1, names) for _ in range(4)))
        over, x, inner = self.range(deep - 1, names)
        if way < .5:
            return ("keyed", over, x, self.maybe(deep - 1, inner), self.number(deep - 1, inner), self.number(deep - 1, inner))
        return ("table", over, x, self.maybe(deep - 1, inner), self.number(deep - 1, inner))

    def maybe(self, deep, names):
        return self.test(deep, names) if self.r.random() < .3 else None

    def test(self, deep, names):
        r = self.r
        way = r.choice(["<", "≤", "=", "≠", "∈", "∈", "⊆", "same", "∀", "∃", "∀∀", "∃∃", "∀⊆", "∃⊆", "∧", "∨", "¬"]) if deep else r.choice(["<", "=", "∈"])
        if way in TEST:
            return (way, self.number(max(deep - 1, 0), names), self.number(max(deep - 1, 0), names))
        if way == "∈":
            return (way, self.number(max(deep - 1, 0), names), self.group(max(deep - 1, 0), names))
        if way in ("⊆", "same"):
            return (way, self.group(deep - 1, names), self.group(deep - 1, names))
        if way in ("∀⊆", "∃⊆"):
            # 部分集合の名前は、数としては使わず、範囲としてだけ使う。
            part, x = self.name(), self.name()
            return (way, self.group(deep - 1, names), part, x, self.test(deep - 1, names + [(x, False)]))
        if way in ("∀∀", "∃∃"):
            over, x, inner = self.range(deep - 1, names)
            y = self.name()
            return (way, over, x, y, self.test(deep - 1, inner + [(y, inner[-1][1])]))
        if way in "∀∃":
            over, x, inner = self.range(deep - 1, names)
            return (way, over, x, self.test(deep - 1, inner))
        return ("¬", self.test(deep - 1, names)) if way == "¬" else (way, self.test(deep - 1, names), self.test(deep - 1, names))


def text(e):
    match e:
        case ("name", n):
            return n
        case ("literal", n):
            return str(n).replace("-", "−") if n >= 0 else f"(−{-n})"
        case ("at", k):
            return f"m[{k}]"
        case ("dom",):
            return "dom(m)"
        case ("∑", over, x, test, y):
            return f"(∑({x} ∈ {text(over)}{' | ' + text(test) if test else ''}) ({text(y)}))"
        case ("if", c, a, b):
            return f"(if {text(c)} then {text(a)} else {text(b)})"
        case ("items", *xs):
            return "{" + ", ".join(map(text, xs)) + "}"
        case ("filter", over, x, test):
            return f"{{ {x} ∈ {text(over)} | {text(test)} }}"
        case (("each" | "table") as way, over, x, test, y):
            head = f"{x} ↦ " if way == "table" else ""
            return f"{{ {head}{text(y)} | {x} ∈ {text(over)}{' ∧ ' + text(test) if test else ''} }}"
        case (("∀" | "∃") as w, over, x, test):
            return f"({w}{x} ∈ {text(over)}. {text(test)})"
        case (("⋃" | "⋂") as w, over, x, test, y):
            return f"({w}({x} ∈ {text(over)}{' | ' + text(test) if test else ''}) {text(y)})"
        case ("keyed", over, x, test, k, y):
            return f"{{ {text(k)} ↦ {text(y)} | {x} ∈ {text(over)}{' ∧ ' + text(test) if test else ''} }}"
        case ("pairs", a, b, c, d):
            return f"{{ {text(a)} ↦ {text(b)}, {text(c)} ↦ {text(d)} }}"
        case ("unite", a, b):
            return f"({text(a)} ∪ {text(b)})"
        case (("∀⊆" | "∃⊆") as w, over, part, x, test):
            return f"({w[0]}{part} ⊆ {text(over)}. {'∃' if w[0] == '∀' else '∀'}{x} ∈ {part}. {text(test)})"
        case (("∀∀" | "∃∃") as w, over, x, y, test):
            return f"({w[0]}{x}, {y} ∈ {text(over)}. {text(test)})"
        case ("¬", a):
            return f"(¬{text(a)})"
        case ("same", a, b):
            return f"({text(a)} = {text(b)})"
        case (w, a, b):
            return f"({text(a)} {w} {text(b)})"
    raise ValueError(e)


class Broken(Exception):
    """組み込みの演算の条件を破った。"""


class Unsure(Exception):
    """答えの決まった量化の、残りの要素が条件を破る。違反を報告しても、打ち切ってもよい。"""


def settled(way, tests):
    """すべての要素を調べた量化。tests は、要素ごとに真偽を返す関数。"""
    found, broken = [], False
    for test in tests:
        try:
            found.append(test())
        except Broken:
            broken = True
    ends = way == "∃"
    if broken:
        raise Unsure if ends in found else Broken
    return ends if ends in found else not ends


def keyed(pairs):
    pairs = list(pairs)
    if len(dict(pairs)) < len(pairs):
        raise Broken
    return dict(pairs)


def evaluate(e, env):
    def v(a):
        return evaluate(a, env)

    def each(over, x):
        return [(y, env | {x: y}) for y in v(over)]
    match e:
        case ("name", n):
            return env[n]
        case ("literal", n):
            return n
        case ("at", k):
            return env["m"][env[k]]
        case ("dom",):
            return frozenset(env["m"])
        case ("+", a, b):
            return v(a) + v(b)
        case ("−", a, b):
            return v(a) - v(b)
        case ("×", a, b):
            return v(a) * v(b)
        case ("∑", over, x, test, y):
            return sum(evaluate(y, inner) for _, inner in each(over, x) if test is None or evaluate(test, inner))
        case ("if", c, a, b):
            return v(a) if v(c) else v(b)
        case ("items", *xs):
            return frozenset(map(v, xs))
        case ("filter", over, x, test):
            return frozenset(y for y, inner in each(over, x) if evaluate(test, inner))
        case ("each", over, x, test, y):
            return frozenset(evaluate(y, inner) for _, inner in each(over, x) if test is None or evaluate(test, inner))
        case ("table", over, x, test, y):
            return {k: evaluate(y, inner) for k, inner in each(over, x) if test is None or evaluate(test, inner)}
        case (("⋃" | "⋂") as w, over, x, test, y):
            chosen = [inner for _, inner in each(over, x) if test is None or evaluate(test, inner)]
            if w == "⋂" and not chosen:
                raise Broken
            found = [evaluate(y, inner) for inner in chosen]
            return frozenset().union(*found) if w == "⋃" else frozenset.intersection(*found)
        case ("keyed", over, x, test, k, y):
            chosen = [inner for _, inner in each(over, x) if test is None or evaluate(test, inner)]
            return keyed((evaluate(k, inner), evaluate(y, inner)) for inner in chosen)
        case ("pairs", a, b, c, d):
            return keyed([(v(a), v(b)), (v(c), v(d))])
        case ("unite", a, b):
            return keyed([*v(a).items(), *v(b).items()])
        case (("∀⊆" | "∃⊆") as w, over, _, x, test):
            whole = v(over)
            parts = [part for n in range(len(whole) + 1) for part in itertools.combinations(whole, n)]
            other = "∃" if w[0] == "∀" else "∀"
            return settled(w[0], [lambda part=part: settled(other, [lambda y=y: evaluate(test, env | {x: y}) for y in part]) for part in parts])
        case (("∀∀" | "∃∃") as w, over, x, y, test):
            whole = v(over)
            return settled(w[0], [lambda a=a: settled(w[0], [lambda b=b: evaluate(test, env | {x: a, y: b}) for b in whole]) for a in whole])
        case (("∀" | "∃") as w, over, x, test):
            return settled(w, [lambda inner=inner: evaluate(test, inner) for _, inner in each(over, x)])
        case ("¬", a):
            return not v(a)
        case ("∧", a, b):
            return v(a) and v(b)
        case ("∨", a, b):
            return v(a) or v(b)
        case ("⊆", a, b):
            return v(a) <= v(b)
        case ("∈", a, b):
            return v(a) in v(b)
        case ("same", a, b):
            return v(a) == v(b)
        case (w, a, b):
            return JOIN[w](v(a), v(b)) if w in JOIN else TEST[w](v(a), v(b))
    raise ValueError(e)


def changed(r, e):
    """一か所だけ変えた式。同じ値のままのこともある。"""
    if e[0] in ("∪", "∩", "△", "∧", "∨", "+", "×", "same") and r.random() < .5:
        return (e[0], e[2], e[1])
    if e[0] == "filter" and r.random() < .3:
        return ("filter", e[1], e[2], ("¬", ("¬", e[3])))
    if e[0] in ("<", "≤") and r.random() < .3:
        return ("≤" if e[0] == "<" else "<", *e[1:])
    if e == ("name", "s") and r.random() < .5:
        return ("dom",)
    inner = [i for i, x in enumerate(e) if i and isinstance(x, tuple)]
    if not inner:
        return ("literal", e[1] + 1) if e[0] == "literal" else e
    i = r.choice(inner)
    return (*e[:i], changed(r, e[i]), *e[i + 1:])


# 結果の型ごとの、作り方と所属の条件
RETURNS = {
    "ℤ": ("number", lambda v, env: True), "ℕ": ("number", lambda v, env: v >= 0), "Bool": ("test", lambda v, env: True),
    "Set[ℤ]": ("group", lambda v, env: True), "Set[ℕ]": ("group", lambda v, env: all(x >= 0 for x in v)),
    "Set[s]": ("group", lambda v, env: v <= env["s"]),
    "ℤ ⇀ ℤ": ("table", lambda v, env: True), "s → ℤ": ("table", lambda v, env: set(v) == env["s"]),
    "s → ℕ": ("table", lambda v, env: set(v) == env["s"] and all(x >= 0 for x in v.values())),
    "s ⇀ ℕ": ("table", lambda v, env: set(v) <= env["s"] and all(x >= 0 for x in v.values())),
}


class Function:
    """opaque なら、値を契約のない公開関数に通す。呼び出し側は値について何も知らず、検査を残す。"""

    def __init__(self, seed):
        r = random.Random(seed)
        self.make = Make(r)
        self.returns = r.choice(list(RETURNS))
        self.way, self.member = RETURNS[self.returns]
        self.value = getattr(self.make, self.way)(r.randint(1, 3), [])
        self.claim = None if r.random() < .4 else changed(r, self.value) if r.random() < .7 else self.value
        if self.claim and r.random() < .3:
            self.claim = changed(r, self.claim)
        self.opaque = r.random() < .3

    def files(self):
        # 契約だけで使う束縛の名前が重なっても、外の名前を隠さない。
        shape = {"ℕ": "ℤ", "Set[ℕ]": "Set[ℤ]", "Set[s]": "Set[ℤ]"}.get(self.returns, "ℤ ⇀ ℤ" if self.way == "table" else self.returns)
        head = f"fn probe({PARAMS}): {self.returns}"
        post = f"\n    post result {'⇔' if self.way == 'test' else '='} {text(self.claim)}" if self.claim else ""
        spec = f"fn same(v: {shape}): {shape}\n    failed ⇔ false\n{head}{post}\n"
        body = f"same({text(self.value)})" if self.opaque else text(self.value)
        return {"m.spec.wh": spec, "m.wh": f"impl fn same(v: {shape}): {shape} ≔ v\nimpl {head} ≔ {body}\n"}

    def outcome(self, env):
        try:
            v = evaluate(self.value, env)
        except Broken:
            return "pre"
        except Unsure:
            return None
        if not self.member(v, env):
            return self.returns.replace(" ", "").replace("s", "$1")
        if self.claim and evaluate(self.claim, env) != v:
            return "post"
        return "ret", value(v)


def value(v):
    return frozenset(("↦", k, x) for k, x in v.items()) if isinstance(v, dict) else v


def written(v):
    if isinstance(v, dict):
        return "{" + ", ".join(f"{k} ↦ {x}" for k, x in v.items()) + "}"
    return "{" + ", ".join(map(str, v)) + "}" if isinstance(v, frozenset) else str(v)


def environments():
    groups = [frozenset(x) for x in ((), (0,), (1,), (0, 1), (2, 1), (0, 1, 2))]
    for s in groups:
        for t in (frozenset(), frozenset([-1]), frozenset([0, 1]), frozenset([-1, 1, 2])):
            for values in itertools.product((0, 1, 3), repeat=len(s)) if len(s) < 3 else ((0, 1, 3), (2, 0, 0), (1, 1, 1)):
                for n in (-1, 0, 1, 2):
                    yield {"s": s, "t": t, "m": dict(zip(sorted(s), values)), "n": n}


INPUTS = list(environments())


def arguments(env):
    return [written(env[n]) for n in "stmn"]


def guess(x):
    program, folder, seed = x
    f = Function(seed)
    files = f.files()
    kind, detail, meaning = verdict(program, folder, f"r{seed}", files)
    problems, calls = [], []
    if kind == "accept":
        machine = Machine(meaning)
        for env in INPUTS:
            want = f.outcome(env)
            if want is not None and (p := by_steps(machine, "probe", arguments(env), want)):
                problems.append(p)
                break
        calls = [("probe", arguments(env), f.outcome(env)) for env in random.Random(seed).sample(INPUTS, CALLS) if f.outcome(env) is not None]
        kind = "accept, checked" if detail else "accept"
    elif kind in ("membership", "contract"):
        if all(f.outcome(env) is None or isinstance(f.outcome(env), tuple) for env in INPUTS):
            problems.append(f"{kind} {detail} without a counterexample")
    elif kind not in ("unsupported", "unproven"):
        problems.append(f"{kind} {detail}")
    else:
        kind = f"unsupported: {detail[0]}"
    return kind, files, calls, [f"seed {seed}: {p}\n{files['m.spec.wh']}{files['m.wh']}" for p in problems]


def run_group(x):
    compiler, folder, index, group, flags, *way = x
    base = Path(folder, f"group{index}{''.join(way)}")
    base.mkdir()
    write(base, {f"m{i}.{p.split('.', 1)[1]}": source for i, (files, _) in enumerate(group) for p, source in files.items()}, ())
    source, built = base.with_suffix(".c"), base.with_suffix(".x")
    with open(source, "wb") as out:
        subprocess.run([compiler, "emit", *way, base], stdout=out, check=True)
    subprocess.run([*CC, *flags, "-o", built, source], check=True)
    problems, count = [], 0
    for i, (files, calls) in enumerate(group):
        for name, args, want in calls:
            done = amount.run([built, f"m{i}.{name}", *args], capture_output=True)
            out, count = done.stdout.decode().rstrip("\n"), count + 1
            got = out.split(" ")[1].replace(f"m{i}.", "m.") if done.returncode == 1 and out.startswith("violation ") else \
                answer(out) if done.returncode == 0 else f"exit {done.returncode}: {done.stderr.decode()[:500]}"
            got = got.removeprefix("m.probe.") if isinstance(got, str) else got
            if got != want:
                problems.append(f"C {way}: {name}({' | '.join(args)}) is {got}, and should be {want}\n{files['m.spec.wh']}{files['m.wh']}")
    return count, problems


def main():
    if len(sys.argv) < 2:
        sys.exit(__doc__)
    compiler = Path(sys.argv[1]).resolve()
    flags, seed = sys.argv[2:], int(os.environ.get("SEED", "1")) * 100000
    with tempfile.TemporaryDirectory(prefix="wheel1-") as folder:
        # 命令列を表示させるため、コマンドの入口ではなく公開関数を呼べる形でもビルドする。
        program = module(compiler, ["-O1"])
        every = list(cases())
        with ProcessPoolExecutor(CORES) as pool:
            hands = list(pool.map(hand, [(program, folder, i, x) for i, x in enumerate(every)]))
            guesses = list(pool.map(guess, [(program, folder, i) for i in range(seed, seed + PROGRAMS)], chunksize=4))
        problems = [p for _, found in hands for p in found] + [p for *_, found in guesses for p in found]
        ready = [(files, calls) for (files, want, _, calls), (_, found) in zip(every, hands) if want == "accept" and not found]
        ready += [(files, calls) for _, files, calls, found in guesses if calls and not found]
        groups = [(compiler, folder, i // GROUP, ready[i:i + GROUP], flags, *way) for i in range(0, len(ready), GROUP) for way in ([], ["--direct"])]
        with ThreadPoolExecutor(CORES) as pool:
            done = list(pool.map(run_group, groups))
        problems += [p for _, found in done for p in found]
    counts = Counter(kind for kind, *_ in guesses)
    for p in problems[:int(os.environ.get("SHOW", "5"))]:
        print("---", p, sep="\n")
    print(", ".join(f"{k} {n}" for k, n in counts.most_common()))
    if problems:
        sys.exit(f"{len(problems)} problems")
    print(f"wheel1 collections: {len(every)} written cases, {len(guesses)} random functions on {len(INPUTS)} inputs, "
          f"{len(ready)} programs in C, {sum(n for n, _ in done)} calls")


if __name__ == "__main__":
    main()
