"""示せなかった条件について、explain が出す説明を調べる。

    python3 -B wheel/wheel1/check_reasons.py <wheel1 の実行ファイル>

- 決めた例: 示せない部分、使える条件、推論の限りを増やしたときの答えが、書いたとおりに出ること。
- features.py の例: 示せない条件で拒否する例のすべてで、一行目と終了コードが check と同じで、空の説明を出さないこと。
"""
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import subprocess
import sys
from tempfile import TemporaryDirectory

import features

SAME = "limit: raising the limits of the search does not help"
ENOUGH = "limit: this can be shown with higher limits of the search, so it is not missing a premise"
SETS = "a: Set[ℕ], b: Set[ℕ], c: Set[ℕ]"
NEAR = "{ q ∈ d | ∃u ∈ e[p]. u ∈ us ∧ b[u] = q }"


def proof(inputs, given, goal):
    return f"proof t({inputs})\n" + "".join(f"    pre {x}\n" for x in given) + f"    post {goal}\n{{ auto }}\n"


# 名前、ソース、一行目より後の説明（位置は除く）
CASES = [
    ("∧ の左", proof(SETS, ["a ⊆ c"], "a ⊆ b ∧ a ⊆ c"), ["not shown: a ⊆ b", "given: a ⊆ c", SAME]),
    ("∧ の右では左を使える", proof(SETS, ["a ⊆ c"], "a ⊆ c ∧ a ⊆ b"), ["not shown: a ⊆ b", "given: a ⊆ c", "given: a ⊆ c", SAME]),
    ("括弧と改行", proof(SETS, [], "(∀x ∈ a. x ∈ c) ⇒\n        (∀x ∈ a.\n            {x} ⊆ b)"),
     ["not shown: {x} ⊆ b", "given: ∀x ∈ a. x ∈ c", "given: ∀x ∈ a", SAME]),
    ("部分集合の全称", proof(SETS, ["a ⊆ c"], "∀s ⊆ c. b ⊆ s ⇒ a ⊆ s"),
     ["not shown: a ⊆ s", "given: a ⊆ c", "given: ∀s ⊆ c", "given: b ⊆ s", SAME]),
    ("関数の契約", "fn f(n: ℕ): Seq[ℕ]\n    pre n > 2\n    post ∀s ⊆ {1, 2}. n + 1 ∈ s ⇒ result = []\n{\n    [n]\n}\n",
     ["not shown: result = []", "given: n > 2", "given: result = [n]", "given: ∀s ⊆ {1, 2}", "given: n + 1 ∈ s", SAME]),
    ("pre の中では、前の pre だけを使える", "proof t(xs: Seq[ℕ], n: ℕ)\n    pre n > 2\n    pre xs[n] = 1\n    pre n < 9\n    post n > 1\n{ auto }\n",
     ["not shown: n ∈ indices(xs)", "given: n > 2", SAME]),
    ("添字の条件は組み立てて示す", proof("xs: Seq[ℕ], n: ℕ", ["n > 2"], "∀i ∈ indices(xs). i > n ⇒ xs[i + n] = 1"),
     ["not shown: i + n ∈ indices(xs)", "given: n > 2", "given: ∀i ∈ indices(xs)", "given: i > n", SAME]),
    ("内包表記の中の、写像のキー", proof("xs: Seq[ℕ], m: ℕ ⇀ ℕ, n: ℕ", [], "[m[k + 1] | k ∈ indices(xs) ∧ k > n] = []"),
     ["not shown: k + 1 ∈ dom(m)", "given: k ∈ indices(xs) ∧ k > n", SAME]),
    ("割る数", proof("n: ℕ, d: ℚ", ["n > 2"], "1.0 ÷ d + 1.0 > 0.0"), ["not shown: d ≠ 0", "given: n > 2", SAME]),
    ("呼び先の契約", "fn g(n: ℕ): ℕ\n    pre n > 5\n≔ n\n" + proof("n: ℕ", [], "g(n) = n"), ["not shown: n > 5", SAME]),
    ("関数の出口までの let と枝", """type T ≔ A(Set[ℕ]) | B
fn g(b: Set[ℕ]): Set[ℕ]
    post b ⊆ result
≔ b
fn f(x: T, a: Set[ℕ], n: ℕ): Set[ℕ]
    post ∀s ⊆ a. result ⊆ s
{
    let c: Set[ℕ] ≔ g(a)
    match x {
        A(s) ↦
            if n > 3 then ∅
            else
                let d: Set[ℕ] ≔ c ∪ s
                g(d)
        B ↦ ∅
    }
}
""", ["not shown: result ⊆ s", "given: let c: Set[ℕ] ≔ g(a)", "given: b ⊆ result", "given: match x", "given: A(s)", "given: not n > 3",
      "given: let d: Set[ℕ] ≔ c ∪ s", "given: result = g(d)", "given: b ⊆ result", "given: ∀s ⊆ a", SAME]),
    ("証明の枝を出た後の結論", """type T ≔ A(Set[ℕ]) | B
proof l(a: Set[ℕ])
    post a ⊆ a ∪ a
{ auto }
proof t(x: T, b: Set[ℕ])
    post b ⊆ b
    post b ⊆ {5}
{
    l(b)
    match x {
        A(s) ↦ assert s ⊆ s
        B ↦ assert b ⊆ b
    }
}
""", ["not shown: b ⊆ {5}", "given: b ⊆ b", "given: l(b)", "given: a ⊆ a ∪ a", "given: match x", "given: A(s)", "given: s ⊆ s", SAME]),
    ("証明の枝の中の手順", """proof t(b: Set[ℕ], s: Set[ℕ], n: ℕ)
    post b ⊆ b
{
    let k: ℕ ≔ n + 1
    if k > 4 then assert b ⊆ b
    else assert s ⊆ b
}
""", ["not shown: s ⊆ b", "given: let k: ℕ ≔ n + 1", "given: not k > 4", SAME]),
    ("本体の中の関数", """fn f(a: Set[ℕ], n: ℕ): Set[ℕ]
    pre n > 2
{
    let k: ℕ ≔ n + 1
    fn g(b: Set[ℕ]): Set[ℕ]
        pre k > 1
        post ∀s ⊆ a. result ⊆ s
    ≔ if n > 5 then b else ∅
    g(a)
}
""", ["not shown: result ⊆ s", "given: n > 2", "given: let k: ℕ ≔ n + 1", "given: k > 1", "given: n > 5", "given: result = b", "given: ∀s ⊆ a", SAME]),
    ("値がないときの枝", """fn h(n: ℕ): ℕ or none ≔ if n > 3 then n else none
fn f(a: Set[ℕ], n: ℕ): Set[ℕ]
    post ∀s ⊆ a. result ⊆ s
{
    if let r: ℕ ≔ h(n) then ∅
    else if n > 9 then ∅
    else a
}
""", ["not shown: result ⊆ s", "given: no value from h(n)", "given: not n > 9", "given: result = a", "given: ∀s ⊆ a", SAME]),
    ("推論の限り", proof("d: Set[ℕ], e: d → Set[ℕ], us: Set[ℕ], b: us → ℕ, g: d → Set[d], k: Set[d], r: Set[d]",
                     ["∀p ∈ d. g[p] = " + NEAR, "∀t ⊆ d. k ⊆ t ∧ (∀p ∈ t. g[p] ⊆ t) ⇒ r ⊆ t"],
                     "∀s ⊆ d. k ⊆ s ∧ (∀p ∈ s. ∀u ∈ e[p]. ∀q ∈ d. u ∈ us ∧ b[u] = q ⇒ q ∈ s) ⇒ r ⊆ s"),
     ["not shown: r ⊆ s", "given: ∀p ∈ d. g[p] = " + NEAR, "given: ∀t ⊆ d. k ⊆ t ∧ (∀p ∈ t. g[p] ⊆ t) ⇒ r ⊆ t", "given: ∀s ⊆ d",
      "given: k ⊆ s ∧ (∀p ∈ s. ∀u ∈ e[p]. ∀q ∈ d. u ∈ us ∧ b[u] = q ⇒ q ∈ s)", ENOUGH]),
]


