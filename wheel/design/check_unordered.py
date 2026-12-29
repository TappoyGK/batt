"""第3章。有限の添字集合で、対象の選択、各項の計算、集計全体の出口を照合する。"""
from itertools import permutations, product
import re

from check_callback_contracts import LOOP, TRAP
from check_modules import check_module
from check_review import document
from check_transactions import Store, fail, normal


def same_failure():
    # 全失敗が fail 0 でも、最初に値を得られなかったところで止めるとどうなるか。
    def serial(order):
        total = 0
        for event in order:
            if event in (TRAP, LOOP) or event.failed:
                return event
            total += event.values[0]
        return normal(total)

    stable = varied = 0
    for events in product((normal(0), normal(1), fail(0), TRAP, LOOP), repeat=3):
        if fail(0) not in events:
            continue
        observed = {serial(order) for order in permutations(events)}
        assert observed == {fail(0)} | ({TRAP, LOOP} & set(events))
        if len(observed) == 1:
            stable += 1
        else:
            varied += 1
    assert (stable, varied) == (19, 42)
    print(f"same fail 0: {stable} stable, {varied} order-dependent")


def total_in_tx():
    header, impl = re.findall(r"^((?:impl )?fn total\(.*?)(?=^\x60{3})",
                              document("03-higher-order"), re.M | re.S)
    signature, = check_module(header, impl).values()
    assert signature.inputs == ("Set[ℕ]", "ℕ ⇀ ℕ")
    assert signature.result == "Result[ℕ, Set[ℕ]]"
    assert "failed ⇔ ¬(keys ⊆ dom(amounts))" in header
    assert "else fail Err(keys ∖ dom(amounts))" in impl

    checked = rejected = 0
    for entries in product((None, 0, 1), repeat=3):
        amounts = {k: v for k, v in enumerate(entries) if v is not None}
        for n in range(4):
            for order in permutations(range(3), n):
                db = Store(0)
                keys = frozenset(order)

                def total():
                    if keys <= amounts.keys():
                        return normal(("Ok", sum(amounts[k] for k in order)))
                    return fail(("Err", keys.difference(amounts)))

                def body():
                    db.work = 1
                    result = db.call(total)
                    db.work = 2
                    return result

                actual = db.tx(body)
                missing = frozenset(k for k in keys if entries[k] is None)
                if missing:
                    assert actual == fail(("Err", missing))
                    assert db.visible == 0 and db.publications == []
                    rejected += 1
                else:
                    assert actual == normal(("Ok", sum(entries[k] for k in keys)))
                    assert db.visible == 2 and db.publications == [2]
                checked += 1
    # キーを 0〜3 件選ぶとき、全件があるのは順に 27、54、72、48 通り。
    assert (checked, rejected) == (432, 231)
    print(f"total: signatures match, {checked} inputs and orders, {rejected} rollbacks")


def stage(order, expression):
    # 各計算は k 回の準備を経て値を渡すか違反に至るか、同じ状態で循環する。
    remaining = {k: k for k in order}
    values = {}
    while remaining:
        before = remaining.copy()
        for k in tuple(remaining):
            if remaining[k]:
                remaining[k] -= 1
                continue
            event = expression(k)
            if event == TRAP:
                return TRAP
            if event != LOOP:
                values[k] = event
                del remaining[k]
        # この有限モデルでだけ使う循環判定。処理系が停止を予測する必要はない。
        if remaining == before:
            return LOOP
    return values


def filtered(order, predicates, terms):
    selected = stage(order, predicates.__getitem__)
    if selected in (TRAP, LOOP):
        return selected
    keys = tuple(k for k in order if selected[k])

    def read(k):
        assert predicates[k] is True
        return terms[k]

    values = stage(keys, read)
    if values in (TRAP, LOOP):
        return values
    return sum(values.values())


def expected(predicates, terms):
    # 一項ずつ進めず、各段階で必要な結果の集合から判定する。
    selected = [t for p, t in zip(predicates, terms, strict=True) if p is True]
    for phase in (predicates, selected):
        if TRAP in phase:
            return TRAP
        if LOOP in phase:
            return LOOP
    return sum(selected)


def sums():
    checked = 0
    for n in range(4):
        for predicates in product((True, False, TRAP, LOOP), repeat=n):
            for terms in product((0, 1, TRAP, LOOP), repeat=n):
                result = expected(predicates, terms)
                for order in permutations(range(n)):
                    assert filtered(order, predicates, terms) == result
                    checked += 1
    assert checked == 25105
    assert filtered((0, 1), (True, False), (1, TRAP)) == 1
    assert filtered((0, 1), (True, LOOP), (TRAP, 1)) == LOOP
    assert filtered((0, 1), (True, True), (LOOP, TRAP)) == TRAP
    print(f"filtered sum: {checked} inputs and orders")


def updates():
    hp = {0: 2, 1: 7}

    def update(order, next_key):
        if not set(order) <= hp.keys():
            return TRAP

        def read(k):
            return hp.get(next_key[k], TRAP)

        values = stage(order, read)
        if values == TRAP:
            return TRAP
        return hp | values

    for order in permutations(hp):
        assert update(order, (1, 0)) == {0: 7, 1: 2}
        assert update(order, (1, 2)) == TRAP
    assert update((0,), (1, 2)) == {0: 7, 1: 7}
    assert update((), ()) == hp
    assert update((2,), ()) == TRAP  # 対象外のキーを検出して右辺に進まない。
    assert hp == {0: 2, 1: 7}
    print("with: pre-state, subset check, unselected keys, invalid right-hand side")


def sequence_updates():
    assert "v with { data[i ∈ indices(v.data)] ≔ v.data[1 − i] }" in document("spec/07-evaluation")

    def replace(xs, order, rhs):
        if any(i not in range(len(xs)) for i in order):
            return TRAP
        changed = stage(order, lambda i: rhs(xs, i))
        if changed in (TRAP, LOOP):
            return changed
        return tuple(changed.get(i, x) for i, x in enumerate(xs))

    for xs in ((2, 7), tuple("車輪"), tuple("A😀")):
        for order in permutations(range(2)):
            assert replace(xs, order, lambda old, i: old[1 - i]) == xs[::-1]
        assert replace(xs, (0,), lambda old, i: old[1]) == (xs[1], xs[1])
        for invalid in ((-1,), (0, 2), (2, 0)):
            assert replace(xs, invalid, lambda old, i: 1 / 0) == TRAP
        assert replace(xs, (), lambda old, i: 1 / 0) == xs
    print("with: fixed sequence length, scalar positions and invalid targets before RHS")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Run without -O so that assertions are checked.")
    same_failure()
    total_in_tx()
    sums()
    updates()
    sequence_updates()
