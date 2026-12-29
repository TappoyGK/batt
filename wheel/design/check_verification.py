"""仕様10の検証器を検査する。wheel の利用者が書くテストケースにはしない。"""
from itertools import islice
import json
from pathlib import Path
import sqlite3
from tempfile import TemporaryDirectory

from check_effects import reject
from explore import (Budget, Search, candidate, connect, coordinates, instance, payment,
                     restore, samples, serial, text_at)
from verification import Incomplete, Run


def change(model, path, old, new):
    original = model.files[path]
    assert original.count(old) == 1
    return {path: original.replace(old, new)}


def finite():
    # pre を満たす入力が 0 件だと分かるのは全域を確認した場合だけ。
    for typ, expected in (("Bool", "empty"), ("ℕ", "incomplete")):
        signature = f"fn f(x: {typ}): Bool"
        files = {"m.spec.wh": signature + "\n    pre false", "m.wh": "impl " + signature + " ≔ true"}
        empty = Search("f", Budget(cases=2), package=("spec", "m"), sources=files).run()
        assert (empty.status, empty.checked, empty.excluded) == (expected, 0, 2)
    damage = Search("damage")
    result = damage.run()
    assert (result.status, result.checked) == ("exhaustive", 16)
    assert Search("powers").run().checked == 4
    short = Search("damage", Budget(cases=15)).run()
    assert (short.status, short.checked) == ("incomplete", 15)
    assert Search("damage", Budget(steps=1)).run().status == "incomplete"
    wrong = change(damage, "duel.wh", "defense = port.C then 3", "defense = port.C then 2")
    bug = Search("damage", changes=wrong).run()
    assert (bug.status, bug.witness) == ("counterexample", (("A", "C"), ()))
    with TemporaryDirectory() as tmp:
        cache = Path(tmp) / "finite.db"
        limited = Search("damage", Budget(cases=4), wrong)
        assert limited.run(cache).status == "incomplete"
        assert limited.run(cache).witness == bug.witness
        assert Search("damage", Budget(cases=15)).run(cache).status == "incomplete"
        assert damage.run(cache).checked == 16
    assert Search("remaining").run().status == "sampled"
    print("damage: 16/16 exhaustive, 15/16 incomplete, changed armor rejected at A,C")


def private():
    points = Search("points")
    wrong = change(points, "health.wh/points.wh", "Hp(n) ↦ n", "Hp(_) ↦ 0")
    result = Search("points", changes=wrong).run()
    assert result.status == "counterexample" and result.witness == ((1,), ())
    weak = {k: v.replace("    post h = Hp(result)\n", "") for k, v in wrong.items()}
    assert Search("points", changes=weak).run().status == "sampled"
    # 呼び出されていない非公開関数でも、定義側で直接検査できる。
    extra = {"health.wh/extra.wh": """fn unused(x: ℕ): ℕ
    pre x > 0
    post result = x
{ if x < 12 then x else 0 }
"""}
    hidden = Search("unused", changes=extra, package=("overload", "health"))
    result = hidden.run()
    assert result.status == "counterexample" and result.excluded == 1
    assert result.witness[0][0] >= 12
    print("private: points(Hp(1)) rejected, unused function reached directly, pre excludes 0")


def rank(values):
    # 列挙側の逆変換。任意の有限な組に対応する番号を構成する。
    result = 0
    for n in reversed(values):
        width = (n + 1).bit_length() - 1
        low = (n + 1) ^ (1 << width)
        result = (result << (2 * width + 1)) + (low << (width + 1)) + (1 << width) - 1
    return result


