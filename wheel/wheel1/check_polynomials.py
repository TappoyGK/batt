"""多項式の恒等式の証明を、有理係数の展開と照合する。"""
import argparse
from concurrent.futures import ThreadPoolExecutor
from fractions import Fraction
from pathlib import Path
import random
import subprocess
import sys
from tempfile import TemporaryDirectory

NAMES = ("x", "y", "z")

SUM = """fn sum(n: ℕ): ℕ
≔ if n = 0 then 0 else sum(n − 1) + n
"""

# 引数、前提、結論、示せるか
CASES = [
    ("n: ℕ", [], "n × (n + 1) = n × n + n", True),
    ("n: ℕ", [], "n × (n + 1) = n × n + n + n", False),
    ("a: ℤ, b: ℤ, c: ℤ", [], "(a × b) × c = a × (c × b)", True),
    ("a: ℤ, b: ℤ, c: ℤ, d: ℤ", [], "(a + b + c + d) × (a + b + c + d) = a × a + b × b + c × c + d × d + 2 × (a × b + a × c + a × d + b × c + b × d + c × d)", True),
    ("a: ℚ, b: ℚ", [], "(a + b) × (a − b) ÷ 4 = a × a × 0.25 − b × b ÷ 4", True),
    ("a: ℤ, b: ℤ, c: ℤ", ["a = b"], "a × c + c = b × c + c", True),
    ("a: ℤ, b: ℤ, c: ℤ", ["a × c = 7", "a = b"], "b × c = 7", True),
    ("a: ℤ, b: ℤ, c: ℤ, d: ℤ", ["a × b × c = 7", "c = d"], "d × b × a = 7", True),
    ("a: ℤ, b: ℤ", ["a = 3"], "a × b = b + b + b", True),
    ("a: ℤ, b: ℤ", ["a × b = a × b × 2 + 1"], "a × b = −1", True),
    ("x: ℤ", ["x × x = x"], "x × x × x = x × x", True),
    ("x: ℤ", [], "x × x = x", False),
    ("x: ℤ", ["x × x = x"], "x = 0", False),
    ("x: ℤ, y: ℤ", [], "x × y ≠ y × x", False),
    ("x: ℤ, y: ℤ", [], "(x + y) × (x + y) ≠ x × x + 2 × x × y + y × y + 1", True),
    ("a: ℚ, b: ℚ", ["b ≠ 0.0"], "(a ÷ b) × (a ÷ b + 1) = (a ÷ b) × (a ÷ b) + a ÷ b", True),
    ("xs: Seq[ℤ], i: ℕ", ["i ∈ indices(xs)"], "xs[i] × (xs[i] + 1) = xs[i] × xs[i] + xs[i]", True),
]


def written(rng, depth):
    """式と、変数ごとの指数の組から係数への表"""
    kind = rng.randrange(7) if depth else rng.randrange(2)
    if kind == 0:
        n = rng.randrange(4)
        return f"{n}.0", {(0, 0, 0): Fraction(n)}
    if kind == 1:
        i = rng.randrange(3)
        return NAMES[i], {tuple(int(i == k) for k in range(3)): Fraction(1)}
    a, p = written(rng, depth - 1)
    if kind == 2:
        return f"(−{a})", {m: -v for m, v in p.items()}
    if kind == 3:
        return f"({a} ÷ 2)", {m: v / 2 for m, v in p.items()}
    b, q = written(rng, depth - 1)
    if kind == 4:
        return f"({a} − {b})", {m: p.get(m, 0) - q.get(m, 0) for m in p.keys() | q.keys()}
    out = {}
    if kind == 5:
        return f"({a} + {b})", {m: p.get(m, 0) + q.get(m, 0) for m in p.keys() | q.keys()}
    for m, v in p.items():
        for n, w in q.items():
            key = tuple(i + j for i, j in zip(m, n))
            out[key] = out.get(key, 0) + v * w
    return f"({a} × {b})", out


def spelled(rng, poly):
    """同じ多項式を、展開した別の順の和で書く。"""
    terms = [(m, v) for m, v in poly.items() if v]
    rng.shuffle(terms)
    out = "0.0"
    for m, v in terms:
        factors = [NAMES[i] for i in range(3) for _ in range(m[i])]
        rng.shuffle(factors)
        sign = "+" if v > 0 else "−"
        out += f" {sign} " + " × ".join(factors + [f"{abs(v.numerator)}.0"]) + (f" ÷ {v.denominator}" if v.denominator > 1 else "")
    return out


def randomly(rng, count):
    while count:
        text, poly = written(rng, 4)
        if sum(map(sum, poly)) == 0:
            continue
        good = rng.randrange(2) == 0
        if not good:
            key = rng.choice(list(poly))
            poly = poly | {key: poly[key] + rng.choice((-1, 1))}
        yield "x: ℚ, y: ℚ, z: ℚ", [], f"{text} = {spelled(rng, poly)}", good
        count -= 1


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("compiler", type=Path)
    parser.add_argument("--count", type=int, default=200)
    parser.add_argument("--seed", type=int, default=1)
    args = parser.parse_args()
    cases = [(f"proof p({a})\n" + "".join(f"    pre {x}\n" for x in pre) + f"    post {goal}\n{{ auto }}\n", good)
             for a, pre, goal, good in CASES + list(randomly(random.Random(args.seed), args.count))]
    # 帰納法の段階は、前の値についての結論と恒等式から閉じる。
    cases += [(SUM + f"proof p(n: ℕ)\n    post 2 × sum(n) = {goal}\n{{\n    if n > 0 then p(n − 1) else assert true\n}}\n", good)
              for goal, good in (("n × (n + 1)", True), ("n × n + n", True), ("n × (n + 2)", False))]
    failed = 0
    with TemporaryDirectory() as name:
        def run(item):
            i, (source, good) = item
            folder = Path(name, str(i))
            folder.mkdir()
            (folder / "m.spec.wh").write_text("")
            (folder / "m.wh").write_text(source)
            got = subprocess.run([args.compiler.resolve(), "check", folder], text=True, capture_output=True, timeout=20)
            return source, good, got

        with ThreadPoolExecutor(6) as pool:
            for source, good, got in pool.map(run, enumerate(cases)):
                wanted = ("accept",) if good else ("reject unproven ", "reject contract ")
                if not got.stdout.startswith(wanted):
                    failed += 1
                    print("受理するはず" if good else "拒否するはず", source, (got.stdout or got.stderr)[:160], sep="\n")
    print(f"polynomials: {len(cases)} cases, {failed} differences")
    return bool(failed)


if __name__ == "__main__":
    sys.exit(main())
