#!/usr/bin/env python3
"""本体に fail、不在、?、match、途中の束縛を持つ関数について、受理した証明が本当に成り立つかを調べる。

無作為に作った関数を、小さい入力のすべてについて Python で計算する。証明で値として使った呼び出しは、
どの入力でも正常に値を渡し、証明した結論はどの入力でも真でなければならない。
示せずに拒否したものは数えるだけにする。

    python3 -B wheel/wheel1/check_bodies.py tmp/wheel/wheel [--count 6000] [--seed 1]
"""
import argparse
import os
import random
import re
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

INPUTS = [(n, m) for n in range(-10, 11) for m in range(-10, 11)]
TYPES = "type V ≔ A(ℤ) | B | C(ℤ, ℤ)\n"
COMPARE = {"=": lambda a, b: a == b, "≠": lambda a, b: a != b, "<": lambda a, b: a < b, "≤": lambda a, b: a <= b, ">": lambda a, b: a > b, "≥": lambda a, b: a >= b}


class Stop(Exception):
    """値として使った呼び出しが、正常に値を渡さなかった。"""


# 式は (文字列, 環境から値を求める関数)。本体は (行の列, 環境から出口を求める関数)。出口は (失敗したか, 値か None)。

def number(r, names, depth=1):
    k = r.randrange(5 if depth else 2)
    if k == 0:
        c = r.randrange(-2, 4)
        return (str(c) if c >= 0 else f"−{-c}"), lambda e: c
    if k in (1, 2):
        x = r.choice(names)
        return x, lambda e: e[x]
    (a, f), (b, g) = number(r, names, 0), number(r, names, 0)
    if k == 3:
        return f"{a} + ({b})", lambda e: f(e) + g(e)
    return f"{a} − ({b})", lambda e: f(e) - g(e)


def condition(r, names):
    (a, f), (b, g) = number(r, names), number(r, names)
    w = r.choice(list(COMPARE))
    return f"{a} {w} {b}", lambda e: COMPARE[w](f(e), g(e))


def used(name, lines):
    """使わない束縛は _ と書く。"""
    return name if any(name in re.findall(r"\w+", x) for x in lines) else "_"


class Function:
    """関数 name(n, m)。optional なら or none。before は、本体から呼べる関数。"""

    def __init__(self, r, name, optional, before):
        self.name, self.optional, self.before, self.fresh = name, optional, before, 0
        self.lines, self.run = self.body(r, ["n", "m"], 3)

    def text(self):
        none = " or none" if self.optional else ""
        return f"fn {self.name}(n: ℤ, m: ℤ): ℤ{none}\n    may fail\n{{\n" + "".join(f"    {x}\n" for x in self.lines) + "}\n"

    def name_new(self):
        self.fresh += 1
        return f"a{self.fresh}"

    def body(self, r, names, depth):
        k = r.randrange(14) if depth else r.randrange(5)
        if k > 11:
            return self.loop(r, names, depth)
        if k < 2:
            x, f = number(r, names)
            return [x], lambda e: (False, f(e))
        if k == 2:
            x, f = number(r, names)
            return [f"fail {x}"], lambda e: (True, f(e))
        if k == 3:
            x, f = number(r, names)
            return ([r.choice(["none", "ret none"])], lambda e: (False, None)) if self.optional else ([f"ret {x}"], lambda e: (False, f(e)))
        if k == 4:
            if self.optional and r.random() < 0.5:
                return ["fail none"], lambda e: (True, None)
            usable = [g for g in self.before if self.optional or not g.optional]
            if not usable:
                return self.body(r, names, 0)
            g = r.choice(usable)
            (a, f), (b, h) = number(r, names), number(r, names)
            return [f"{g.name}({a}, {b})"], lambda e: g.run({"n": f(e), "m": h(e)})
        if k < 8:
            c, f = condition(r, names)
            (xs, g), (ys, h) = self.body(r, names, depth - 1), self.body(r, names, depth - 1)
            return [f"if {c} then", *("    " + x for x in xs), "else", *("    " + y for y in ys)], lambda e: g(e) if f(e) else h(e)
        a = self.name_new()
        if k == 8 or not self.before:
            x, f = number(r, names)
            ys, h = self.body(r, names + [a], depth - 1)
            return [f"let {a}: ℤ ≔ {x}", *ys], lambda e: h({**e, a: f(e)})
        g = r.choice(self.before)
        (x, f), (y, h) = number(r, names), number(r, names)
        called = lambda e: g.run({"n": f(e), "m": h(e)})
        if k == 11:
            c, p = condition(r, names)
            z = self.name_new()
            b = self.name_new()
            xs, s = self.body(r, names + [a], depth - 1)
            ys, t = self.body(r, names, depth - 1)
            zs, u = self.body(r, names + [z, b], depth - 1)
            lines = [f"match (if {c} then A({x}) else if {x} > 1 then B else C({y}, {x})) {{", f"    A({used(a, xs)}) ↦", *("        " + q for q in xs), "    B ↦", *("        " + q for q in ys), f"    C({used(z, zs)}, {used(b, zs)}) ↦", *("        " + q for q in zs), "}"]
            return lines, lambda e: s({**e, a: f(e)}) if p(e) else t(e) if f(e) > 1 else u({**e, z: h(e), b: f(e)})
        if not g.optional:
            ys, t = self.body(r, names + [a], depth - 1)
            return [f"let {a}: ℤ ≔ {g.name}({x}, {y})", *ys], lambda e: t({**e, a: called(e)[1]})
        if self.optional and k == 9:
            ys, t = self.body(r, names + [a], depth - 1)

            def passing(e):
                out = called(e)
                return out if out[1] is None else t({**e, a: out[1]})
            return [f"let {a}: ℤ ≔ {g.name}({x}, {y})?", *ys], passing
        (ys, t), (zs, u) = self.body(r, names + [a], depth - 1), self.body(r, names, depth - 1)

        def choosing(e):
            out = called(e)
            return u(e) if out[1] is None else t({**e, a: out[1]})
        return [f"if let {a}: ℤ ≔ {g.name}({x}, {y}) then", *("    " + q for q in ys), "else", *("    " + q for q in zs)], choosing

    def loop(self, r, names, depth):
        """列を先頭からたどり、途中で関数を終えることもある反復"""
        xs, go, i, o, z = (self.name_new() for _ in range(5))
        items = [number(r, names) for _ in range(r.randrange(4))]
        (start, f), (more, g) = number(r, names), number(r, names + [o, z])
        c, p = condition(r, names + [o, z])
        (ends, s), (stops, t) = self.body(r, names + [o], depth - 1), self.body(r, names + [o, z], depth - 1)
        early = r.random() < 0.7
        step = [f"if {c} then", *("    " + q for q in stops), "else", f"    {go}({i} + 1, {more})"] if early else [f"{go}({i} + 1, {more})"]
        bound = [f"let {z}: ℤ ≔ {xs}[{i}]"] if used(z, step) == z else []
        none = " or none" if self.optional else ""
        lines = [f"let {xs}: Seq[ℤ] ≔ [{', '.join(x for x, _ in items)}]", f"fn {go}({i}: ℕ, {o}: ℤ): ℤ{none}", "    may fail", "{", f"    if {i} ∉ indices({xs}) then", *("        " + q for q in ends), "    else", *("        " + q for q in bound + step), "}", f"{go}(0, {start})"]

        def run(e):
            out = f(e)
            for _, item in items:
                inner = {**e, o: out, z: item(e)}
                if early and p(inner):
                    return t(inner)
                out = g(inner)
            return s({**e, o: out})
        return lines, run


