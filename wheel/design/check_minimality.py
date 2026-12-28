"""第5・9章。反復の結果を保証する補題と least の二つの事後条件を照合する。"""

from itertools import product
import re

from check_control import Done, Next
from check_fixed_points import least, subsets
from check_growth import LOOP, TRAP, follow, monotone_rules, satisfies
from check_review import document


def declarations():
    control = document("05-control")
    proof, = re.findall(r"^proof driveValue\[.*?(?=^\x60{3})", control, re.M | re.S)
    assert "pre inv(s)\n    pre ∀x ∈ S. inv(x) ⇒ (match step(x) {" in proof
    assert "Next(y) ↦ inv(y) ∧ rank(y) < rank(x)" in proof
    assert "Done(r) ↦ accept(r)" in proof
    assert proof.endswith("    post accept(drive(s, step))\n")

    chapter = document("09-fixed-points")
    signature, = re.findall(r"^fn least\[T\]\(.*?^\): Set\[u\]", chapter, re.M | re.S)
    assert f"impl {signature} {{\n    drive(∅, (known: Set[u]) ↦" in chapter
    assert """    failed ⇔ false
    post rule(result) = result
    post ∀c ⊆ u. rule(c) ⊆ c ⇒ result ⊆ c""" in chapter
    assert """    post least(u, rule)↓
    post rule(least(u, rule)) = least(u, rule)""" in chapter
    print("driveValue, least, leastStops: declarations OK")


def yields_value(step, start, ranks, accept):
    # ranks の定義域で inv が成立。停止だけを示す条件には違反による停止も含まれる。
    if not satisfies(step, start, ranks):
        return False
    for x in ranks:
        action = step[x]
        if not isinstance(action, Next):
            if not isinstance(action, Done) or not accept(action.result):
                return False
    return True


def drive_values():
    states = range(3)
    actions = [Done(0), Done(1), TRAP, LOOP, *map(Next, states)]
    candidates = [{x: r for x, r in enumerate(row) if r is not None}
                  for row in product([None, *states], repeat=len(states))]
    checked = proved = 0
    for step in product(actions, repeat=len(states)):
        for start in states:
            end, _ = follow(step, start)
            for accepted in subsets([0, 1]):
                valid = any(yields_value(step, start, ranks, accepted.__contains__)
                            for ranks in candidates)
                assert valid == (isinstance(end, Done) and end.result in accepted)
                checked += 1
                proved += valid
    # 常に真の条件でも、値が得られなければ使えない。範囲外の違反は無関係。
    assert satisfies([TRAP], 0, {0: 0})
    assert not yields_value([TRAP], 0, {0: 0}, lambda r: True)
    assert yields_value([Done(0), TRAP], 0, {0: 0}, lambda r: True)
    assert (checked, proved) == (4116, 780)
    print(f"driveValue: {proved} proved out of {checked} cases")


def least_values():
    tables = candidates = bounds = strict = 0
    fixed_only = minimal_only = 0
    for size in range(4):
        u = frozenset(range(size))
        sets = list(subsets(u))
        for rule in monotone_rules(sets):
            # 公開契約の二行を、実装の反復とは独立に全候補に適用する。
            closed = [c for c in sets if rule[c] <= c]
            fixed = {r for r in sets if rule[r] == r}
            below = {r for r in sets if all(r <= c for c in closed)}
            answer, = fixed & below
            assert u in closed
            assert least(u, rule.__getitem__) == answer
            fixed_only += len(fixed - below)
            minimal_only += len(below - fixed)
            tables += 1
            candidates += len(sets)

            # c を替えても実際の一段と初期状態は変えない。
            step = {x: Done(x) if x == y else Next(y) for x, y in rule.items()}
            for c in closed:
                ranks = {x: len(u - x) for x in sets if x <= rule[x] and x <= c}
                assert yields_value(step, frozenset(), ranks,
                                    lambda r: rule[r] == r and r <= c)
                bounds += 1
                strict += rule[c] < c
    assert (tables, candidates) == (8040, 64151)
    assert (bounds, strict) == (33922, 13075)
    assert (fixed_only, minimal_only) == (12807, 3689)
    print(f"least: {tables} tables, {candidates} candidates, {bounds} closed sets "
          f"including {strict} strict bounds")
    print(f"extra answers: {fixed_only} with only fixed point, {minimal_only} with only minimality")


def unreachable():
    calls = {"main": set(), "A": {"B"}, "B": {"A"}, "D": set()}
    sets = list(subsets(calls))
    rule = {s: {"main"} | {y for x in s for y in calls[x]} for s in sets}
    c = frozenset(["main", "D"])
    assert rule[c] < c
    fixed = {r for r in sets if rule[r] == r}
    below = {r for r in sets if all(r <= b for b in sets if rule[b] <= b)}
    assert fixed - below == {frozenset(["main", "A", "B"])}
    assert below - fixed == {frozenset()}
    assert fixed & below == {frozenset(["main"])}
    # この c は閉じていないが、結果を含む。十分条件の逆は成り立たない。
    c = frozenset(["main", "A"])
    assert not rule[c] <= c and all(r <= c for r in fixed & below)
    print("unreachable: cycle excluded, entry retained, strict bound OK")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Run without -O so that assertions are checked.")
    declarations()
    drive_values()
    least_values()
    unreachable()
