"""第16章。同じ Accounts を入出金と履歴の記録に渡す場合を照合する。"""
from dataclasses import dataclass, replace
from itertools import product
import re

from check_effect_contracts import Accounts, ROOT, check_success, check_total, operation, recording_fee
from check_effects import Rejected, Tx, check_limit, effect_declarations, parse, reject, require_call
from check_modules import module_sources
from check_transactions import (
    BANK_GROUPS, CREDIT, DEBIT, FAILED_IFF_ERR, LEDGER, Store, check_context, fail, normal, signature_of,
)


KINDS, OPS = effect_declarations(LEDGER, "ledger")


def read_charge(ledger, *, fee=1):
    text = operation(ledger, "Journal!recordWithFee")
    signature, _, contract = text.partition(" pre ")
    # 通常の関数と同じ位置対応で、操作に追加したエフェクト引数を解決する。
    line = "fn " + signature.removeprefix("Journal!")
    decl, _, resolve = parse(line.replace(": Accounts;", ": ledger.Accounts;"), OPS, set())
    check_limit({resolve("a!debit")}, decl.allowed)
    assert contract.startswith("t.source ∈ dom(before.a.balance) pre t.source ∉ before.a.closed ")
    assert "post failed ⇔ result ≠ Ok" in contract
    # 他の口座を保存する保証は、総額を調べるときだけ必要になる。
    short = "= 0" if fee == 1 else f"< {fee}"
    if (f"post before.a.balance[t.source] {short} ⇒ result = Err(Insufficient)" not in contract or
            f"post before.a.balance[t.source] ≥ {fee} ⇒ (result = Ok ∨ result = Err(Unavailable))" not in contract):
        raise Rejected("inconsistent fee threshold")
    return decl


def required(caller, charge, call):
    decl, names, resolve = caller
    match = re.fullmatch(r"(\w+)!(\w+)\((\w+); t\)", call)
    if not match or match[2] != charge.name:
        raise Rejected("operation signature")
    receiver, name, account = match.groups()
    direct = resolve(receiver + "!" + name)
    return require_call(decl, names, charge, (account,)) | {direct}


def declarations():
    charge = read_charge(LEDGER)
    header, (body,) = module_sources(ROOT, "fees")
    client = signature_of(body, OPS)
    impl, _, resolve = client
    assert impl == signature_of(header, OPS)[0]
    assert "post " not in body and "post " + FAILED_IFF_ERR in header
    code = body.split("\n{\n", 1)[1]
    call, = re.findall(r"^    (j!recordWithFee\(.*\))$", code, re.M)
    delegated = required(client, charge, call)
    direct = {resolve(op) for op in re.findall(r"(a!\w+)\(", code)}
    assert delegated == {(0, "debit"), (1, "recordWithFee")}
    assert direct == {(0, "debit"), (0, "credit")}
    assert impl.allowed == direct | delegated
    check_context(impl.allowed, impl.effects, KINDS, ("bank", "bank"), True, BANK_GROUPS)
    reject("no joint commit", check_context, delegated, impl.effects, KINDS, ("bank", "log"), True, BANK_GROUPS)
    reject("cannot participate", check_context, delegated, impl.effects,
           {**KINDS, "ledger.Journal": "final"}, ("bank", "bank"), True)
    # 両方を別々の取引に許可しても、一つの操作で共同利用する許可にはならない。
    separate = {Tx(frozenset({op})) for op in delegated}
    reject("effect exceeds limit", check_limit, {Tx(delegated)}, separate)

    wrapper = parse("fn run(log: ledger.Journal, x: ledger.Accounts, y: ledger.Accounts; "
                    "t: ledger.Request): Reply !{log!recordWithFee, x!debit}", OPS, set())
    allowed = wrapper[0].allowed
    assert required(wrapper, charge, "log!recordWithFee(x; t)") == allowed
    other = required(wrapper, charge, "log!recordWithFee(y; t)")
    reject("effect exceeds limit", check_limit, other, allowed)
    for op in allowed:
        reject("effect exceeds limit", check_limit, allowed, allowed - {op})
    reject("effect argument mismatch", required, wrapper, charge, "log!recordWithFee(log; t)")
    reject("operation signature", required, wrapper, charge, "log!recordWithFee(t)")
    reject("effect exceeds limit", read_charge, LEDGER.replace("    !{a!debit}\n", ""))
    # 実引数が同じなら、更新する対象は一つになる。
    both = replace(wrapper[0], allowed=allowed | other)
    assert both.substitute((1, 0, 0)) == delegated
    assert both.substitute((1, 0, 2)) == delegated | {(2, "debit")}
    print("recordWithFee: receiver, forwarded account, missing permission and tx groups OK")

    check_success(LEDGER, header, body)
    free, (free_body,) = module_sources(ROOT, "payment")
    check_total(LEDGER, free, free_body)
    reject("unbalanced: 0n-1", check_total, LEDGER, header.replace(" + 1 =", " ="), body)
    reject("unbalanced: 0n+1", check_total, LEDGER, header, free_body)
    changed = LEDGER.replace("before.a.balance[t.source] − 1", "before.a.balance[t.source] − 2")
    changed = changed.replace("balance[t.source] = 0", "balance[t.source] < 2")
    changed = changed.replace("balance[t.source] ≥ 1", "balance[t.source] ≥ 2")
    reject("unbalanced: 0n-1", check_total, changed, header, body)
    assert read_charge(changed, fee=2) == charge
    check_success(changed, header.replace(" + 1", " + 2"), body)
    reject("unknown source account", check_total, LEDGER, header, body.replace("t.source", "t.target"))
    # 保証を弱めても操作の許可は残る。これだけでは総和を証明できない。
    weak = LEDGER.replace("after.a = before.a with { balance[t.source] ≔ before.a.balance[t.source] − 1 }",
                          "after.a.balance[t.source] = before.a.balance[t.source] − 1")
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