def asked(compiler, sources):
    """check と explain の (終了コード, 標準エラー)"""
    with TemporaryDirectory() as folder:
        for name, text in sources.items():
            path = Path(folder) / name
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_text(text)
        done = [subprocess.run([compiler, way, folder], capture_output=True, text=True) for way in ("check", "explain")]
    return [(x.returncode, x.stderr) for x in done]


def told(line):
    """説明の一行から、位置を除く。"""
    label, rest = line.strip().split(": ", 1)
    return f"{label}: {rest if label == 'limit' else rest.split(': ', 1)[1]}"


def wrong(answers, want=None):
    (code, plain), (again, full) = answers
    if ": unproven: " not in plain:
        return None if want is None else f"示せないと答えない: {code} {plain}"
    if code != again or not full.startswith(plain):
        return f"check と違う: {plain}{full}"
    lines = full[len(plain):].splitlines()
    if any(x.endswith(": ") for x in lines):
        return f"空の説明: {full}"
    got = [told(x) for x in lines]
    return f"{want} のはず: {got}" if want is not None and got != want else None


def main():
    compiler = str(Path(sys.argv[1]).resolve())
    examples = [(f"features {name}", sources, None) for name, sources in listed()]
    cases = [(name, {"m.spec.wh": "", "m.wh": text}, want) for name, text, want in CASES] + examples
    with ThreadPoolExecutor(4) as pool:
        found = [(name, x) for (name, _, want), x in zip(cases, pool.map(lambda y: wrong(asked(compiler, y[1]), y[2]), cases)) if x]
    for name, x in found:
        print(f"{name}: {x}")
    print(f"例 {len(cases)}、違い {len(found)}")
    return bool(found)


def listed():
    """features.py の例のうち、拒否するもの"""
    def inside(x):
        if isinstance(x, tuple) and x and isinstance(x[0], dict):
            yield x
        elif isinstance(x, (list, tuple)):
            for y in x:
                yield from inside(y)
    return [(i, x[0]) for i, x in enumerate(inside([v for v in vars(features).values() if isinstance(v, (list, tuple))])) if x[-1] == "reject"]


if __name__ == "__main__":
    sys.exit(main())
