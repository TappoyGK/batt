"""wheel 草案 08。部分写像の選択、生存者集合、名前解決と型検査の差分更新。"""

from dataclasses import dataclass
from itertools import combinations, product

from check_diagnostics import OUTER, Problem, Report, duplicates, reference, split
from check_errors import Err, Ok, get
from check_examples import alive, impact


def tables(keys, values):
    # 定義域を先に選ぶ。値の候補に「不在」は含めない。
    for n in range(len(keys) + 1):
        for domain in combinations(keys, n):
            for items in product(values, repeat=n):
                yield dict(zip(domain, items))


def changes(old, new):
    return (old.keys() ^ new.keys()) | {
        k for k in old.keys() & new.keys() if old[k] != new[k]
    }


def refresh(previous, candidates, domain, evaluate):
    result = previous.copy()
    for k in candidates:
        if k in domain:
            result[k] = evaluate(k)
        elif k in result:
            del result[k]
    return result


def select(previous, a, b, da, db):
    # a, b は変更後の部分写像。左側が Err でも右側には進まない。
    candidates = da | (db - a.keys())
    return refresh(previous, candidates, a.keys() | b.keys(),
                   lambda k: a[k] if k in a else b[k])


def check_select():
    maps = list(tables(("x", "y"), (Ok(1), Ok(2), Err("duplicate"))))
    pairs = 0
    for a0, a1, b0, b1 in product(maps, repeat=4):
        before = {**b0, **a0}
        after = select(before, a1, b1, changes(a0, a1), changes(b0, b1))
        assert after == {**b1, **a1}
        assert before == {**b0, **a0}
        pairs += 1
    assert pairs == 65536
    print("left-biased choice:", pairs, "transitions OK")


def check_alive():
    worlds = list(tables(("p", "q", "r"), (0, 1, 2, 5)))

    def update(previous, hp, candidates):
        return (previous - candidates) | {p for p in candidates & hp.keys() if hp[p] > 0}

    pairs = 0
    for old, new in product(worlds, repeat=2):
        delta = changes(old, new)
        before, expected = alive(old), alive(new)
        assert update(before, new, delta) == expected
        assert update(before, new, delta | {"q"}) == expected
        assert before == alive(old)
        pairs += 1
    # 既存の要素だけを監視すると、空集合に加わった最初の要素を見落とす。
    assert update(set(), {"p": 1}, set()) != alive({"p": 1})
    assert pairs == 15625
    print("alive:", pairs, "transitions, exact and enlarged candidates OK")

    # 草案 01 の更新対象を直接使い、HP の変更を全件比較せずに alive を得る。
    cases = 0
    for hp in tables(("p", "q"), (0, 1, 2, 5)):
        before = alive(hp)
        shots = tuple(product(before, (0, 1, 3)))
        for hits in tables((1, 2, 3), shots):
            target = {b: p for b, (p, _) in hits.items()}
            power = {b: n for b, (_, n) in hits.items()}
            after = impact(hp, set(hits), target, power)
            candidates = set(target.values())
            incremental = update(before, after, candidates)
            assert changes(hp, after) <= candidates
            assert incremental == alive(after)
            cases += 1
    assert cases == 3859
    print("impact:", cases, "inputs, target-based candidates OK")


# 外側の宣言は初期状態で固定する。第7章の例では整数でソース位置を表す。
@dataclass(frozen=True)
class State:
    outer: dict
    decls: dict
    uses: dict
    groups: dict
    probes: dict
    resolved: dict
    names: dict
    actual: dict
    accepted: dict

    def report(self):
        bound, blocked = split(self.names)
        typed = {u for u, ok in self.accepted.items() if ok}
        # 表示に使う宣言は現在の参照先から引き直す。
        wrong = {u: Problem("wrong type", u, self.uses[u], (bound[u],))
                 for u in bound.keys() - typed}
        problems = {duplicates(x, ds) for x, ds in self.groups.items() if len(ds) > 1}
        problems.update(blocked.values())
        problems.update(wrong.values())
        return Report(bound, blocked, typed, wrong, problems)


def initial_state(outer=OUTER):
    # 版列の間は同じ外側の宣言を使い、内側の宣言が消えたときに再び参照する。
    probes = {k: Ok(site) for k, site in outer.items()}
    return State(probes, {}, {}, {}, {}, probes, {}, {}, {})


EMPTY = initial_state()


