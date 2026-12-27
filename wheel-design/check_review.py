"""草案の複数章にまたがる反例。宣言の読み取りは本文にある形に限る。"""
from itertools import permutations, product
from pathlib import Path
import re

from check_effects import ROOT, Rejected, check_limit, parse, reject, require_call
from check_modules import examples, read_spec
from check_transactions import NORMAL, Store, Violation, check_context, fail, normal


def document(name):
    return (Path(__file__).parent / (name + ".md")).read_text(encoding="utf-8")


def search_contract(chapter, name):
    block, = re.findall(rf"^fn {name}\[.*\n(?:    .+\n)+", document(chapter), re.M)
    return block.splitlines()


def searches():
    get = search_contract("06-errors", "get")
    assert get == search_contract("18-transactions", "get") == search_contract("notation", "get")
    first = search_contract("06-errors", "first")
    assert get[1:] == ["    defined ⇔ k ∈ dom(m)", "    failed ⇔ false", "    post result = m[k]"]
    assert first[1:] == ["    defined ⇔ len(xs) > 0", "    failed ⇔ false", "    post result = xs[0]"]

    # 定義域と、渡すなら 7 という値の条件だけはすべての候補で満たす。
    for values in ((), (7,)):
        ok, bad = normal(*values), fail(*values)
        results = []
        for guarantee, rule in ((None, None), (NORMAL, None), (None, lambda defined: False)):
            exits = []
            for end in (ok, bad):
                try:
                    end.check(guarantee, defined=bool(values), failed_iff=rule)
                except Violation:
                    continue
                exits.append(end)
            results.append(exits)
        assert results == [[ok, bad], [ok] if values else [ok, bad], [ok]]

    # 伝播先も不在を許す。弱い契約で許される二つの不在を同じ tx の or に渡す。
    def fallback(end):
        db = Store(0)

        def body():
            db.work = 1
            found = db.call(lambda: end, NORMAL, defined=False)
            return found if found.values else normal(0)

        return db.tx(body), db.visible

    assert fallback(normal()) == (normal(0), 1)
    assert fallback(fail()) == (fail(), 0)
    print("first/get: 3 contracts on 4 exits, ret none continues and fail none rolls back")


def aggregation():
    header, _ = examples()
    for name in ("points", "loss", "remaining"):
        assert re.search(rf"^fn {name}\(.*\n    post ¬failed$", header, re.M)

    def evaluate(order, failing):
        db = Store(0)

        def body():
            total = 0
            for n in order:
                # 一つの純粋な実装を、fail を選ぶ入力の集合で指定する。
                end = fail(n) if n in failing else normal(n)
                assert end.values == (n,)  # post result = n
                total += db.call(lambda: end).values[0]
            return normal(total)

        return db.tx(body)

    checked = ambiguous = 0
    for keys in ((1, 2), (1, 2, 3)):
        for flags in product((False, True), repeat=len(keys)):
            failing = {n for n, flag in zip(keys, flags) if flag}
            observed = {evaluate(order, failing) for order in permutations(keys)}
            expected = {fail(n) for n in failing} if failing else {normal(sum(keys))}
            assert observed == expected
            checked += 1
            ambiguous += len(observed) > 1
    assert (checked, ambiguous) == (12, 5)
    print("unordered sum in tx: 5 of 12 pure implementations expose iteration order")


def effects():
    # 同じ Fs 操作を、分類と位置だけを変えて第18章の検査に通す。
    fs = (ROOT / "fs.effect.wh").read_text(encoding="utf-8")
    operations = {"fs.Fs": set(re.findall(r"^fn Fs!(\w+)\(", fs, re.M))}
    signature, = [s for s in read_spec(ROOT, "source").splitlines() if s.startswith("fn load(")]
    load = parse(signature, operations, set())[0]
    matrix = {}
    for kind in ("effect", "final", "tx"):
        legal = []
        for inside in (False, True):
            try:
                check_context(load.allowed, load.effects, {"fs.Fs": kind}, ("disk",), inside)
            except Rejected as error:
                assert str(error) == ("cannot participate" if inside else "tx required")
                legal.append(False)
            else:
                legal.append(True)
        matrix[kind] = legal
    assert matrix == {"effect": [True, False], "final": [True, False], "tx": [False, True]}

    # readAll の関数引数と source.load を照合する。実体は上限から補わない。
    callback, = re.findall(r"^    read: fn(\(f: .+)$", document("16-effects"), re.M)
    read, names, _ = parse("fn read" + callback, operations, set())
    assert (read.effects, read.values, read.result, read.allowed) == (
        load.effects, load.values, load.result, load.allowed)
    assert read.effects == ("fs.Fs",) and read.allowed == {(0, "read_file")}
    assert "f: fn(A): B !E" in document("03-higher-order")
    reject("effect argument mismatch", require_call, read, names, load, ())
    required = require_call(read, names, load, ("f",))
    check_limit(required, read.allowed)
    reject("effect exceeds limit", check_limit, {(0, "write_file")}, read.allowed)
    print("effects: 6 contexts, callback signature, missing instance and excess permission OK")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Run without -O so that assertions are checked.")
    searches()
    aggregation()
    effects()