def full_space():
    for values in [(0, 0), (1001, 0, 17), (0, 1 << 512, 1, 1), (1 << 24000, 3)]:
        assert tuple(islice(coordinates(rank(values)), len(values))) == values
        assert restore(json.loads(json.dumps(serial(values)))) == values
    assert [text_at(n) for n in (0, 1, 0xD800, 0xD801, 0x10F800, 0x10F801)] == [
        "", "\0", "\ud7ff", "\ue000", "\U0010ffff", "\0\0"]
    # パスと応答は独立に選べる。入金先残高、閉鎖、口座の別名、既存の履歴も固定しない。
    pair = candidate("load", coordinates(rank((0xD801, 0x10F801))), 1)
    assert pair == ("\ue000", "\0\0")
    decisions = (101, 3, 8, 1, 1, 3, 1, 5000, 0, 1, 8, 1, 2000, 0, 1, 9, 0, 1, 0,
                 1, 8, 9, 3, 0, 1, 0)
    inputs = candidate("transfer", coordinates(rank(decisions)), 1)
    assert inputs == ((101, 3, 8, 2), ((3, 5000), (8, 2000)), (9,), (((8, 9, 3, 1), 1),))
    outcomes = list(Search("transfer").paths(inputs))
    assert len(outcomes) == 2
    for end, run in outcomes:
        visible = run.store.visible
        assert visible["ledger"]["balance"][8] == (2000 if end.failed else 2002)
        assert len(visible["ledger"]["history"]) == (1 if end.failed else 2)
    # 旧上限の直後だけを誤る関数と、ホストの標準の十進変換桁数を超えた値。
    points = Search("points")
    for digits in ("1001", "1" + "0" * 5000):
        wrong = change(points, "health.wh/points.wh", "Hp(n) ↦ n",
                       "Hp(n) ↦ if n = " + digits + " then 0 else n")
        report = Search("points", changes=wrong).run()
        assert report.status == "counterexample" and report.witness[0] == (
            1001 if digits == "1001" else 10 ** 5000,)
    a = list(islice(samples("remaining", Budget(seed=37), 2), 128))
    b = list(islice(samples("remaining", Budget(seed=37), 2, start=70), 58))
    assert a[70:] == b
    assert any(x > 1000 and y > 1000 for x, y in a)
    transfers = islice(samples("transfer", Budget(seed=73), 1), 192)
    assert any(n > 1000 and p != q and p not in closed and q not in closed
               and dict(balances).get(p) == n + 1 and q in dict(balances)
               for (_, p, q, n), balances, closed, _ in transfers)
    print("domain: arbitrary tuples, Unicode, initial ledger and history, violations at 1001 and 10^5000")


def resume():
    with TemporaryDirectory() as tmp:
        cache = Path(tmp) / "search.db"
        settings = Budget(cases=8, seed=37)
        base = Search("points", settings)
        first = base.run(cache)
        second = Search("points", settings).run(cache)
        assert (first.checked, second.checked, second.reused) == (8, 8, 8)
        with sqlite3.connect(cache) as db:
            assert db.execute("SELECT COUNT(DISTINCT input) FROM samples").fetchone() == (16,)
        db.close()
        wrong = change(base, "health.wh/points.wh", "Hp(n) ↦ n", "Hp(n) ↦ if n = 2 then 0 else n")
        failed = Search("points", settings, wrong).run(cache)
        assert failed.witness == ((2,), ()) and failed.reused == 0
        repaired = change(base, "health.wh/points.wh", "Hp(n) ↦ n", "Hp(n) ↦ n + 0")
        again = Search("points", Budget(cases=1), repaired).run(cache)
        assert (again.checked, again.reused) == (1, 0)
        with sqlite3.connect(cache) as db:
            assert db.execute("SELECT input FROM samples ORDER BY rowid DESC LIMIT 1").fetchone() == ("[2]",)
        db.close()
        cut = Search("load", Budget(paths=1)).run(cache)
        assert (cut.status, cut.checked, cut.paths) == ("incomplete", 0, 1)
        full = Search("load", Budget(cases=1)).run(cache)
        assert (full.paths, full.reused) == (6, 0)
        # 毎回一件でも除外された 0 に留まらない。入力が未完了なら再試行する。
        positive = change(base, "health.wh/points.wh", "    failed ⇔ false",
                          "    pre h ≠ Hp(0)\n    failed ⇔ false")
        search = Search("points", Budget(cases=1), positive)
        fresh = Path(tmp) / "positive.db"
        assert search.run(fresh).excluded == 1
        assert search.run(fresh).checked == 1
        money = Search("transfer")
        money.run(cache)
        stricter = change(money, "ledger.tx.wh", "n > before.balance", "n ≥ before.balance")
        changed = Search("transfer", changes=stricter).run(cache)
        assert changed.status == "counterexample" and changed.reused == 0
        assert changed.detail.startswith("post[2] fees.spec.wh:")
        assert changed.operations == (("Ledger!debit", "fail Err(Insufficient)"),)
        assert changed.observed == "fail Err(Insufficient)"
    print("cache: 8 + 8 distinct, witness first after repair, no stale results on effect change or cut")


