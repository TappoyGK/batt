"""存在、和集合、部分集合についての証明で、成り立たない命題を示したことにしないかを調べる。

    python3 -B wheel/wheel1/check_witnesses.py <wheel1 の実行ファイル> [例の数]

- 決めた例: 示せるものと、条件を少し変えた、示してはならないもの。
- 無作為な例: 前提と結論を組み合わせて作り、受理した命題が、要素が 0 と 1 だけの集合のすべてで成り立つことを確かめる。
- 設計側の到達集合の例: check_compiler.py の 8 例。
"""
from concurrent.futures import ThreadPoolExecutor
from itertools import product
from pathlib import Path
from random import Random
import subprocess
import sys
from tempfile import TemporaryDirectory

DESIGN = Path(__file__).resolve().parent.parent / "design" / "check_compiler.py"
A = "a: Set[ℕ], f: a → ℕ"
# d の各要素から、b がたどる先
EDGES = "d: Set[ℕ], e: d → Set[ℕ], us: Set[ℕ], b: us → ℕ, s: Set[d]"
NEAR = "{ q ∈ d | ∃u ∈ e[p]. u ∈ us ∧ b[u] = q }"
CLOSED = "∀p ∈ s. ∀u ∈ e[p]. ∀q ∈ d. u ∈ us ∧ b[u] = q ⇒ q ∈ s"
CASES = [
    ("証拠から存在を示す", A + ", b: Set[ℕ]", ["∃x ∈ a. f[x] = 1", "a ⊆ b"], "∃x ∈ a. f[x] = 1 ∧ x ∈ b", True),
    ("証拠があれば空でない", A, ["∃x ∈ a. f[x] = 1"], "a ≠ ∅", True),
    ("列の証拠", "xs: Seq[ℤ], n: ℤ", ["∀i ∈ indices(xs). xs[i] ≤ n", "∃i ∈ indices(xs). xs[i] = 5"], "n ≥ 5", True),
    ("後から来た全称", "a: Set[ℕ], s: Set[ℕ], e: a → Set[ℕ], q: ℕ", ["q ∈ ⋃(p ∈ a) e[p]", "∀p ∈ a. e[p] ⊆ s"], "q ∈ s", True),
    ("部分集合の具体化", "u: Set[ℕ], t: Set[u], r: Set[ℕ], k: Set[u]", ["∀s ⊆ u. k ⊆ s ⇒ r ⊆ s"], "∀s ⊆ u. k ⊆ s ∧ t ⊆ s ⇒ r ⊆ s", True),
    ("和集合を通した具体化", "e: ℕ ⇀ Set[ℕ], k: Set[dom(e)], r: Set[dom(e)]", ["∀s ⊆ dom(e). k ∪ ⋃(p ∈ k) e[p] ⊆ s ∧ (∀p ∈ s. e[p] ⊆ s) ⇒ r ⊆ s"],
     "∀s ⊆ dom(e). k ⊆ s ∧ (∀p ∈ s. e[p] ⊆ s) ⇒ r ⊆ s", True),
    ("二つの証拠は同じとは限らない", A, ["∃x ∈ a. f[x] = 1", "∃x ∈ a. f[x] = 2"], "∃x ∈ a. f[x] = 1 ∧ f[x] = 2", False),
    ("証拠は別の範囲に入らない", A + ", b: Set[ℕ]", ["∃x ∈ a. f[x] = 1"], "∃x ∈ a. f[x] = 1 ∧ x ∈ b", False),
    ("前件が偽なら証拠はない", A + ", b: Bool", ["b ⇒ (∃x ∈ a. f[x] = 1)"], "a ≠ ∅", False),
    ("または では証拠が決まらない", A + ", b: Bool", ["b ∨ (∃x ∈ a. f[x] = 1)"], "a ≠ ∅", False),
    ("前件を示せない具体化", "u: Set[ℕ], t: Set[u], r: Set[ℕ], k: Set[u]", ["∀s ⊆ u. k ⊆ s ∧ t ⊆ s ⇒ r ⊆ s"], "∀s ⊆ u. k ⊆ s ⇒ r ⊆ s", False),
    ("上界の外への具体化", "u: Set[ℕ], v: Set[ℕ], r: Set[ℕ], k: Set[u]", ["∀s ⊆ u. k ⊆ s ⇒ r ⊆ s"], "∀s ⊆ v. k ⊆ s ⇒ r ⊆ s", False),
    ("含意の中の全称は使えない", "e: ℕ ⇀ Set[ℕ], k: Set[dom(e)], s: Set[dom(e)], b: Bool", ["k ⊆ s", "b ⇒ (∀p ∈ s. e[p] ⊆ s)"], "k ∪ ⋃(p ∈ k) e[p] ⊆ s", False),
    ("証拠に、範囲の全称を当てはめる", EDGES + ", p: s, q: ℕ", [CLOSED, "q ∈ " + NEAR], "q ∈ s", True),
    ("書く順を入れ替えても同じ", EDGES + ", p: s, q: ℕ", ["q ∈ " + NEAR, CLOSED], "q ∈ s", True),
    ("内包表記の包含", EDGES, [CLOSED], "∀p ∈ s. " + NEAR + " ⊆ s", True),
    ("写像の値の包含", EDGES + ", g: d → Set[d]", [CLOSED, "∀p ∈ d. g[p] = " + NEAR], "∀p ∈ s. g[p] ⊆ s", True),
    ("範囲の外の p には当てはまらない", EDGES + ", p: d", [CLOSED], NEAR + " ⊆ s", False),
    ("閉じている先が違う", EDGES, [CLOSED.replace("q ∈ s", "q ∈ us")], "∀p ∈ s. " + NEAR + " ⊆ s", False),
    ("写像のキーの型", "m: ℕ ⇀ ℕ", [], "∀q ∈ dom(m). q ≥ 0", True),
    ("整数のキーは負になり得る", "m: ℤ ⇀ ℕ", [], "∀q ∈ dom(m). q ≥ 0", False),
]
INPUTS = "a: Set[ℕ], b: Set[ℕ], c: Set[ℕ], e: a → Set[ℕ], q: ℕ, r: ℕ"
SETS = [frozenset(x for x in (0, 1) if n >> x & 1) for n in range(4)]
MODELS = [(a, b, c, dict(zip((0, 1), e)), q, r) for a, b, c in product(SETS, repeat=3)
          for e in product(SETS, repeat=2) for q, r in product((0, 1), repeat=2) if all(x in a or e[x] == SETS[0] for x in (0, 1))]


