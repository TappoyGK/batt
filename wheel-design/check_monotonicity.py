"""第9章。型と束縛を確認した後の式について、包含の向きを有限表と照合する。"""

from functools import cache
from itertools import product
import operator

from check_fixed_points import subsets
from check_review import document


# 各葉は二つの入力の間での関係を表す。別々の FIXED が同じ値とは限らない。
KNOWN, FIXED, UNKNOWN = "known", "fixed", "unknown"


POINTWISE = {"∪": operator.or_, "∩": operator.and_, "∖": lambda a, b: a and not b}


@cache
def membership(expr):
    """新たに加わる一要素について、所属の変化を下から集める。"""
    if expr == KNOWN:
        return {(False, True)}
    if expr == FIXED:
        return {(False, False), (True, True)}
    if not isinstance(expr, tuple) or expr[0] not in POINTWISE:
        return None
    op, a, b = expr
    left, right = membership(a), membership(b)
    if left is None or right is None:
        return None
    combine = POINTWISE[op]
    return {(combine(x, y), combine(xx, yy))
            for (x, xx), (y, yy) in product(left, right)}


def proves(expr, forward, *, refine=True):
    """集合の包含または条件の含意を、指定した向きに示せるか。"""
    if expr == KNOWN:
        return forward
    if expr == FIXED:
        return True
    if expr == UNKNOWN:
        return False
    if refine:
        changes = membership(expr)
        if changes is not None:
            forbidden = (True, False) if forward else (False, True)
            return forbidden not in changes

    def need(term, direction=forward):
        return proves(term, direction, refine=refine)

    op, *args = expr
    if op == "¬":
        return need(args[0], not forward)
    if op == "∈":
        x, a = args
        return x == FIXED and need(a)
    if op == "select":
        a, predicate, value = args
        return value == FIXED and need(a) and need(predicate)
    if op == "⋂":
        a, body, nonempty = args
        return nonempty and need(a, not forward) and need(body)
    a, b = args
    if op in ("∪", "∩", "∧", "∨", "⋃"):
        return need(a) and need(b)
    if op == "∖":
        return need(a) and need(b, not forward)
    if op == "⊆":
        return need(a, not forward) and need(b)
    raise ValueError(op)


U = frozenset("ab")
SETS = tuple(subsets(U))
PAIRS = [(s, t) for s in SETS for t in SETS if s <= t]
FORWARD, REVERSE, BOTH, NEITHER = (True, False), (False, True), (True, True), (False, False)


def directions(expr):
    return proves(expr, True), proves(expr, False)


def check(expr, table):
    # 集合の <= は包含、真偽値の <= は含意。式の検査には表を渡さない。
    actual = (all(table[s] <= table[t] for s, t in PAIRS),
              all(table[t] <= table[s] for s, t in PAIRS))
    derived = directions(expr)
    assert all(not d or a for d, a in zip(derived, actual)), (expr, table)
    return derived, actual


def binary(ops, leaves):
    for (symbol, op), (left, a), (right, b) in product(ops, leaves, leaves):
        yield (symbol, left, right), {s: op(a[s], b[s]) for s in SETS}


