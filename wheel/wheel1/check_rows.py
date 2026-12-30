"""列の内包表記の長さと要素について示したことを、小さい入力の総当たりと比べる。

    python3 -B wheel/wheel1/check_rows.py <wheel1 の実行ファイル>

- 決めた例: 示せるものと、示してはならないものの別。関数の契約では、示せれば実行時の検査が残らない。
- 無作為な命題: 示したものが、長さ 3 までの列のすべてで成り立つこと。偽の命題も多く混ぜる。
"""
from concurrent.futures import ThreadPoolExecutor
from itertools import product
from pathlib import Path
from random import Random
import os
import subprocess
import sys
from tempfile import TemporaryDirectory


def proof(inputs, given, goal):
    return f"proof t({inputs})\n" + "".join(f"    pre {x}\n" for x in given) + f"    post {goal}\n{{ auto }}\n"


def function(inputs, posts, body, returned="Seq[ℤ]", before=""):
    return before + f"fn f({inputs}): {returned}\n" + "".join(f"    post {x}\n" for x in posts) + f"≔ {body}\n"


A = "a: Seq[ℤ]"
AI = A + ", i: ℕ"
AB = A + ", b: Seq[ℤ], i: ℕ"
IN = "i ∈ indices(a)"
MORE = "[a[j] + 1 | j ∈ indices(a)]"
KEPT = "[a[j] | j ∈ indices(a) ∧ a[j] > 3]"

SAME = """fn m(a: Seq[ℤ]): Seq[ℤ]
    post indices(result) = indices(a)
≔ [a[i] + 1 | i ∈ indices(a)]
fn once(b: Seq[ℤ], a: Seq[ℤ], i: ℕ): ℤ
    pre i ∈ indices(b)
    pre i ∈ indices(a)
≔ b[i]
"""

