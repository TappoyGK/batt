"""第16章。同じ Accounts を入出金と履歴の記録に渡す場合を照合する。"""
from dataclasses import dataclass, replace
from itertools import product
import re

from check_effect_contracts import Accounts, ROOT, check_success, check_total, operation, recording_fee
from check_effects import Rejected, check_limit, effect_declarations, reject
from check_modules import module_sources
from check_transactions import (
    CREDIT, DEBIT, FAILED_IFF_ERR, LEDGER, Store, check_context, fail, normal, signature_of,
)


KINDS, OPS = effect_declarations(LEDGER, "ledger")


def read_charge(ledger, *, fee=1):
    text = operation(ledger, "Ledger!recordWithFee")
    signature, _, contract = text.partition(" pre ")
    if signature != "Ledger!recordWithFee(t: Request): Reply":
        raise Rejected("operation signature")
    assert contract.startswith("t.source ∈ dom(before.balance) pre t.source ∉ before.closed ")
    assert "may fail post failed ⇔ result ≠ Ok" in contract
    # 他の口座を保存する保証は、総額を調べるときだけ必要になる。
    short = "= 0" if fee == 1 else f"< {fee}"
    if (f"post before.balance[t.source] {short} ⇒ result = Err(Insufficient)" not in contract or
            f"post before.balance[t.source] ≥ {fee} ⇒ (result = Ok ∨ result = Err(Unavailable))" not in contract):
        raise Rejected("inconsistent fee threshold")
    return signature


def declarations():
    charge = read_charge(LEDGER)
    header, (body,) = module_sources(ROOT, "fees")
    impl, _, resolve = signature_of(body, OPS)
    assert impl == signature_of(header, OPS)[0]
    assert "post " not in body and "post " + FAILED_IFF_ERR in header
    code = body.split("\n{\n", 1)[1]
    direct = {resolve(op) for op in re.findall(r"(s!\w+)\(", code)}
    assert impl.allowed == direct == {(0, "debit"), (0, "credit"), (0, "recordWithFee")}
    check_context(impl.allowed, impl.effects, KINDS, ("bank",), True)
    for op in direct:
        reject("effect exceeds limit", check_limit, direct, direct - {op})
    reject("operation signature", read_charge, LEDGER.replace("recordWithFee(t:", "recordWithFee(a: Ledger; t:"))
    print("recordWithFee: one receiver, no extra resource argument, method permissions OK")

    check_success(LEDGER, header, body)
    free, (free_body,) = module_sources(ROOT, "payment")
    check_total(LEDGER, free, free_body)
    reject("unbalanced: 0n-1", check_total, LEDGER, header.replace(" + 1 =", " ="), body)
    reject("unbalanced: 0n+1", check_total, LEDGER, header, free_body)
    changed = LEDGER.replace("before.balance[t.source] − 1", "before.balance[t.source] − 2")
    changed = changed.replace("balance[t.source] = 0", "balance[t.source] < 2")
    changed = changed.replace("balance[t.source] ≥ 1", "balance[t.source] ≥ 2")
    reject("unbalanced: 0n-1", check_total, changed, header, body)
    assert read_charge(changed, fee=2) == charge
    check_success(changed, header.replace(" + 1", " + 2"), body)
    reject("unknown source account", check_total, LEDGER, header, body.replace("t.source", "t.target"))
    # 保証を弱めても操作の許可は残る。これだけでは総和を証明できない。
    weak = LEDGER.replace("balance[t.source] ≔ before.balance[t.source] − 1",
                          "balance ≔ before.balance")
    assert read_charge(weak) == charge
    reject("missing account update", check_total, weak, header, body)
    print("sum: free and charged contracts distinguished; precondition and frame checked")


@dataclass(frozen=True)
class Books:
    accounts: Accounts
    journal: tuple = ()


def run(db, target, amount, unavailable):
    def change(operation, account, n):
        assert db.active
        reason, next_state = operation.run(db.work.accounts, account, n)
        if reason != "Ok":
            return fail(reason)
        db.work = replace(db.work, accounts=next_state)
        return normal("Ok")

    def record():
        # 模擬環境では手数料を引いた後で記録に失敗する場合も作る。
        assert db.work.accounts.balance["A"] >= 0 and "A" not in db.work.accounts.closed
        db.call(lambda: change(DEBIT, "A", recording_fee(LEDGER)), FAILED_IFF_ERR)
        if unavailable:
            return fail("Unavailable")
        db.work = replace(db.work, journal=db.work.journal + ((target, amount),))
        return normal("Ok")

    db.call(lambda: change(DEBIT, "A", amount), FAILED_IFF_ERR)
    db.call(lambda: change(CREDIT, target, amount), FAILED_IFF_ERR)
    return db.call(record, FAILED_IFF_ERR)


def payments():
    cases = committed = 0
    for a, b, amount, target, closed, unavailable in product(
        range(7), range(3), range(1, 6), ("A", "B"), (False, True), (False, True)
    ):
        before = Accounts({"A": a, "B": b, "C": 19}, frozenset({"B"}) if closed else frozenset())
        initial = Books(before)
        db = Store(initial)
        end = db.tx(lambda: db.call(lambda: run(db, target, amount, unavailable), FAILED_IFF_ERR))
        # 期待値は出金の可否と口座ごとの純増減から直接求める。
        sent = amount if target != "A" else 0
        reason = ("Insufficient" if a < amount else "Closed" if closed and target == "B"
                  else "Insufficient" if a == sent else "Unavailable" if unavailable else None)
        if reason:
            assert end == fail(reason)
            assert db.visible == db.work == initial and not db.publications
        else:
            assert end == normal("Ok")
            after = {"A": a - sent - 1, "B": b + sent, "C": 19}
            assert db.visible == Books(Accounts(after, before.closed), ((target, amount),))
            assert sum(after.values()) + 1 == sum(before.balance.values())
            assert db.publications == [db.visible]
            committed += 1
        cases += 1
    print(f"payments: {cases} cases, {committed} committed, {cases - committed} rolled back")


if __name__ == "__main__":
    declarations()
    payments()
