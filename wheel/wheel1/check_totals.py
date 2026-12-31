"""総和と総乗の範囲を分けて示したことを、小さい入力の総当たりと比べる。

    python3 -B wheel/wheel1/check_totals.py <wheel1 の実行ファイル>

- 決めた例: 示せるもの（1）と、示してはならないもの（0）の別。
- 無作為な命題: 示したものが、小さい列と集合のすべてで成り立つこと。偽の命題も混ぜる。
"""
from concurrent.futures import ThreadPoolExecutor
from itertools import chain, combinations, product
from pathlib import Path
from random import Random
import os
import subprocess
import sys
from tempfile import TemporaryDirectory


def P(inputs, given, goal):
    return f"proof t({inputs})\n" + "".join(f"    pre {x}\n" for x in given) + f"    post {goal}\n{{ auto }}\n"


def T(where, e, test=""):
    return f"(∑(i ∈ {where}{' | ' + test if test else ''}) {e})"


A = "a: Seq[ℤ], b: Seq[ℤ], y: ℤ"
S = "s: Set[ℤ], u: Set[ℤ], k: ℤ"

CASES = [
    ("末尾",P(A,[],T("indices(a ++ [y])","(a ++ [y])[i]")+" = "+T("indices(a)","a[i]")+" + y"),1),
    ("連結",P(A,[],T("indices(a ++ b)","(a ++ b)[i]")+" = "+T("indices(a)","a[i]")+" + "+T("indices(b)","b[i]")),1),
    ("連結 二乗",P(A,[],T("indices(a ++ b)","((a ++ b)[i] × (a ++ b)[i])")+" = "+T("indices(b)","(b[i] × b[i])")+" + "+T("indices(a)","(a[i] × a[i])")),1),
    ("連結 誤り",P(A,[],T("indices(a ++ b)","(a ++ b)[i]")+" = "+T("indices(a)","a[i]")+" + "+T("indices(b)","a[i]")),0),
    ("連結 誤り2",P(A,[],T("indices(a ++ b)","(a ++ b)[i]")+" = "+T("indices(a)","a[i]")),0),
    ("位置の和",P(A,[],T("indices(a ++ [y])","i")+" = "+T("indices(a)","i")+" + "+T("indices(a)","1")),1),
    ("末尾 絞り",P(A,["y > 0"],T("indices(a ++ [y])","(a ++ [y])[i]","(a ++ [y])[i] > 0")+" = "+T("indices(a)","a[i]","a[i] > 0")+" + y"),1),
    ("末尾 絞り 外れ",P(A,["y ≤ 0"],T("indices(a ++ [y])","(a ++ [y])[i]","(a ++ [y])[i] > 0")+" = "+T("indices(a)","a[i]","a[i] > 0")),1),
    ("末尾 絞り 不明",P(A,[],T("indices(a ++ [y])","(a ++ [y])[i]","(a ++ [y])[i] > 0")+" ≥ "+T("indices(a)","a[i]","a[i] > 0")),1),
    ("絞り 個数",P(A,[],T("indices(a ++ b)","1","(a ++ b)[i] > 0")+" = "+T("indices(a)","1","a[i] > 0")+" + "+T("indices(b)","1","b[i] > 0")),1),
    ("書いた列",P(A,[],T("indices([y, 2, y])","[y, 2, y][i]")+" = 2 × y + 2"),1),
    ("和集合",P(S,["s ∩ u = ∅"],T("(s ∪ u)","(i × i)")+" = "+T("s","(i × i)")+" + "+T("u","(i × i)")),1),
    ("和集合 全称",P(S,["∀x ∈ s. x ∉ u"],T("(s ∪ u)","i")+" = "+T("s","i")+" + "+T("u","i")),1),
    ("和集合 重なり",P(S,[],T("(s ∪ u)","i")+" = "+T("s","i")+" + "+T("u","i")),0),
    ("一つ足す",P(S,["k ∉ s"],T("(s ∪ {k})","i")+" = "+T("s","i")+" + k"),1),
    ("ある物を足す",P(S,["k ∈ s"],T("(s ∪ {k})","i")+" = "+T("s","i")),1),
    ("足す 不明",P(S,[],T("(s ∪ {k})","i")+" = "+T("s","i")+" + k"),0),
    ("一つ除く",P(S,["k ∈ s"],T("(s ∖ {k})","i")+" = "+T("s","i")+" − k"),1),
    ("除く 個数",P(S,["k ∈ s"],T("(s ∖ {k})","1")+" + 1 = "+T("s","1")),1),
    ("除く 不明",P(S,[],T("(s ∖ {k})","i")+" = "+T("s","i")+" − k"),0),
    ("和集合 個数",P(S,["s ∩ u = ∅"],T("(s ∪ u)","1")+" = "+T("s","1")+" + "+T("u","1")),1),
    ("空",P(S,[],"(∑(i ∈ {k}) i) = k"),1),
    ("総乗",P(A,[],"(∏(i ∈ indices(a ++ [y])) (a ++ [y])[i]) = (∏(i ∈ indices(a)) a[i]) × y"),1),
    ("有理数",P("a: Seq[ℚ], y: ℚ",[],T("indices(a ++ [y])","(a ++ [y])[i]")+" = "+T("indices(a)","a[i]")+" + y"),1),
    ("片方だけ書く",P(A,["(∑(i ∈ indices(a)) a[i]) ≥ 0","y > 0"],T("indices(a ++ [y])","(a ++ [y])[i]")+" > 0"),1),
    ("前半が先",P(A,[],T("indices(a)","a[i]")+" + y = "+T("indices(a ++ [y])","(a ++ [y])[i]")),1),
    ("条件で分ける",P(S,[],T("s","i","i > 1")+" + "+T("s","i","¬(i > 1)")+" = "+T("s","i")),1),
    ("条件で分ける 別の書き方",P(S,[],T("s","(i × i)")+" = "+T("s","(i × i)","i ≤ 1")+" + "+T("s","(i × i)","i > 1")),1),
    ("条件で分ける 境目が重なる",P(S,[],T("s","i")+" = "+T("s","i","i ≤ 1")+" + "+T("s","i","i ≥ 1")),0),
    ("条件で分ける 境目が抜ける",P(S,[],T("s","i")+" = "+T("s","i","i < 1")+" + "+T("s","i","i > 1")),0),
    ("条件で分ける 項が違う",P(S,[],T("s","i")+" = "+T("s","i","i ≤ 1")+" + "+T("s","1","i > 1")),0),
    ("条件で分ける 範囲が違う",P(S,[],T("s","i")+" = "+T("s","i","i ≤ 1")+" + "+T("u","i","i > 1")),0),
    ("条件で分ける 前提から",P(S,["k = 1"],T("s","i")+" = "+T("s","i","i ≤ k")+" + "+T("s","i","i > 1")),1),
    ("条件で分ける 前提不足",P(S,[],T("s","i")+" = "+T("s","i","i ≤ k")+" + "+T("s","i","i > 1")),0),
    ("絞りを保って分ける",P(S,[],T("s","i","i > 0")+" = "+T("s","i","i > 0 ∧ i > k")+" + "+T("s","i","i > 0 ∧ i ≤ k")),1),
    ("絞りを保たない",P(S,[],T("s","i","i > 0")+" = "+T("s","i","i > 0 ∧ i > k")+" + "+T("s","i","i ≤ k")),0),
    ("列を条件で分ける",P(A,[],T("indices(a)","a[i]")+" = "+T("indices(a)","a[i]","a[i] > y")+" + "+T("indices(a)","a[i]","a[i] ≤ y")),1),
    ("個数を分ける",P(S,[],T("s","1","i > 0")+" ≤ "+T("s","1")),1),
    ("総乗を分ける",P(S,[],"(∏(i ∈ s) i) = (∏(i ∈ s | i > 1) i) × (∏(i ∈ s | i ≤ 1) i)"),1),
    ("総乗を分ける 和で合わせる",P(S,[],"(∏(i ∈ s) i) = (∏(i ∈ s | i > 1) i) + (∏(i ∈ s | i ≤ 1) i)"),0),
    ("総乗 一つ足す",P(S,["k ∉ s"],"(∏(i ∈ s ∪ {k}) i) = (∏(i ∈ s) i) × k"),1),
    ("総乗 一つ除く",P(S,["k ∈ s"],"(∏(i ∈ s) i) = (∏(i ∈ s ∖ {k}) i) × k"),1),
    ("総乗 除く側が先",P(S,["k ∈ s"],"k × (∏(i ∈ s ∖ {k}) i) = (∏(i ∈ s) i)"),1),
    ("総乗 ない物を除く",P(S,["k ∉ s"],"(∏(i ∈ s) i) = (∏(i ∈ s ∖ {k}) i)"),1),
    ("総乗 除く 不明",P(S,[],"(∏(i ∈ s) i) = (∏(i ∈ s ∖ {k}) i) × k"),0),
    ("総乗 0 で割らない",P(S,["k ∈ s","(∏(i ∈ s) i) = 0"],"(∏(i ∈ s ∖ {k}) i) = 0"),0),
    ("関数","fn f(a: Seq[ℤ], y: ℤ): Seq[ℤ]\n    post (∑(i ∈ indices(result)) result[i]) = (∑(i ∈ indices(a)) a[i]) + y\n≔ a ++ [y]\n",1),
    ("三つ",P(A,[],T("indices(a ++ b ++ [y])","(a ++ b ++ [y])[i]")+" = "+T("indices(a)","a[i]")+" + "+T("indices(b)","b[i]")+" + y"),1),
]

