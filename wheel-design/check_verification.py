"""仕様10の検証器を検査する。wheel の利用者が書くテストケースにはしない。"""
from pathlib import Path
import sqlite3
from tempfile import TemporaryDirectory

from check_effects import reject
from explore import Budget, Search, connect, instance
from verification import Incomplete, Run


def change(model, path, old, new):
    original = model.files[path]
    assert original.count(old) == 1
    return {path: original.replace(old, new)}


def finite():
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
    assert Search("remaining").run().status == "sampled"
    print("damage: 16/16 exhaustive, 15/16 incomplete, changed armor rejected at A,C")


def private():
    points = Search("points")
    wrong = change(points, "health.wh/points.wh", "Hp(n) ↦ n", "Hp(n) ↦ 0")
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
        assert (full.paths, full.reused) == (10, 0)
        money = Search("transfer")
        money.run(cache)
        stricter = change(money, "ledger.effect.wh", "n > before.balance", "n ≥ before.balance")
        changed = Search("transfer", changes=stricter).run(cache)
        assert changed.status == "counterexample" and changed.reused == 0
        assert changed.detail.startswith("post[2] fees.spec.wh:")
        assert changed.operations == (("Accounts!debit", "fail Err(Insufficient)"),)
        assert changed.observed == "fail Err(Insufficient)"
    print("cache: 8 + 8 distinct, witness first after repair, no stale results on effect change or cut")


def environment():
    load = Search("load")
    exits = [end for end, run in load.paths(("",))]
    assert len(exits) == 10 and sum(end.failed for end in exits) == 5
    strong = change(load, "source.spec.wh", "!{src!readFile}", "!{src!readFile}\n    failed ⇔ false")
    assert Search("load", changes=strong).run().status == "counterexample"
    spawn = Search("spawn")
    run = Run(spawn.program)
    a, b = (run.call_routine(spawn.root, ()).values[0] for _ in range(2))
    assert a != b
    # 共有する二実体を一緒に確定できない環境は、最初の操作より前に拒否する。
    transfer = Search("transfer")
    reject("no joint commit", connect, transfer.program, transfer.root, ("accounts", "journal"), ())
    outcomes = list(transfer.paths((4, 2, "open", False)))
    assert len(outcomes) == 2
    for end, run in outcomes:
        assert len(run.trace) == 3
        if end.failed:
            assert run.store.visible == instance("transfer", (4, 2, "open", False))[0]
            assert not run.store.publications
        else:
            assert run.store.visible["accounts"]["balance"] == {"p": 1, "q": 3}
            assert len(run.store.publications) == len(run.store.visible["journal"]["history"]) == 1
    wrong = change(transfer, "fees.wh", "credit(t.target, n)", "credit(t.target, n + 1)")
    result = Search("transfer", changes=wrong).run()
    assert result.status == "counterexample" and result.witness[0] == (1, 1, "self", False)
    assert result.detail.startswith("post[4] fees.spec.wh:") and result.observed == "ret Ok"
    assert [op for op, _ in result.operations] == ["Accounts!debit", "Accounts!credit", "Journal!recordWithFee"]
    # accept の正常な Err(Unavailable) 経路は履歴が未指定。暗黙の保存を仮定しない。
    state, args = instance("transfer", (4, 2, "open", False))
    accept = transfer.program.operations[("type", "ledger.effect.wh", "Journal"), "accept"]
    run = Run(transfer.program, state)
    try:
        run.store.tx(lambda: run.call_routine(accept, args[2:], "journal"))
    except Incomplete as error:
        assert "unspecified after" in str(error)
    else:
        raise AssertionError("unspecified state")
    assert run.store.visible == state and not run.store.publications
    print("effects: readFile 10 sample exits, fresh IDs, commit/rollback, unspecified history incomplete")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Run without -O so that assertions are checked.")
    finite()
    private()
    resume()
    environment()
