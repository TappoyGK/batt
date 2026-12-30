"""集合の包含と等式の判定を、一要素の所属の真理値表と比べる。

    python3 -B wheel/wheel1/check_inclusions.py <wheel1 の実行ファイル>

三つの集合 a、b、c を ∅、∪、∩、∖ で組み合わせた式と、値 x の所属について、前提と結論を無作為に作る。
前提を満たすどの所属でも結論が真なら、実行時の検査を残さずに受理すること。そうでなければ、反例を示して拒否すること。
環境変数 SEED で無作為な入力を変える。
"""
from collections import Counter
from concurrent.futures import ThreadPoolExecutor
import os
from pathlib import Path
import random
import subprocess
import sys
from tempfile import TemporaryDirectory

NAMES = "abc"
WAYS = {"∪": lambda x, y: x or y, "∩": lambda x, y: x and y, "∖": lambda x, y: x and not y}
MANY = 600


def made(r, depth):
    if depth == 0 or r.random() < 0.3:
        return r.choice(NAMES) if r.random() < 0.94 else "∅"
    return (r.choice("∪∩∖"), made(r, depth - 1), made(r, depth - 1))


def shown(x):
    return x if isinstance(x, str) else f"({shown(x[1])} {x[0]} {shown(x[2])})"


def holds(x, row):
    if isinstance(x, str):
        return x != "∅" and row[x]
    return WAYS[x[0]](holds(x[1], row), holds(x[2], row))


def fits(claim, row):
    """集合どうしの主張を、任意の一要素の所属 row で調べる。x についての主張なら、row は x の所属。"""
    way, x, y = claim
    if way in "∈∉":
        return holds(y, row) == (way == "∈")
    return (not holds(x, row) or holds(y, row)) if way == "⊆" else holds(x, row) == holds(y, row)


def claimed(r, pointed):
    way = r.choice("∈∉") if pointed and r.random() < 0.6 else r.choice("⊆⊆=")
    x, y = "x" if way in "∈∉" else made(r, 2), made(r, 2)
    # 両辺が ∅ だけでは、要素の型が決まらない。
    return claimed(r, pointed) if {x, y} <= {"∅", "x"} else (way, x, y)


def example(seed):
    r = random.Random(seed)
    pointed = seed % 2 == 1
    *given, goal = [claimed(r, pointed) for _ in range(r.choice((1, 2, 2, 3)))]
    rows = [dict(zip(NAMES, ((n >> k) & 1 for k in range(3)))) for n in range(8)]
    about = [g for g in given if g[0] in "∈∉"]
    others = [row for row in rows if all(fits(g, row) for g in given if g not in about)]
    own = [row for row in others if all(fits(g, row) for g in about)]
    true = all(fits(goal, row) for row in (own if goal[0] in "∈∉" else others if own else []))
    # 仮引数がすべて使われるように、いつも成り立つ前提で触れる。
    text = "fn f(a: Set[ℤ], b: Set[ℤ], c: Set[ℤ], x: ℤ): ℤ\n    pre a ∪ b ∪ c = a ∪ b ∪ c\n    pre x = x\n"
    text += "".join(f"    pre {shown(x)} {way} {shown(y)}\n" for way, x, y in given)
    text += f"    failed ⇔ false\n    post {shown(goal[1])} {goal[0]} {shown(goal[2])}\n≔ 0\n"
    return text, true


def judged(wheel, seed):
    text, true = example(seed)
    with TemporaryDirectory() as folder:
        Path(folder, "m.spec.wh").write_text("", encoding="utf-8")
        Path(folder, "m.wh").write_text(text, encoding="utf-8")
        done = subprocess.run([wheel, "check", folder], capture_output=True, text=True, timeout=60)
    lines = done.stdout.splitlines() or [done.stderr.strip()]
    kept = any(x.startswith("contract ") for x in lines)
    way = "示した" if lines[0] == "accept" and not kept else "検査を残した" if lines[0] == "accept" else "反例" if lines[0].startswith("reject contract") and "given" in done.stderr + done.stdout else lines[0]
    # 反例を必ず作れるのは、前提が包含と等式だけのとき。
    beyond = not true and way == "検査を残した" and ("pre x ∈" in text or "pre x ∉" in text)
    return true, way, beyond or way == ("示した" if true else "反例"), f"seed {seed}: {lines[0]} {'成り立つ' if true else '成り立たない'}\n{text}"


def main():
    wheel, start = Path(sys.argv[1]).resolve(), int(os.environ.get("SEED", "1")) * 100000
    with ThreadPoolExecutor(6) as pool:
        found = list(pool.map(lambda n: judged(wheel, n), range(start, start + MANY)))
    bad = [x for x in found if not x[2]]
    for x in bad[:6]:
        print(x[3])
    print(Counter(("成り立つ" if x[0] else "成り立たない", x[1]) for x in found))
    print(f"wheel1 inclusions: {MANY} 例、違い {len(bad)}")
    return bool(bad)


if __name__ == "__main__":
    raise SystemExit(main())
