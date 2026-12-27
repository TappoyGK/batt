"""第10・13・15章。複合型の所属と候補選択を有限の列・集合・写像で照合する。"""
from itertools import product

from check_fixed_points import subsets
from check_modules import check_module, numeric_bases
from check_notation import BLOCK
from check_overloads import reject, select
from check_review import document
from check_static import decision


def signatures():
    chapter = document("10-inference")
    header, = (b for b in BLOCK.findall(chapter) if b.startswith("fn gather("))
    impl = "impl fn gather(t: Text, js: Seq[indices(t)]): Text {\n}\n"
    public = check_module(header, impl)
    key = select(public, "gather", ("Text", "Seq[ℤ]"))
    assert public[key].inputs == ("Text", "Seq[indices(@0)]")
    reject("signature mismatch gather", check_module, header, impl.replace("indices(t)", "ℤ"))
    reject("invalid index source s", check_module, header.replace("s: Text", "s: ℕ"))
    two = header.replace("order: Seq", "other: Text, order: Seq")
    wrong = impl.replace("js: Seq", "u: Text, js: Seq").replace("indices(t)", "indices(u)")
    reject("signature mismatch gather", check_module, two, wrong)

    # 実引数の所属で候補を絞らない。宣言に対応する実装では同じ条件を要求する。
    positive, = (b.splitlines()[0] for b in BLOCK.findall(chapter) if b.startswith("type Positive ≔"))
    ranges = numeric_bases(positive)
    for left, right in [
        ("Seq[Positive]", "Seq[ℤ]"),
        ("Set[Seq[Positive]]", "Set[Seq[ℕ]]"),
        ("Player ⇀ Seq[Positive]", "Player ⇀ Seq[ℤ]"),
        ("Seq[ℕ ⇀ Positive]", "Seq[ℤ ⇀ ℤ]"),
    ]:
        first = f"fn f(x: {left}): Text"
        second = f"fn f(x: {right}): Text"
        spec = positive + "\n" + first
        public = check_module(spec, "impl " + first + " {\n}\n")
        key = select(public, "f", (right,), ranges=ranges)
        assert public[key].inputs == (left,)
        reject("duplicate f", check_module, spec + "\n" + second)
        reject("signature mismatch f", check_module, spec, "impl " + second + " {\n}\n")

    params = "fn hp(ps: Set[Player], live: Set[ps], m: ps → ℕ): Text"
    for change in ("live → ℕ", "ps ⇀ ℕ", "ps → ℤ"):
        other = params.replace("ps → ℕ", change)
        reject("duplicate hp", check_module, params + "\n" + other)
        reject("signature mismatch hp", check_module, params, "impl " + other + " {\n}\n")
    for left, right in [("Seq[Player]", "Seq[Bullet]"), ("Seq[Player]", "Set[Player]"),
                        ("Seq[ℤ]", "Seq[ℚ]"), ("Player ⇀ ℕ", "Bullet ⇀ ℕ")]:
        decl = f"fn f(x: {left}): Text"
        public = check_module(decl, "impl " + decl + " {\n}\n")
        reject("no match f", select, public, "f", (right,))
    print("gather and nested inputs: selection, duplicates, signature and type mismatches OK")


def sequences():
    # 正であると確認した接頭部を読み直さず、残りの検査だけで済むか。
    words = [xs for n in range(4) for xs in product((-1, 0, 1, 2), repeat=n)]
    reused = 0
    for xs, ys in product(words, repeat=2):
        known = all(x > 0 for x in xs)
        pending = ys if known else xs + ys
        assert all(x > 0 for x in pending) == (min(xs + ys, default=1) > 0)
        reused += bool(xs) and known
    print("positive sequences:", len(words)**2, "concatenations,", reused, "nonempty prefixes reused")


def gather():
    # 戻り口の観測を 0 件または 1 件の記録で表す。空文字の記録は 1 件。
    def attempt(s, order):
        if any(i < 0 or i >= len(s) for i in order):
            return ()
        return ("".join(s[i] for i in order),)

    assert attempt("車輪", (1, 0, 1)) == ("輪車輪",)
    assert attempt("車輪", (1, 2)) == ()
    assert attempt("", ()) == ("",)
    texts = ("", "車", "車輪", "車輪🍎")
    cases = smaller_ok = smaller_bad = 0
    for n in range(5):
        for order in product(range(-1, 4), repeat=n):
            for s in texts:
                cases += 1
                result = attempt(s, order)
                assert bool(result) == (set(order) <= set(range(len(s))))
                if not result:
                    continue
                text, = result
                assert len(text) == n and all(text[j] == s[order[j]] for j in range(n))
                # 既知なのは order ∈ Seq[indices(s)] と長さの関係だけ。
                for t in texts:
                    status = decision(len(s) <= len(t), executable=True)
                    if status == "proved":
                        assert attempt(t, order)
                    else:
                        assert status == "runtime"
                        if attempt(t, order):
                            smaller_ok += 1
                        else:
                            smaller_bad += 1
    assert smaller_ok and smaller_bad
    print("gather:", cases, "cases, shorter target:", smaller_ok, "valid,", smaller_bad, "invalid")


def mappings():
    # キーの不在、空列、正だけの列、0 を含む列を区別する。
    keys = range(3)
    teams = list(subsets(keys))
    values = ((), (0,), (1,), (1, 0), (2, 1))
    good = ((), (1,), (2, 1))
    tables = [dict(zip(domain, row, strict=True)) for domain in teams
              for row in product(values, repeat=len(domain))]
    checked = accepted = extra = missing = 0
    for team, total in product(teams, (False, True)):
        # 基準は、許される定義域を選び、各キーに有効な列だけを割り当てて作る。
        domains = [team] if total else list(subsets(team))
        expected = {frozenset(zip(d, row, strict=True)) for d in domains
                    for row in product(good, repeat=len(d))}
        for m in tables:
            domain_ok = m.keys() == team if total else m.keys() <= team
            values_ok = all(x > 0 for xs in m.values() for x in xs)
            actual = domain_ok and values_ok
            assert actual == (frozenset(m.items()) in expected)
            checked += 1
            accepted += actual
            if total and values_ok:
                extra += m.keys() > team
                missing += m.keys() < team
            restricted = {k: m[k] for k in team if k in m}
            assert restricted.keys() == m.keys() & team
    assert extra and missing
    print("maps:", checked, "checks,", accepted, "accepted, total with extra/missing keys:", extra, missing)


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Run without -O so that assertions are checked.")
    signatures()
    sequences()
    gather()
    mappings()