SHOWN = [
    ("長さ", proof(A, [], f"indices({MORE}) = indices(a)")),
    ("要素", proof(AI, [IN], f"{MORE}[i] = a[i] + 1")),
    ("全要素", proof(A, [], f"∀i ∈ indices(a). {MORE}[i] = a[i] + 1")),
    ("関数の契約", function(A, ["indices(result) = indices(a)", "∀i ∈ indices(a). result[i] = a[i] + 1"], "[a[i] + 1 | i ∈ indices(a)]")),
    ("絞り込み", function(A, ["∀i ∈ indices(result). result[i] > 3"], "[a[i] | i ∈ indices(a) ∧ a[i] > 3]")),
    ("絞り込みの長さ", proof(A, [], f"(∑(i ∈ indices({KEPT})) 1) ≤ (∑(i ∈ indices(a)) 1)")),
    ("同じ位置", proof(AI, [f"i ∈ indices({KEPT})"], f"{KEPT}[i] = {KEPT}[i]")),
    ("真偽値の要素", proof(AI, [IN], "[a[j] > 3 | j ∈ indices(a)][i] ⇔ a[i] > 3")),
    ("真偽値の要素を前提に使う", proof(AI, [IN, "[a[j] > 3 | j ∈ indices(a)][i]"], "a[i] > 2")),
    ("入れ子", proof(AI, [IN], f"[{MORE}[k] × 2 | k ∈ indices(a)][i] = 2 × a[i] + 2")),
    ("連結の左", proof(AB, [IN], f"({MORE} ++ b)[i] = a[i] + 1")),
    ("連結の長さ", proof(AB, [], f"indices({MORE} ++ b) = indices(a ++ b)")),
    ("添字の範囲が同じ列", proof(AB, ["indices(a) = indices(b)", IN], "b[i] = b[i]")),
    ("契約から同じと分かる添字の範囲", function(A, [], "∑(i ∈ indices(a)) once(m(a), a, i)", "ℤ", before=SAME)),
    ("同じ範囲の添字で両方を読む", SAME.replace("fn once(b: Seq[ℤ], a: Seq[ℤ], i: ℕ): ℤ\n    pre i ∈ indices(b)\n    pre i ∈ indices(a)\n≔ b[i]\n", "") + f"fn f({A}): ℤ\n{{\n    let b: Seq[ℤ] ≔ m(a)\n    ∑(i ∈ indices(a)) (a[i] + b[i])\n}}\n"),
    ("範囲の等しさを後から知る", proof(AB, [IN, "indices(a) = indices(b)"], "b[i] = b[i]")),
    ("レコードの項目", function("a: Seq[R]", ["∀i ∈ indices(a). result[i] = a[i].v"], "[a[i].v | i ∈ indices(a)]", before="record R {\n    v: ℤ\n    w: ℤ\n}\n")),
    ("二段の内包表記", f"fn f({A}): Seq[ℤ]\n    post ∀i ∈ indices(result). result[i] > 4\n{{\n    let b: Seq[ℤ] ≔ {KEPT}\n    [b[i] + 1 | i ∈ indices(b)]\n}}\n"),
    ("枝で作る列", function(A + ", n: ℤ", ["indices(result) = indices(a)", "∀i ∈ indices(a). result[i] ≥ a[i]"], "if n > 0 then [a[i] + n | i ∈ indices(a)] else a")),
    ("要素の計算に関数を使う", function(A, ["∀i ∈ indices(a). result[i] > a[i]"], "[g(a[i]) | i ∈ indices(a)]", before="fn g(x: ℤ): ℤ\n    post result > x\n≔ x + 1\n")),
    ("元の列の条件を引き継ぐ", proof(A, ["∀k ∈ indices(a). a[k] > 1"], f"∀i ∈ indices({MORE}). {MORE}[i] > 2")),
    ("絞り込んだ列が、元の列の条件を引き継ぐ", proof(A, ["∀k ∈ indices(a). a[k] ≠ 7"], f"∀i ∈ indices({KEPT}). {KEPT}[i] ≠ 7")),
    ("写像の値", function("m: ℕ ⇀ ℤ, a: Seq[ℕ]", ["∀i ∈ indices(result). result[i] > 0"], "[m[a[i]] | i ∈ indices(a) ∧ a[i] ∈ dom(m) ∧ m[a[i]] > 0]")),
]
NOT_SHOWN = [
    ("誤った要素", proof(A, [], f"∀i ∈ indices(a). {MORE}[i] = a[i]")),
    ("別の添字", proof(AI + ", k: ℕ", [IN, "k ∈ indices(a)"], f"{MORE}[i] = a[k] + 1")),
    ("絞り込みより強い条件", proof(A, [], f"∀i ∈ indices({KEPT}). {KEPT}[i] > 4")),
    ("絞り込んだ後の番号は、元の番号と違う", proof(AI, [f"i ∈ indices({KEPT})", IN], f"{KEPT}[i] = a[i]")),
    ("絞り込んだ列の二つの位置", proof(AI + ", k: ℕ", [f"i ∈ indices({KEPT})", f"k ∈ indices({KEPT})"], f"{KEPT}[i] = {KEPT}[k]")),
    ("絞り込みの長さは同じでない", proof(A, [], f"indices({KEPT}) = indices(a)")),
    ("長さの違う列", proof(A, [], "indices(a ++ [1]) = indices(a)")),
    ("添字の範囲が違う列", proof(AB, ["indices(a) ≠ indices(b)", IN], "b[i] = b[i]")),
    ("元の列の条件より強い", proof(A, ["∀k ∈ indices(a). a[k] > 1"], f"∀i ∈ indices({MORE}). {MORE}[i] > 3")),
    ("関数の誤った契約", function(A, ["∀i ∈ indices(a). result[i] = a[i] + 2"], "[a[i] + 1 | i ∈ indices(a)]")),
    ("片方の枝だけで成り立つ契約", function(A + ", n: ℤ", ["∀i ∈ indices(result). result[i] > a[i]"], "if n > 0 then [a[i] + n | i ∈ indices(a)] else a")),
]

LONGEST = 3
VALUES = range(-3, 5)
WIDE = (-9, 0, 2, 9)


def term(random, at):
    """位置 at の要素から作る式と、その値"""
    n = random.randint(-1, 2)
    return random.choice([
        (f"a[{at}] + {n}" if n >= 0 else f"a[{at}] − {-n}", lambda a, j: a[j] + n),
        (f"a[{at}]", lambda a, j: a[j]),
        (f"2 × a[{at}]", lambda a, j: 2 * a[j]),
        (f"{at}", lambda a, j: j),
        (f"a[{at}] + {at}", lambda a, j: a[j] + j),
    ])


def test(random, at):
    n, m = random.randint(0, 1), random.randint(0, 2)
    return random.choice([
        (f"a[{at}] > {n}", lambda a, j: a[j] > n),
        (f"a[{at}] ≠ {n}", lambda a, j: a[j] != n),
        (f"{at} ≥ {m}", lambda a, j: j >= m),
        (f"a[{at}] = {at}", lambda a, j: a[j] == j),
    ])