TERMS = [("{x}", lambda x, i: x), ("({x} × {x})", lambda x, i: x * x), ("1", lambda x, i: 1), ("i", lambda x, i: i), ("({x} + i)", lambda x, i: x + i)]
TESTS = [("", lambda x: True), ("{x} > 0", lambda x: x > 0), ("{x} ≠ 1", lambda x: x != 1)]


def total(random, sources):
    """一つの総和の式と、その値。sources は範囲の式から、要素の読み方と値の求め方への対応"""
    where, read, items = random.choice(sources)
    e, f = random.choice(TERMS)
    t, g = random.choice(TESTS)
    return T(where, e.format(x=read), t.format(x=read)), lambda *v: sum(f(x, i) for i, x in items(*v) if g(x))


ROWS = [(f"indices({s})", f"({s})[i]", lambda *v, f=f: list(enumerate(f(*v)))) for s, f in [
    ("a", lambda a, b, y: a), ("b", lambda a, b, y: b), ("a ++ b", lambda a, b, y: a + b), ("a ++ [y]", lambda a, b, y: a + (y,)),
    ("[y] ++ a", lambda a, b, y: (y,) + a), ("[y, 1]", lambda a, b, y: (y, 1))]]
SETS = [(s, "i", lambda *v, f=f: [(x, x) for x in f(*v)]) for s, f in [
    ("s", lambda s, u, k: s), ("u", lambda s, u, k: u), ("(s ∪ u)", lambda s, u, k: s | u), ("(s ∪ {k})", lambda s, u, k: s | {k}),
    ("(s ∖ {k})", lambda s, u, k: s - {k}), ("{k}", lambda s, u, k: {k})]]
