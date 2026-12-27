"""第3章の関数型。有限な契約の含意と、本文の宣言の一部を照合する。"""
from dataclasses import dataclass
from itertools import product
import re

from check_laws import commutes
from check_modules import InvalidModule, check_module
from check_review import document
from check_transactions import fail, normal


# 0 と 1 は戻り値。下の文字列は検査用で、wheel の出口ではない。
VALUES = (normal(0), normal(1))
RETURNS = (*VALUES, normal())
EXITS = (*RETURNS, fail(0), fail(1), fail())
TRAP, LOOP, OUTSIDE = "violation", "diverge", "outside pre"


@dataclass(frozen=True)
class Promise:
    exits: frozenset
    down: bool = False


def accepts(actual, required):
    # None はその入力を契約の対象外とする印。
    return all(r is None or (a is not None and a.exits <= r.exits and (not r.down or a.down))
               for a, r in zip(actual, required, strict=True))


def implementations(contract):
    # 別の判定方法として、各入力で可能な振る舞いを列挙する。
    def permits(row, event):
        if row is None:
            return True
        if event == OUTSIDE:
            return False
        if event in (TRAP, LOOP):
            return not row.down
        return event in row.exits and (not row.down or event in RETURNS)

    return {body for body in product((*EXITS, TRAP, LOOP, OUTSIDE), repeat=len(contract))
            if all(permits(row, outcome) for row, outcome in zip(contract, body))}


def substitution():
    # 入力は二つ。前提の範囲と、値を取り出せるかどうかを変える。
    weak = Promise(frozenset(RETURNS))
    strong = Promise(frozenset(RETURNS), True)
    post_only = Promise(frozenset((*RETURNS, fail())))
    total = Promise(frozenset(VALUES), True)
    rows = (None, Promise(frozenset(EXITS)), post_only, weak, strong,
            Promise(frozenset(VALUES)), total, Promise(frozenset([normal(0)]), True))
    contracts = tuple(product(rows, repeat=2))
    models = {c: implementations(c) for c in contracts}
    accepted = 0
    for actual, required in product(contracts, repeat=2):
        allowed = accepts(actual, required)
        assert allowed == (models[actual] <= models[required])
        accepted += allowed

    assert accepts((total, weak), (strong, None))
    assert not accepts((total, weak), (strong, strong))
    assert not accepts((post_only,), (weak,))  # fail none
    assert not accepts((strong,), (total,))     # ret none
    assert not accepts((weak,), (strong,))      # 停止性の根拠がない
    assert len(contracts) == 64 and accepted == 1225
    print(f"substitution: {len(contracts)**2} pairs, {accepted} accepted")


def prove_down(graph):
    # 節点は有限の入力。各節点から得る出口または次の入力が一つ決まる場合。
    known = {x for x, result in enumerate(graph) if result in VALUES}
    while True:
        added = {x for x, target in enumerate(graph) if target in known} - known
        if not added:
            return known
        known.update(added)


def finite_calls():
    cases = 0
    inputs = range(3)
    for graph in product((*inputs, normal(0), fail(0), TRAP), repeat=len(inputs)):
        proven = prove_down(graph)
        # 同じ入力を再訪すれば循環。制限時間で終了と判定しない。
        for start in inputs:
            x, seen = start, set()
            while x in inputs and x not in seen:
                seen.add(x)
                x = graph[x]
            assert (start in proven) == (x == normal(0))
            cases += 1
    assert prove_down((normal(0), 0, 2)) == {0, 1}
    assert cases == 648
    print(f"normal value: {cases} finite call paths including loops and violations")


def aggregations():
    # 2 キー、2 状態。有限表の各欄が直ちに示す出口を使う。
    states = keys = (0, 1)
    counts = [0, 0, 0]
    for table in product((*VALUES, fail(0), TRAP, LOOP), repeat=4):
        if not all(v in VALUES for v in table):
            counts[0] += 1
            continue

        def step(s, k):
            return table[2 * s + k].values[0]

        if not commutes(states, keys, step):
            counts[1] += 1
        else:
            counts[2] += 1
            for start in states:
                assert step(step(start, 0), 1) == step(step(start, 1), 0)
    assert counts == [609, 6, 10]
    print("foldSet: missing normal return, noncommuting, accepted:", counts)


def declarations():
    chapter = document("03-higher-order")
    header, = re.findall(r"^fn tabulate\[.*?\n    failed ⇔ false\n", chapter, re.M | re.S)
    assert header in document("notation")
    impl, = re.findall(r"^impl fn tabulate\[.*?^}", chapter, re.M | re.S)
    assert "f: fn(x: s): B\n        failed ⇔ false" in header
    # この例の型は同じ名前で書かれている。外側の契約だけを取り除く。
    signature = header.removesuffix("\n    failed ⇔ false\n")

    def matches(body):
        return body.split(" {\n", 1)[0] == "impl " + signature

    assert matches(impl)
    assert not matches(impl.replace("\n        failed ⇔ false", ""))
    assert not matches(impl.replace("B\n        failed ⇔ false", "B ↓"))
    assert not matches(impl.replace(" {\n", "\n    failed ⇔ false {\n"))
    assert "step: fn(S, keys): S ↓\n): S ↓" in document("12-laws")
    assert "rule: fn(Set[u]): Set[u] ↓): Set[u] ↓" in document("09-fixed-points")
    dec, body = re.findall(r"^((?:impl )?fn dec\(.*?)(?=^\x60{3})", document("13-proofs"), re.M | re.S)
    assert "ℕ ↓" in dec and check_module(dec, body)["dec", ("Positive",)].result == "ℕ"
    try:
        check_module(dec, body.replace("ℕ {", "ℕ ↓ {"))
    except InvalidModule as error:
        assert str(error) == "contract on impl"
    else:
        raise AssertionError("outer guarantee on impl")
    print("tabulate and dec: declarations match, 4 mismatches rejected")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Run without -O so that assertions are checked.")
    declarations()
    substitution()
    finite_calls()
    aggregations()
