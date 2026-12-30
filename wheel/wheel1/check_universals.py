"""すべての要素についての条件を、示せるものは検査の時点で示し、成り立たないものを示したことにしないかを調べる。

    python3 -B wheel/wheel1/check_universals.py <wheel1 の実行ファイル>

- 示せる: accept で、実行時の検査が一つも残らないこと。
- 示せない: accept なら実行時の検査が残るか、反例を示して拒否すること。条件か本体を少し変えた、成り立たない例。
"""
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import subprocess
import sys
from tempfile import TemporaryDirectory

READ = "fn f(xs: Seq[ℕ], n: ℕ, i: ℕ): ℕ\n    pre ∀k ∈ indices(xs). %s\n    post %s\n{\n    if i ∈ indices(xs) then xs[i] else 0\n}\n"
BOX = "record Box {\n    size: ℕ\n    items: Seq[ℕ]\n}\n\ntype Good ≔ { t ∈ Box | ∀k ∈ indices(t.items). t.items[k] ≤ t.size }\n\n"
HOLD = BOX + "fn f(t: Good, i: ℕ): ℕ\n    post result %s t.size\n{\n    if i ∈ indices(t.items) then t.items[i] else 0\n}\n"
GROW = "fn go(n: ℕ, out: Seq[ℤ]): Seq[ℤ]\n    pre ∀k ∈ indices(out). %s\n    post ∀k ∈ indices(result). %s\n{\n    if n = 0 then out else go(n − 1, %s)\n}\n"
JOIN = "fn f(a: Set[ℕ], b: Set[ℕ], n: ℕ): Set[ℕ]\n    pre ∀k ∈ a. k ≤ n\n    pre ∀k ∈ b. k ≤ %s\n    post ∀k ∈ result. k ≤ n\n≔ %s\n"
TREE = """type Tree ≔ Leaf(ℕ) | Pair(Tree, Tree)

fn uses(e: Tree): Set[ℕ]
    failed ⇔ false
    post result = (match e {
        Leaf(n) ↦ {n}
        Pair(a, b) ↦ uses(a) ∪ uses(b)
    })
{
    match e {
        Leaf(n) ↦ {n}
        Pair(a, b) ↦ uses(a) ∪ uses(b)
    }
}

fn both(a: Tree, b: Tree, n: ℕ): Tree
    pre ∀k ∈ uses(a). k ≤ n
    pre ∀k ∈ uses(b). k ≤ %s
    post ∀k ∈ uses(result). k ≤ n
≔ Pair(a, b)
"""
WORD = """fn len(xs: Seq[ℤ]): ℕ
    post result = ∑(i ∈ indices(xs)) 1
≔ ∑(i ∈ indices(xs)) 1

fn word(xs: Seq[ℤ], i: ℕ): Seq[ℤ]
    post i ≤ len(xs) ⇒ i + len(result) ≤ len(xs)
≔ if i ∈ indices(xs) then [xs[i]] else []

fn go(xs: Seq[ℤ], i: ℕ, n: ℤ): ℕ
    pre i ≤ len(xs)
{
    if i ∉ indices(xs) then 0
    else
        let s: ℕ ≔ if n = 0 then %s else len(word(xs, i))
        go(xs, i + s, n + 1)
}
"""
SHOWN = {
    "前提を、読んだ位置に当てはめる": READ % ("xs[k] ≤ n", "result ≤ n"),
    "位置の条件が付いた前提": READ % ("k ≥ 1 ⇒ xs[k] ≤ n", "i ≥ 1 ⇒ result ≤ n"),
    "部分型の条件を、読んだ位置に当てはめる": HOLD % "≤",
    "前提を、集合の要素に当てはめる": "fn f(xs: Set[ℕ], n: ℕ, i: ℕ): ℕ\n    pre ∀k ∈ xs. k ≤ n\n    post result ≤ n\n{\n    if i ∈ xs then i else 0\n}\n",
    "列の後ろに足す": GROW % ("out[k] > 0", "result[k] > 0", "out ++ [n]"),
    "列の後ろに二つ足す": GROW % ("out[k] > 0", "result[k] > 0", "out ++ [n, 3]"),
    "列の前に足す": GROW % ("out[k] > 0", "result[k] > 0", "[n] ++ out"),
    "二度つなぐ": GROW % ("out[k] > 0", "result[k] > 0", "(out ++ [n]) ++ [2]"),
    "自分自身とつなぐ": GROW % ("out[k] > 0", "result[k] > 0", "out ++ out"),
    "和集合": JOIN % ("n", "a ∪ b"),
    "一つ加えた集合": JOIN % ("n", "a ∪ {n}"),
    "木から集めた集合": TREE % "n",
    "枝の値が列の長さ": WORD % "1",
}
OPEN = {
    "読んだ位置より強い結論": READ % ("xs[k] ≤ n", "result < n"),
    "当てはまらない位置": READ % ("k ≥ 1 ⇒ xs[k] ≤ n", "result ≤ n"),
    "部分型より強い結論": HOLD % "<",
    "0 になり得る要素を足す": GROW % ("out[k] > 0", "result[k] > 0", "out ++ [n − 1]"),
    "二つ目が 0 になり得る": GROW % ("out[k] > 0", "result[k] > 0", "out ++ [n, n − 1]"),
    "位置と比べる条件": GROW % ("out[k] > k", "result[k] > k", "out ++ [n]"),
    "前に足すと位置がずれる": GROW % ("out[k] ≥ k", "result[k] ≥ k", "[0] ++ out"),
    "片方の集合だけの前提": JOIN % ("n + 1", "a ∪ b"),
    "大きい要素を加える": JOIN % ("n", "a ∪ {n + 1}"),
    "木の片方だけの前提": TREE % "n + 1",
    "長さを超える枝": WORD % "2",
}


def checked(wheel, code):
    with TemporaryDirectory() as folder:
        Path(folder, "m.spec.wh").write_text("", encoding="utf-8")
        Path(folder, "m.wh").write_text(code, encoding="utf-8")
        done = subprocess.run([wheel, "check", folder], capture_output=True, text=True, timeout=60)
    lines = done.stdout.splitlines()
    return lines[0] if lines else done.stderr.strip(), lines[1:]


def judged(wheel, name, code, shown):
    first, rest = checked(wheel, code)
    kept = [x for x in rest if x.startswith("contract ")]
    good = first == "accept" and not kept if shown else first == "accept" and kept or first.startswith("reject contract")
    return None if good else f"{name}: {first} {rest}"


def main():
    wheel = Path(sys.argv[1]).resolve()
    with ThreadPoolExecutor(6) as pool:
        jobs = [pool.submit(judged, wheel, name, code, shown) for table, shown in ((SHOWN, True), (OPEN, False)) for name, code in table.items()]
        bad = [x for x in (j.result() for j in jobs) if x]
    print(*bad, sep="\n", end="\n" if bad else "")
    print(f"wheel1 universals: 示せる {len(SHOWN)} 例、示せない {len(OPEN)} 例、違い {len(bad)}")
    return bool(bad)


if __name__ == "__main__":
    raise SystemExit(main())