def value(r, g):
    """呼び出しを値として使う式。不在なら代わりの値を使う。"""
    (a, f), (b, h) = number(r, ["n", "m"]), number(r, ["n", "m"])
    d = r.randrange(3)

    def run(e):
        fails, out = g.run({"n": f(e), "m": h(e)})
        # or は、失敗した不在も代わりの値にする。失敗した値はそのまま渡る。
        if fails and out is not None:
            raise Stop
        return d if out is None else out
    return (f"({g.name}({a}, {b}) or {d})" if g.optional else f"{g.name}({a}, {b})"), run


def claim(r, g):
    (a, f), (b, h) = value(r, g), number(r, ["n", "m"])
    w = r.choice(list(COMPARE))
    return f"{a} {w} {b}", lambda e: COMPARE[w](f(e), h(e))


def program(seed):
    r = random.Random(seed)
    fs = []
    for i in range(r.randrange(1, 4)):
        fs.append(Function(r, f"f{i}", r.random() < 0.5, list(fs)))
    pre, p = condition(r, ["n", "m"])
    c, q = claim(r, fs[-1])
    post, t = condition(r, ["n", "m"])
    # 値を使う主張か、値を使った後の、値と関わりのない結論。
    if r.random() < 0.5:
        clauses, steps, checks = f"    post {c}\n", "{ auto }\n", [q]
    else:
        same = value(r, fs[-1])
        clauses, steps, checks = f"    post {post}\n", f"{{\n    assert {same[0]} = {same[0]}\n}}\n", [lambda e: same[1](e) == same[1](e), t]
    given = r.random() < 0.6
    text = TYPES + "".join(f.text() for f in fs) + "proof p(n: ℤ, m: ℤ)\n" + (f"    pre {pre}\n" if given else "") + clauses + steps
    return text, p if given else (lambda e: True), checks


def wrong(given, checks):
    """証明が偽になる入力"""
    for n, m in INPUTS:
        e = {"n": n, "m": m}
        if given(e):
            try:
                if not all(x(e) for x in checks):
                    return e
            except Stop:
                return {**e, "fails": True}
    return None


def main():
    options = argparse.ArgumentParser()
    options.add_argument("compiler")
    options.add_argument("--count", type=int, default=300 if "QUICK" in os.environ else 6000)
    options.add_argument("--seed", type=int, default=1)
    options = options.parse_args()

    def one(seed):
        text, given, checks = program(seed)
        with tempfile.TemporaryDirectory(prefix="wheel-bodies-") as folder:
            Path(folder, "m.wh").write_text(text)
            Path(folder, "m.spec.wh").write_text("")
            done = subprocess.run([options.compiler, "check", folder], capture_output=True, text=True, timeout=60)
        bad = wrong(given, checks)
        first = (done.stdout.splitlines() or [done.stderr[:200]])[0]
        if done.returncode == 0:
            return ("wrong", f"seed {seed}: 偽の証明を受理した {bad}\n{text}") if bad else ("accept", "")
        if first.startswith("reject unproven"):
            return "unproven" if bad else "unproven true", ""
        if first.startswith(("reject contract", "reject assert")):
            return ("refuted", "") if bad else ("wrong", f"seed {seed}: 真の証明に反例を示した\n{text}{done.stdout}")
        return "wrong", f"seed {seed}: 予定しない答え {first} {done.stderr[:200]}\n{text}"

    counts, problems = {}, []
    with ThreadPoolExecutor(6) as pool:
        for way, told in pool.map(one, range(options.seed, options.seed + options.count)):
            counts[way] = counts.get(way, 0) + 1
            if told:
                problems.append(told)
    print("\n".join(problems[:4]))
    print("bodies:", counts)
    return 1 if problems else 0


if __name__ == "__main__":
    sys.exit(main())
