"""草案の複数章にまたがる反例。宣言の読み取りは本文にある形に限る。"""
from itertools import permutations, product
from pathlib import Path
import re

from check_effects import ROOT, Tx, check_limit, effect_declarations, parse, reject, require_call
from check_modules import examples, read_spec
from check_propagation import Contract, plan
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
    assert first[1:] == ["    defined ⇔ 0 ∈ indices(xs)", "    failed ⇔ false", "    post result = xs[0]"]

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


def classifications():
    declared = {}
    missing = "expected tx effect or final effect"
    for path in sorted(ROOT.parent.rglob("*.effect.wh")):
        module = path.name.removesuffix(".effect.wh")
        source = path.read_text(encoding="utf-8")
        kinds, _ = effect_declarations(source, module)
        for typ, kind in kinds.items():
            name = typ.split(".")[1]
            without = source.replace(f"{kind} effect {name}", f"effect {name}")
            reject(missing, effect_declarations, without, module)
            declared[typ] = kind
    assert declared == {"fs.Fs": "final", "game.Progress": "tx", "ledger.Accounts": "tx",
                        "ledger.Journal": "tx", "ledger.Numbers": "final"}
    for prefix in ("", "tx tx ", "tx final ", "final tx ", "final final ", "other "):
        reject(missing, effect_declarations, prefix + "effect Unused", "mock")
    reject("duplicate effect mock.Disk", effect_declarations,
           "tx effect Disk\nfinal effect Disk", "mock")
    # 分類のないデータを既定の final として扱わない。操作がなくても同じ。
    for kinds in ({}, {"fs.Fs": "unspecified"}):
        reject("invalid effect classification", check_context, set(), ("fs.Fs",), kinds, ("disk",), False)
    print("declarations: 5 types in 3 files, omissions, conflicts and unknown classifications rejected")


def read_all_exits(read):
    # 同じ ReadError を ret と fail で渡す。それぞれの後にもう一件読む。
    result = f"Seq[{read.result}]"
    assert f"): {result} !{{src!readFile}}\n    failed ⇔ false\n    trace result = [ read!" in document("16-effects")
    error = ("ReadError", "offline")
    responses = (error, "NotFound")
    target = Contract(result, frozenset({normal(responses)}))
    for first in (normal(error), fail(error)):
        db = Store(0)
        replies = (first, normal("NotFound"))

        def read_all():
            return normal(tuple(db.call(lambda: end).values[0] for end in replies))

        # final の場合、通常の let でどちらの応答も受け取れる。
        target.check(db.call(read_all, NORMAL))
        # tx に変えたときは束縛前に伝播先を検査する。詰め替えても fail は残る。
        source = Contract(read.result, frozenset(replies))
        if first.failed:
            reject("missing conversion", plan, source, target)
            reject("caller forbids this failure", plan, source, target, {(error,): ((error,),)})
        else:
            plan(source, target)
            target.check(db.tx(read_all))
    print("readAll: final collects both replies, tx needs a non-failing callback")


def effects():
    fs = (ROOT / "fs.effect.wh").read_text(encoding="utf-8")
    assert fs in document("16-effects")
    kinds, operations = effect_declarations(fs, "fs")
    signature, = [s for s in read_spec(ROOT, "source").splitlines() if s.startswith("fn load(")]
    load = parse(signature, operations, set())[0]

    # readAll の関数引数と source.load を照合する。実体は上限から補わない。
    callback, = re.findall(r"^    read: fn(\(f: .+)$", document("16-effects"), re.M)
    read, names, _ = parse("fn read" + callback, operations, set())
    assert (read.effects, read.values, read.result, read.allowed) == (
        load.effects, load.values, load.result, load.allowed)
    assert read.effects == ("fs.Fs",) and read.allowed == {(0, "readFile")}
    assert "f: fn(A): B !E" in document("03-higher-order")
    reject("effect argument mismatch", require_call, read, names, load, ())
    required = require_call(read, names, load, ("f",))
    check_limit(required, read.allowed)
    reject("effect exceeds limit", check_limit, {(0, "writeFile")}, read.allowed)
    # 読み書き、load の公開上限、関数引数への置換後の許可を同じ規則で検査する。
    assert kinds == {"fs.Fs": "final"}
    bounds = [{(0, op)} for op in sorted(operations["fs.Fs"])] + [load.allowed, required]
    cases = 0
    for kind in ("tx", "final"):
        revised = fs.replace("final effect Fs", f"{kind} effect Fs")
        classification, ops = effect_declarations(revised, "fs")
        assert ops == operations and classification == {"fs.Fs": kind}
        context = (load.effects, classification, ("disk",))
        for direct in bounds:
            grouped = {Tx(frozenset(direct))}
            if kind == "tx":
                reject("tx required", check_context, direct, *context, False)
                check_context(direct, *context, True)
                check_context(grouped, *context, False)
            else:
                check_context(direct, *context, False)
                reject("cannot participate", check_context, direct, *context, True)
                reject("cannot participate", check_context, grouped, *context, False)
            reject("nested tx", check_context, grouped, *context, True)
            cases += 4
        # 読み終えたデータを使うだけなら、その場所に新しい読み取りの許可は要らない。
        check_context(set(), load.effects, classification, ("disk",), True)
    assert cases == 32
    read_all_exits(read)
    print(f"effects: {cases} contexts, callback signature, missing instance and excess permission OK")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Run without -O so that assertions are checked.")
    searches()
    aggregation()
    classifications()
    effects()