def update_groups(old, decls):
    # 宣言の改名では元の名前と新しい名前の両方を更新する。
    before = {d: x for d, (x, _) in old.decls.items()}
    after = {d: x for d, (x, _) in decls.items()}
    changed = changes(before, after)
    groups = old.groups.copy()
    touched = set()
    for d in changed & before.keys():
        x = before[d]
        touched.add(x)
        groups[x] = groups[x] - {d}
        if not groups[x]:
            del groups[x]
    for d in changed & after.keys():
        x = after[d]
        touched.add(x)
        groups[x] = groups.get(x, frozenset()) | {d}
    return groups, touched


def advance(old, decls, uses):
    groups, touched = update_groups(old, decls)

    def probe(x):
        sites = groups[x]
        if len(sites) == 1:
            return Ok(next(iter(sites)))
        return Err(duplicates(x, sites))

    # 内側にある名前だけが probe の定義域。外側は固定。
    probes = refresh(old.probes, touched, groups, probe)
    resolved = select(old.resolved, probes, old.outer, touched, set())
    changed_names = changes(old.resolved, resolved)
    visits = changes(old.uses, uses) | {u for u, x in uses.items() if x in changed_names}

    def lookup(u):
        x = uses[u]
        return get(resolved, x, lambda item: item,
                   lambda: Err(Problem("undefined", u, x)))

    names = refresh(old.names, visits, uses, lookup)
    previous, _ = split(old.names)
    bound, _ = split(names)
    changed_decls = changes(old.decls, decls)
    reads = changes(previous, bound) | {u for u, d in bound.items() if d in changed_decls}

    def read_type(u):
        d = bound[u]
        return "Int" if Ok(d) in old.outer.values() else decls[d][1]

    actual = refresh(old.actual, reads, bound, read_type)
    checks = changes(old.actual, actual)
    accepted = refresh(old.accepted, checks, actual, lambda u: actual[u] == "Int")
    assert actual.keys() == accepted.keys() == bound.keys()
    state = State(old.outer, decls, uses, groups, probes, resolved, names, actual, accepted)
    return state, (visits & uses.keys(), reads & bound.keys(), checks & actual.keys())


def verify(state, expected):
    report = state.report()
    assert report == expected
    assert report.display() == expected.display()
    assert report.ready(state.uses) == expected.ready(state.uses)
    assert state.actual == {u: ("Int" if u in expected.typed else "Bool")
                            for u in expected.bound}


def check_edits():
    uses = {10: "x", 11: "x", 12: "y", 13: "n", 14: "z"}
    declarations = list(tables((2, 3, 4), tuple(product(("x", "y"), ("Int", "Bool")))))
    expected = [reference(decls, uses) for decls in declarations]
    states = [advance(EMPTY, decls, uses)[0] for decls in declarations]
    pairs = 0
    for old, original in zip(states, expected):
        for target, full in zip(states, expected):
            new, _ = advance(old, target.decls, uses)
            verify(new, full)
            assert new == target
            pairs += 1
        verify(old, original)
    assert pairs == 15625
    print("compiler:", pairs, "transitions, bindings, types and diagnostics OK")


def check_history():
    uses = {10: "x"}
    initial, _ = advance(EMPTY, {}, uses)
    assert initial.report().bound == {10: 0}
    state = initial
    skip = set()
    use = {10}
    # 各段で実際に求め直す名前、宣言の型、引数の適合判定の位置。
    steps = [
        ({3: ("y", "Bool")}, uses, (skip, skip, skip)),
        ({2: ("x", "Int")}, uses, (use, use, skip)),
        ({2: ("x", "Bool")}, uses, (skip, use, use)),
        ({4: ("x", "Bool")}, uses, (use, use, skip)),
        ({4: ("x", "Bool"), 2: ("x", "Int")}, uses, (use, skip, skip)),
        ({4: ("x", "Bool"), 2: ("x", "Int")}, {}, (skip, skip, skip)),
        ({4: ("x", "Bool"), 2: ("y", "Int")}, {11: "y"}, ({11}, {11}, {11})),
        ({}, {11: "z"}, ({11}, skip, skip)),
        ({}, uses, (use, use, use)),
    ]
    for decls, refs, expected_work in steps:
        state, work = advance(state, decls, refs)
        verify(state, reference(decls, refs))
        assert work == expected_work
    assert initial == state
    # 選んだ宣言しか記録しない場合の反例。外側の宣言は一度も変更していない。
    inserted = {"x": Ok(2)}
    stale = select(initial.resolved, inserted, initial.outer, set(), set())
    assert stale["x"] == Ok(0) and reference({2: ("x", "Int")}, uses).bound == {10: 2}
    print("history:", len(steps), "edits, rechecks and original state OK")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Run without -O so that assertions are checked.")
    check_select()
    check_alive()
    check_edits()
    check_history()
