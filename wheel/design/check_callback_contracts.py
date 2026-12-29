"""第3章の関数型。有限な契約の含意と、本文の宣言の一部を照合する。"""
from itertools import permutations, product
import re

from check_laws import commutes
from check_lexical import Invalid
from check_modules import InvalidModule, check_module
from check_names import provide
from check_review import document
from check_transactions import fail, normal


# 0 と 1 は戻り値。下の文字列は検査用で、wheel の出口ではない。
VALUES = (normal(0), normal(1))
RETURNS = (*VALUES, normal())
EXITS = (*RETURNS, fail(0), fail(1), fail())
TRAP, LOOP, OUTSIDE = "violation", "diverge", "outside pre"


def accepts(actual, required):
    # None はその入力を契約の対象外とする印。
    return all(r is None or (a is not None and a <= r)
               for a, r in zip(actual, required, strict=True))


def implementations(contract):
    # 別の判定方法として、各入力で可能な振る舞いを列挙する。
    def permits(row, event):
        if row is None:
            return True
        if event == OUTSIDE:
            return False
        if event in (TRAP, LOOP):
            return True  # 出口での約束は停止や契約違反の有無を決めない。
        return event in row

    return {body for body in product((*EXITS, TRAP, LOOP, OUTSIDE), repeat=len(contract))
            if all(permits(row, outcome) for row, outcome in zip(contract, body))}


def substitution():
    # 入力は二つ。前提の範囲と、値を取り出せるかどうかを変える。
    no_fail = frozenset(RETURNS)
    post_only = frozenset((*RETURNS, fail()))
    present = frozenset((*VALUES, fail(0), fail(1)))
    normal_value = frozenset(VALUES)
    rows = (None, frozenset(EXITS), post_only, no_fail, present,
            normal_value, frozenset([normal(0)]), frozenset([normal()]))
    contracts = tuple(product(rows, repeat=2))
    models = {c: implementations(c) for c in contracts}
    accepted = 0
    for actual, required in product(contracts, repeat=2):
        allowed = accepts(actual, required)
        assert allowed == (models[actual] <= models[required])
        accepted += allowed

    assert accepts((normal_value, no_fail), (no_fail, None))
    assert not accepts((no_fail, None), (no_fail, no_fail))
    assert not accepts((post_only,), (no_fail,))        # fail none
    assert not accepts((no_fail,), (normal_value,))     # ret none
    assert not accepts((present,), (normal_value,))     # fail 0
    assert (TRAP, LOOP) in models[normal_value, normal_value]
    assert len(contracts) == 64
    print(f"substitution: {len(contracts)**2} pairs, {accepted} accepted")


def prove_down(graph):
    # 節点は有限の入力。各節点から得る出口または次の入力が一つ決まる場合。
    known = {x for x, result in enumerate(graph) if result in EXITS or result == TRAP}
    while True:
        added = {x for x, target in enumerate(graph) if target in known} - known
        if not added:
            return known
        known.update(added)


def finite_calls():
    cases = 0
    inputs = range(3)
    for graph in product((*inputs, normal(0), normal(), fail(0), fail(), TRAP), repeat=len(inputs)):
        proven = prove_down(graph)
        # 同じ入力を再訪すれば循環。制限時間で終了と判定しない。
        for start in inputs:
            x, seen = start, set()
            while x in inputs and x not in seen:
                seen.add(x)
                x = graph[x]
            assert (start in proven) == (x not in inputs)
            cases += 1
    known = prove_down((normal(0), 0, 2))
    assert {0, 1} <= known and not {0, 1, 2} <= known
    assert prove_down((fail(0), fail(), TRAP)) == {0, 1, 2}
    assert cases == 1536
    print(f"termination: {cases} paths including loops, all four exits and violations")


def aggregations():
    # 2 キー、2 状態。有限表の各欄が直ちに示す出口を使う。
    states = keys = (0, 1)
    counts = [0, 0, 0, 0, 0]
    for table in product((*VALUES, fail(0), TRAP, LOOP), repeat=4):
        if LOOP in table:
            counts[0] += 1
            continue
        if TRAP in table:
            counts[1] += 1
            continue
        if fail(0) in table:
            counts[2] += 1
            continue

        def step(s, k):
            return table[2 * s + k].values[0]

        if not commutes(states, keys, step):
            counts[3] += 1
        else:
            counts[4] += 1
            for start in states:
                assert step(step(start, 0), 1) == step(step(start, 1), 0)
    assert counts == [369, 175, 65, 6, 10]
    print("foldSet: loop, violation, fail, noncommuting, accepted:", counts)


