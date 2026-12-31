"""属さない、等しくない、含まれるという結論の証明を、小さい入力の総当たりと比べる。

    python3 -B wheel/wheel1/check_differences.py <wheel1 の実行ファイル>

- 決めた例: 示せるもの（1）と、示してはならないもの（0）の別。
- 無作為な命題: 示したものが、小さい集合と列のすべてで成り立つこと。
環境変数 SEED で無作為な入力を、MANY で件数を変える。
"""
from collections import Counter
from concurrent.futures import ThreadPoolExecutor
from itertools import combinations, product
import os
from pathlib import Path
import random
import subprocess
import sys
from tempfile import TemporaryDirectory

INPUTS = "r: Set[ℤ], s: Set[ℤ], xs: Seq[ℤ], x: ℤ"
CASES = [
    (["r ⊆ {1, 2}"], "3 ∉ r", 1), (["r ⊆ {1, 2}"], "2 ∉ r", 0), (["r ⊆ {1, 2}", "x > 2"], "x ∉ r", 1),
    (["r ⊆ {1, 2}"], "r ≠ {3}", 1), (["r ⊆ {1, 2}"], "r ⊆ {1, 2, 3}", 1), (["r ⊆ {1, 2, 3}"], "r ⊆ {1, 2}", 0),
    (["r ⊆ s", "s ⊆ {1, 2}"], "r ⊆ {1, 2, 3}", 1), (["r ⊆ {1, 2, 3}", "3 ∉ r"], "r ⊆ {1, 2}", 1),
    (["r ⊆ { k ∈ {1, 2, 3} | k < 3 }"], "3 ∉ r", 1), (["∀k ∈ r. k > 2"], "1 ∉ r", 1), (["∀k ∈ r. k > 2"], "3 ∉ r", 0),
    (["r ⊆ {0}", "0 ∈ indices(xs)"], "r ⊆ indices(xs)", 1), (["r ⊆ indices(xs)"], "−1 ∉ r", 1),
    (["0 ∈ indices(xs)", "xs[0] = 3"], "xs ≠ [0]", 1), (["0 ∈ indices(xs) ⇒ xs[0] = 3"], "xs ≠ []", 0),
    (["x ∈ indices(xs)", "xs[x] > 5"], "xs ≠ [1, 2]", 1), (["x ∈ indices(xs) ⇒ xs[x] > 5"], "xs ≠ [1, 2]", 0),
    (["∀i ∈ indices(xs). xs[i] ≥ 0"], "[xs[i] + 1 | i ∈ indices(xs)] ≠ [0]", 1),
    (["∀i ∈ indices(xs). xs[i] ≥ 0"], "[xs[i] + 1 | i ∈ indices(xs) ∧ i > 0] ≠ [0]", 1),
    (["∀i ∈ indices(xs). xs[i] ≥ 0"], "[xs[i] + 1 | i ∈ indices(xs) ∧ i > 0] ≠ [1]", 0),
    (["∑(k ∈ s) 1 ≤ 1", "s = {1, 2}"], "false", 1), (["2 ∉ s", "s = {1, 2}"], "false", 1), (["−1 ∈ s"], "s ≠ {2, 0}", 1),
    (["0 ∈ indices(xs)", "xs[0] = 2", "xs = [1]"], "false", 1), (["∑(k ∈ s) 1 ≤ 1", "s = {1, x}"], "false", 0),
    (["0 ∈ r", "∀k ∈ s. k > 1"], "r ≠ s", 1), (["2 ∈ r", "∀k ∈ s. k > 1"], "r ≠ s", 0),
    (["r ⊆ s"], "∑(k ∈ r) 1 ≤ ∑(k ∈ s) 1", 1), (["r ⊆ s"], "∑(k ∈ r) k ≤ ∑(k ∈ s) k", 0),
    (["r ⊆ s", "∀k ∈ s. k ≥ 0"], "∑(k ∈ r) k ≤ ∑(k ∈ s) k", 1), (["r ⊆ {1, x}"], "∑(k ∈ r) 1 ≤ 2", 1), (["r = {1, x}"], "∑(k ∈ r) 1 = 2", 0),
]
SMALL = (-1, 0, 1, 2)
SETS = [frozenset(c) for n in range(5) for c in combinations((-2, *SMALL, 3), n)]
ROWS = [row for n in range(3) for row in product((0, 1, 2), repeat=n)]


def number(n):
    return str(n).replace("-", "−")


def members(ks):
    return "{" + ", ".join(map(number, ks)) + "}" if ks else "∅"