GIVEN = {
    A: [("y > 0", lambda a, b, y: y > 0), ("y = 1", lambda a, b, y: y == 1), ("∀j ∈ indices(b). b[j] = 0", lambda a, b, y: not any(b))],
    S: [("s ∩ u = ∅", lambda s, u, k: not s & u), ("k ∈ s", lambda s, u, k: k in s), ("k ∉ s", lambda s, u, k: k not in s), ("k > 0", lambda s, u, k: k > 0)],
}


def claim(random):
    """前提、結論、真偽を求める関数"""
    inputs, sources = random.choice([(A, ROWS), (S, SETS)])
    given = random.sample(GIVEN[inputs], random.randint(0, 2))
    # 似た項どうしを比べる命題を増やすため、項と条件を選ぶ乱数を揃える。
    seed = random.random()
    parts = []
    for _ in range(3):
        same = Random(seed)
        where = random.choice(sources)
        parts.append(total(same if random.random() < 0.8 else random, [where]))
    (p, f), (q, g), (r, h) = parts
    if random.random() < 0.5:
        return inputs, given, f"{p} = {q} + {r}", lambda *v: f(*v) == g(*v) + h(*v)
    return inputs, given, f"{p} ≥ {q}", lambda *v: f(*v) >= g(*v)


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
    compiler, count = str(Path(sys.argv[1]).resolve()), 200 if "QUICK" in os.environ else 1500
    random = Random(int(os.environ.get("SEED", "1")))
    rows = [x for n in range(3) for x in product((-2, 0, 1, 3), repeat=n)]
    sets = [frozenset(x) for x in chain.from_iterable(combinations((-2, 0, 1, 3), n) for n in range(5))]
    inputs = {A: list(product(rows, rows, (-2, 0, 1, 3))), S: list(product(sets, sets, (-2, 0, 1, 3)))}
    claims = [claim(random) for _ in range(count)]
    truth = [all(f(*v) for v in inputs[a] if all(g(*v) for _, g in given)) for a, given, _, f in claims]
    with ThreadPoolExecutor(4) as pool:
        got = list(pool.map(lambda x: shows(compiler, x), [s for _, s, _ in CASES] + [P(a, [x for x, _ in given], s) for a, given, s, _ in claims]))
    bad = [f"{name}: {x}" for (name, _, want), x in zip(CASES, got) if x is not bool(want)]
    made = [(f"{'; '.join(x for x, _ in given)} ⊢ {s}", x, real) for (_, given, s, _), x, real in zip(claims, got[len(CASES):], truth)]
    bad += [f"{'偽なのに示した' if x is True else x}: {s}" for s, x, real in made if isinstance(x, str) or x and not real]
    print("\n".join(bad[:20]))
    print(f"例 {len(CASES)}、無作為な命題 {count}（真 {sum(truth)}、示した {sum(x is True for _, x, _ in made)}）、違い {len(bad)}")
    if "--missed" in sys.argv:
        print("\n".join(s for s, x, real in made if real and x is not True))
    return bool(bad)


if __name__ == "__main__":
    sys.exit(main())
