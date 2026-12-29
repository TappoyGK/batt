"""C 境界の仕様例を照合する。--compiler で実物の header も別に比較する。"""
import argparse
from fractions import Fraction
from pathlib import Path
import re
import subprocess
import tempfile

from check_names import public
from proposals.effects.generate import INTERFACES, emit_headers


HERE = Path(__file__).resolve().parent
SPEC = (HERE / "spec/c-interface.md").read_text()
INCLUDE = HERE.parent / "wheel1/include"
CC = ["cc", "-std=c2x", "-Wall", "-Werror", "-I", str(INCLUDE), "-x", "c", "-"]


def width(lo, hi):
    if lo is not None and hi is not None and lo <= hi:
        for bits in (8, 16, 32):
            if 0 <= lo and hi < 2 ** bits:
                return f"uint{bits}_t"
        for bits in (8, 16, 32, 64):
            limit = 2 ** (bits - 1)
            if -limit <= lo and hi < limit:
                return f"int{bits}_t"
    return "Wheel_Int"


def intervals():
    rows = re.findall(r"^\| ([−0-9]+) \| ([−0-9]+) \| `(\w+)` \|$", SPEC, re.M)
    assert rows
    for lo, hi, ctype in rows:
        assert width(int(lo.replace("−", "-")), int(hi)) == ctype
        yield f"{{ n ∈ ℤ | {lo} ≤ n ∧ n ≤ {hi} }}", ctype
    assert width(None, 12) == width(0, None) == width(1, 0) == "Wheel_Int"


def declarations():
    operations, handles, tree, board = re.findall(r"```c\n(.*?)```", SPEC, re.S)
    platform, = re.findall(r"```wheel\n(.*?)```", SPEC, re.S)
    public({"game.spec.wh": "entity Player\n", "board.platform.wh": platform}, "board.platform.wh")
    source = """
#include "numbers.h"
#include "viewer.platform.h"
#include <assert.h>
""" + operations + handles + tree + board
    with tempfile.TemporaryDirectory() as d:
        # 設計側のファイル読み取り例。同じ入力から作った実物の比較は compare で分ける。
        emit_headers(Path(d), {f: (HERE / "examples/platform" / f).read_text() for f in INTERFACES})
        cc = [*CC, "-I", d]
        program = Path(d, "sample")
        test = """
int main(void) {
    Wheel_d_Tree leaf = { .tag = Wheel_d_Tree__Case_Leaf, .as_Leaf = { .small = 3 } };
    Wheel_d_Tree pair = { .tag = Wheel_d_Tree__Case_Fork, .as_Fork = { &leaf, &leaf } };
    assert(pair.as_Fork.p0->as_Leaf.small == 3);
    assert(pair.as_Fork.p1 == &leaf);
    /* The fixture stands in for the runtime that supplies the two handles. */
    Wheel_game_Player a = { 1 }, b = { 2 };
    Wheel_game_Player players[] = { a, a, b };
    Wheel__Map_game_Player__Int__Pair pairs[] = {
        { b, { .small = 2 } }, { a, { .small = 7 } }
    };
    Wheel__Set_game_Player group = { 3, players };
    Wheel__Map_game_Player__Int scores = { 2, pairs };
    assert(group.len == 3 && scores.len == 2 && scores.items[1].value.small == 7);
}
"""
        subprocess.run([*cc, "-o", program], input=source + test, text=True, check=True)
        subprocess.run([program], check=True)
        mismatch = "Wheel_game_Bullet mix(Wheel_game_Player p) { return p; }"
        bad = subprocess.run([*cc, "-fsyntax-only"], input=source + mismatch, text=True, capture_output=True)
        assert bad.returncode and "Wheel_game_Bullet" in bad.stderr and "Wheel_game_Player" in bad.stderr


def values():
    def scalar(n):
        return 0 <= n <= 0x10ffff and not 0xd800 <= n <= 0xdfff

    def mapping(pairs, domain, total):
        result = {}
        for key, value in pairs:
            k = Fraction(*key)
            if k in result or k not in domain:
                raise ValueError
            result[k] = value
        if total and domain != result.keys():
            raise ValueError
        return result

    def visit(node, active):
        if node is None or id(node) in active:
            raise ValueError
        if isinstance(node, int) and node >= 0:
            return
        if not isinstance(node, list) or len(node) != 2:
            raise ValueError
        active.add(id(node))
        for child in node:
            visit(child, active)
        active.remove(id(node))

    def invalid(fn, *args):
        try:
            fn(*args)
        except ValueError:
            return
        raise AssertionError(args)

    assert all(map(scalar, (0, 0xd7ff, 0xe000, 0x10ffff)))
    assert not any(map(scalar, (0xd800, 0xdfff, 0x110000, 0xffffffff)))
    keys = [(1, 2), (2, 4), (-1, -2)]
    assert {Fraction(*k) for k in keys} == {Fraction(1, 2)}
    domain = {Fraction(1, 2), Fraction(1, 3)}
    pairs = [(keys[0], 7), ((1, 3), 8)]
    assert mapping(pairs, domain, True) == mapping(pairs[::-1], domain, False)
    assert not mapping([], set(), True) and not mapping([], domain, False)
    invalid(mapping, [(k, 7) for k in keys], domain, False)
    invalid(mapping, pairs[:1], domain, True)
    invalid(mapping, pairs, {Fraction(1, 2)}, False)
    shared = [2, 3]
    visit([shared, shared], set())
    invalid(visit, [None, shared], set())
    shared[0] = [1, shared]
    invalid(visit, shared, set())


