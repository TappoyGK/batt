"""wheel 草案 09。有限集合の最小不動点、呼び出しと作用、循環を含む編集を照合する。"""

from itertools import combinations, product

from check_control import Done, Next, drive


def subsets(items):
    items = tuple(items)
    for size in range(len(items) + 1):
        for chosen in combinations(items, size):
            yield frozenset(chosen)


def least(universe, rule):
    # 単調性は呼び出す側で確かめる。この一列が増大するだけでは証明にならない。
    def step(known):
        more = rule(known)
        assert known <= more <= universe
        return Done(known) if more == known else Next(more)

    return drive(frozenset(), step)


def reference(universe, rule):
    # 反復から独立に、規則の下で閉じているすべての集合を列挙する。
    closed = [s for s in subsets(universe) if rule(s) <= s]
    result = universe.intersection(*closed)
    assert rule(result) == result
    return result


def check_rules():
    universe = frozenset("ab")
    sets = list(subsets(universe))
    tried = monotone = 0
    for values in product(sets, repeat=len(sets)):
        f = dict(zip(sets, values))
        tried += 1
        if all(f[s] <= f[t] for s in sets for t in sets if s <= t):
            assert least(universe, f.__getitem__) == reference(universe, f.__getitem__)
            monotone += 1
    assert (tried, monotone) == (256, 36)
    assert all(universe - s != s for s in sets)

    # 空からの反復は a だけを選んで止まるが、b だけの解と比較できない。
    def choose(known):
        return known if known else frozenset("a")

    assert least(universe, choose) == {"a"}
    assert choose({"b"}) == {"b"} and choose(set()) != set()

    # 片方の素材だけでは作れない。素材は消費しないと仮定する。
    items = frozenset(("ore", "fuel", "metal", "key"))
    needs = {"metal": {"ore", "fuel"}, "key": {"metal"}}
    for supplies in subsets(items):
        def make(known):
            return supplies | {item for item, inputs in needs.items() if inputs <= known}

        result = least(items, make)
        assert result == reference(items, make)
        assert ("key" in result) == ("key" in supplies or "metal" in supplies
                                     or {"ore", "fuel"} <= supplies)
    print("rules:", tried, "tables,", monotone, "monotone, 16 supply sets OK")


def closure(edges, roots):
    # 辺の向きは事実が伝わる向き。到達は呼び出し先へ、作用は呼び出し元へ。
    return explore(roots, edges.__getitem__)


def explore(roots, expand, *, processed=frozenset()):
    seen = set(roots)
    assert processed <= seen
    todo = list(seen - processed) if processed else list(seen)
    while todo:
        for v in expand(todo.pop()):
            if v not in seen:
                seen.add(v)
                todo.append(v)
    return frozenset(seen)


def reachable(nodes, edges, roots):
    return least(nodes, lambda s: roots | {v for u in s for v in edges[u]})


def edit(before, roots0, old, after, roots1):
    # 同じ節点集合で、入口と辺が同時に変わりうる。
    assert before.keys() == after.keys()
    changed = (roots0 ^ roots1) | {v for u in before for v in before[u] ^ after[u]}
    # 辺が消えたときも、その行き先から先を取りこぼさないようにする。
    both = {u: before[u] | after[u] for u in before}
    region = closure(both, changed)
    kept = old - region
    boundary = {v for u in kept for v in after[u] if v in region}
    derived = closure(after, (roots1 & region) | boundary)
    assert derived <= region
    return kept | derived, region


def graphs(nodes):
    choices = tuple(subsets(nodes))
    for rows in product(choices, repeat=len(nodes)):
        yield dict(zip(nodes, rows))


