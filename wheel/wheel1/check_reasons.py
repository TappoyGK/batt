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
     ["not shown: result = []", "given: n > 2", "given: ∀s ⊆ {1, 2}", "given: n + 1 ∈ s", SAME]),
    ("pre の中では、前の pre だけを使える", "proof t(xs: Seq[ℕ], n: ℕ)\n    pre n > 2\n    pre xs[n] = 1\n    pre n < 9\n    post n > 1\n{ auto }\n",
     ["given: n > 2", SAME]),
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
