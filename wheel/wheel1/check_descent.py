#!/usr/bin/env python3
"""再帰が一周で必ず減るかの判定を、選び方をすべて試す計算と比べる。

    python3 -B wheel/wheel1/check_descent.py <wheel1 の実行ファイル>

関数は 3 個まで、引数は 3 個までの、無作為な呼び出しの図を使う。環境変数 SEED で図を変える。
"""

from collections import Counter
from concurrent.futures import ThreadPoolExecutor
from itertools import combinations, permutations, product
import os
from pathlib import Path
import random
import subprocess
import sys
import tempfile

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
from amount import many  # noqa: E402

# コマンドから渡せるように、全部を一本の数の列にし、バイトのファイルで渡す。呼び出しごとに、対応の数、元、先、続けて対応ごとに param、from、less。
HEADER = "fn judge(all: Seq[ℕ]): Bool\n    failed ⇔ false\n"
BODY = """use descent
use names
use source

fn number(xs: Seq[ℕ], i: ℕ): ℕ
    failed ⇔ false
≔ if i ∈ indices(xs) then xs[i] else 0

fn place(n: ℕ): names.Place
    failed ⇔ false
≔ names.Place { file ≔ "m.wh", at ≔ source.Pos { byte ≔ n, line ≔ 1, column ≔ 1 } }

fn sizes(xs: Seq[ℕ], i: ℕ, n: ℕ): Seq[descent.Shrink]
    failed ⇔ false
≔ [descent.Shrink { param ≔ number(xs, i + 3 × k), from ≔ number(xs, i + 3 × k + 1), less ≔ number(xs, i + 3 × k + 2) = 1 } | k ∈ indices(xs) ∧ k < n]

fn calls(xs: Seq[ℕ], i: ℕ, out: Seq[descent.Call]): Seq[descent.Call]
    failed ⇔ false
{
    if i ∉ indices(xs) then out
    else calls(xs, i + 3 + 3 × xs[i], out ++ [
        descent.Call { from ≔ place(number(xs, i + 1)), to ≔ place(number(xs, i + 2)), sizes ≔ sizes(xs, i + 3, xs[i]) }
    ])
}

impl fn judge(all: Seq[ℕ]): Bool ≔ descent.isDescending(calls(all, 0, []))
"""


def built(compiler, folder):
    for name in ("descent", "names", "seqs", "sets", "source"):
        for path in HERE.glob(f"{name}.*wh"):
            (folder / path.name).write_bytes(path.read_bytes())
    (folder / "m.spec.wh").write_text(HEADER)
    (folder / "m.wh").write_text(BODY)
    done = subprocess.run([compiler, "emit", folder], capture_output=True)
    if done.returncode:
        sys.exit(done.stdout.decode() + done.stderr.decode())
    (folder / "m.c").write_bytes(done.stdout)
    subprocess.run(["clang", "-std=c23", "-O1", "-o", folder / "m", folder / "m.c"], check=True)
    return folder / "m"


def reaches(edges, start):
    seen, open_ = set(), [start]
    while open_:
        for a, b in edges:
            if a == open_[0] and b not in seen:
                seen.add(b)
                open_.append(b)
        open_.pop(0)
    return seen


def pairing(sizes, to, source):
    """対応がなければ None、あれば、必ず減る対応を含められるか"""
    if len(to) != len(source):
        return None
    found = [any((p, f, True) in sizes for p, f in zip(to, order))
             for order in permutations(source) if all((p, f, True) in sizes or (p, f, False) in sizes for p, f in zip(to, order))]
    return any(found) if found else None


def descending(calls):
    """循環に入る呼び出しの全部に対応が付き、どれかが必ず減る選び方があれば、減らない呼び出しだけで選び直す。"""
    edges = {(a, b) for a, b, _ in calls}
    calls = [c for c in calls if c[0] in {c[1]} | reaches(edges, c[1])]
    if not calls:
        return True
    nodes = sorted({c[0] for c in calls})
    subsets = [c for n in (1, 2, 3) for c in combinations(range(3), n)]
    for choice in product(subsets, repeat=len(nodes)):
        chosen = dict(zip(nodes, choice))
        found = [pairing(s, chosen[b], chosen[a]) for a, b, s in calls]
        if all(x is not None for x in found) and any(found) and descending([c for c, less in zip(calls, found) if not less]):
            return True
    return False


def drawn(r):
    count, calls = r.randrange(1, 4), []
    for _ in range(r.randrange(1, 5)):
        sizes = sorted({(p, f, r.random() < .4) for p in range(3) for f in range(3) if r.random() < (.75 if p == f else .2)})
        calls.append((r.randrange(count), r.randrange(count), sizes))
    return calls


def main():
    if len(sys.argv) != 2:
        sys.exit(__doc__)
    r = random.Random(int(os.environ.get("SEED", "1")))
    graphs = [drawn(r) for _ in range(many(2000))]

    with tempfile.TemporaryDirectory(prefix="wheel-descent-") as folder, ThreadPoolExecutor(6) as pool:
        folder = Path(folder)
        program = built(sys.argv[1], folder)

        def asked(item):
            k, calls = item
            path = folder / f"in{k}"
            path.write_bytes(bytes(int(x) for a, b, sizes in calls for x in (len(sizes), a, b, *(y for size in sizes for y in size))))
            done = subprocess.run([program, "m.judge", f"@{path}"], capture_output=True, text=True)
            return done.stdout.strip() + done.stderr.strip()
        got = list(pool.map(asked, enumerate(graphs)))
    table, wrong = Counter(), []
    for calls, answer in zip(graphs, got):
        want = descending(calls)
        table[want] += 1
        if answer != f"ret {str(want).lower()}":
            wrong.append(f"{calls}: {answer}, should be {want}")
    print("\n".join(wrong[:5]))
    print(f"wheel1 descent: {len(graphs)} graphs, {table[True]} descend, {len(wrong)} problems")
    sys.exit(bool(wrong) or not table[True] or not table[False])


if __name__ == "__main__":
    main()