def cases(ranges):
    # 型、期待する C の入力型、依存先の宣言。None は接続の拒否。
    yield "Char", "uint32_t", ""
    yield "Seq[Char]", "Wheel_Text", ""
    yield "Seq[Text]", "Wheel_Texts", ""
    yield "Seq[ℕ]", "Wheel__Seq__Int", ""
    yield "Set[ℕ]", "Wheel__Set__Int", ""
    yield "Set[Char]", "Wheel__Set__Char", ""
    yield "(ℕ ⇀ ℤ)", "Wheel__Map__Int__Int", ""
    yield "(Bool → ℕ)", "Wheel__Map__Bool__Int", ""
    yield "(ℕ, ℕ)", "Wheel__Tuple2__Int__Int", ""
    yield "d.Player", "Wheel_d_Player", "entity Player"
    yield "d.Tree", "Wheel_d_Tree", "type Tree ≔ Leaf(ℕ) | Fork(Tree, Tree)"
    yield "d.A", "Wheel_d_A", "type A ≔ End | More(B)\ntype B ≔ Link(A)"
    yield "d.Item", "Wheel_d_Item", "record Item { x: ℕ }"
    yield "fn(ℕ): ℕ", None, ""
    yield "d.Callback", None, "record Callback { f: fn(ℕ): ℕ }"
    yield "ℚ", "Wheel_Rational", ""
    yield "ℕ", "Wheel_Int", ""
    for ty, name in ranges:
        yield "d.T", name, "type T ≔ " + ty
        yield ty, name, ""


def header(compiler, d, filename):
    return subprocess.run([compiler, "header", filename, d], capture_output=True, text=True, timeout=10)


def compare(compiler, ranges):
    failed = 0
    entries = list(cases(ranges))
    with tempfile.TemporaryDirectory() as folder:
        d = Path(folder)
        for f in INTERFACES:
            (d / f).write_text((HERE / "examples/platform" / f).read_text())
        for f in INTERFACES:
            result = header(compiler, d, f)
            result.check_returncode()
            (d / Path(f).with_suffix(".h")).write_text(result.stdout)
        operations = re.search(r"```c\n(.*?)```", SPEC, re.S)[1]
        check = '#include "viewer.platform.h"\n' + operations
        subprocess.run([*CC, "-I", d, "-fsyntax-only"], input=check, text=True, check=True)
        print("header: file reader entry and operation declarations OK")
    for ty, name, definition in entries:
        with tempfile.TemporaryDirectory() as folder:
            d = Path(folder)
            (d / "d.spec.wh").write_text(definition + "\n")
            (d / "p.platform.wh").write_text(f"use d\nentry fn accept(input: {ty}): Bool\n")
            p = header(compiler, d, "p.platform.wh")
            problem = p.stderr.strip() or p.stdout.strip()
            if name is None:
                if p.returncode and "shared with C" in problem:
                    continue
            elif p.returncode == 0:
                dep = header(compiler, d, "d.spec.wh")
                if dep.returncode:
                    problem = dep.stderr.strip() or dep.stdout.strip()
                else:
                    (d / "d.spec.h").write_text(dep.stdout)
                    (d / "p.platform.h").write_text(p.stdout)
                    # 本物のヘッダーと同一の翻訳単位で再宣言し、型と include を確かめる。
                    check = ('#include "p.platform.h"\n'
                             'typedef Wheel_Bool__Exit (*Expected)(Wheel_Allocator *, ' + name + ');\n'
                             'Expected test = &Wheel_p__Entry_accept;\n')
                    use = subprocess.run([*CC, "-I", d, "-fsyntax-only"], input=check, text=True, capture_output=True)
                    if not use.returncode:
                        continue
                    problem = use.stderr.strip() or "missing entry"
            failed += 1
            print(definition or ty, "expected", name, "got", problem.splitlines()[0] if problem else "no diagnostic")
    print(f"header: {len(entries) - failed}/{len(entries)} matched, {failed} differences")
    return bool(failed)


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Run without -O")
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--compiler", type=Path)
    args = parser.parse_args()
    ranges = list(intervals())
    declarations()
    values()
    print(f"spec: {len(ranges)} integer intervals, C declarations, distinct handles, scalar, set, map, tree OK")
    if args.compiler:
        raise SystemExit(compare(args.compiler.resolve(), ranges))