def row(random):
    """列の式と、その値。列は、元の列、内包表記、絞り込み、二つをつないだもの"""
    way = random.randrange(6)
    if way == 0:
        return "a", lambda a: list(a)
    if way == 5:
        (s, f), (t, g) = row(random), row(random)
        return f"({s} ++ {t})", lambda a: f(a) + g(a)
    s, f = term(random, "j")
    if way < 3:
        return f"[{s} | j ∈ indices(a)]", lambda a: [f(a, j) for j in range(len(a))]
    t, g = test(random, "j")
    return f"[{s} | j ∈ indices(a) ∧ {t}]", lambda a: [f(a, j) for j in range(len(a)) if g(a, j)]


def claim(random):
    """命題と、その真偽"""
    (s, f), (t, g) = row(random), row(random)
    n = random.randint(-1, 2)
    shown = str(n) if n >= 0 else f"0 − {-n}"
    way = random.randrange(6)
    if way == 0:
        return f"indices({s}) = indices({t})", lambda a: len(f(a)) == len(g(a))
    if way == 1:
        return f"(∑(i ∈ indices({s})) 1) ≤ (∑(i ∈ indices({t})) 1)", lambda a: len(f(a)) <= len(g(a))
    if way == 2:
        op, holds = random.choice([(">", lambda x: x > n), ("≥", lambda x: x >= n), ("≠", lambda x: x != n)])
        u, h = test(random, "k")
        # 前提に条件を置き、列の要素について問う。
        return f"(∀k ∈ indices(a). {u}) ⇒ (∀i ∈ indices({s}). {s}[i] {op} {shown})", lambda a: not all(h(a, k) for k in range(len(a))) or all(map(holds, f(a)))
    if way == 3:
        op, holds = random.choice([(">", lambda x: x > n), ("≥", lambda x: x >= n), ("≠", lambda x: x != n)])
        return f"∀i ∈ indices({s}). {s}[i] {op} {shown}", lambda a: all(map(holds, f(a)))
    if way == 4:
        u, h = term(random, "i")
        return f"∀i ∈ indices({s}). i ∈ indices(a) ⇒ {s}[i] = {u}", lambda a: all(f(a)[i] == h(a, i) for i in range(min(len(f(a)), len(a))))
    op, holds = random.choice([("=", lambda x, y: x == y), ("≤", lambda x, y: x <= y)])
    return f"∀i ∈ indices({s}). i ∈ indices({t}) ⇒ {s}[i] {op} {t}[i]", lambda a: all(holds(x, y) for x, y in zip(f(a), g(a)))


def shows(compiler, text):
    """検査を残さずに受理したか。書き方の誤りで拒否されたら、その説明を返す。"""
    with TemporaryDirectory() as folder:
        Path(folder, "m.spec.wh").write_text("")
        Path(folder, "m.wh").write_text(text)
        done = subprocess.run([compiler, "check", folder], capture_output=True, text=True, timeout=10)
    if done.returncode and ": unproven: " not in done.stderr and ": contract: " not in done.stderr:
        return done.stderr
    return done.returncode == 0 and not any(x.startswith(("check ", "contract ")) for x in done.stdout.splitlines())


def main():
    compiler, count = str(Path(sys.argv[1]).resolve()), 300 if "QUICK" in os.environ else 3000
    random = Random(int(os.environ.get("SEED", "1")))
    claims = [claim(random) for _ in range(count)]
    rows = [a for n in range(LONGEST + 1) for a in product(VALUES, repeat=n)]
    # 値が小さく短い列だけで成り立つ命題を、真と数えないため。
    rows += [a for n in (1, 2, 5) for a in product(WIDE, repeat=n)]
    rows += [(n,) * 9 for n in WIDE]
    truth = [all(f(a) for a in rows) for _, f in claims]
    texts = [x for _, x in SHOWN + NOT_SHOWN] + [proof(A, [], s) for s, _ in claims]
    with ThreadPoolExecutor(4) as pool:
        got = list(pool.map(lambda x: shows(compiler, x), texts))
    fixed = len(SHOWN) + len(NOT_SHOWN)
    bad = [f"{name}: {x}" for (name, _), x, want in zip(SHOWN + NOT_SHOWN, got, [True] * len(SHOWN) + [False] * len(NOT_SHOWN)) if x is not want]
    bad += [f"{'偽なのに示した' if x is True else x}: {s}" for (s, _), x, real in zip(claims, got[fixed:], truth) if isinstance(x, str) or x and not real]
    print("\n".join(bad[:20]))
    print(f"例 {fixed}、無作為な命題 {count}（真 {sum(truth)}、示した {sum(x is True for x in got[fixed:])}）、違い {len(bad)}")
    if "--missed" in sys.argv:
        print("\n".join(s for (s, _), x, real in zip(claims, got[fixed:], truth) if real and x is not True))
    return bool(bad)


if __name__ == "__main__":
    sys.exit(main())