def projections():
    # 第3章の内包表記を確認済みとする。計画を決める時点では実行結果を使わない。
    def plan(order, wanted, proven):
        return tuple(k for k in order if k == wanted or k not in proven)

    def evaluate(order, table, wanted, build_map):
        stored = {}
        calls = []
        pending = False
        for k in order:
            calls.append(k)
            outcome = table[k]
            if outcome == TRAP:
                return (TRAP, k), calls, len(stored)
            if outcome == LOOP:
                # この表では無限計算も一度は進める。別のキーの違反を隠さない。
                pending = True
            elif build_map or k == wanted:
                stored[k] = outcome
        return (LOOP if pending else stored[wanted]), calls, len(stored)

    checked = reduced = 0
    for n in range(1, 4):
        keys = tuple(range(1, n + 1))
        for order in permutations(keys):
            for bits in product((False, True), repeat=n):
                proven = {k for k, bit in zip(keys, bits) if bit}
                selected = plan(order, 1, proven)
                assert 1 in selected
                # 証明済みなら正常な値。未確認なら停止や契約違反について仮定しない。
                possible = [VALUES if k in proven else (*VALUES, TRAP, LOOP) for k in keys]
                for behavior in product(*possible):
                    table = dict(zip(keys, behavior))
                    ref, calls, _ = evaluate(order, table, 1, True)
                    result, kept, size = evaluate(selected, table, 1, False)
                    assert result == ref and size <= 1
                    assert kept == [k for k in calls if k == 1 or k not in proven]
                    checked += 1
                    reduced += len(kept) < len(calls)

    assert plan((1, 2, 3), 1, {2}) == (1, 3)
    for event in (TRAP, LOOP):
        table = {1: normal(0), 2: event}
        assert evaluate((1, 2), table, 1, True)[0] != table[1]
    assert evaluate((1, 2), {1: LOOP, 2: TRAP}, 1, True)[0] == (TRAP, 2)
    assert (checked, reduced) == (1374, 622)
    print(f"tabulate projection: {checked} cases, {reduced} with fewer calls")


def declarations():
    chapter = document("03-higher-order")
    header, = re.findall(r"^fn tabulate\[.*?(?=^\x60{3})", chapter, re.M | re.S)
    assert header in document("notation")
    impl, = re.findall(r"^impl fn tabulate\[.*?^}", chapter, re.M | re.S)
    assert "f: fn(x: s): B\n        failed ⇔ false" in header
    # この例の型は同じ名前で書かれている。外側の契約だけを取り除く。
    _, post = header.split("\n    failed ⇔ false\n", 1)
    assert post == "    post ∀x ∈ s. result[x] = f(x)\n"

    def matches(body):
        try:
            provide({"m.spec.wh": header, "m.wh": body})
        except (InvalidModule, Invalid):
            return False
        return True

    assert matches(impl)
    # 宣言の照合だけでは、同じ入力で再帰し続ける実装も区別できない。
    expression = "{ x ↦ f(x) | x ∈ s }"
    assert expression in impl
    assert matches(impl.replace(expression, "tabulate(s, f)"))
    assert matches(impl.replace("\n        failed ⇔ false", ""))
    assert not matches(impl.replace("failed ⇔ false", "may fail"))
    assert not matches(impl.replace("failed ⇔ false", "failed ⇔ true"))
    assert not matches(impl.replace(" {\n", "\n    failed ⇔ false {\n"))
    assert document("12-laws").count("pre ∀s ∈ S. ∀k ∈ keys. step(s, k)↓") == 2
    assert "pre ∀s ⊆ u. rule(s)↓" in document("09-fixed-points")
    dec, body = re.findall(r"^((?:impl )?fn dec\(.*?)(?=^\x60{3})", document("13-proofs"), re.M | re.S)
    assert "post dec(h)↓" in dec
    assert check_module(dec, body)["dec", ("Positive",)].result == "ℕ"
    for header, impl, reason in [
        (dec.replace(": ℕ\n", ": ℕ ↓\n"), body, "termination predicate in type"),
        (dec, body.replace("ℕ {", "ℕ ↓ {"), "termination predicate in type"),
        (dec, body.replace("ℕ {", "ℕ\n    failed ⇔ false {"), "contract on impl"),
    ]:
        try:
            check_module(header, impl)
        except InvalidModule as error:
            assert str(error) == reason
        else:
            raise AssertionError(reason)
    print("tabulate and dec: declarations match, 6 mismatches rejected")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Run without -O so that assertions are checked.")
    declarations()
    substitution()
    finite_calls()
    aggregations()
    projections()
