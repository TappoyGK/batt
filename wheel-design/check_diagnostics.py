"""wheel 草案 07。独立な検査の順序、依存する検査の範囲、診断の表示を照合する。"""

from dataclasses import dataclass
from itertools import permutations, product

from check_control import Done, Next, drive
from check_errors import Ok, Err, get


@dataclass(frozen=True)
class Problem:
    rule: str
    position: int | tuple[int, int]
    name: str
    related: tuple = ()


def duplicates(name, sites):
    a, b, *others = sorted(sites)
    return Problem("duplicate", b, name, (a, *others))


def resolve(groups, outer, pos, name):
    # 名前がない場合だけ外側を調べる。重複の診断が値として渡れば探索は完了。
    def local(sites):
        if len(sites) > 1:
            return Err(duplicates(name, sites))
        return Ok(sites[0])

    def fallback():
        return get(outer, name, Ok, lambda: Err(Problem("undefined", pos, name)))

    return get(groups, name, local, fallback)


def split(table):
    values, errors = {}, {}
    for k, item in table.items():
        if isinstance(item, Ok):
            values[k] = item.value
        else:
            assert isinstance(item, Err)
            errors[k] = item.reason
    assert set(values).isdisjoint(errors)
    assert set(values).union(errors) == set(table)
    reconstructed = {k: Ok(v) for k, v in values.items()}
    reconstructed.update({k: Err(e) for k, e in errors.items()})
    assert reconstructed == table
    return values, errors


@dataclass
class Report:
    bound: dict
    blocked: dict
    typed: set
    wrong: dict
    problems: set

    def ready(self, uses):
        return (not self.problems and set(self.bound) == set(uses)
                and self.typed == set(uses))

    def display(self):
        notes = {}
        for pos, problem in self.blocked.items():
            if problem.rule == "duplicate":
                notes.setdefault(problem, []).append(pos)
        return [(p, tuple(sorted(notes.get(p, ()))))
                for p in sorted(self.problems,
                                key=lambda d: (d.position, d.rule, d.related, d.name))]


# 位置 0 と 1 は外側の宣言。内側には 2 以降の異なる位置を割り当てる。
OUTER = {"x": 0, "n": 1}


def check(decls, uses, decl_order, use_order, fused):
    # 名前を引く前に、対象のスコープの全宣言を確定させる。
    decl_order = tuple(decl_order)
    if len(decl_order) != len(decls) or set(decl_order) != set(decls):
        raise ValueError("incomplete declaration phase")
    groups = {}
    types = {0: "Int", 1: "Int"}
    for site in decl_order:
        name, kind = decls[site]
        groups.setdefault(name, []).append(site)
        types[site] = kind
    problems = {duplicates(name, sites) for name, sites in groups.items()
                if len(sites) > 1}

    def argument(pos, decl):
        if types[decl] == "Int":
            return Ok("Int")
        return Err(Problem("wrong type", pos, uses[pos], (decl,)))

    names, results = {}, {}
    for pos in use_order:
        item = resolve(groups, OUTER, pos, uses[pos])
        names[pos] = item
        if fused and isinstance(item, Ok):
            results[pos] = argument(pos, item.value)

    bound, blocked = split(names)
    if not fused:
        results = {p: argument(p, d) for p, d in bound.items()}
    assert set(results) == set(bound)
    passed, wrong = split(results)
    problems.update(blocked.values())
    problems.update(wrong.values())
    return Report(bound, blocked, set(passed), wrong, problems)


def reference(decls, uses, *, outer=OUTER):
    # 宣言を毎回ソース順に探す。先に引いた名前表や split は使わない。
    def sites_for(x):
        return [p for p in sorted(decls) if decls[p][0] == x]

    problems, blocked, bound, wrong, typed = set(), {}, {}, {}, set()
    for x, _ in decls.values():
        sites = sites_for(x)
        if len(sites) > 1:
            problems.add(Problem("duplicate", sites[1], x, (sites[0], *sites[2:])))
    for pos, name in uses.items():
        sites = sites_for(name)
        if len(sites) > 1:
            blocked[pos] = Problem("duplicate", sites[1], name, (sites[0], *sites[2:]))
        elif not sites and name not in outer:
            blocked[pos] = Problem("undefined", pos, name)
            problems.add(blocked[pos])
        else:
            site = sites[0] if sites else outer[name]
            bound[pos] = site
            if sites and decls[site][1] == "Bool":
                wrong[pos] = Problem("wrong type", pos, name, (site,))
                problems.add(wrong[pos])
            else:
                typed.add(pos)
    return Report(bound, blocked, typed, wrong, problems)


