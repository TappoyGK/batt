"""第9章。固定集合の包含条件を逆引きと不足数に変換して照合する。"""

from collections import defaultdict
from itertools import combinations, product

from check_fixed_points import explore, least, reference, subsets
from check_growth import monotone_rules
from check_review import document


EMPTY = frozenset()


def requirements(test):
    """型と束縛を確認済みの式。field は同じ行で known に依存しない値を読む。"""
    match test:
        case ("⊆", ("field", i), "known"):
            return lambda row: row[i]
        case ("∈", ("field", i), "known"):
            return lambda row: frozenset([row[i]])
        case ("∧", left, right):
            a, b = requirements(left), requirements(right)
            if a and b:
                return lambda row: a(row) | b(row)
    return None


def lower(expr):
    # 戻り値は固定した初期集合と、各行の必要集合・出力集合。
    match expr:
        case ("∪", frozenset() as initial, ("select", tuple() as rows, test, ("field", j))):
            need = requirements(test)
            if need:
                return initial, tuple((need(row), frozenset([row[j]])) for row in rows)
    return None


def recipes(initial, rows):
    test = ("⊆", ("field", 0), "known")
    return lower(("∪", initial, ("select", rows, test, ("field", 1))))


class Index:
    def __init__(self, initial, rules, processed=EMPTY):
        self.processed = processed
        self.uses = defaultdict(list)
        self.missing = []
        self.rules = rules
        self.seed = set(initial)
        self.updates = 0
        for i, (needs, output) in enumerate(rules):
            # 全行が同じ処理済み集合を見る。途中で得た出力はまだ差し引かない。
            count = 0
            for x in needs:
                if x not in processed:
                    self.uses[x].append(i)
                    count += 1
            self.missing.append(count)
            if count == 0:
                self.seed.update(output)

    def expand(self, x):
        for i in self.uses.get(x, ()):
            assert self.missing[i] > 0
            self.missing[i] -= 1
            self.updates += 1
            if self.missing[i] == 0:
                yield from self.rules[i][1]

    def run(self):
        return explore(self.seed, self.expand, processed=self.processed)


def scan_first(u, initial, rows, rule):
    # 元の式で一度判定する。結果が確定していれば、逆引き用のデータを作らない。
    first = frozenset(rule(initial))
    if first == initial or first == u:
        return first, None
    index = Index(*recipes(initial, rows), processed=first)
    return index.run(), index


def check_lowering():
    assert "supplies ∪ { r.output | r ∈ recipes ∧ r.needs ⊆ known }" in document("09-fixed-points")
    a, b = frozenset("ab"), frozenset("bc")
    rows = ((a, b, "a", "key"),)
    left = ("⊆", ("field", 0), "known")
    right = ("⊆", ("field", 1), "known")
    member = ("∈", ("field", 2), "known")

    def make(test, output=("field", 3)):
        return lower(("∪", EMPTY, ("select", rows, test, output)))

    # 重なる条件は同じ素材を一つと数える。
    assert make(("∧", left, right)) == (EMPTY, ((a | b, {"key"}),))
    assert make(("∧", member, left)) == (EMPTY, ((a, {"key"}),))
    for s in subsets(a | b):
        for test, enabled in [(("∧", left, right), a <= s and b <= s),
                              (("∧", member, left), "a" in s and a <= s)]:
            _, ((need, _),) = make(test)
            assert (need <= s) == enabled
    assert make(("∨", left, right)) is None
    assert make(("⊆", "known", ("field", 0))) is None
    assert make(("⊆", ("call", "known"), "known")) is None
    assert make(left, "known") is None
    assert lower(("∪", EMPTY, ("select", "known", left, ("field", 3)))) is None


def orders(initial, rules, expected, processed=EMPTY):
    # 未処理のどの要素を選んでも、各段で同じ条件が成立するかを確かめる。
    index = Index(initial, rules, processed=processed)

    def visit(done, seen):
        assert done <= seen <= expected
        assert index.missing == [len(needs - done) for needs, _ in rules]
        assert seen == initial.union(*(out for needs, out in rules if needs <= done))
        if seen == done:
            assert seen == expected
            return 1
        count = 0
        for x in seen - done:
            saved = index.missing.copy(), index.updates
            new = seen.union(index.expand(x))
            count += visit(done | {x}, new)
            index.missing, index.updates = saved
        return count

    return visit(processed, frozenset(index.seed))


