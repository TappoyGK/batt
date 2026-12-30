"""emit --parts で分けた C を別々にコンパイルしてつなぎ、規則ごとの例の答えになるかを調べる。

    python3 -B wheel/wheel1/check_parts.py <wheel1 の実行ファイル>

例の答えは check_features.py と同じもの。モジュールをまたぐ呼び出しのない例が多いので、次の例を足す。
重ねた関数、型引数のある関数とそれが呼ぶ非公開の関数、関数の値、集合と写像、計算で決まる項目、実行時に残る検査。
短い版では、一つのモジュールだけの例を 1/10 にする。
"""
from concurrent.futures import ThreadPoolExecutor
import os
from pathlib import Path
import subprocess
import sys
import tempfile

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import amount  # noqa: E402

COMPILER = Path(sys.argv[1]).resolve()

import check_features as features  # noqa: E402

SHARED = ({
    "k.spec.wh": """type Small ≔ { n ∈ ℤ | n < bound() }
record Pair {
    a: ℤ
    b: ℤ
    sum ≔ total(a, b)
}
type Tree ≔ Leaf(ℤ) | Fork(Seq[Tree])
fn bound(): ℤ
    failed ⇔ false
    post result = 10
fn total(a: ℤ, b: ℤ): ℤ
    failed ⇔ false
    post result = a + b
fn size(n: ℤ): ℤ
    failed ⇔ false
fn size(s: Text): ℤ
    failed ⇔ false
fn size(t: Tree): ℤ
fn mapped[A, B](xs: Seq[A], f: fn(x: A): B): Seq[B]
fn half(n: ℤ): ℤ or none
fn small(n: Small): ℤ
""",
    "k.wh": """impl fn bound(): ℤ ≔ 10
impl fn total(a: ℤ, b: ℤ): ℤ ≔ a + b
impl fn size(n: ℤ): ℤ ≔ n
impl fn size(s: Text): ℤ ≔ ∑(i ∈ indices(s)) 1
impl fn size(t: Tree): ℤ {
    match t {
        Leaf(n) ↦ n
        Fork(xs) ↦ ∑(i ∈ indices(xs)) size(xs[i])
    }
}
impl fn mapped[A, B](xs: Seq[A], f: fn(x: A): B): Seq[B] ≔ [f(xs[i]) | i ∈ indices(xs) ∧ kept(i)]
fn kept(i: ℤ): Bool ≔ i ≠ 1
impl fn half(n: ℤ): ℤ or none ≔ if n < 0 then none else n
impl fn small(n: Small): ℤ ≔ n
""",
    "m.spec.wh": """use k
fn sizes(n: ℤ): Seq[ℤ]
fn deep(n: ℤ): ℤ
fn doubled(n: ℤ): Seq[ℤ]
fn given(n: ℤ): Seq[ℤ]
fn halved(n: ℤ): ℤ or none
fn pair(a: ℤ, b: ℤ): (ℤ, k.Pair)
fn table(n: ℤ): ℤ ⇀ ℤ
fn within(n: ℤ): ℤ
""",
    "m.wh": """use k
impl fn sizes(n: ℤ): Seq[ℤ] ≔ [k.size(n), k.size("ab")]
impl fn deep(n: ℤ): ℤ ≔ k.size(k.Fork([k.Leaf(n), k.Fork([k.Leaf(2), k.Leaf(3)])]))
impl fn doubled(n: ℤ): Seq[ℤ] ≔ k.mapped([1, 2, 3], x ↦ x × n)
impl fn given(n: ℤ): Seq[ℤ] ≔ k.mapped(["ab", "c", ""], x ↦ k.size(x) + n)
impl fn halved(n: ℤ): ℤ or none {
    let x: ℤ ≔ k.half(n)?
    x + 1
}
impl fn pair(a: ℤ, b: ℤ): (ℤ, k.Pair) {
    let p: k.Pair ≔ k.Pair { a ≔ a, b ≔ b }
    (p.sum, p)
}
impl fn table(n: ℤ): ℤ ⇀ ℤ ≔ { x ↦ k.size(x + 1) | x ∈ {n, n + 1} }
impl fn within(n: ℤ): ℤ ≔ k.small(n)
""",
}, [("3", "ret [3, 2]", "sizes"), ("1", "ret 6", "deep"), ("5", "ret [5, 15]", "doubled"), ("1", "ret [3, 1]", "given"),
    ("4", "ret 5", "halved"), ("-1", "ret none", "halved"), ("1, 2", "ret (3, Pair { a ≔ 1, b ≔ 2, sum ≔ 3 })", "pair"), ("1", "ret {1 ↦ 2, 2 ↦ 3}", "table"), ("3", "ret 3", "within"), ("30", "violation k.Small", "within")], "accept")


def answers(example, folder):
    sources, calls, _ = example
    for name, text in sources.items():
        (folder / "in" / name).parent.mkdir(parents=True, exist_ok=True)
        (folder / "in" / name).write_text(text)
    code, out, err = features.run(COMPILER, "emit", "--parts", folder / "c", folder / "in")
    if code:
        return f"emit: {out}{err}"
    files = [p for p in sorted((folder / "c").glob("*.c")) if p.name != "runtime.c"]
    for p in files:
        done = subprocess.run(["clang", "-std=c23", "-O0", "-Wall", "-Wextra", "-Werror", "-c", p, "-o", p.with_suffix(".o")], capture_output=True, text=True)
        if done.returncode:
            return done.stderr[:600]
    done = subprocess.run(["clang", *[p.with_suffix(".o") for p in files], "-o", folder / "p"], capture_output=True, text=True)
    if done.returncode:
        return done.stderr[:600]
    for args, answer, *name in calls:
        _, out, err = features.run(folder / "p", f"m.{(name or ['f'])[0]}", *features.split(args))
        if answer not in (out.strip(), " ".join(out.split()[:2]) if out.startswith("violation ") else None):
            return f"{(name or ['f'])[0]}({args}) は {answer} のはず: {out.strip()} {err.strip()[:200]}"
    return None


def main():
    all_ = [x[0] if len(x) == 2 else x for _, _, xs in features.FEATURES for x in xs]
    all_ = [x for x in all_ if x[1] and x[2] == "accept" and not any(".platform." in y or ".effect." in y for y in x[0])]
    alone = [x for x in all_ if sum(y.endswith(".wh") and not y.endswith(".spec.wh") for y in x[0]) < 2]
    jobs = [SHARED] + [x for x in all_ if x not in alone] + (alone[::10] if amount.QUICK else alone)
    with tempfile.TemporaryDirectory(prefix="wheel-parts-") as base, ThreadPoolExecutor(amount.CORES) as pool:
        found = list(pool.map(lambda x: answers(x[1], Path(base, str(x[0]))), enumerate(jobs)))
    wrong = [(x, y) for x, y in zip(jobs, found) if y]
    for (sources, *_), why in wrong[:12]:
        print(why, "\n", sources.get("m.wh", "")[:300])
    if wrong:
        sys.exit(f"違い {len(wrong)} / {len(jobs)}")
    print(f"wheel1 parts: 分けた C {len(jobs)} 件が例の答えと一致")


if __name__ == "__main__":
    main()
