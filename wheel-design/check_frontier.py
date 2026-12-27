"""第9章。検査済みの集合式を初期集合と一要素ごとの式に分け、探索と基準を照合する。"""

from collections import Counter
from itertools import product

from check_fixed_points import explore, graphs, least, reachable, reference, subsets
from check_growth import monotone_rules
from check_review import document


# 型と束縛の確定後の式。定数は評価済みの集合、写像は呼び出し中に変わらない。
KNOWN, ONE = "known", "{x}"
EMPTY = frozenset()


class Rows:
    """行を読む回数と、実際に列挙した行き先の数を別々に数える。"""

    def __init__(self, rows):
        self.rows = rows
        self.reads = Counter()
        self.visits = 0

    def __getitem__(self, key):
        self.reads[key] += 1
        for value in self.rows[key]:
            self.visits += 1
            yield value


def split(expr):
    """値を計算せずに二つの式を作る。None は変換の根拠が足りない場合。"""
    if expr == KNOWN:
        return EMPTY, ONE
    if isinstance(expr, frozenset):
        return expr, EMPTY
    if not isinstance(expr, tuple) or len(expr) != 3:
        return None
    op, a, b = expr
    if op == "∩" and isinstance(a, frozenset):
        a, b = b, a
    if op in ("∩", "∖") and isinstance(b, frozenset):
        parts = split(a)
        if parts is not None:
            seed, one = parts
            return (op, seed, b), (op, one, b)
    if op == "⋃" and isinstance(b, Rows):
        parts = split(a)
        if parts is not None:
            seed, one = parts
            return image(seed, b), image(one, b)
    if op == "∪":
        left, right = split(a), split(b)
        if left is not None and right is not None:
            return union(left[0], right[0]), union(left[1], right[1])
    return None


def union(a, b):
    if a == EMPTY:
        return b
    if b == EMPTY:
        return a
    return ("∪", a, b)


def image(keys, rows):
    if keys == EMPTY:
        return EMPTY
    if keys == ONE:
        return ("row", rows)
    return ("⋃", keys, rows)


def evaluate(expr, known=None, x=None):
    if isinstance(expr, frozenset):
        return expr
    if expr == KNOWN:
        assert known is not None
        return known
    if expr == ONE:
        assert x is not None
        return frozenset([x])
    if expr[0] == "row":
        return frozenset(expr[1][x])
    op, left, right = expr
    a = evaluate(left, known, x)
    if op == "⋃":
        return frozenset(y for i in a for y in right[i])
    b = evaluate(right, known, x)
    if op == "∪":
        return a | b
    if op == "∩":
        return a & b
    if op == "∖":
        return a - b
    raise ValueError(op)


def run(plan):
    seed, one = plan
    # 一行で済む場合はそのまま列挙する。全節点の行を前もって作らない。
    if isinstance(one, tuple) and one[0] == "row":
        return explore(evaluate(seed), one[1].__getitem__)
    return explore(evaluate(seed), lambda x: evaluate(one, x=x))


def reach_plan(roots, edges):
    plan = split(("∪", roots, ("⋃", KNOWN, edges)))
    assert plan == (roots, ("row", edges))
    return plan


def expressions():
    assert "roots ∪ ⋃(x ∈ known) edges[x]" in document("09-fixed-points")
    u = frozenset("ab")
    sets = tuple(subsets(u))
    count = 0
    for graph, roots, mask in product(graphs(u), sets, sets):
        edges = Rows(graph)
        paths = ("⋃", KNOWN, edges)
        base = ("∪", roots, paths)
        forms = [KNOWN, roots, base, ("∩", mask, base), ("∖", base, mask),
                 ("∪", base, ("∩", KNOWN, mask)), ("⋃", base, edges),
                 ("∪", roots, ("⋃", ("∖", KNOWN, mask), edges))]
        for expr in forms:
            seed, one = split(expr)
            table = {s: evaluate(expr, s) for s in sets}
            for s in sets:
                assert table[s] == evaluate(seed).union(*(evaluate(one, x=x) for x in s))
            assert run((seed, one)) == reference(u, table.__getitem__)
            count += 1

    # 両辺が変化する共通部分、変化する右辺、添字以外にも known を読む本体。
    paths = ("⋃", KNOWN, Rows({"a": {"b"}, "b": set()}))
    both = ("∩", KNOWN, paths)
    assert split(both) is None
    assert evaluate(both, u) == {"b"}
    assert all(not evaluate(both, {x}) for x in u)
    assert split(("∖", u, KNOWN)) is None
    assert split(("⋃", KNOWN, ("∩", KNOWN, u))) is None
    assert split(("user_union", KNOWN, u)) is None
    assert split(("∪", u, ("opaque", KNOWN))) is None
    assert count == 2048
    print(f"split: {count} expressions, all inputs and least results agree")


