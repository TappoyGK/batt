"""本体の中で宣言する関数を提案の書き方のまま処理系に渡し、値、残る検査、拒否の理由を設計側の期待値と比べる。

    python3 -B wheel/wheel1/check_inner.py <wheel1 の実行ファイル>

例と期待値は design/proposals の local-fn.md と local-facts.md、同じ場所の実験スクリプトから読む。
入れ子、複数の組、反復と匿名関数の中、型引数のある相互再帰、取引の中の失敗はここで加えた。
"""
from concurrent.futures import ThreadPoolExecutor
from itertools import product
from pathlib import Path
import re
import sys

HERE = Path(__file__).resolve().parent
sys.path[:0] = [str(HERE.parent / "design" / "proposals"), str(HERE.parent / "design")]
import check_local_facts as facts  # noqa: E402
import check_local_fn as local  # noqa: E402
from probe_control import invoke  # noqa: E402

HEAD = "impl fn visit(xs: Seq[ℤ]): ℤ {\n"
INPUTS = [xs for n in range(7) for xs in product((-2, 0, 3), repeat=n)]
SHORT = [xs for n in range(5) for xs in product((-2, 0, 3), repeat=n)]
NEXT = {"source.spec.wh": "fn next(xs: Seq[ℤ]): ℤ\n"}

# ここで加えた例。答えは、同じ計算を Python で書いたもの。
MORE = {
    "入れ子": (HEAD + """    let base: ℤ ≔ 10
    fn outer(n: ℤ): ℤ {
        let more: ℤ ≔ n + 1
        fn inner(k: ℕ): ℤ {
            if k ∈ indices(xs) then xs[k] + inner(k + 1) else base + more
        }
        inner(0)
    }
    outer(2) + outer(3)
}
""", lambda xs: 2 * sum(xs) + 27),
    "二つの組": (HEAD + """    fn size(k: ℕ): ℕ { if k ∈ indices(xs) then size(k + 1) else k }
    let n: ℕ ≔ size(0)
    fn twice(): ℕ { 2 × n + size(0) }
    twice()
}
""", lambda xs: 3 * len(xs)),
    "反復の中": (HEAD + """    fn go(i: ℕ, sum: ℤ): ℤ
    {
        if i ∉ indices(xs) then sum
        else
            fn at(k: ℤ): ℤ { sum × k + xs[i] }
            go(i + 1, at(2))
    }
    go(0, 0)
}
""", lambda xs: __import__("functools").reduce(lambda s, x: 2 * s + x, xs, 0)),
    "匿名関数の中": (HEAD + """    apply(n ↦
        fn down(k: ℕ): ℤ { if k = 0 then n else 1 + down(k − 1) }
        down(3)
    )
}

fn apply(f: fn(ℤ): ℤ): ℤ { f(3) + f(4) }
""", lambda xs: 13),
    "枝の中": (HEAD + """    match pick(xs) {
        Some(v) ↦
            fn add(n: ℤ): ℤ
                post result = v + n
            { v + n }
            add(add(1))
        Nothing ↦ −1
    }
}

type Pick ≔ Some(ℤ) | Nothing

fn pick(xs: Seq[ℤ]): Pick { if 0 ∈ indices(xs) then Some(xs[0]) else Nothing }
""", lambda xs: 2 * xs[0] + 1 if xs else -1),
    "型引数": (HEAD + """    if both(xs, 0) then 1 else 0
}

fn both[T: Eq](xs: Seq[T], from: ℕ): Bool {
    fn even(i: ℕ): Bool { if i ∈ indices(xs) then odd(i + 1) else true }
    fn odd(i: ℕ): Bool { if i ∈ indices(xs) then even(i + 1) else false }
    even(from)
}
""", lambda xs: int(len(xs) % 2 == 0)),
    "名前を隠す": (HEAD + """    fn pick(n: ℤ): ℤ { n + 1 }
    let a: ℤ ≔ pick(1)
    fn pick(n: ℤ): ℤ { a + n }
    let xs: Seq[ℤ] ≔ [5]
    pick(xs[0])
}

fn pick(n: ℤ): ℤ { 100 × n }
""", lambda xs: 7),
    "関数の値を捕捉": (HEAD + """    let add: fn(ℤ): ℤ ≔ n ↦ n + 1
    fn twice(n: ℤ): ℤ { add(add(n)) }
    twice(3)
}
""", lambda xs: 5),
}
# 拒否する書き方と理由
BAD = {
    "値として渡す": ("closure", lambda s: s.replace("n ↦ add(n)", "add"), "name"),
    "値を束縛する": ("closure", lambda s: s.replace("apply(n ↦ add(n))", "\n    let g: fn(ℤ): ℤ ≔ add\n    g(1)"), "name"),
    "型引数": ("closure", lambda s: s.replace("fn add(", "fn add[T]("), "syntax"),
    "同じ名前": ("alternate", lambda s: s.replace("fn odd(", "fn even("), "duplicate"),
    "後の束縛": ("shadow", lambda s: s.replace("    let base: ℤ ≔ if 0 ∈ indices(xs) then xs[0] else 0\n", ""), "name"),
    "合わない引数": (None, lambda _: HEAD + "    fn visit(): ℤ { 7 }\n    visit(xs)\n}\n", "arguments"),
    "前の組から後の組": (None, lambda _: HEAD + "    fn a(): ℤ { b() }\n    let n: ℤ ≔ 1\n    fn b(): ℤ { n }\n    a()\n}\n", "name"),
    "外からは見えない": (None, lambda _: HEAD + "    let n: ℤ ≔\n        if 0 ∈ indices(xs) then\n            fn a(): ℤ { 1 }\n            a()\n        else 0\n    n + a()\n}\n", "name"),
    "失敗を書かない": ("failure", lambda s: s.replace("        may fail\n", ""), "contract"),
    "契約違反": (None, lambda _: HEAD + "    fn one(): ℤ\n        post result = 2\n    { 1 }\n    one()\n}\n", "contract"),
}


