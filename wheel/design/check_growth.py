"""第5・9・13章。反復の停止の根拠を小さな有限表と照合する。"""

from itertools import product
import re

from check_control import Done, Next
from check_fixed_points import least, reference, subsets
from check_review import document
from check_termination import witness


def declarations():
    chapter = document("05-control")
    lemma, = re.findall(r"^proof driveStops\[.*?(?=^\x60{3})", chapter, re.M | re.S)
    assert "post inv(x) ⇒ (match result {" in lemma
    assert "Next(y) ↦ inv(y) ∧ rank(y) < rank(x)" in lemma
    assert "Done(_) ↦ true" in lemma
    assert "pre inv(s)\n    pre ∀x ∈ S. inv(x) ⇒ step(x)↓" in lemma
    assert lemma.endswith("    post drive(s, step)↓\n")
    assert "Next(t) ↦ drive(t, step)\n        Done(r) ↦ r" in chapter

    chapter = document("09-fixed-points")
    fn, = re.findall(r"^fn least\[T\](.*?)^\): Set\[u\]\n(.*?)^    failed ⇔ false", chapter, re.M | re.S)
    proof, = re.findall(r"^proof leastStops\[T\](.*?)^\)\n(.*?)^    post least\(u, rule\)↓",
                        chapter, re.M | re.S)
    assert fn == proof
    assert "if next = known then Done(known) else Next(next)" in chapter
    print("driveStops: exit rules OK, leastStops: same arguments and premises as least")


def remaining(old, new, *, upper, next_upper, bounded, subsets_of, distinct):
    # 名前は同じ値と検査済みの項を一つにまとめた後のもの。
    if upper != next_upper or (new, upper) not in bounded:
        return None
    if (old, new) not in subsets_of:
        return None
    return (upper, old), frozenset((old, new)) in distinct


def growth():
    premises = dict(upper="u", next_upper="u", bounded={("y", "u")},
                    subsets_of={("x", "y")}, distinct={frozenset(("x", "y"))})

    params = {"grow": ("u", "x")}
    bounds = {"grow": {"x": "u"}}
    measure = ("u", "x")

    def check(**changes):
        facts = premises | changes
        fixed = ("u", False) if facts["next_upper"] == "u" else None
        edge = ("grow", "grow", {"u": fixed, measure: remaining("x", "y", **facts)})
        return witness(params, [edge], bounds=bounds)

    assert check() == {"grow": (measure,)}
    assert check(next_upper="v") is None
    assert check(bounded=set()) is None
    assert check(subsets_of=set()) is None
    assert check(distinct=set()) is None

    # 二つの枝で、列が短くなるか、集合が増える。どちらか片方だけでは足りない。
    seq = "xs"
    args = {"grow": ("u", "x", seq)}
    calls = [
        ("grow", "grow", {seq: (seq, True), measure: (measure, False)}),
        ("grow", "grow", {seq: (seq, False), measure: remaining("x", "y", **premises)}),
    ]
    assert witness(args, calls) is None
    assert witness(args, calls, bounds=bounds) == {"grow": (measure, seq)}

    # 厳密な包含、等しい場合、上限が変わる場合を具体的な集合で独立に確認。
    checked = 0
    for u in subsets(range(4)):
        for y in subsets(u):
            for x in subsets(y):
                assert len(u - x) == len(u - y) + len(y - x)
                assert (len(u - x) > len(u - y)) == (x != y)
                checked += 1
    assert checked == 256
    u, v, x, y = {0}, {0, 1}, set(), {0}
    assert x < y <= u and len(u - x) == len(v - y)
    assert x < {1} and len(u - x) == len(u - {1})
    print(f"finite upper bound: {checked} chains, 4 missing premises excluded")


# 契約違反も有限の停止に含む。LOOP は一段の計算自体が終わらない場合。
TRAP, LOOP = "violation", "diverge"


def satisfies(step, start, ranks):
    # このモデルでは辞書の定義域を inv の真になる範囲とする。
    if start not in ranks or any(r < 0 for r in ranks.values()):
        return False
    for x, rank in ranks.items():
        action = step[x]
        if action == LOOP:
            return False
        if isinstance(action, Next):
            y = action.state
            if y not in ranks or ranks[y] >= rank:
                return False
    return True


def follow(step, start):
    # 証明条件とは独立に実際の遷移を追う。循環に入ったら打ち切る。
    seen = set()
    x = start
    while x not in seen:
        seen.add(x)
        action = step[x]
        if not isinstance(action, Next):
            return action, len(seen)
        x = action.state
    return LOOP, len(seen)


def drives():
    states = range(3)
    actions = [Done(0), TRAP, LOOP, *map(Next, states)]
    candidates = [{x: r for x, r in enumerate(row) if r is not None}
                  for row in product([None, *states], repeat=len(states))]
    checked = proved = trapped = 0
    for step in product(actions, repeat=len(states)):
        for start in states:
            end, calls = follow(step, start)
            valid = [r for r in candidates if satisfies(step, start, r)]
            assert bool(valid) == (end != LOOP)
            assert all(calls <= r[start] + 1 for r in valid)
            checked += 1
            proved += bool(valid)
            trapped += end == TRAP
    assert satisfies([Done(0), LOOP], 0, {0: 0})  # 不変条件の外では止まらなくてよい。
    assert not satisfies([Next(1), LOOP], 0, {0: 1})
    assert not satisfies([Next(0)], 0, {0: 1})
    assert not satisfies([Done(0)], 0, {})
    assert not satisfies([Done(0)], 0, {0: -1})
    assert (checked, proved, trapped) == (648, 300, 150)
    print(f"drive: {checked} starts, {proved} stopping including {trapped} violations")


def monotone_rules(sets):
    # 各出力要素の所属を独立な単調ブール関数として列挙する。
    u = sets[-1]
    rows = [row for row in product((False, True), repeat=len(sets))
            if all(not row[i] or row[j] for i, x in enumerate(sets)
                   for j, y in enumerate(sets) if x <= y)]
    for columns in product(rows, repeat=len(u)):
        yield {x: frozenset(k for k, col in zip(u, columns) if col[i])
               for i, x in enumerate(sets)}


def fixed_points():
    checked = partial = tight = 0
    for n in range(4):
        u = frozenset(range(n))
        sets = list(subsets(u))
        tables = 0
        for rule in monotone_rules(sets):
            ranks = {x: len(u - x) for x in sets if x <= rule[x]}
            step = {x: Done(x) if x == y else Next(y) for x, y in rule.items()}
            assert satisfies(step, frozenset(), ranks)
            end, calls = follow(step, frozenset())
            assert isinstance(end, Done) and calls <= len(u) + 1
            assert end.result == least(u, rule.__getitem__) == reference(u, rule.__getitem__)
            partial += len(ranks) < len(sets)
            tight += calls == len(u) + 1
            tables += 1
        assert tables == (1, 3, 36, 8000)[n]
        checked += tables
    assert (checked, partial, tight) == (8040, 7812, 246)
    print(f"least: {checked} monotone rules, {partial} not inflationary on all subsets, "
          f"{tight} reached the call bound")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Run without -O so that assertions are checked.")
    declarations()
    growth()
    drives()
    fixed_points()
