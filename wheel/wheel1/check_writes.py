"""反復の状態にある写像を、写さずに書き換える規則を調べる。

    python3 -B wheel/wheel1/check_writes.py <wheel1 の実行ファイル>

書き換えた版としない版（--direct）の答えを、領域をすぐに返す設定（WH_STRESS）も含めて比べる。
その場で書くはずの例は C に書き換えがあり、更新の前の写像を後で使う例は C に書き換えがないことも調べる。
"""
from concurrent.futures import ThreadPoolExecutor
import os
from pathlib import Path
import subprocess
import sys
from tempfile import TemporaryDirectory

HEAD = """record P {
    at: ℕ ⇀ ℕ
    n: ℕ
}

record Q {
    a: ℕ ⇀ ℕ
    b: ℕ ⇀ ℕ
}

record H {
    p: P
    q: ℕ
}

fn begun(xs: Seq[ℕ]): ℕ ⇀ ℕ
≔ { xs[i] ↦ xs[i] | i ∈ indices(xs) ∧ (∀j ∈ indices(xs). j < i ⇒ xs[j] ≠ xs[i]) }

fn total(m: ℕ ⇀ ℕ): ℕ
≔ ∑(k ∈ dom(m)) ((k + 1) × m[k])

impl fn f(xs: Seq[ℕ]): Seq[ℕ]
{
    let m: ℕ ⇀ ℕ ≔ begun(xs)
"""


def loop(state, start, body, end, more=""):
    """列 xs を順にたどり、状態 s を body で進める。"""
    return f"""    fn go(i: ℕ, s: {state}): {state}
    ≔ if i ∉ indices(xs) then s
      else
          let k: ℕ ≔ xs[i]
{body}
    let r: {state} ≔ go(0, {start})
{more}    {end}
}}
"""


P = ("P", "P { at ≔ m, n ≔ 0 }")
SUMS = "[total(r.at), r.n, total(m)]"
# 名前: (反復の一段と前後, その場で書くか)
CASES = {
    "項目": (loop(*P, "          go(i + 1, if k ∈ dom(s.at) then s with { at[k] ≔ i } else s)", SUMS), True),
    "古い値を読む": (loop(*P, "          go(i + 1, if k ∈ dom(s.at) then s with { at[k] ≔ s.at[k] + i } else s)", SUMS), True),
    "ほかの項目も": (loop(*P, "          go(i + 1, if k ∈ dom(s.at) then s with { at[k] ≔ s.at[k] + i, n ≔ s.n + 1 } else s)", SUMS), True),
    "読んでから書く": (loop(*P, "          let v: ℕ ≔ if k ∈ dom(s.at) then s.at[k] else 0\n          go(i + 1, if k ∈ dom(s.at) then s with { at[k] ≔ v + 1, n ≔ s.n + v } else s)", SUMS), True),
    "書いてから読む": (loop(*P, "          let t: P ≔ if k ∈ dom(s.at) then s with { at[k] ≔ i } else s\n          go(i + 1, t with { n ≔ s.n + (if k ∈ dom(t.at) then t.at[k] else 0) })", SUMS), True),
    "二度書く": (loop(*P, "          let t: P ≔ if k ∈ dom(s.at) then s with { at[k] ≔ i } else s\n          go(i + 1, if i ∈ dom(t.at) then t with { at[i] ≔ 7 } else t)", SUMS), True),
    "同じ段でほかの項目が読む": (loop(*P, "          go(i + 1, if k ∈ dom(s.at) then s with { at[k] ≔ i, n ≔ s.n + s.at[k] } else s)", SUMS), False),
    "書いた後に前を読む": (loop(*P, "          let t: P ≔ if k ∈ dom(s.at) then s with { at[k] ≔ i } else s\n          go(i + 1, t with { n ≔ s.n + (if k ∈ dom(s.at) then s.at[k] else 0) })", SUMS), False),
    "前に戻す": (loop(*P, "          let t: P ≔ if k ∈ dom(s.at) then s with { at[k] ≔ i } else s\n          go(i + 1, if k = 2 then s else t)", SUMS), False),
    "前を合計する": (loop(*P, "          let t: P ≔ if k ∈ dom(s.at) then s with { at[k] ≔ i } else s\n          go(i + 1, t with { n ≔ total(s.at) })", SUMS), False),
    "列に残す": (loop("Seq[P]", "[P { at ≔ m, n ≔ 0 }]", "          let p: P ≔ if 0 ∈ indices(s) then s[0] else P { at ≔ m, n ≔ 0 }\n          go(i + 1, [if k ∈ dom(p.at) then p with { at[k] ≔ i } else p] ++ s)",
                  "[total(r[j].at) | j ∈ indices(r)] ++ [total(m)]"), False),
    "二つの項目が同じ写像": (loop("Q", "Q { a ≔ m, b ≔ m }", "          go(i + 1, if k ∈ dom(s.a) then s with { a[k] ≔ i } else s)", "[total(r.a), total(r.b), total(m)]"), True),
    "項目を入れ替える": (loop("Q", "Q { a ≔ m, b ≔ m }", "          let t: Q ≔ if k ∈ dom(s.a) then s with { a[k] ≔ i } else s\n          go(i + 1, Q { a ≔ t.b, b ≔ t.a })", "[total(r.a), total(r.b), total(m)]"), False),
    "ほかの項目に写す": (loop("Q", "Q { a ≔ m, b ≔ m }", "          let t: Q ≔ if k ∈ dom(s.a) then s with { a[k] ≔ i } else s\n          go(i + 1, if k = 2 then t with { b ≔ t.a } else t)", "[total(r.a), total(r.b), total(m)]"), False),
    "始めの値を後で使う": (loop(*P, "          go(i + 1, if k ∈ dom(s.at) then s with { at[k] ≔ i } else s)", "[total(r.at), total(b.at), total(m)]").replace(
        "go(0, P { at ≔ m, n ≔ 0 })", "go(0, b)").replace("    fn go(", "    let b: P ≔ P { at ≔ m, n ≔ 0 }\n    fn go("), True),
    "二回たどる": (loop(*P, "          go(i + 1, if k ∈ dom(s.at) then s with { at[k] ≔ s.at[k] + i } else s)", "[total(r.at), total(t.at), total(m)]", "    let t: P ≔ go(0, r)\n"), True),
    "レコードの中のレコード": (loop("H", "H { p ≔ P { at ≔ m, n ≔ 0 }, q ≔ 0 }", "          go(i + 1, if k ∈ dom(s.p.at) then s with { p ≔ s.p with { at[k] ≔ i } } else s)", "[total(r.p.at), total(m)]"), False),
}
# 領域を片付けるときに、探すための表も移す。移した後で増やす集合と、呼び出しの外で作った集合を探す。
CASES["増える集合を探す"] = (loop("(Set[ℕ], ℕ)", "({0}, 0)", """          let (seen: Set[ℕ], n: ℕ) ≔ s
          let v: ℕ ≔ total({ x ↦ x | x ∈ seen })
          go(i + 1, (if k ∈ seen then seen else seen ∪ {k}, if k ∈ seen then n + v else n))""", "[n]", "    let (_: Set[ℕ], n: ℕ) ≔ r\n"), False)