def check_orders(graph, roots, expected):
    # 小さい入力に限り、未処理からの選択を全通り試して各段の条件を調べる。
    def visit(done, seen):
        assert done <= seen <= expected
        assert seen == roots | {y for x in done for y in graph[x]}
        if done == seen:
            assert seen == expected
            return 1
        return sum(visit(done | {x}, seen | graph[x]) for x in seen - done)

    return visit(EMPTY, roots)


def check_graphs():
    checked = orders = 0
    for n in range(4):
        u = frozenset(range(n))
        for graph, roots in product(graphs(u), subsets(u)):
            expected = reference(u, lambda s: roots | {y for x in s for y in graph[x]})
            orders += check_orders(graph, roots, expected)
            before, after = Rows(graph), Rows(graph)
            plan = reach_plan(roots, after)
            assert not after.reads
            assert reachable(u, before, roots) == run(plan) == expected
            assert after.reads == Counter(expected)
            assert after.visits == sum(len(graph[x]) for x in expected) <= before.visits
            checked += 1
    assert (checked, orders) == (4165, 10197)
    print(f"reachability: {checked} graphs with roots, {orders} orders, one read per reached row")


def union_law():
    checked = additive = wrong = 0
    for n in range(4):
        u = frozenset(range(n))
        sets = list(subsets(u))
        for rule in monotone_rules(sets):
            preserves = all(rule[s | t] == rule[s] | rule[t] for s in sets for t in sets)

            def one(x):
                return rule[frozenset([x])]

            seed = rule[EMPTY]
            assert preserves == all(rule[s] == seed.union(*map(one, s)) for s in sets)
            agrees = explore(seed, one) == reference(u, rule.__getitem__)
            if preserves:
                assert agrees
            checked += 1
            additive += preserves
            wrong += not agrees

    # 鉱石から燃料を作り、鉱石と燃料から金属を作る。単調でも一要素ずつでは足りない。
    items = frozenset(["ore", "fuel", "metal"])

    def make(s):
        return {"ore"} | ({"fuel"} if "ore" in s else set()) | (
            {"metal"} if {"ore", "fuel"} <= s else set())

    assert make({"ore", "fuel"}) != make({"ore"}) | make({"fuel"})
    assert least(items, make) == items
    assert explore(make(set()), lambda x: make({x})) == {"ore", "fuel"}
    assert (checked, additive, wrong) == (8040, 758, 165)
    print(f"union law: {additive}/{checked} monotone rules, {wrong} wrong if applied unconditionally")


def checked_closure(roots, edges):
    # 入力の型と pre を実行時に調べる場合。探索は検査が終わった後に行う。
    if not roots <= edges.rows.keys():
        raise ValueError("root outside domain")
    if any(y not in edges.rows for x in edges.rows for y in edges[x]):
        raise ValueError("edge outside domain")
    return run(reach_plan(roots, edges))


def check_precondition():
    roots = frozenset(["main"])
    rows = {"main": EMPTY, "unused": {"missing"}}
    # 到達する行しか読まない本体だけなら違反が隠れる。
    assert run(reach_plan(roots, Rows(rows))) == roots
    try:
        checked_closure(roots, Rows(rows))
    except ValueError as error:
        assert str(error) == "edge outside domain"
    else:
        raise AssertionError("unreachable invalid row was missed")


def measure():
    n = 1024
    u = frozenset(range(n))
    start = frozenset([0])
    chain = {x: frozenset([x + 1]) if x + 1 < n else EMPTY for x in u}
    star = {x: u - start if x == 0 else EMPTY for x in u}
    isolated = {x: frozenset([x]) if x else EMPTY for x in u}
    for name, graph, roots, expected in [
        ("chain", chain, start, (524800, 1024, 524799, 1023)),
        ("star", star, start, (1025, 1024, 2046, 1023)),
        ("all roots", chain, u, (1024, 1024, 1023, 1023)),
        ("isolated", isolated, start, (1, 1, 0, 0)),
    ]:
        before, after = Rows(graph), Rows(graph)
        old = reachable(u, before, roots)
        assert run(reach_plan(roots, after)) == old
        assert after.reads == Counter(old)
        counts = sum(before.reads.values()), sum(after.reads.values()), before.visits, after.visits
        assert counts == expected
        checked = Rows(graph)
        assert checked_closure(roots, checked) == old
        assert checked.reads == Counter(graph.keys()) + after.reads
        assert checked.visits == 1023 + after.visits
        print(f"{name}: rows {counts[0]}/{counts[1]}, edges {counts[2]}/{counts[3]}, "
              f"including precondition {checked.visits}")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Run without -O so that assertions are checked.")
    expressions()
    check_graphs()
    union_law()
    check_precondition()
    measure()