def check_changes(nodes, max_changes):
    # 入口ごと、辺ごとの 1 ビットは入力と編集の列挙だけに使う。
    n = len(nodes)
    width = n + n * n
    flips = [sum(1 << i for i in chosen)
             for count in range(1, max_changes + 1)
             for chosen in combinations(range(width), count)]
    states = []
    for bits in range(1 << width):
        def row(start):
            return frozenset(v for i, v in enumerate(nodes) if bits & (1 << (start + i)))

        roots = row(0)
        edges = {u: row((i + 1) * n) for i, u in enumerate(nodes)}
        expected = reference(frozenset(nodes),
                             lambda s: roots | {v for u in s for v in edges[u]})
        assert reachable(frozenset(nodes), edges, roots) == closure(edges, roots) == expected
        states.append((edges, roots, expected))

    partial = 0
    for i, (old, roots, result) in enumerate(states):
        assert edit(old, roots, result, old, roots) == (result, set())
        for flip in flips:
            new, entries, expected = states[i ^ flip]
            updated, region = edit(old, roots, result, new, entries)
            assert updated == expected
            assert (result ^ expected) <= region
            if len(region) < n:
                partial += 1
    print("graph:", n, "nodes,", len(states), "states,", len(states) * len(flips),
          "edits,", partial, "proper subregions OK")


def infer(calls, direct, public):
    # public の宣言は呼び出すときの上限。各関数の本体を検査する責務は残る。
    callers = {g: set() for g in calls}
    base = {f: set(es) for f, es in direct.items()}
    for f, targets in calls.items():
        for g in targets:
            if g in public:
                base[f].update(public[g])
            else:
                callers[g].add(f)
    needed = {f: set() for f in calls}
    for e in set().union(*base.values()):
        roots = {f for f in base if e in base[f]}
        for f in closure(callers, roots):
            needed[f].add(e)
    return needed


def check_effects():
    nodes = ("main", "A", "B")
    effects = ("Clock", "FileWrite")
    cases = 0
    variants = list(subsets(effects))
    for graph in graphs(nodes):
        paths = {f: reference(frozenset(nodes),
                              lambda s: {f} | {v for u in s for v in graph[u]})
                 for f in nodes}
        for rows in product(variants, repeat=len(nodes)):
            base = dict(zip(nodes, rows))
            expected = {f: set().union(*(base[g] for g in paths[f])) for f in nodes}
            assert infer(graph, base, {}) == expected
            cases += 1
    assert cases == 32768

    graph = {"client": {"api"}, "api": set()}
    public = {"api": {"Clock"}}
    pure = {"client": set(), "api": set()}
    assert infer(graph, pure, public) == {"client": {"Clock"}, "api": set()}
    bad = infer(graph, {**pure, "api": {"FileWrite"}}, public)
    assert bad["api"] - public["api"] == {"FileWrite"}
    print("effects:", cases, "graphs with direct effects, declared bounds OK")


def check_cycle():
    roots = {"main"}
    before = {"main": {"A"}, "A": {"B"}, "B": {"A"}}
    after = {**before, "main": set()}
    old = closure(before, roots)
    assert old == {"main", "A", "B"}
    # 古い結果は入口を切った後も等式を満たすが、最小ではない。
    assert roots | {v for u in old for v in after[u]} == old
    current, area = edit(before, roots, old, after, roots)
    assert current == roots and area == {"A", "B"}
    alternate = {**before, "main": {"B"}}
    assert edit(before, roots, old, alternate, roots) == (old, {"A", "B"})
    effects = {"main": set(), "A": set(), "B": {"Clock"}}
    assert infer(before, effects, {}) == {f: {"Clock"} for f in before}
    assert infer(after, effects, {}) == {"main": set(), "A": {"Clock"}, "B": {"Clock"}}
    assert infer(after, {**effects, "B": set()}, {}) == {f: set() for f in before}
    # Clock の伝播を逆向きの辺で更新する。入口は Clock を直接使う B。
    callers0 = {"main": set(), "A": {"main", "B"}, "B": {"A"}}
    callers1 = {**callers0, "A": {"B"}}
    clock, _ = edit(callers0, {"B"}, set(before), callers1, {"B"})
    assert clock == {"A", "B"}
    assert edit(callers1, {"B"}, clock, callers1, set()) == (set(), {"A", "B"})
    print("cycle: disconnected, alternate path and direct effect removal OK")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Run without -O so that assertions are checked.")
    check_rules()
    check_cycle()
    check_changes(("A", "B"), 6)
    check_changes(("main", "A", "B"), 2)
    check_effects()