def reject(wheel, name, code, reason, header=None, root=None):
    r = invoke(wheel, {**local.testfile(name, code), **(header or {})}, root)
    assert r.returncode == 1 and r.stdout.startswith("reject " + reason + " "), (name, reason, r.stdout, r.stderr)


def values(wheel, files, answer, inputs, checks="accept"):
    """残る検査の一覧と、両方の出し方での値"""
    r = invoke(wheel, files, None)
    assert r.returncode == 0 and r.stdout.strip() == checks, (r.stdout, r.stderr)
    rows = [(xs, "ret " + str(answer(xs))) for xs in inputs]
    for direct in (False, True):
        local.run(wheel, files, rows, direct)
    return 2 * len(rows)


def designed(wheel, name, code):
    files = local.testfile(name, code)
    r = invoke(wheel, files, None)
    assert r.stdout == "accept\n", (name, r.stdout, r.stderr)
    if name in ("typed", "dependent"):
        return 1
    rows = list(local.observed(name))
    for direct in (False, True):
        local.run(wheel, files, rows, direct)
    return 2 * len(rows)


def paired(wheel):
    """isPaired の 18,720 入力と、停止の証明"""
    code = local.paired()[1]
    whole = re.sub(r"^fn isPaired(From)?\(.*?^}\n", "", (HERE / "descent.wh").read_text(encoding="utf-8"), flags=re.M | re.S)
    for more in ("", local.ENDS):
        files = {p.name: p.read_text(encoding="utf-8") for n in ("descent", "names", "seqs", "sets", "source") for p in HERE.glob(f"{n}.*wh")}
        r = invoke(wheel, {**files, "descent.wh": whole + "\n" + code + more})
        assert r.returncode == 0, (r.stdout, r.stderr)
    rows = list(local.pair_cases())
    local.run(wheel, local.package(code), rows, False)
    return len(rows)


def effects(wheel):
    for tx in (False, True):
        deps, src = local.effect_case(tx)
        r = invoke(wheel, {**deps, "pair.wh": src}, "pair.wh")
        assert r.returncode == 0, (r.stdout, r.stderr)
        implicit = re.sub(r"again\(t: .*?;\)", "again()", src).replace("t!lookup", "s!lookup").replace("again!(s;)", "again()")
        for code, reason in ((src.replace(" !{t!lookup}", ""), "permission"), (implicit, "effect")):
            r = invoke(wheel, {**deps, "pair.wh": code}, "pair.wh")
            assert r.returncode == 1 and r.stdout.startswith("reject " + reason + " "), (tx, reason, r.stdout, r.stderr)
    return 6