def atom(r):
    """命題の綴りと、入力 (r, s, xs, x) での真偽"""
    a, i = r.randrange(2), r.randrange(2)
    name, ks, k = "rs"[a], tuple(r.sample(SMALL, r.randrange(1, 4))), r.choice(SMALL)
    row = tuple(r.choice((0, 1, 2)) for _ in range(r.randrange(3)))
    return r.choice([
        (f"{name} ⊆ {members(ks)}", lambda v: v[a] <= set(ks)),
        (f"{name} = {members(ks)}", lambda v: v[a] == set(ks)),
        (f"{name} ≠ {members(ks)}", lambda v: v[a] != set(ks)),
        ("r ⊆ s", lambda v: v[0] <= v[1]),
        ("r ≠ s", lambda v: v[0] != v[1]),
        (f"{number(k)} ∈ {name}", lambda v: k in v[a]),
        (f"{number(k)} ∉ {name}", lambda v: k not in v[a]),
        (f"x ∈ {name}", lambda v: v[3] in v[a]),
        (f"x ∉ {name}", lambda v: v[3] not in v[a]),
        (f"x > {number(k)}", lambda v: v[3] > k),
        (f"x < {number(k)}", lambda v: v[3] < k),
        (f"∀k ∈ {name}. k > {number(k)}", lambda v: all(y > k for y in v[a])),
        (f"xs = [{', '.join(map(str, row))}]", lambda v: v[2] == row),
        (f"xs ≠ [{', '.join(map(str, row))}]", lambda v: v[2] != row),
        (f"{i} ∈ indices(xs) ∧ xs[{i}] = {r.randrange(3)}", None),
        (f"{name} ⊆ indices(xs)", lambda v: all(0 <= y < len(v[2]) for y in v[a])),
        (f"∑(k ∈ {name}) 1 ≤ {len(ks)}", lambda v: len(v[a]) <= len(ks)),
        ("∑(k ∈ r) 1 ≤ ∑(k ∈ s) 1", lambda v: len(v[0]) <= len(v[1])),
    ])


def claim(r):
    text, test = atom(r)
    if test is None:
        i, n = int(text[0]), int(text[-1])
        test = lambda v: i < len(v[2]) and v[2][i] == n
    return text, test


def asked(wheel, base, i, given, goal):
    folder = base / str(i)
    folder.mkdir()
    (folder / "m.spec.wh").write_text("fn f(n: ℕ): ℕ\n")
    (folder / "m.wh").write_text(f"impl fn f(n: ℕ): ℕ ≔ n\nproof t({INPUTS})\n" + "".join(f"    pre {x}\n" for x in given) + f"    post {goal}\n{{ auto }}\n")
    done = subprocess.run([wheel, "check", folder], capture_output=True, text=True)
    return done.returncode, done.stdout + done.stderr


def main():
    wheel = str(Path(sys.argv[1]).resolve())
    r = random.Random(int(os.environ.get("SEED", 1)))
    inputs = r.sample(list(product(SETS, SETS, ROWS, (-2, *SMALL, 3))), 8000)
    tests = [([claim(r) for _ in range(r.randrange(1, 4))], claim(r)) for _ in range(int(os.environ.get("MANY", 300)))]
    seen = Counter()
    with TemporaryDirectory() as name, ThreadPoolExecutor(8) as pool:
        base = Path(name)
        fixed = pool.map(lambda x: asked(wheel, base, f"c{x[0]}", x[1][0], x[1][1]), enumerate(CASES))
        for (given, goal, want), (code, out) in zip(CASES, fixed):
            assert (code == 0) == bool(want), (given, goal, want, out)
        found = pool.map(lambda x: asked(wheel, base, f"r{x[0]}", [g[0] for g in x[1][0]], x[1][1][0]), enumerate(tests))
        for (given, goal), (code, out) in zip(tests, found):
            assert code in (0, 1), (given, goal, code, out)
            shown = [g[0] for g in given], goal[0]
            fits = [v for v in inputs if all(g[1](v) for g in given)]
            true = all(goal[1](v) for v in fits)
            # 小さい入力だけで成り立つ命題もあるので、示せないことは数えるだけにする。
            assert code == 1 or true, (*shown, next(v for v in fits if not goal[1](v)))
            seen["示した" if code == 0 else "真だが示していない" if true else "偽"] += 1
            if code and true and "-v" in sys.argv:
                print(*shown, out.replace("\n", " ")[:80])
    print(f"differences: {len(CASES)} cases, {dict(seen)}")


if __name__ == "__main__":
    main()
