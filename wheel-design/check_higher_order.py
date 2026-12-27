"""wheel 草案 03 の有限例。実装の集合を列挙して契約の含意と照合する。"""

from itertools import combinations, permutations, product

from check_functions import Player, issue, partial_maps


def subsets(items):
    items = tuple(items)
    for n in range(len(items) + 1):
        for group in combinations(items, n):
            yield frozenset(group)


# 2 個の入力値について許す出力を列挙する。空行は呼べない入力を表す。
# 実装が返す None はその入力に対応しないことを表す。
VALUES = (0, 1)
ROWS = tuple(product(subsets(VALUES), repeat=2))
BUDGETS = tuple(subsets(("Clock", "fresh Player")))
BODIES = tuple(product((None, *VALUES), repeat=2))


def conforms(body, rows):
    return all(not rows[x] or body[x] in rows[x] for x in VALUES)


def can_pass(candidate, required):
    outputs, effects = candidate
    promises, allowed = required
    return effects <= allowed and all(
        not promises[x] or (outputs[x] and outputs[x] <= promises[x])
        for x in VALUES
    )


def check_substitution():
    contracts = tuple(product(ROWS, BUDGETS))
    models = {
        contract: {(body, effects) for body in BODIES for effects in BUDGETS
                   if conforms(body, contract[0]) and effects <= contract[1]}
        for contract in contracts
    }
    accepted = 0
    for f, r in product(contracts, repeat=2):
        # 代入できるのは f の全実装が r を満たすとき。
        allowed = can_pass(f, r)
        assert allowed == (models[f] <= models[r]), (f, r)
        accepted += int(allowed)
    assert accepted == 729
    print("substitution:", len(contracts)**2, "pairs,", accepted, "accepted")


def check_composition():
    # 中間値が一つでも g の定義域外なら全実装に対する保証を出せない。
    bodies = {r: [f for f in BODIES if conforms(f, r)] for r in ROWS}
    cases = 0
    for first, second in product(ROWS, repeat=2):
        for x in VALUES:
            middle = first[x]
            if middle and all(second[y] for y in middle):
                inferred = set().union(*(second[y] for y in middle))
            else:
                inferred = set()
            observed = {None if f[x] is None else g[f[x]]
                        for f in bodies[first] for g in bodies[second]}
            guaranteed = set() if None in observed else observed
            assert inferred == guaranteed, (first, second, x)
            cases += 1
    assert cases == 512
    print("composition:", cases, "contract/input combinations")


def damage(w, targets, after):
    assert all(w[p] > 0 for p in targets)
    r = w.copy()
    for p in targets:
        n = after(p)
        if not (0 <= n < w[p]):
            raise ValueError("result")
        r[p] = n
    return r


def check_damage():
    players = (Player(), Player(), Player())
    count = allowed = 0
    for w in partial_maps(players, (0, 1, 2, 3)):
        before = w.copy()
        alive = {p for p in w if w[p] > 0}
        strong = {p for p in w if w[p] >= 2}

        def two(p):
            if w[p] < 2:
                raise ValueError("domain")
            return w[p] - 2

        for targets in subsets(alive):
            calls = []

            def capped(p):
                calls.append(p)
                return max(0, w[p] - 2)

            result = damage(w, targets, capped)
            assert set(calls) == targets and len(calls) == len(targets)
            assert result == {p: max(0, n - 2) if p in targets else n
                              for p, n in before.items()}
            count += 1
            # 全員が呼べるかを実際の引数で照合する。試し呼びはこのモデル限定。
            try:
                exact = damage(w, targets, two)
            except ValueError as exc:
                assert str(exc) == "domain" and not targets <= strong
            else:
                assert targets <= strong and exact == result
                allowed += 1
            assert w == before
    assert (count, allowed) == (512, 343)

    # どちらの状態でも p は生存している。古い状態を捕捉すると出力条件が破れる。
    p = players[0]
    old = {p: 3}

    def old_one(q):
        return old[q] - 1

    current = damage(old, {p}, old_one)
    assert current == {p: 2}
    try:
        damage(current, {p}, old_one)
    except ValueError as exc:
        assert str(exc) == "result"
    else:
        raise AssertionError("old closure accepted")
    assert damage(current, {p}, lambda q: current[q] - 1) == {p: 1}
    print("damage:", count, "world/target pairs,", allowed, "allow subtracting 2")


def check_groups():
    inputs = orders = 0
    for key in partial_maps(("a", "b", "c", "d"), ("x", "y", "z")):
        specified = {k: {x for x in key if key[x] == k} for k in set(key.values())}
        inputs += 1
        for order in permutations(key):
            result = {}
            for x in order:
                result.setdefault(key[x], set()).add(x)
            assert result == specified
            assert set().union(*result.values()) == set(key)
            assert sum(map(len, result.values())) == len(key)
            orders += 1
    assert (inputs, orders) == (256, 2713)
    print("groups:", inputs, "maps,", orders, "orders")


def check_traversal():
    cases = 0
    for size in range(5):
        for values in product((1, 2, 3), repeat=size):
            log = []

            def generate(n):
                event = issue(n)
                log.append((n, event.player))
                return event

            assert not log
            events = list(map(generate, values))
            assert [n for n, _ in log] == list(values)
            assert [e.hp for e in events] == list(values)
            assert [e.player for e in events] == [p for _, p in log]
            assert len({e.player for e in events}) == size
            cases += 1
    assert cases == 121
    print("traverse:", cases, "sequences with ordered issuance")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Run without -O so that assertions are checked.")
    check_substitution()
    check_composition()
    check_damage()
    check_groups()
    check_traversal()