CASES["外の集合を探す"] = (loop("ℕ", "0", """          let v: ℕ ≔ total({ x ↦ x + i | x ∈ dom(m) })
          go(i + 1, if k + 1 ∈ dom(m) then s + v + m[k + 1] else s)""", "[r, total(m)]"), False)
INPUTS = [[(7 * i) % 61 for i in range(150)], [], [1], [2, 2], [3, 1, 2, 3, 1], [0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 3, 2, 2, 5], [30 - 3 * (i % 10) for i in range(40)], [2, 9, 2, 7, 9, 2, 250, 2, 7]]
# 日常検査では、サニタイザを省く。
SAFE = [] if "QUICK" in os.environ else ["-fsanitize=address,undefined"]
BUILDS = [("direct", ["--direct"], []), ("written", [], []), ("stress", [], ["-DWH_STRESS"])]


def answers(wheel, root, name, code):
    """それぞれの版の答え。最適化した版の C も返す。"""
    folder = root / "p"
    folder.mkdir(parents=True)
    (folder / "m.spec.wh").write_text("fn f(xs: Seq[ℕ]): Seq[ℕ]\n")
    (folder / "m.wh").write_text(HEAD + code)
    outs, text = [], ""
    # ℕ の列は、ファイルの各バイトとして渡す。
    for i, xs in enumerate(INPUTS):
        (root / f"{i}.in").write_bytes(bytes(xs))
    for kind, way, flags in BUILDS:
        made = subprocess.run([wheel, "emit", *way, folder], capture_output=True, text=True, timeout=20)
        assert made.returncode == 0, (name, kind, made.stdout[:300], made.stderr[:300])
        text = made.stdout
        (root / f"{kind}.c").write_text(text)
        subprocess.run(["clang", "-std=c23", "-O1", "-w", *SAFE, *flags, "-o", root / kind, root / f"{kind}.c"], check=True, timeout=60)
        runs = [subprocess.run([root / kind, "m.f", f"@{root / str(i)}.in"], capture_output=True, text=True, timeout=20) for i in range(len(INPUTS))]
        assert all(x.returncode == 0 for x in runs), (name, kind, [x.stderr[:300] for x in runs if x.returncode][:1])
        outs.append([x.stdout for x in runs])
    return outs, text


def one(wheel, root, name, code, written):
    outs, text = answers(wheel, root, name, code)
    assert outs[0] == outs[1] == outs[2], (name, outs)
    used = any("wh_write_" in line and "static" not in line for line in text.splitlines())
    assert used == written, (name, "その場で書くか", used)
    return len(INPUTS)


def main():
    wheel = Path(sys.argv[1]).resolve()
    with TemporaryDirectory() as folder, ThreadPoolExecutor(4) as pool:
        jobs = [pool.submit(one, wheel, Path(folder) / str(i), name, code, written) for i, (name, (code, written)) in enumerate(CASES.items())]
        failed = [x.exception() for x in jobs if x.exception()]
        for x in failed:
            print(str(x)[:900])
        assert not failed, f"{len(failed)} of {len(jobs)} differ"
        print(f"writes: {len(jobs)} programs, {sum(x.result() for x in jobs)} inputs agree in {len(BUILDS)} builds")


if __name__ == "__main__":
    main()
