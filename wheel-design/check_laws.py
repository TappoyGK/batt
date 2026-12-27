"""wheel 草案 12。契約で要求する等式と、規則の適用順に依存しないことを照合する。"""

from itertools import combinations, permutations, product

from check_operators import Advance, Damage, Health, Spot, append, combine, hurt, measure, move


def run(order, state, step):
    for key in order:
        state = step(state, key)
    return state


def outcomes(keys, state, step):
    # 草案の基準となる式。集合の走査順を観測せず、可能な結果を全部返す。
    if not keys:
        return {state}
    return set().union(*(outcomes(keys - {k}, step(state, k), step) for k in keys))


def commute_at(step, s, a, b):
    return step(step(s, a), b) == step(step(s, b), a)


def commutes(states, keys, step):
    return all(commute_at(step, s, a, b) for s in states for a, b in combinations(keys, 2))


def associative_at(join, a, b, c):
    return join(join(a, b), c) == join(a, join(b, c))


def compatible_at(apply, join, s, a, b):
    return apply(apply(s, a), b) == apply(s, join(a, b))


def check_updates():
    # 状態 3 個の間の全域関数は 27 通り。同じ動作でもキーは別々に保つ。
    states = range(3)
    keys = frozenset(range(3))
    actions = tuple(product(states, repeat=3))
    orders = tuple(permutations(keys))
    proved = unique_extra = multiple = false_accepts = 0
    for table in product(actions, repeat=3):
        def step(s, k):
            return table[k][s]

        valid = commutes(states, keys, step)
        for start in states:
            results = outcomes(keys, start, step)
            assert results == {run(order, start, step) for order in orders}
            if valid:
                assert results == {run(keys, start, step)}
                proved += 1
            elif len(results) == 1:
                unique_extra += 1
            else:
                multiple += 1
                if commutes([start], keys, step):
                    false_accepts += 1
    assert (proved, unique_extra, multiple, false_accepts) == (1719, 5292, 52038, 738)
    print("updates:", proved, "proved,", unique_extra, "other unique,", multiple,
          "ambiguous,", false_accepts, "false accepts if only the initial state is checked")


def check_counterexample():
    def step(s, k):
        return s * s + 1 if k == "b" else s + 1

    keys = frozenset("abc")
    assert outcomes(frozenset(), 0, step) == {0}
    assert outcomes(frozenset("ab"), 0, step) == {2}
    assert commutes([0], keys, step)
    assert not commute_at(step, 1, "a", "b")
    assert run("bac", 0, step) == 3 and run("acb", 0, step) == 5
    assert outcomes(keys, 0, step) == {3, 5}
    print("initial state counterexample: two keys give {2}, three keys give {3, 5}")


def grouped_results(xs, join):
    # 葉を並べ替えず、空でない列のすべての二分木で演算した結果。
    if len(xs) == 1:
        return {xs[0]}
    return {join(l, r) for i in range(1, len(xs))
            for l in grouped_results(xs[:i], join)
            for r in grouped_results(xs[i:], join)}


def check_joins():
    domain = range(3)
    tested = monoids = commutative = sequences = 0
    for table in product(domain, repeat=9):
        def join(a, b):
            return table[3 * a + b]

        tested += 1
        units = [e for e in domain if all(join(e, x) == join(x, e) == x for x in domain)]
        if not units or not all(associative_at(join, *t) for t in product(domain, repeat=3)):
            continue
        assert len(units) == 1
        monoids += 1
        swaps = all(join(a, b) == join(b, a) for a, b in combinations(domain, 2))
        commutative += swaps
        for n in range(5):
            for xs in product(domain, repeat=n):
                left = run(xs, units[0], join)
                if xs:
                    assert grouped_results(xs, join) == {left}
                else:
                    assert left == units[0]
                if swaps:
                    assert all(run(order, units[0], join) == left for order in permutations(xs))
                sequences += 1
    assert (tested, monoids, commutative, sequences) == (19683, 33, 27, 3993)
    print("joins:", tested, "tables,", monoids, "monoids,", commutative,
          "commutative,", sequences, "sequences OK")


def check_armor():
    def effective(d):
        return Damage(max(0, d.points - 1))

    def armored(h, d):
        return hurt(h, effective(d))

    hp = tuple(Health(x) for x in range(11))
    shots = tuple(Damage(x) for x in range(5))
    incompatible = 0
    for h, a, b in product(hp, shots, shots):
        assert commute_at(hurt, h, a, b) and commute_at(armored, h, a, b)
        assert compatible_at(hurt, combine, h, a, b)
        if not compatible_at(armored, combine, h, a, b):
            incompatible += 1
        assert armored(armored(h, a), b) == hurt(h, combine(effective(a), effective(b)))

    # 実際に命中した弾をキーにする。威力が等しくても一発にはならない。
    power = {"a": Damage(3), "b": Damage(3)}
    keys = frozenset(power)
    start = Health(10)
    assert outcomes(keys, start, lambda s, k: hurt(s, power[k])) == {Health(4)}
    assert outcomes(keys, start, lambda s, k: armored(s, power[k])) == {Health(6)}
    assert armored(start, combine(*power.values())) == Health(5)
    assert incompatible == 112
    print("armor: 275 triples commute,", incompatible, "fail if raw damage is combined")


def check_positions():
    z = Advance(0, 0)
    fragments = ("", "a", "日本", "\n", "あ\n", "\nい", "a\r\nb\nc")
    ds = tuple(map(measure, fragments))
    for d in ds:
        assert append(z, d) == append(d, z) == d
    for a, b, c in product(ds, repeat=3):
        assert associative_at(append, a, b, c)
    start = Spot(1, 1)
    for a, b in product(ds, repeat=2):
        assert compatible_at(move, append, start, a, b)
    x, y = measure("あ\n"), measure("い")
    assert append(x, y) != append(y, x)
    assert run((x, y), start, move) == Spot(2, 2)
    assert run((y, x), start, move) == Spot(2, 1)
    assert outcomes(frozenset((x, y)), start, move) == {Spot(2, 1), Spot(2, 2)}
    print("positions: 343 triples associate, 49 pairs compose, swapping can change the result")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Run without -O so that assertions are checked.")
    check_updates()
    check_counterexample()
    check_joins()
    check_armor()
    check_positions()
