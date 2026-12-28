"""第18章。公開契約が許す有限の出口と、取引中に実際に通る出口を照合する。"""
from dataclasses import dataclass
from itertools import product
import re

from check_effects import Rejected, check_limit, reject, require_call
from check_declarations import parse_file
from check_lexical import Invalid
from check_modules import module_sources, read_spec
from check_transactions import (
    LEDGER, ROOT, State, Store, Violation, fail, normal, signature_of, transfer,
)


@dataclass(frozen=True)
class Contract:
    typ: str
    exits: frozenset

    def check(self, end):
        if end not in self.exits:
            raise Violation(self.typ)


def plan(source, target, rules=None):
    """値のタプルだけを変換する。空のタプルは値のない経路を表す。"""
    table = {}
    for end in source.exits:
        if not end.failed:
            continue
        values = end.values
        if rules is not None and values in rules:
            values = rules[values]
        elif end.values and source.typ != target.typ:
            raise Rejected("missing conversion")
        elif not end.values and fail() not in target.exits:
            raise Rejected("missing none branch")
        if fail(*values) not in target.exits:
            raise Rejected("caller forbids this failure")
        table[end.values] = values
    return table.__getitem__


def checkout():
    # transfer の実装は開かない。宣言から失敗時の候補を取り出す。
    payment = read_spec(ROOT, "payment")
    header, (body,) = module_sources(ROOT, "checkout")
    assert "use payment" in body.splitlines()
    operations = {}
    for name, op in re.findall(r"^fn (\w+)!(\w+)\(", LEDGER, re.M):
        operations.setdefault("ledger." + name, set()).add(op)
    callee, _, _ = signature_of(payment, operations)
    caller, names, _ = signature_of(body, operations)
    assert caller == signature_of(header, operations)[0]
    assert (callee.name, callee.result) == ("transfer", "ledger.Reply")
    assert (caller.name, caller.result) == ("settle", "Outcome")
    assert "type Reply ≔ Ok | Err(Reason)" in LEDGER
    assert "post failed ⇔ result ≠ ledger.Ok" in payment
    assert "type Outcome ≔ Paid | Declined(ledger.Reason)" in header
    assert "post failed ⇔ result ≠ Paid" in header
    reasons = re.search(r"^type Reason ≔ (.+)$", LEDGER, re.M)[1].split(" | ")
    # 既存の振込モデルでは Err(e) を e に略している。
    reply = Contract(callee.result, frozenset([normal("Ok"), *(fail(e) for e in reasons)]))
    outcome = Contract(caller.result, frozenset(
        [normal("Paid"), *(fail(("Declined", e)) for e in reasons)]))

    def compile_body(source):
        # 改行を消すと、末尾の fail と詰め替えの fail の区別を失う。
        try:
            item, = parse_file(ROOT / "checkout.wh", source.encode()).declarations
            tree = item.body
        except Invalid as error:
            raise Rejected("invalid syntax") from error
        match tree:
            case ("body", ("let", (":", "_", (".", "ledger", "Reply")), node), ("ret", "Paid")):
                call, expr = node, None
            case _:
                raise Rejected("unsupported body")
        match node:
            case ("convert", callee_node, ("↦", ("case", (".", "ledger", "Err"), "e"), value)):
                call, expr = callee_node, value
        match call:
            case ("call!", (".", "payment", "transfer"), ("effects", a, j), "t"):
                check_limit(require_call(caller, names, callee, (a, j)), caller.allowed)
            case _:
                raise Rejected("unsupported call")
        if expr is None:
            return plan(reply, outcome)
        if expr[0] == "call!":
            raise Rejected("not a pure result expression")
        if expr not in (("call", "Declined", "e"), "Paid"):
            raise Rejected("wrong result type")
        rules = {(e,): ("Paid",) if expr == "Paid" else (("Declined", e),)
                 for e in reasons}
        return plan(reply, outcome, rules)

    repack = compile_body(body)
    inline = compile_body(body.replace("\n{\n", " { "))
    assert all(inline((e,)) == repack((e,)) for e in reasons)
    reject("missing conversion", compile_body, re.sub(r"\s+fail \{[^{}]*\}", "", body))
    reject("invalid syntax", compile_body, body.replace(") fail {", ")\n        fail {"))
    for expr in ("ret Paid", "fail Paid", "convert(e)?", "if p then ret Paid else Declined(e)"):
        reject("invalid syntax", compile_body, body.replace("Declined(e)", expr))
    reject("not a pure result expression", compile_body, body.replace("Declined(e)", "j!reject(t, e)"))
    reject("caller forbids this failure", compile_body, body.replace("Declined(e)", "Paid"))
    reject("wrong result type", compile_body, body.replace("Declined(e)", "ledger.Err(e)"))
    # 仮に Ok も失敗として届くなら、Err だけでは網羅できない。
    weak = Contract(reply.typ, reply.exits | {fail("Ok")})
    reject("missing conversion", plan, weak, outcome, {(e,): repack((e,)) for e in reasons})
    print("checkout: signatures, effects, missing branches, invalid results and ret rejected")
    return reply, outcome, repack