def small_recipes():
    checked = sequences = switched = later_orders = 0
    for n in range(4):
        u = frozenset(range(n))
        sets = tuple(subsets(u))
        choices = tuple(product(sets, u))
        # 2 品目までは全レシピ集合、3 品目では 3 レシピまで。
        limit = len(choices) if n <= 2 else 3
        for size in range(limit + 1):
            for rows in combinations(choices, size):
                for supplies in sets:
                    def rule(s):
                        return supplies | {v for need, v in rows if need <= s}

                    expected = reference(u, rule)
                    plan = recipes(supplies, rows)
                    index = Index(*plan)
                    assert index.run() == expected == least(u, rule)
                    assert index.updates == sum(len(need & expected) for need, _ in rows)
                    sequences += orders(*plan, expected)
                    result, delayed = scan_first(u, supplies, rows, rule)
                    assert result == expected
                    if delayed is not None:
                        first = delayed.processed
                        assert first == rule(supplies)
                        assert not set(delayed.uses) & first
                        rest = expected - first
                        assert delayed.updates == sum(len(need & rest) for need, _ in rows)
                        later_orders += orders(*plan, expected, first)
                        switched += 1
                    checked += 1
    assert (checked, sequences) == (19633, 45933)
    assert (switched, later_orders) == (3548, 3551)
    print(f"recipes: {checked} inputs, {sequences} processing orders, "
          f"{switched} switched, {later_orders} orders after switch")


def all_monotone():
    # 構文からの変換とは別に、有限表から作った条件の組で一般性を確かめる。
    checked = 0
    for n in range(4):
        u = frozenset(range(n))
        sets = tuple(subsets(u))
        for table in monotone_rules(sets):
            rules = tuple(table.items())
            for s in sets:
                assert table[s] == EMPTY.union(*(out for need, out in rules if need <= s))
            assert Index(EMPTY, rules).run() == reference(u, table.__getitem__)
            checked += 1
    assert checked == 8040
    print(f"monotone: {checked} finite tables, all subsets and least results agree")


def examples():
    ore, fuel, metal, key = "ore", "fuel", "metal", "key"
    rows = (({ore}, fuel), ({ore, fuel}, metal), ({metal}, key))
    assert Index(*recipes(frozenset([ore]), rows)).run() == {ore, fuel, metal, key}
    cycle = (({ore}, fuel), ({fuel}, ore))
    assert not Index(*recipes(EMPTY, cycle)).run()
    # 同じ出力を複数回作れても一度しか数えない。別経路の条件は混ぜない。
    repeated = ((EMPTY, ore), ({key}, ore), ({ore, fuel}, metal))
    assert Index(*recipes(frozenset([ore, key]), repeated)).run() == {ore, key}
    assert Index(*recipes(EMPTY, (({ore}, key), ({fuel}, key)))).run() == EMPTY
    assert Index(*recipes(frozenset([fuel]), (({ore}, key), ({fuel}, key)))).run() == {fuel, key}
    # 一つの条件から複数の出力を得る場合も、重複した出力は再登録しない。
    shared = ((EMPTY, {ore, fuel}), ({ore}, {fuel}), ({ore, fuel}, {metal, key}))
    index = Index(EMPTY, shared)
    assert index.run() == {ore, fuel, metal, key}
    assert index.updates == 3


def measure():
    n = 1024
    tool, start = -1, 0
    u = frozenset(range(-1, n + 1))
    chain = tuple((frozenset([tool, i]), i + 1) for i in range(n))
    fan = tuple((frozenset([tool, start]), i + 1) for i in range(n))
    both = frozenset([tool, start])
    for name, rows, initial, expected in [
        ("chain", chain, both, (1026, 2048, 1022, 1022)),
        ("fan", fan, both, (3, 2048, 0, 0)),
        ("tool only", chain, frozenset([tool]), (2, 1024, 0, 0)),
        ("empty", chain, EMPTY, (1, 0, 0, 0)),
    ]:
        scans = tests = 0

        def rule(s):
            nonlocal scans, tests
            scans += 1
            found = set(initial)
            for need, item in rows:
                tests += 1
                if need <= s:
                    found.add(item)
            return found

        plan = recipes(initial, rows)
        index = Index(*plan)
        answer = least(u, rule)
        assert answer == index.run()
        baseline = scans, tests
        scans = tests = 0
        result, delayed = scan_first(u, initial, rows, rule)
        assert result == answer and (scans, tests) == (1, n)
        links = sum(map(len, index.uses.values()))
        assert len(index.missing) == n and links == 2 * n
        later = sum(map(len, delayed.uses.values())) if delayed else 0
        updates = delayed.updates if delayed else 0
        assert baseline[1] == baseline[0] * n
        assert (baseline[0], index.updates, later, updates) == expected
        assert (delayed is None) == (name != "chain")
        print(f"{name}: {baseline[0]} scans, {baseline[1]} subset tests, "
              f"index {links} links/{index.updates} updates, "
              f"delayed {tests} tests + {later} links/{updates} updates")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Run without -O so that assertions are checked.")
    check_lowering()
    examples()
    small_recipes()
    all_monotone()
    measure()
