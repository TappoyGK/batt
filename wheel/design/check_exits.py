"""仕様07。例の本体を名前解決し、枝の合流、伝播、取引ごとの出口を照合する。"""
from dataclasses import replace
from functools import partial
from itertools import product
from pathlib import Path

from check_confirmation import FIRST, SECOND, Ledger, Stopped
from check_declarations import parse_file
from check_expressions import parse
from check_names import EXAMPLES, provide, public, source_files
from check_notation import BLOCK
from check_review import document
from check_transactions import CREDIT, DEBIT, NORMAL, Accounts, State, Store, Violation, fail, normal
from effects import Effects
from evaluation import Case, Evaluation, receive
from names import Scope


HEADER, BRANCHES, CHOICE = BLOCK.findall(document("spec/07-evaluation"))


def patterns():
    source, = (s for s in BLOCK.findall(document("spec/02-expressions")) if s.startswith("type Door ≔"))
    scope = Scope(provide({"m.spec.wh": "", "m.wh": source}), "m.wh")
    fn, = (d for d in scope.unit.declarations if d.name == "canEnter")
    body = scope.term(fn.body, scope.routine(fn)[1])
    opened, closed, locked = (scope.lookup(name, "value") for name in ("Open", "Closed", "Locked"))
    for door, n, expected in ((Case(opened), 3, True), (Case(closed), 3, False),
                              (Case(locked, (2,)), 2, True), (Case(locked, (2,)), 3, False)):
        assert receive(Evaluation().body(body, ((door, n),))) is expected
    print("patterns: canEnter distinguishes Open, Closed and both key comparisons")


def choice_body():
    files = {
        "store.tx.wh": "tx Source { fn read(): ℕ\n    may fail\n}",
        "sample.platform.wh": "use store",
        "m.spec.wh": "on sample",
        "m.wh": "on sample\n" + CHOICE + "\nfn next(n: ℕ): ℕ\n    failed ⇔ false\n{ n + 1 }",
    }
    pkg = provide(files)
    scope = Scope(pkg, "m.wh")
    d, = (d for d in scope.unit.declarations if d.name == "choose")
    Effects(pkg).body("m.wh", d)
    return scope.term(d.body, scope.routine(d)[1])


def branches():
    scope = Scope(public({"m.spec.wh": HEADER}), "m.spec.wh")
    bodies = {d.name: scope.term(d.body, scope.routine(d)[1])
              for d in parse_file(Path("m.wh"), BRANCHES.encode()).declarations}

    def tree(source):
        return scope.term(parse(source, body=True), {"p": ("local", 0), None: 1})

    bodies["tail"] = tree("if p then read() else 0")
    bodies["abort"] = tree("let n: ℕ ≔ if p then fail read() else 0\nnext(n)")
    bodies["lambda"] = tree("let n: ℕ ≔ (x ↦ if p then ret x else 0)(3)\nnext(n)")
    bodies["inner"] = choice_body()
    count = 0
    for p, source, active in product((True, False), (normal(3), fail(3)), (False, True)):
        for name, body in bodies.items():
            if active and name == "inner":
                continue  # 入れ子の tx は不可。
            ev = Evaluation()
            trace = []

            def read():
                trace.append("read")
                return source

            def advance(n):
                trace.append("next")
                return normal(n + 1)

            ev.register(("value", "m.spec.wh", "read"), read)
            ev.register(("!", "source", "read"), read)
            ev.register(("value", "m.spec.wh", "next"), advance, check=NORMAL)

            args = ("source", p) if name == "inner" else (p,)

            def invoke():
                return ev.store.call(lambda: ev.body(body, args))

            end = ev.store.tx(invoke) if active else invoke()
            if name == "lambda":
                expected, calls = normal(4 if p else 1), ["next"]
            elif not p:
                expected, calls = (normal(0), []) if name == "tail" else (normal(1), ["next"])
            elif (active and source.failed) or name == "tail":
                expected, calls = source, ["read"]
            elif name == "leave":
                expected, calls = normal(3), ["read"]
            elif name == "abort":
                expected, calls = fail(3), ["read"]
            else:
                expected, calls = normal(4), ["read", "next"]
            assert (end, trace) == (expected, calls), (name, source, p, active, end, trace)
            if name == "inner":
                assert ev.store.publications == ([] if p and source.failed else [0])
            count += 1
    print(f"branches: {count} exits and call sequences, including lambda and tx boundaries")