def check_example():
    decls = {11: ("x", "Int"), 21: ("x", "Int"), 31: ("flag", "Bool")}
    uses = {41: "x", 42: "missing", 51: "x", 52: "flag", 61: "n"}
    r = check(decls, uses, reversed(decls), reversed(uses), True)
    assert r == reference(decls, uses)
    assert r.display() == [
        (Problem("duplicate", 21, "x", (11,)), (41, 51)),
        (Problem("undefined", 42, "missing"), ()),
        (Problem("wrong type", 52, "flag", (31,)), ()),
    ]
    assert r.bound == {52: 31, 61: 1} and r.typed == {61}
    assert not r.ready(uses)
    # 部分的に成功していても、未検査の位置を成功扱いしない。
    incomplete = check({}, {41: "n", 42: "x"}, (), (41,), False)
    assert not incomplete.problems and not incomplete.ready({41, 42})
    try:
        check(decls, uses, (11, 31), uses, True)
    except ValueError as exc:
        assert str(exc) == "incomplete declaration phase"
    else:
        raise AssertionError("lookup started before all declarations were checked")
    print("example: 5 uses, 2 type checks, 3 diagnostics, incomplete report rejected")


def tables(options, start):
    for n in range(4):
        for items in product(options, repeat=n):
            yield dict(enumerate(items, start))


def check_schedules():
    programs = schedules = 0
    declarations = tuple(product(("x", "y"), ("Int", "Bool")))
    for decls in tables(declarations, 2):
        for uses in tables(("x", "y", "n", "z"), 10):
            expected = reference(decls, uses)
            staged = check(decls, uses, decls, uses, False)
            assert expected == staged
            assert expected.ready(uses) == (not expected.problems)
            display = staged.display()
            programs += 1
            for declarations_first in permutations(decls):
                for visits in permutations(uses):
                    fused = check(decls, uses, declarations_first, visits, True)
                    assert fused == expected and fused.display() == display
                    schedules += 1
    assert (programs, schedules) == (7225, 177241)
    print("schedules:", programs, "inputs,", schedules, "orders OK")


def try_traverse(xs, check_one):
    def step(state):
        i, out = state
        if i == len(xs):
            return Done(Ok(out))
        r = check_one(xs[i])
        if isinstance(r, Err):
            return Done(r)
        return Next((i + 1, out + (r.value,)))
    return drive((0, ()), step)


def check_effects():
    count = different = 0
    for n in range(7):
        for xs in product(("ok", "B", "C"), repeat=n):
            # 処理順にかかわらず、C の診断の表示位置が B より前に来る。
            priority = {"C": 1, "B": 2}
            visits = []

            def read(i):
                visits.append(i)
                return Ok(i) if xs[i] == "ok" else Err(priority[xs[i]])

            positions = tuple(range(n))
            result = try_traverse(positions, read)
            failures = [i for i in positions if xs[i] != "ok"]
            if failures:
                stop = failures[0]
                assert result == Err(priority[xs[stop]])
                assert visits == list(range(stop + 1))
            else:
                assert result == Ok(positions) and visits == list(positions)

            visits.clear()
            all_results = [read(i) for i in positions]
            assert visits == list(positions)
            display = sorted(r.reason for r in all_results if isinstance(r, Err))
            assert display == sorted(priority[xs[i]] for i in failures)
            if display and display[0] != result.reason:
                different += 1
            count += 1
    assert (count, different) == (1093, 423)
    print("ordered checks:", count, "inputs,", different, "different first reports")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Run without -O so that assertions are checked.")
    check_example()
    check_schedules()
    check_effects()
