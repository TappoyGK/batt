"""第9章。型と束縛を確認した後の式について、包含の向きを有限表と照合する。"""

import argparse
from functools import cache
from itertools import product
import operator
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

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
    if op in ("∃", "∀"):
        domain, predicate = args
        return need(domain, forward if op == "∃" else not forward) and need(predicate)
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


def subset_witness(left, right, given=()):
    """第13章。各葉を束縛で区別した集合式で、一つの要素の所属を比較する。"""
    names = set()

    def atoms(expr):
        if isinstance(expr, tuple):
            op, a, b = expr
            assert op in POINTWISE
            atoms(a)
            atoms(b)
        elif expr != "∅":
            names.add(expr)

    def member(expr):
        if expr == "∅":
            return False
        if not isinstance(expr, tuple):
            return flags[expr]
        op, a, b = expr
        return POINTWISE[op](member(a), member(b))

    for a, b in (*given, (left, right)):
        atoms(a)
        atoms(b)
    ordered = sorted(names)
    for values in product((False, True), repeat=len(ordered)):
        flags = dict(zip(ordered, values))
        if all(not member(a) or member(b) for a, b in given):
            if member(left) and not member(right):
                return flags
    return None


def shared_sets(shapes):
    # 今度は FIXED の全出現を同じ一つの集合 b に束縛する。
    def bind(expr, source):
        if expr == KNOWN:
            return source
        if expr == FIXED:
            return "b"
        op, a, b = expr
        return op, bind(a, source), bind(b, source)

    def evaluate(expr, source, fixed):
        if expr == KNOWN:
            return source
        if expr == FIXED:
            return fixed
        op, a, b = expr
        combine = {"∪": operator.or_, "∩": operator.and_, "∖": operator.sub}[op]
        return combine(evaluate(a, source, fixed), evaluate(b, source, fixed))

    count = 0
    for expr in shapes:
        left, right = bind(expr, "s"), bind(expr, "t")
        witness = subset_witness(left, right, (("s", "t"),))
        valid = all(evaluate(expr, s, b) <= evaluate(expr, t, b)
                    for (s, t), b in product(PAIRS, SETS))
        assert valid == (witness is None)
        if not valid:
            # この例では {a} と空集合を自由に入力できるので、違反を再現できる。
            def concrete(name):
                return frozenset("a") if witness.get(name) else frozenset()

            s, t, b = map(concrete, ("s", "t", "b"))
            assert s <= t and not evaluate(expr, s, b) <= evaluate(expr, t, b)
        count += valid
    repeated = ("∖", "b", ("∪", "b", "known"))
    distinct = ("∖", "b", ("∪", "c", "known"))
    assert subset_witness(repeated, "∅") is None
    assert subset_witness(distinct, "∅") == {"b": True, "c": False, "known": False}
    assert subset_witness(distinct, "∅", (("b", "c"),)) is None
    assert subset_witness(("∩", "players", "alive"), "alive") is None
    assert subset_witness("alive", ("∩", "players", "alive"), (("alive", "players"),)) is None
    assert count == 537
    print(f"同じ固定集合を共有する {len(shapes)} 式、単調 {count}、反例 {len(shapes) - count}")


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
    # 出現を区別する簡略な検査だけでは、同じ b の二つの出現を結び付けられない。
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

    shared_sets(shapes)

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


def quantified(chapter):
    assert "∃i ∈ indices(all). all[i].to = x ∧ all[i].from ∈ s" in chapter
    member = ("∈", FIXED, KNOWN)
    domains = [(KNOWN, lambda s: s), (("∖", FIXED, KNOWN), lambda s: U - s)]
    domains.extend((FIXED, lambda s, fixed=fixed: fixed) for fixed in SETS)
    predicates = [(member, lambda s, i: i in s),
                  (("¬", member), lambda s, i: i not in s)]
    predicates.extend((FIXED, lambda s, i, fixed=fixed: i in fixed) for fixed in SETS)
    count = 0
    for (op, test), (a, domain), (p, predicate) in product(
            (("∃", any), ("∀", all)), domains, predicates):
        check((op, a, p), {s: test(predicate(s, i) for i in domain(s)) for s in SETS})
        count += 1
    assert directions(("∃", KNOWN, FIXED)) == FORWARD
    assert directions(("∀", KNOWN, FIXED)) == REVERSE
    assert directions(("∀", FIXED, member)) == FORWARD
    assert directions(("∃", FIXED, ("¬", member))) == REVERSE

    def rule(p):
        condition = ("∃", FIXED, ("∧", FIXED, p))
        return ("∪", FIXED, ("select", FIXED, condition, FIXED))

    # 同じ辺を二つの向きから読む。二番目は終点ごとに存在する添字を調べる。
    assert directions(rule(member)) == FORWARD
    assert directions(rule(("¬", member))) == REVERSE
    graphs = 0
    for edges, xs in product(subsets(product(U, U)), SETS):
        nodes = xs | {y for _, y in edges}
        table = {s: xs | {y for y in nodes if any(b == y and a in s for a, b in edges)}
                 for s in SETS}
        assert all(table[s] == xs | {y for x, y in edges if x in s} for s in SETS)
        check(rule(member), table)
        graphs += 1
    negative = {s: frozenset("a") | {y for x, y in [("a", "b")] if x not in s} for s in SETS}
    assert check(rule(("¬", member)), negative) == (REVERSE, REVERSE)
    print(f"有限量化 {count} 件、辺の列からの二つの到達規則 {graphs} 件、否定の反例 OK")


def compare(compiler, chapter):
    from check_notation import BLOCK

    wheel1 = Path(__file__).resolve().parents[1] / "wheel1"
    files = {name: (wheel1 / name).read_text() for name in ("sets.spec.wh", "sets.wh")}
    files["m.spec.wh"], first, second = (code for code in BLOCK.findall(chapter)
                                         if "fn reach(all: Seq[Call]" in code)
    cases = [("union", first, True), ("exists", second, True),
             ("negative", second.replace("from ∈ s", "from ∉ s"), False)]
    failed = 0
    with TemporaryDirectory() as folder:
        for name, source in files.items():
            Path(folder, name).write_text(source)
        for name, code, accept in cases:
            Path(folder, "m.wh").write_text(code)
            result = subprocess.run([compiler, "check", folder], capture_output=True, text=True, timeout=10)
            # 受理でも、単調性の確認を実行時の契約検査に残してはいけない。
            lines = result.stdout.splitlines()
            if accept:
                ok = result.returncode == 0 and lines[:1] == ["accept"] and all(
                    line.startswith("proof ") for line in lines[1:])
            else:
                ok = result.returncode == 1 and result.stdout.startswith(("reject unproven ", "reject contract "))
            if not ok:
                failed += 1
                print(name, "expected", "accept" if accept else "reject", "got", *lines, result.stderr.strip())
    print(f"monotonicity: {len(cases) - failed}/{len(cases)} matched, {failed} differences")
    return bool(failed)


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
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--compiler", type=Path)
    args = parser.parse_args()
    chapter = document("09-fixed-points")
    expressions()
    indexed(chapter)
    quantified(chapter)
    recipes(chapter)
    if args.compiler:
        raise SystemExit(compare(args.compiler.resolve(), chapter))