def absence():
    header = "fn look(): ℕ or none\n    may fail\nfn other(): ℕ"
    scope = Scope(public({"m.spec.wh": header}), "m.spec.wh")
    forms = ("look() or other()", "if let x: ℕ ≔ look() then x else other()",
             "let x: ℕ ≔ look()?\nx", "let x: ℕ ≔ look() fail { none ↦ 7 }?\nx")
    trees = [scope.term(parse(source, body=True), {None: 0}) for source in forms]
    count = 0
    for active, source in product((False, True), (normal(0), fail(0), normal(), fail())):
        for index, tree in enumerate(trees):
            calls = []
            ev = Evaluation()

            def look():
                calls.append("look")
                return source

            def other():
                calls.append("other")
                return normal(5)

            ev.register(("value", "m.spec.wh", "look"), look, optional=True)
            ev.register(("value", "m.spec.wh", "other"), other, check=NORMAL)

            def run():
                return ev.store.call(lambda: ev.body(tree), defined=None)

            actual = ev.store.tx(run) if active else run()
            if index == 3 and source.failed:
                expected = fail(7) if not source.values else source
            elif active and source.failed:
                expected = source
            elif index == 0:
                expected = source if source.values else normal(5)
            elif index == 1:
                expected = normal(0 if source.values else 5)
            else:
                expected = normal(0) if source.values else source
            fallback = index < 2 and not source.values and not (active and source.failed)
            assert actual == expected and calls == (["look", "other"] if fallback else ["look"])
            count += 1
    print(f"absence: {count} exits, fallback calls and propagation before binding OK")


def explicit_exit():
    header = "fn look(): ℤ or none\nfn ready(): Bool\n    may fail"
    scope = Scope(public({"m.spec.wh": header}), "m.spec.wh")

    def run(source, end=normal()):
        ev = Evaluation()
        ev.register(("value", "m.spec.wh", "look"), lambda: end, optional=True)
        ev.register(("value", "m.spec.wh", "ready"), lambda: fail(False))
        body = scope.term(parse(source, body=True), {None: 0})
        return ev.store.call(lambda: ev.body(body), defined=None)

    assert run("if ready() then 1 else 2") == normal(2)
    assert run("ret (if true then fail 1 else 2)") == fail(1)
    assert run("ret (if false then fail 1 else 2)") == normal(2)
    assert run("let x: ℕ ≔ if true then ret none else 0\nx") == normal()
    assert run("let x: ℕ ≔ if true then fail none else 0\nx") == fail()
    for source, place in (("if let x: ℕ ≔ look() then x else 0", "ℕ"),
                          ("let x: ℕ ≔ look()?\nx", "ℕ")):
        try:
            run(source, normal(-1))
        except Violation as exc:
            assert exc.args == (place,)
        else:
            raise AssertionError(source)
    print("explicit exits: control leaves the enclosing expression, membership violations stop")


def check_outcome(name, success, end):
    if end.failed != (receive(end) != success):
        raise Violation("post", name)


def transfer_program(change=None):
    files = source_files(EXAMPLES / "transfer")
    if change:
        file, old, new = change
        text = files[file].read_text(encoding="utf-8")
        assert text.count(old) == 1
        files[file] = text.replace(old, new)
    package = provide(files)
    # 三つの公開宣言では最初の post が値と出口の対応を定める。
    checks = {}
    for file in ("payment.spec.wh", "checkout.spec.wh", "bank.platform.wh"):
        scope = Scope(package, file)
        d, = (d for d in scope.unit.declarations if d.kind in ("fn", "entry fn"))
        clauses = scope.declaration(d)[2]
        match next(expr for tag, expr in clauses if tag == "post"):
            case ("⇔", "failed", ("≠", "result", ref)):
                checks[d.name] = partial(check_outcome, d.name, Case(ref))
            case ("¬", "failed"):
                checks[d.name] = NORMAL
            case other:
                raise NotImplementedError(other)
    bodies = {}
    for file in ("payment.wh", "checkout.wh", "main.entry.wh"):
        scope = Scope(package, file)
        d, = scope.unit.declarations
        bodies[d.name] = scope.term(d.body, scope.routine(d)[1])
    return bodies, checks


