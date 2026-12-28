"""第2・13章。判定に必要な根拠、重複する検査、取引の内外の出口を照合する。"""

from itertools import product

from check_notation import BLOCK
from check_review import document
from check_static import decision
from check_transactions import Store, Violation, fail, normal


KEY = "path ∈ dom(files)"
LINE = "0 ∈ indices(files[path])"


def first_line():
    block, = (b for b in BLOCK.findall(document("02-functions")) if b.startswith("fn firstLine("))
    signature, *conditions, failure, post, start, body, end = block.strip().splitlines()
    assert signature == "fn firstLine(files: Text ⇀ Seq[Text], path: Text): Text"
    assert all(c.strip().startswith("pre ") for c in conditions)
    assert failure.strip() == "failed ⇔ false"
    assert (start, body.strip(), end) == ("{", "files[path][0]", "}")
    assert post.strip() == "post result = " + body.strip()
    return tuple(c.strip().removeprefix("pre ") for c in conditions)


def plan(conditions, incoming):
    # 同じ files と path について、全ての流入経路で成立する事実だけを引き継ぐ。
    known = set.intersection(*incoming)
    tests = []
    for index, condition in enumerate(conditions, 1):
        safe = condition == KEY or (condition == LINE and KEY in known)
        action = decision(condition in known, executable=safe)
        if action == "unproved":
            raise ValueError(condition)
        if action == "runtime":
            tests.append((index, condition))
        known.add(condition)
    assert {KEY, LINE} <= known  # 本体の二つの読み取りは安全。戻り値は post の右辺そのもの。
    return tests


def execute(tests, files, path):
    for index, condition in tests:
        valid = path in files if condition == KEY else len(files[path]) > 0
        if not valid:
            return "pre", index
    return "value", files[path][0]


def check_entries():
    conditions = first_line()
    assert conditions == (KEY, LINE)
    all_tests = plan(conditions, [set()])
    assert all_tests == [(1, KEY), (2, LINE)]
    assert plan(conditions, [{KEY}, {KEY, LINE}]) == [(2, LINE)]
    assert plan(conditions, [set(), {KEY, LINE}]) == all_tests
    assert not plan(conditions, [{KEY, LINE}])
    try:
        plan(conditions[::-1], [set()])
    except ValueError as error:
        assert error.args == (LINE,)
    else:
        raise AssertionError("unguarded read")

    # 各キーの状態は欠落、空列、最初の行が空、二行。事前の分岐は実際に評価する。
    paths = ("a", "b")
    states = (None, (), ("",), ("one", "two"))
    snapshots = [{p: xs for p, xs in zip(paths, pair) if xs is not None}
                 for pair in product(states, repeat=2)]
    count = 0
    counts = [0, 0, 0]
    for files, path, guard in product(snapshots, paths, range(3)):
        facts = set()
        if guard >= 1 and path in files:
            facts.add(KEY)
            if guard == 2 and files[path]:
                facts.add(LINE)
        baseline = execute(all_tests, files, path)
        tests = plan(conditions, [facts])
        assert execute(tests, files, path) == baseline
        counts[len(tests)] += 1
        count += 1
    assert counts == [16, 32, 48]

    print(f"firstLine: {count} paths agree, 0/1/2 preconditions left: {counts}, reversed pre rejected")

    # 片方のキーを更新するとき、別のキーについては確認済みの根拠を保てる。
    failures = set()
    updates = 0
    for old, path, changed, xs in product(snapshots, paths, paths, states):
        if not old.get(path):
            continue
        new = old.copy()
        if xs is None:
            new.pop(changed, None)
        else:
            new[changed] = xs
        facts = {KEY, LINE} if path != changed else set()
        expected = execute(all_tests, new, path)
        assert execute(plan(conditions, [facts]), new, path) == expected
        if expected[0] == "pre":
            # 古い根拠で二条件とも消すと、先に報告すべき pre を通り越す。
            try:
                execute([], new, path)
            except (KeyError, IndexError) as error:
                failures.add((expected[1], type(error)))
        updates += 1
    assert failures == {(1, KeyError), (2, IndexError)}
    print(f"updates: {updates} paths agree, stale facts would bypass both violation sites")


def check_exits():
    # 型は ℕ or none。defined ⇔ p、failed ⇔ q、post result > 0、post result = 1。
    # ここでは本体から来た候補を直接渡し、静的に棄却されるものも含めて順序を調べる。
    def validate(end, p, q):
        if end.values and end.values[0] < 0:
            raise Violation("type")
        end.check(defined=p, failed_iff=lambda _: q)
        if end.values:
            value, = end.values
            if value <= 0:
                raise Violation("post 1")
            if value != 1:
                raise Violation("post 2")

    def run(end, p, q, inside):
        db = Store(0)

        def body():
            db.work += 1
            return end

        def checked(callee):
            return db.call(callee, lambda candidate: validate(candidate, p, q), defined=None)

        try:
            result = db.tx(lambda: checked(body)) if inside else checked(lambda: db.tx(body))
        except Violation as error:
            result, = error.args
        return result, db.visible, len(db.publications)

    count = 0
    failures = set()
    candidates = ((), (-1,), (0,), (1,), (2,))
    flags = (False, True)
    for values, failed, p, q, inside in product(candidates, flags, flags, flags, flags):
        end = (fail if failed else normal)(*values)
        # 一度に複数の条件に違反する場合も、先に要求する条件を報告する。
        violations = [
            ("type", values == (-1,)),
            ("defined", bool(values) != p),
            ("failed", failed != q),
            ("post 1", values in ((-1,), (0,))),
            ("post 2", bool(values) and values != (1,)),
        ]
        expected = next((name for name, wrong in violations if wrong), end)
        if expected != end:
            failures.add(expected)
        committed = int(not failed and (not inside or expected == end))
        assert run(end, p, q, inside) == (expected, committed, committed)
        count += 1
    assert failures == {"type", "defined", "failed", "post 1", "post 2"}
    print(f"exits: {count} cases, all four exits, five violation sites and tx publication checked")


if __name__ == "__main__":
    check_entries()
    check_exits()