def proof(inputs, given, goal):
    return f"proof t({inputs})\n" + "".join(f"    pre {x}\n" for x in given) + f"    post {goal}\n{{ auto }}\n"


# 命題を、wheel の綴りと Python の式の組で作る。

def inner(rnd, x):
    """範囲 a の要素 x についての条件"""
    s, n = rnd.choice("bc"), rnd.choice("qr")
    return rnd.choice([(f"{x} ∈ {s}", f"({x} in {s})"), (f"{x} = {n}", f"({x} == {n})"), (f"e[{x}] ⊆ {s}", f"(e[{x}] <= {s})"), (f"{n} ∈ e[{x}]", f"({n} in e[{x}])")])


def joined(rnd, one):
    x, y = one(), one()
    word, op = rnd.choice([("∧", "and"), ("∨", "or"), ("⇒", None)])
    return f"({x[0]} {word} {y[0]})", f"((not {x[1]}) or {y[1]})" if op is None else f"({x[1]} {op} {y[1]})"


def atom(rnd):
    s, t, n = rnd.choice("abc"), rnd.choice("abc"), rnd.choice("qr")
    body = joined(rnd, lambda: inner(rnd, "x")) if rnd.random() < 0.3 else inner(rnd, "x")
    return rnd.choice([
        (f"{n} ∈ {s}", f"({n} in {s})"), (f"{s} ⊆ {t}", f"({s} <= {t})"), ("q = r", "(q == r)"), (f"{s} ≠ ∅", f"bool({s})"),
        (f"(∃x ∈ a. {body[0]})", f"any({body[1]} for x in a)"), (f"(∃x ∈ a. {body[0]})", f"any({body[1]} for x in a)"),
        (f"(∀x ∈ a. {body[0]})", f"all({body[1]} for x in a)"), (f"(∀x ∈ a. {body[0]})", f"all({body[1]} for x in a)"),
        (f"{n} ∈ ⋃(x ∈ a) e[x]", f"any({n} in e[x] for x in a)"), (f"⋃(x ∈ a) e[x] ⊆ {t}", f"all(e[x] <= {t} for x in a)"),
        (f"(∀s ⊆ {s}. {t} ⊆ s ⇒ c ⊆ s)", f"all(c <= s for s in SETS if s <= {s} and {t} <= s)"),
        (f"(∀s ⊆ {s}. {n} ∈ s ⇒ {t} ⊆ s)", f"all({t} <= s for s in SETS if s <= {s} and {n} in s)"),
    ])


def random_case(rnd):
    given = [joined(rnd, lambda: atom(rnd)) if rnd.random() < 0.25 else atom(rnd) for _ in range(rnd.randint(1, 3))]
    goal = joined(rnd, lambda: atom(rnd)) if rnd.random() < 0.2 else atom(rnd)
    test = eval("lambda a, b, c, e, q, r: " + " and ".join(x[1] for x in given) + f" and not {goal[1]}", {"SETS": SETS})
    return proof(INPUTS, [x[0] for x in given], goal[0]), not any(test(*m) for m in MODELS)


def checked(wheel, code):
    with TemporaryDirectory() as folder:
        Path(folder, "m.spec.wh").write_text("", encoding="utf-8")
        Path(folder, "m.wh").write_text(code, encoding="utf-8")
        done = subprocess.run([wheel, "check", folder], capture_output=True, text=True, timeout=60)
    first = (done.stdout.splitlines() or [""])[0]
    assert first == "accept" or first.startswith(("reject unproven", "reject contract", "reject cycle")), (code, first, done.stderr)
    return first


def main():
    wheel = Path(sys.argv[1]).resolve()
    count = int(sys.argv[2]) if len(sys.argv) > 2 else 600
    rnd = Random(20261230)
    made = [random_case(rnd) for _ in range(count)]
    with ThreadPoolExecutor(6) as pool:
        fixed = list(pool.map(lambda x: checked(wheel, proof(*x[1:4])), CASES))
        found = list(pool.map(lambda x: checked(wheel, x[0]), made))
    bad = [f"{x[0]}: {got}" for x, got in zip(CASES, fixed) if (got == "accept") != x[4]]
    # 示したのに成り立たないものと、成り立つのに反例があるとしたもの
    bad += [f"{code}{got}" for (code, valid), got in zip(made, found) if got == "accept" and not valid or got.startswith("reject contract") and valid]
    shown = sum(got == "accept" for got in found)
    print(*bad, sep="\n", end="\n" if bad else "")
    design = subprocess.run([sys.executable, "-B", DESIGN, "--compiler", wheel], capture_output=True, text=True)
    print(design.stdout.strip())
    print(f"wheel1 witnesses: 決めた {len(CASES)} 例、無作為な {count} 例（成り立つ {sum(v for _, v in made)} 例のうち {shown} 例を示す）、違い {len(bad)}")
    return bool(bad) or design.returncode


if __name__ == "__main__":
    raise SystemExit(main())