def bank(program, db, amount, closed, unavailable, entry, *, trace=None):
    bodies, checks = program
    ev = Evaluation(db)
    calls = [] if trace is None else trace

    def ledger(name):
        return ("value", "ledger.tx.wh", name)

    def checkout(name):
        return ("value", "checkout.spec.wh", name)

    ok = Case(ledger("Ok"))
    paid = Case(checkout("Paid"))
    ev.constructors.update((ok.ref, ledger("Err"), paid.ref, checkout("Declined")))
    request = {"source": "A", "target": "B", "amount": Case(ledger("Yen"), (amount,))}
    args = ("ledger", request)

    def change(op, account, n):
        assert db.active
        calls.append("debit" if op is DEBIT else "credit")
        before = Accounts({"A": db.work.source, "B": db.work.target},
                          frozenset({"B"}) if closed else frozenset())
        reason, after = op.run(before, account, n)
        if reason != "Ok":
            return fail(Case(ledger("Err"), (reason,)))
        db.work = replace(db.work, source=after.balance["A"], target=after.balance["B"])
        return normal(ok)

    def accept(t):
        assert db.active and t == request
        calls.append("accept")
        if unavailable:
            return normal(Case(ledger("Err"), ("Unavailable",)))
        db.work = replace(db.work, history=db.work.history + ("accepted",))
        return normal(ok)

    def reject(t, reason):
        assert db.active and t == request
        calls.append("reject")
        db.work = replace(db.work, history=db.work.history + (("rejected", reason),))
        return normal(Case(ledger("Recorded")))

    ev.register(("!", "ledger", "debit"), partial(change, DEBIT), check=partial(check_outcome, "debit", ok))
    ev.register(("!", "ledger", "credit"), partial(change, CREDIT), check=partial(check_outcome, "credit", ok))
    ev.register(("!", "ledger", "accept"), accept, check=NORMAL)
    ev.register(("!", "ledger", "reject"), reject, check=NORMAL)
    ev.register(("value", "payment.spec.wh", "transfer"),
                lambda *values: ev.body(bodies["transfer"], values), check=checks["transfer"])

    def invoke():
        return db.call(lambda: ev.body(bodies[entry], args), checks[entry])

    try:
        result = invoke() if entry == "submit" else db.tx(invoke)
    except Stopped as stop:
        result = stop.args
    return result, calls


def payments():
    program = transfer_program()
    total = 0
    # 出金、入金、記録のどこで止まるかを入力から独立に決める。
    for amount, closed, unavailable in product((1, 10, 11), (False, True), (False, True)):
        reason = ("Insufficient" if amount > 10 else "Closed" if closed
                  else "Unavailable" if unavailable else None)
        prefix = ["debit", "credit", "accept"][:{"Insufficient": 1, "Closed": 2}.get(reason, 3)]
        initial = State(10, 2)
        for entry in ("transfer", "settle", "submit"):
            db = Store(initial)
            end, calls = bank(program, db, amount, closed, unavailable, entry)
            settlement = entry == "settle"
            module = "checkout.spec.wh" if settlement else "ledger.tx.wh"
            case = ("Declined" if reason else "Paid") if settlement else ("Err" if reason else "Ok")
            value = Case(("value", module, case), (reason,) if reason else ())
            abort = reason is not None and entry != "submit"
            assert end == (fail(value) if abort else normal(value))
            assert calls == prefix + (["reject"] if reason and not abort else [])
            if abort:
                expected = initial
            elif reason:
                expected = State(10, 2, (("rejected", reason),))
            else:
                expected = State(10 - amount, 2 + amount, ("accepted",))
            assert db.visible == expected and db.publications == ([] if abort else [expected])
            total += 1
    print(f"transfer, settle, submit: {total} resolved .wh paths, operations, exit, balance and history OK")

    # 未確認は不在ではない。振込の取消確認より先に拒否記録を始めない。
    first = ("abort", [(FIRST, "abort", True)])
    for plan, missing, calls in (([("abort", [])], FIRST, ["debit", "credit"]),
                                 ([first, ("commit", [])], SECOND, ["debit", "credit", "reject"])):
        db = Ledger(plan)
        result, actual = bank(program, db, 1, True, False, "submit")
        assert result == (missing, "unconfirmed") and actual == calls
    print("confirmation: no next transaction or reply before the respective confirmation")


def violations():
    # 戻り値が同じでも、出口を変えれば詰め替え前に transfer の post に反する。
    wrong = transfer_program(("payment.wh", "fail ledger.Err(e)", "ret ledger.Err(e)"))
    paid = transfer_program(("checkout.wh", "ledger.Err(e) ↦ Declined(e)", "ledger.Err(_) ↦ Paid"))
    for program, entry, blame in ((wrong, "settle", "transfer"), (wrong, "submit", "transfer"),
                                  (paid, "settle", "settle")):
        initial = State(10, 2)
        db = Store(initial)
        trace = []
        try:
            bank(program, db, 1, False, True, entry, trace=trace)
        except Violation as exc:
            assert exc.args == ("post", blame)
        else:
            raise AssertionError("missed contract violation")
        assert trace == ["debit", "credit", "accept"]
        assert db.visible == db.work == initial and not db.publications
    print("contracts: 3 bad exits stopped at the original or converted post, no publication")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Run without -O so that assertions are checked.")
    patterns()
    branches()
    absence()
    explicit_exit()
    payments()
    violations()
