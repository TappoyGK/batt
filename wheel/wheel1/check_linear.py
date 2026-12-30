"""整数の一次式と分岐の判定を、範囲を限った総当たりと比べる。

    python3 -B wheel/wheel1/check_linear.py <wheel1 の実行ファイル>

二つか三つの整数について、範囲の前提、一次式の前提、if を含む一次式の結論を無作為に作る。
前提を満たすどの値でも結論が真なら、実行時の検査を残さずに受理すること。そうでなければ、反例を示して拒否すること。
環境変数 SEED で無作為な入力を変える。
"""
from collections import Counter
from concurrent.futures import ThreadPoolExecutor
import itertools
import operator
import os
from pathlib import Path
import random
import subprocess
import sys
from tempfile import TemporaryDirectory

TESTS = {"=": operator.eq, "≠": operator.ne, "<": operator.lt, "≤": operator.le, ">": operator.gt, "≥": operator.ge}
MANY = 600


def line(r, names):
    terms = [(r.choice((-3, -2, -1, 1, 1, 2, 3)), n) for n in names if r.random() < 0.7]
    return ("line", terms, r.randint(-4, 4))


def test(r, names, depth):
    if depth and r.random() < 0.35:
        return (r.choice("∧∨"), test(r, names, depth - 1), test(r, names, depth - 1))
    return ("test", r.choice(list(TESTS)), value(r, names, depth), line(r, names))


def value(r, names, depth):
    if depth and r.random() < 0.3:
        return ("if", test(r, names, 0), line(r, names), line(r, names))
    return line(r, names)


def shown(x):
    if x[0] == "line":
        text = " + ".join([f"{str(k).replace('-', '−')} × {n}" if k != 1 else n for k, n in x[1]] + [str(x[2]).replace("-", "−")])
        return f"({text})"
    if x[0] == "if":
        return f"(if {shown(x[1])} then {shown(x[2])} else {shown(x[3])})"
    if x[0] == "test":
        return f"{shown(x[2])} {x[1]} {shown(x[3])}"
    return f"({shown(x[1])} {x[0]} {shown(x[2])})"


def told(x, row):
    if x[0] == "line":
        return sum(k * row[n] for k, n in x[1]) + x[2]
    if x[0] == "if":
        return told(x[2] if told(x[1], row) else x[3], row)
    if x[0] == "test":
        return TESTS[x[1]](told(x[2], row), told(x[3], row))
    return (told(x[1], row) and told(x[2], row)) if x[0] == "∧" else (told(x[1], row) or told(x[2], row))


def example(seed):
    r = random.Random(seed)
    names = "nmk"[:r.choice((2, 2, 3))]
    ends = {n: sorted((r.randint(-6, 6), r.randint(-6, 6))) for n in names}
    given = [test(r, names, 0) for _ in range(r.choice((0, 1, 1, 2)))]
    rows = [dict(zip(names, v)) for v in itertools.product(*(range(a, b + 1) for a, b in ends.values()))]
    rows = [row for row in rows if all(told(g, row) for g in given)]
    goal = test(r, names, 1)
    # 成り立つ例も十分に作る。
    for _ in range(12):
        if seed % 2 == 0 or all(told(goal, row) for row in rows):
            break
        goal = test(r, names, 1)
    minus = lambda n: str(n).replace("-", "−")
    text = f"fn f({', '.join(n + ': ℤ' for n in names)}): ℤ\n"
    text += "".join(f"    pre {minus(a)} ≤ {n} ∧ {n} ≤ {minus(b)}\n" for n, (a, b) in ends.items())
    text += "".join(f"    pre {shown(g)}\n" for g in given) + f"    failed ⇔ false\n    post {shown(goal)}\n≔ 0\n"
    return text, all(told(goal, row) for row in rows)


def judged(wheel, seed):
    text, true = example(seed)
    with TemporaryDirectory() as folder:
        Path(folder, "m.spec.wh").write_text("", encoding="utf-8")
        Path(folder, "m.wh").write_text(text, encoding="utf-8")
        done = subprocess.run([wheel, "check", folder], capture_output=True, text=True, timeout=60)
    lines = done.stdout.splitlines() or [done.stderr.strip()]
    kept = any(x.startswith("contract ") for x in lines)
    way = "示した" if lines[0] == "accept" and not kept else "検査を残した" if lines[0] == "accept" else "反例" if lines[0].startswith("reject contract") else lines[0]
    return true, way, way == ("示した" if true else "反例"), f"seed {seed}: {lines[0]} {'成り立つ' if true else '成り立たない'}\n{text}"


def main():
    wheel, start = Path(sys.argv[1]).resolve(), int(os.environ.get("SEED", "1")) * 100000
    with ThreadPoolExecutor(6) as pool:
        found = list(pool.map(lambda n: judged(wheel, n), range(start, start + MANY)))
    bad = [x for x in found if not x[2]]
    for x in bad[:6]:
        print(x[3])
    print(Counter(("成り立つ" if x[0] else "成り立たない", x[1]) for x in found))
    print(f"wheel1 linear: {MANY} 例、違い {len(bad)}")
    return bool(bad)


if __name__ == "__main__":
    raise SystemExit(main())