def environment():
    load = Search("load")
    exits = [end for end, run in load.paths(("好きなパス", "空でない応答"))]
    assert len(exits) == 6 and sum(end.failed for end in exits) == 3
    assert {end.values[0].fields for end in exits} == {(), ("空でない応答",)}
    strong = change(load, "source.spec.wh", "!{src!readFile}", "!{src!readFile}\n    failed ⇔ false")
    assert Search("load", changes=strong).run().status == "counterexample"
    # 現行の fs.effect.wh ではエラーという名前でも正常終了を許す。
    assumption = change(load, "source.spec.wh", "!{src!readFile}", """!{src!readFile}
    post match result {
        fs.ReadError(_) ↦ failed
        _ ↦ true
    }""")
    counter = Search("load", changes=assumption).run()
    assert counter.status == "counterexample" and counter.observed.startswith("ret ReadError(")
    # 提供者が同じ条件を保証すると、応答の候補から ret ReadError だけが消える。
    promised = change(load, "fs.effect.wh", "): ReadResult", """): ReadResult
    post match result {
        ReadError(_) ↦ failed
        _ ↦ true
    }""")
    model = Search("load", changes=assumption | promised)
    assert len(list(model.paths(("path", "text")))) == 5
    # 別の宣言で四つの出口を確認する。値を伴わない出口では post を評価しない。
    optional = {name: src.replace(": fs.ReadResult", ": Text or none")
                .replace("): ReadResult", '): Text or none\n    post result ≠ ""')
                for name, src in load.files.items()}
    model = Search("load", changes=optional)
    for text, expected in (("", {()}), ("a", {(), ("a",)})):
        ends = {(e.failed, e.values) for e, _ in model.paths(("path", text))}
        assert ends == {(failed, values) for failed in (False, True) for values in expected}
    spawn = Search("spawn")
    run = Run(spawn.program)
    a, b = (run.call_routine(spawn.root, ()).values[0] for _ in range(2))
    assert a != b
    other = Run(spawn.program).call_routine(spawn.root, ()).values[0]
    assert other not in (a, b)
    # 一つの Ledger を要求する関数に二実体を渡す環境を拒否する。
    transfer = Search("transfer")
    reject("effect arity", connect, transfer.program, transfer.root, ("a", "b"))
    outcomes = list(transfer.paths(payment(4, 2, "open")))
    assert len(outcomes) == 2
    for end, run in outcomes:
        assert len(run.trace) == 3
        if end.failed:
            assert run.store.visible == instance("transfer", payment(4, 2, "open"))[0]
            assert not run.store.publications
        else:
            assert run.store.visible["ledger"]["balance"] == {0: 1, 1: 3}
            assert len(run.store.publications) == len(run.store.visible["ledger"]["history"]) == 1
    wrong = change(transfer, "fees.wh", "credit(t.target, n)", "credit(t.target, n + 1)")
    result = Search("transfer", changes=wrong).run()
    assert result.status == "counterexample" and result.witness[0] == payment(1, 1, "self")
    assert result.detail.startswith("post[4] fees.spec.wh:") and result.observed == "ret Ok"
    assert [op for op, _ in result.operations] == ["Ledger!debit", "Ledger!credit", "Ledger!recordWithFee"]
    # accept の正常な Err(Unavailable) 経路は履歴が未指定。暗黙の保存を仮定しない。
    state, args = instance("transfer", payment(4, 2, "open"))
    accept = transfer.program.operations[("type", "ledger.tx.wh", "Ledger"), "accept"]
    run = Run(transfer.program, state)
    try:
        run.store.tx(lambda: run.call_routine(accept, args[1:], "ledger"))
    except Incomplete as error:
        assert "unspecified after" in str(error)
    else:
        raise AssertionError("unspecified state")
    assert run.store.visible == state and not run.store.publications
    print("effects: readFile 6 exits, 5 with post, optional 4 exits, fresh IDs, commit/rollback, unspecified history incomplete")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Run without -O so that assertions are checked.")
    finite()
    full_space()
    private()
    resume()
    environment()
