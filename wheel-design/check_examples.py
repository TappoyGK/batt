"""wheel 草案 01 の有限例を Python で照合する。標準ライブラリのみを使う。"""

from collections import defaultdict
from itertools import permutations, product


def alive(hp):
    return {p for p in hp if hp[p] > 0}


def check_inputs(hp, hits, target, power):
    if set(target) != hits or set(power) != hits:
        raise ValueError("domain")
    if not set(target.values()).issubset(alive(hp)):
        raise ValueError("membership")
    if any(n < 0 for n in power.values()):
        raise ValueError("power")


def impact(hp, hits, target, power):
    """各被弾者について式をそのまま評価する。"""
    check_inputs(hp, hits, target, power)
    result = hp.copy()
    for p in set(target.values()):
        damage = sum(power[b] for b in hits if target[b] == p)
        result[p] = max(0, hp[p] - damage)
    return result


def grouped(hp, order, target, power):
    """検査済みの入力について各弾を一度ずつ見る。"""
    damage = defaultdict(int)
    for b in order:
        damage[target[b]] += power[b]
    return {p: max(0, n - damage.get(p, 0)) for p, n in hp.items()}


def compare():
    cases = orders = 0
    for x, y in product((0, 1, 5, 10), repeat=2):
        hp = {"a": x, "b": y}
        for size in range(4):
            hits = tuple(range(size))
            for destinations in product(alive(hp), repeat=size):
                target = dict(zip(hits, destinations))
                for values in product((0, 1, 3), repeat=size):
                    power = dict(zip(hits, values))
                    expected = impact(hp, set(hits), target, power)
                    assert expected.keys() == hp.keys()
                    assert all(0 <= n <= hp[p] for p, n in expected.items())
                    assert alive(expected).issubset(alive(hp))
                    for order in permutations(hits):
                        actual = grouped(hp, order, target, power)
                        assert actual == expected, (hp, target, power, order)
                        orders += 1
                    assert hp == {"a": x, "b": y}
                    cases += 1
    assert (cases, orders) == (2572, 13480)
    print(f"impact: {cases} inputs, {orders} ordered evaluations")


def reject(reason, *args):
    try:
        impact(*args)
    except ValueError as exc:
        assert str(exc) == reason
    else:
        raise AssertionError(reason)


def examples():
    hp = {"p": 10}
    power = {1: 3, 2: 3}
    assert impact(hp, {1, 2}, {1: "p", 2: "p"}, power) == {"p": 4}
    assert hp["p"] - sum(set(power.values())) == 7
    assert impact(hp, set(), {}, {}) == hp
    assert impact(hp, {1}, {1: "p"}, {1: 10**100}) == {"p": 0}
    reject("domain", hp, {1}, {}, {1: 1})
    reject("domain", hp, {1}, {1: "p"}, power)
    reject("power", hp, {1}, {1: "p"}, {1: -1})

    before = {"p": 1}
    after = impact(before, {1}, {1: "p"}, {1: 1})
    assert "p" in alive(before) and "p" not in alive(after)
    reject("membership", after, {1}, {1: "p"}, {1: 1})

    values = {"a": 2, "b": 7}
    successor = {"a": "b", "b": "a"}
    for order in permutations(values):
        assert {p: values[successor[p]] for p in order} == {"a": 7, "b": 2}
        overwritten = values.copy()
        for p in order:
            overwritten[p] = overwritten[successor[p]]
        assert len(set(overwritten.values())) == 1

    names = {"decl1": "x", "decl2": "x"}
    assert len(set(names.values())) == 1
    assert len({d for d in names if names[d] == "x"}) == 2
    print("examples: multiplicity, domain, membership, swap, declarations OK")


def valid(players, hp, bullets, owner):
    return (players == set(hp) and bullets == set(owner)
            and set(owner.values()).issubset(players)
            and all(n >= 0 for n in hp.values()))


def check_leave():
    players, hp, bullets = {"a", "b"}, {"a": 1, "b": 0}, {1, 2}
    cases = 0
    for owners in product(players, repeat=2):
        owner = dict(zip((1, 2), owners))
        assert valid(players, hp, bullets, owner)
        for p in players:
            keep = players.difference({p})
            remain = {b for b in bullets if owner[b] in keep}
            new_hp = {q: hp[q] for q in keep}
            new_owner = {b: owner[b] for b in remain}
            assert valid(keep, new_hp, remain, new_owner)
            assert valid(keep, new_hp, bullets, owner) == (p not in owners)
            cases += 1
    print(f"leave: {cases} inputs OK")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Run without -O so that assertions are checked.")
    compare()
    examples()
    check_leave()