def unborrowed(wheel):
    """取引の中から呼ばない関数は、途中で受け取る失敗と返す値の型が違ってもよい。"""
    size = "\nfn size(x: ℤ): Text\n    may fail\n≔ if x < 0 then fail \"\" else \"ab\"\n"
    long = "        let t: Text ≔ size(x)\n        if t = \"\" then 0 else 2\n"
    pick = "    if 0 ∈ indices(xs) then f(xs[0]) else 7\n}\n"
    count = 0
    for src in (HEAD + "    fn f(x: ℤ): ℤ {\n" + long + "    }\n" + pick + size,
                HEAD + "    let f: fn(x: ℤ): ℤ ≔ x ↦\n" + long + pick + size,
                HEAD + "    let f: fn(x: ℤ): ℤ ≔ far\n" + pick + "\nfn far(x: ℤ): ℤ {\n" + long + "}\n" + size):
        count += values(wheel, local.testfile("visit", src), lambda xs: (0 if xs[0] < 0 else 2) if xs else 7, SHORT)
    return count


def known(wheel, cases):
    """宣言した位置で分かっていることを使う。分からないだけなら、検査を元の位置に残す。"""
    n = 0
    first = lambda xs: xs[0] if xs else 0
    after = cases["first"].replace("        here()", "        let xs: Seq[ℤ] ≔ []\n        here()")
    both = cases["seven"].replace("≔ 7", "≔ if 0 ∈ indices(xs) then 7 else 7")
    for src, answer in ((cases["seven"], lambda xs: 7), (both, lambda xs: 7), (cases["first"], first), (after, first),
                        (cases["mutual"], lambda xs: xs[0] + len(xs) if xs else 0)):
        n += values(wheel, local.testfile("visit", src), answer, INPUTS)
    reject(wheel, "visit", cases["seven"].replace("≔ 7", "≔ 8"), "contract")
    # 片方の枝だけが約束を破るのも、検査の時点で分かる。
    reject(wheel, "visit", both.replace("else 7", "else 8"), "contract")
    for name, src, left in (("checked", cases["checked"], 1), ("unknown", cases["unknown"], 1), ("later", cases["later"], 1)):
        r = invoke(wheel, {**local.testfile("visit", src), **NEXT}, "pair.wh")
        assert r.returncode == 0 and len(r.stdout.splitlines()) == 1 + left, (name, r.stdout, r.stderr)
        n += 1
    # 負の値が届いても、呼ばない枝では止まらない。
    source = {"source.spec.wh": NEXT["source.spec.wh"], "source.wh": "impl fn next(xs: Seq[ℤ]): ℤ { if 0 ∈ indices(xs) then 3 else −1 }\n"}
    files = {**local.testfile("visit", cases["unknown"]), **source}
    rows = [(xs, "ret " + str(6 if xs else 0)) for xs in INPUTS]
    local.run(wheel, files, rows, False)
    return n + len(rows)


def main():
    wheel = Path(sys.argv[1]).resolve()
    cases, more = local.samples(), facts.examples()
    jobs = [(name, designed, (name, code)) for name, code in cases.items()]
    jobs += [(name, values, (local.testfile("visit", code), answer, SHORT)) for name, (code, answer) in MORE.items()]
    jobs += [("拒否 " + name, reject, (base or "visit", edit(cases.get(base, "")), reason)) for name, (base, edit, reason) in BAD.items()]
    jobs += [("isPaired", paired, ()), ("作用", effects, ()), ("取引の外の失敗", unborrowed, ()), ("分かっていること", known, (more,))]
    bad, total = 0, 0
    with ThreadPoolExecutor(8) as pool:
        for (name, _, _), done in [(j, pool.submit(j[1], wheel, *j[2])) for j in jobs]:
            try:
                total += done.result() or 1
            except Exception as err:  # noqa: BLE001
                bad += 1
                print(name, "が違う:", str(err)[:600])
    print(f"inner fn: {len(jobs)} 組、{total} 通り、違い {bad}")
    return bad > 0


if __name__ == "__main__":
    raise SystemExit(main())