def settlements(reply, outcome, repack):
    count = 0
    for balance, amount, closed, unavailable in product(
        range(6), range(1, 6), (False, True), (False, True)
    ):
        initial = State(balance, 2)
        db = Store(initial)
        reached = []

        def settle():
            db.call(lambda: transfer(db, amount, closed, unavailable), reply.check, repack=repack)
            reached.append("Paid")
            return normal("Paid")

        result = db.tx(lambda: db.call(settle, outcome.check))
        reason = ("Insufficient" if balance < amount else "Closed" if closed
                  else "Unavailable" if unavailable else None)
        if reason:
            assert result == fail(("Declined", reason)) and not reached
            assert db.visible == db.work == initial and not db.publications
        else:
            assert result == normal("Paid") and reached == ["Paid"]
            assert db.visible == State(balance - amount, 2 + amount, ("accepted",))
            assert db.publications == [db.visible]
        count += 1
    print(f"settle: {count} replies, balances, continuations and commits OK")


def boundaries(reply, outcome, repack):
    # 異なる型への変換を二回行い、同じ型の境界でも外側の契約を検査する。
    final = Contract("Report", frozenset({fail("Denied")}))
    convert = plan(outcome, final, {x.values: ("Denied",) for x in outcome.exits if x.failed})
    identity = plan(final, final)
    assert identity(("Denied",)) == ("Denied",)
    db = Store(0)
    trace = []

    def step():
        db.work = 1
        return db.call(lambda: fail("Closed"), reply.check, repack=repack)

    def outer():
        return db.call(step, outcome.check, repack=convert)

    def checked(c):
        def check(end):
            c.check(end)
            trace.append(c.typ)
        return check

    def top():
        db.call(outer, checked(final))
        raise AssertionError("continued after failure")

    assert db.tx(lambda: db.call(top, checked(final))) == fail("Denied")
    assert trace == ["Report", "Report"] and db.visible == 0 and not db.publications
    forbidden = Contract("Report", frozenset({normal("Denied")}))
    reject("caller forbids this failure", plan, final, forbidden)
    for body, reason in (
        (lambda: db.call(lambda: fail("Ok"), reply.check, repack=repack), reply.typ),
        (lambda: db.call(top, forbidden.check), forbidden.typ),
    ):
        try:
            db.tx(body)
        except Violation as error:
            assert error.args == (reason,)
        else:
            raise AssertionError("hidden contract violation")
        assert db.visible == db.work == 0 and not db.publications
    print("chain: two conversions, same-type forwarding, source and caller contracts OK")


def payload_and_status():
    # 同じ値を正常と異常のどちらでも渡せる公開契約で、両経路を区別する。
    source = Contract("Reply", frozenset({normal("Err"), fail("Err")}))
    target = Contract("Outcome", frozenset({normal("Paid"), fail("Paid")}))
    repack = plan(source, target, {("Err",): ("Paid",)})
    for transactional, end in product((True, False), source.exits):
        db = Store(0)
        reached = []

        def inner():
            if db.active:
                db.work = 1
            return end

        def caller():
            db.call(inner, source.check, repack=repack)
            reached.append("next")
            return normal("Paid")

        def run():
            return db.call(caller, target.check)

        result = db.tx(run) if transactional else run()
        assert result == (fail("Paid") if end.failed else normal("Paid"))
        assert reached == ([] if end.failed else ["next"])
        assert db.publications == ([1] if transactional and not end.failed else [])
        assert db.visible == db.work == int(transactional and not end.failed)
    print("status: normal Err bypasses conversion, fail Paid cannot commit; outside tx OK")


def absence():
    # post ¬failed だけでは、値を渡さない失敗を排除できない。
    optional = Contract("Score", frozenset({normal(10), normal(), fail()}))
    step = Contract("Step", frozenset({normal("Next"), fail()}))
    required = Contract("Save", frozenset({normal("Saved"), fail("Unavailable")}))
    plan(Contract("Score", frozenset({normal(10), normal()})), required)
    reject("missing none branch", plan, optional, required)
    reject("missing conversion", plan, required, step)
    drop = {("Unavailable",): ()}
    assert plan(required, step, drop)(("Unavailable",)) == ()
    reject("caller forbids this failure", plan, required, required, drop)
    for target, rules, expected in ((step, None, fail()),
                                    (required, {(): ("Unavailable",)}, fail("Unavailable"))):
        repack = plan(optional, target, rules)
        for end in optional.exits:
            db = Store(0)

            def save():
                db.work = 1
                return end

            def use():
                saved = db.call(save, optional.check, defined=None, repack=repack)
                assert saved == end and not saved.failed
                return normal("Next" if target == step else "Saved")

            result = db.tx(lambda: db.call(use, target.check, defined=None))
            if end.failed:
                assert result == expected and db.visible == 0
            else:
                assert not result.failed and db.visible == 1
    print("absence: normal none, fail none, explicit reason and missing branch OK")


if __name__ == "__main__":
    contracts = checkout()
    settlements(*contracts)
    boundaries(*contracts)
    payload_and_status()
    absence()