def expressions():
    atoms = [(KNOWN, {s: s for s in SETS})]
    atoms.extend((FIXED, {s: c for s in SETS}) for c in SETS)
    ops = [("∪", operator.or_), ("∩", operator.and_), ("∖", operator.sub)]
    children = atoms + list(binary(ops, atoms))
    shapes = {}
    count = 0
    for expr, table in binary(ops, children):
        derived, actual = check(expr, table)
        count += 1
        # 各 FIXED の場所に独立に全4通りを代入した結果を、一つの形にまとめる。
        shapes[expr] = shapes.get(expr, True) and actual[0]
        for direction, result in zip((True, False), derived):
            assert not proves(expr, direction, refine=False) or result
    assert directions(("∖", KNOWN, FIXED)) == FORWARD
    assert directions(("∖", FIXED, ("∖", FIXED, KNOWN))) == FORWARD
    assert check(("∖", KNOWN, KNOWN), {s: s - s for s in SETS}) == (BOTH, BOTH)
    assert directions(("∪", KNOWN, ("∖", FIXED, KNOWN))) == FORWARD
    assert directions(("∪", KNOWN, UNKNOWN)) == NEITHER
    assert directions(("⋃", FIXED, ("∖", KNOWN, KNOWN))) == BOTH
    same = ("∖", FIXED, ("∪", FIXED, KNOWN))
    for b in SETS:
        assert check(same, {s: b - (b | s) for s in SETS}) == (REVERSE, BOTH)
    assert len(PAIRS) == 9 and len(shapes) == 588 and count == 19200
    basic = sum(proves(e, True, refine=False) for e in shapes)
    refined = sum(proves(e, True) for e in shapes)
    assert (basic, refined) == (348, 496)
    assert all(proves(e, True) == expected for e, expected in shapes.items())
    print(f"集合式 {count} 件、形 {len(shapes)} 通り、全代入で単調 {sum(shapes.values())} 通り、"
          f"向きのみ {basic} 通り、所属も使うと {refined} 通り")

    tests = list(binary([("⊆", operator.le)], atoms))
    tests.extend((("∈", FIXED, e), {s: x in a[s] for s in SETS})
                 for x, (e, a) in product(U, atoms))
    predicates = tests + [(("¬", e), {s: not p[s] for s in SETS}) for e, p in tests]
    predicates += list(binary([("∧", operator.and_), ("∨", operator.or_)], tests))
    for expr, table in predicates:
        check(expr, table)
    assert directions(("⊆", KNOWN, FIXED)) == REVERSE
    assert directions(("¬", ("∈", FIXED, KNOWN))) == REVERSE
    assert directions(("∈", UNKNOWN, KNOWN)) == NEITHER
    print(f"条件式 {len(predicates)} 件")


def indexed(chapter):
    assert "roots ∪ ⋃(x ∈ known) edges[x]" in chapter
    assert "known ∪ ⋃(x ∈ u ∖ known) edges[x]" in chapter
    closure = ("∪", FIXED, ("⋃", KNOWN, FIXED))
    bad = ("∪", KNOWN, ("⋃", ("∖", FIXED, KNOWN), FIXED))
    common = ("⋂", ("∪", FIXED, KNOWN), FIXED, True)
    growing = ("⋂", ("∪", FIXED, ("∖", FIXED, KNOWN)), ("∪", FIXED, KNOWN), True)
    assert directions(closure) == directions(growing) == FORWARD
    assert directions(common) == REVERSE
    assert directions(("⋂", FIXED, FIXED, False)) == NEITHER
    assert directions(("⋃", FIXED, ("∖", FIXED, KNOWN))) == REVERSE
    graphs = intersections = violations = 0
    for rows in product(SETS, repeat=len(U)):
        edges = dict(zip(sorted(U), rows))
        table = {s: s | frozenset(y for x in U - s for y in edges[x]) for s in SETS}
        derived, actual = check(bad, table)
        assert derived == NEITHER and all(s <= table[s] for s in SETS)
        violations += not actual[0]
        if edges == {"a": {"b"}, "b": set()}:
            assert table[frozenset()] == {"b"} and table[frozenset("a")] == {"a"}
        for roots in SETS:
            check(closure, {s: roots | frozenset(y for x in s for y in edges[x]) for s in SETS})
            graphs += 1
            if roots:
                check(common, {s: frozenset.intersection(*(edges[x] for x in roots | s))
                               for s in SETS})
                check(growing, {s: frozenset.intersection(*(edges[x] | s for x in roots | (U - s)))
                                for s in SETS})
                intersections += 2
    print(f"到達可能性 {graphs} 件、共通部分 {intersections} 件、入力を残す規則の反例 {violations} 写像")


def recipes(chapter):
    assert "supplies ∪ { r.output | r ∈ recipes ∧ r.needs ⊆ known }" in chapter
    enabled = ("⊆", FIXED, KNOWN)
    makeable = ("∪", FIXED, ("select", FIXED, enabled, FIXED))
    assert directions(makeable) == FORWARD
    assert directions(("select", KNOWN, FIXED, UNKNOWN)) == NEITHER
    assert directions(("select", KNOWN, ("¬", enabled), FIXED)) == NEITHER
    count = 0
    for rules, supplies in product(subsets(product(SETS, U)), SETS):
        check(makeable, {s: supplies | frozenset(out for needs, out in rules if needs <= s)
                         for s in SETS})
        count += 1
    print(f"レシピと初期所持品 {count} 件")


if __name__ == "__main__":
    chapter = document("09-fixed-points")
    expressions()
    indexed(chapter)
    recipes(chapter)
