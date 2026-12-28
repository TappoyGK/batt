"""第18章。同じ tx の中で呼び出しをまとめ直しても、更新と出口が変わらないことを照合する。"""
from itertools import combinations, product
from string import ascii_uppercase

from check_effects import Rejected, Tx, reject
from check_transactions import FAILED_IFF_ERR, Store, Violation, fail, normal, check_context


def trees(start, stop):
    """葉の順を保つ二分木。整数は一回の呼び出し、組は二つをまとめた関数。"""
    if start + 1 == stop:
        yield start
        return
    for middle in range(start + 1, stop):
        for left in trees(start, middle):
            for right in trees(middle, stop):
                yield left, right


def trace(tree, ends, proceeds):
    # 各葉は自分の文字を末尾に追加する。子の呼び出しから戻った時だけ次の枝を決める。
    db = Store("")
    reads = []

    def visit(node):
        assert db.visible == "" and not db.publications
        if isinstance(node, int):
            reads.append(db.work)
            db.work += ascii_uppercase[node]
            return ends[node]
        left, right = node
        end = db.call(lambda: visit(left), defined=None)
        if proceeds(end):
            return db.call(lambda: visit(right), defined=None)
        return end

    result = db.tx(lambda: visit(tree))
    assert db.work == db.visible
    assert db.publications == ([] if result.failed else [db.visible])
    return result, db.visible, reads


def sequential(ends, proceeds):
    """関数に分けず、一列に並べた操作から答えを直接求める。"""
    stop = next((i for i, end in enumerate(ends) if end.failed or not proceeds(end)), len(ends) - 1)
    final = ends[stop]
    writes = "" if final.failed else ascii_uppercase[:stop + 1]
    return final, writes, [ascii_uppercase[:i] for i in range(stop + 1)]


def check_regrouping(name, exits, proceeds):
    count = 0
    for size in range(1, 6):
        layouts = list(trees(0, size))
        for ends in product(exits, repeat=size):
            expected = sequential(ends, proceeds)
            for tree in layouts:
                assert trace(tree, ends, proceeds) == expected
                count += 1
    print(f"{name}: {count} trees agree on exits, reads and committed writes")


def check_guarantees():
    # 第18章の transfer では、異常終了と Err が対応する。
    values = (normal("Ok"), fail("Ok"), normal("Err"), fail("Err"))
    accepted = []
    for end in values:
        try:
            end.check(FAILED_IFF_ERR, defined=True)
        except Violation:
            continue
        accepted.append(end)
    assert accepted == [normal("Ok"), fail("Err")]
    assert all(not e.failed for e in accepted if e.values == ("Ok",))
    # 正常な Err の伝播では、それまでの更新が残る。
    ends = (normal("Ok"), normal("Err"), normal("Ok"))
    assert trace((0, (1, 2)), ends, lambda e: e.values == ("Ok",)) == (
        normal("Err"), "AB", ["", "A"])
    # fail Ok でも第三の操作は呼ばれず、先行する書き込みまで消える。
    ends = normal("Ok"), fail("Ok"), normal("Ok")
    for tree in trees(0, 3):
        assert trace(tree, ends, lambda e: e.values == ("Ok",)) == (
            fail("Ok"), "", ["", "A"])


def check_effects():
    # 第16章の実引数への置換を済ませた同じ環境で上限を合成する。
    types = ("Accounts", "Journal", "Numbers", "Device")
    kinds = dict(zip(types, ("tx", "tx", "final", "final")))
    atoms = ((0, "debit"), (0, "credit"), (1, "accept"), (2, "issue"), (3, "read"))
    bounds = [frozenset(atom for atom, present in zip(atoms, bits) if present)
              for bits in product((False, True), repeat=len(atoms))]
    for shared in (True, False):
        instances = ("bank", "bank", "seq", "device")
        groups = (frozenset({("Accounts", "bank"), ("Journal", "bank")}),) if shared else ()
        admissible = {}
        for bound in bounds:
            try:
                check_context(bound, types, kinds, instances, True, groups)
                admissible[bound] = True
            except Rejected:
                admissible[bound] = False

        def combine(a, b):
            if a is None or b is None or not admissible[a | b]:
                return None
            return a | b

        valid = 0
        for a, b, c in product(bounds, repeat=3):
            total = a | b | c
            caps = {i for i, _ in total}
            allowed = not caps & {2, 3}
            if not shared and {0, 1} <= caps:
                allowed = False
            expected = total if allowed else None
            assert combine(combine(a, b), c) == combine(a, combine(b, c)) == expected
            valid += expected is not None
        print(f"joint={shared}: {valid}/{len(bounds)**3} permitted, both groupings agree")


def overlapping_groups():
    types = ("Accounts", "Journal", "Journal")
    kinds = {"Accounts": "tx", "Journal": "tx"}
    instances = ("bank", "bank", "audit")
    participants = frozenset(zip(types, instances))
    pairs = tuple(map(frozenset, combinations(participants, 2)))
    operations = frozenset({(0, "debit"), (1, "accept"), (2, "accept")})
    separate = {Tx(frozenset(ops)) for ops in combinations(operations, 2)}
    # 三つのどの二者で取引できても、三者をまとめてよいとは限らない。
    check_context(separate, types, kinds, instances, False, pairs)
    reject("no joint commit", check_context, {Tx(operations)}, types, kinds, instances, False, pairs)
    check_context({Tx(operations)}, types, kinds, instances, False, (participants,))
    check_context(separate, types, kinds, instances, False, (participants,))
    # 二つの Journal が同じ実体なら二者の保証で足りる。
    check_context({Tx(operations)}, types, kinds, ("bank", "bank", "bank"), False, pairs)
    print("joint: pairwise guarantees do not cover a triple, aliases counted once")


if __name__ == "__main__":
    replies = normal("Ok"), fail("Ok"), normal("Err"), fail("Err")
    check_regrouping("pattern", replies, lambda e: e.values == ("Ok",))
    optional = normal("v"), fail("v"), normal(), fail()
    check_regrouping("absence", optional, lambda e: bool(e.values))
    fallback = normal(), fail(), normal("v"), fail("v")
    check_regrouping("fallback", fallback, lambda e: not e.values)
    check_guarantees()
    check_effects()
    overlapping_groups()
