"""第2段階の手数料付き振込。--demo は一時 DB で通知の前後を表示する。"""

import argparse
from collections import Counter
from concurrent.futures import ThreadPoolExecutor
from dataclasses import replace
from itertools import product
from pathlib import Path
from tempfile import TemporaryDirectory
from threading import Barrier

from check_confirmation import Stopped
from check_effect_contracts import Accounts, ROOT
from check_effects import Rejected
from check_modules import check_imports
from check_transactions import fail, normal
from examples.database.bank import Bank, Request, Status
from examples.database.program import APP, BODY, ENTRY, HEADER, LEDGER, PLATFORM, fee_in_contract, load


T = Request(42, "A", "B", 3)
FIRST, SECOND = (42, "transfer"), (42, "reject")
START = Accounts({"A": 10, "B": 2, "C": 19})
CLOSED = replace(START, closed=frozenset({"B"}))


def expect_error(exception, message, fn, *args, **kwargs):
    try:
        fn(*args, **kwargs)
    except exception as error:
        assert error.args[-1] == message, error
    else:
        raise AssertionError(message)


def interfaces():
    check_imports(ROOT, (APP / "tests" / "fees.test.wh").read_text())
    app = load()
    assert app.record_rejection and app.fee == 1
    free = (ROOT / "bank.platform.wh").read_text()
    expect_error(Rejected, "signature mismatch", load, platform=free)
    split = "tx(a!debit), tx(a!credit, j!recordWithFee)"
    old = "tx(a!debit, a!credit, j!recordWithFee)"
    expect_error(Rejected, "effect exceeds limit", load, platform=PLATFORM.replace(old, split),
                 entry=ENTRY.replace(old, split))
    expect_error(Rejected, "wrong account update", load, body=BODY.replace("t.target", "t.source"))
    expect_error(Rejected, "unsupported submit", load,
                 entry=ENTRY.replace("tx { j!reject(t, e) }", "j!reject(t, e)"))

    # 作用の上限と戻り型だけなら記録を消しても通る。受付の通知条件には反する。
    omitted = ENTRY.replace("            let _: ledger.Entry ≔ tx { j!reject(t, e) }\n", "")
    with Bank(program=load(entry=omitted)) as bank:
        bank.seed(CLOSED)
        bank.submit(T)
        expect_error(Stopped, "missing rejection", bank.notice, FIRST, "abort")
        assert bank.history() == () and bank.status(T) == Status(FIRST)

    # モデル内の変更例。提供者の操作、公開する残高・総和・拒否理由をそろえる。
    two = LEDGER.replace("balance[t.source] − 1", "balance[t.source] − 2")
    expect_error(Rejected, "unbalanced: 0n-1", load, ledger=two)
    header = HEADER.replace(" + 1", " + 2")
    expect_error(Rejected, "inconsistent fee threshold", load, ledger=two, header=header)
    two = two.replace("balance[t.source] = 0", "balance[t.source] < 2")
    two = two.replace("balance[t.source] ≥ 1", "balance[t.source] ≥ 2")
    stale = header.replace("then 0 else n) + 2", "then 0 else n) + 1")
    expect_error(Rejected, "fee mismatch", load, ledger=two, header=stale)
    changed = load(ledger=two, header=header)
    assert changed.fee == 2
    print("interfaces: free/charged, tx groups, wrong target, missing rejection, fee changes OK")
    return ((app, fee_in_contract(HEADER)), (changed, fee_in_contract(header)))


def expected(before, t, fee, unavailable):
    """公開条件から前後の値を直接計算する。SQL や操作列の途中の値は使わない。"""
    s, d, n = t.source, t.target, t.amount
    balance = before.balance
    open_accounts = balance.keys() - before.closed
    sent = n if s != d else 0
    if s not in open_accounts:
        return "Closed", before
    if balance[s] < n:
        return "Insufficient", before
    if d not in open_accounts:
        return "Closed", before
    if balance[s] < sent + fee:
        return "Insufficient", before
    if unavailable:
        return "Unavailable", before
    after = {p: b + n * (p == d) - (n + fee) * (p == s) for p, b in balance.items()}
    return "Ok", Accounts(after, before.closed)


def payments(program, fee):
    counts = Counter()
    for a, b, amount, dest, closed, unavailable in product(
            range(7), range(3), range(1, 6), ("A", "B", "missing"),
            ((), ("A",), ("B",), ("A", "B")), (False, True)):
        before = Accounts({"A": a, "B": b, "C": 19}, frozenset(closed))
        t = replace(T, target=dest, amount=amount)
        reason, after = expected(before, t, fee, unavailable)
        accepted = reason == "Ok"
        event = (t, reason, fee if accepted else 0)
        with Bank(program=program) as bank:
            bank.seed(before)
            status = bank.submit(t, unavailable=unavailable)
            assert status == Status(FIRST)
            assert bank.accounts() == after and bank.history() == ((event,) if accepted else ())
            assert bank.pending[42].waiting.end == (normal("Ok") if accepted else fail(reason))
            bank.notice(FIRST, "commit" if accepted else "abort")
            if not accepted:
                assert bank.status(t) == Status(SECOND) and bank.history() == (event,)
                bank.notice(SECOND, "commit")
            final = Status(FIRST if accepted else SECOND, normal(reason))
            assert bank.status(t) == bank.submit(t) == final and not bank.pending
            assert bank.accounts() == after and bank.history() == (event,)
        counts[reason] += 1
    print(f"SQLite fee {fee}: {sum(counts.values())} requests", dict(counts))


def boundaries():
    # 外部テストの未登録口座、拒否理由が競合する境界、同一口座と大きな金額を区別する。
    big = 2**80
    for before, request, value, balances in (
        (Accounts({}), T, "Closed", {}),
        (Accounts({"A": 2, "B": 5}, CLOSED.closed), T, "Insufficient", {"A": 2, "B": 5}),
        (Accounts({"A": 3, "B": 5}, CLOSED.closed), T, "Closed", {"A": 3, "B": 5}),
        (Accounts({"A": 3}), replace(T, target="A"), "Ok", {"A": 2}),
        (Accounts({"A": big + 1, "B": 0}), replace(T, ticket=big, amount=big),
         "Ok", {"A": 0, "B": big}),
    ):
        with Bank() as bank:
            bank.seed(before)
            ticket = request.ticket
            bank.submit(request)
            bank.notice((ticket, "transfer"), "commit" if value == "Ok" else "abort")
            if value != "Ok":
                bank.notice((ticket, "reject"), "commit")
            assert bank.status(request).reply == normal(value)
            assert bank.accounts() == Accounts(balances, before.closed)
    for invalid in (0, -1, True):
        expect_error(ValueError, "amount", replace, T, amount=invalid)
    print("absent, competing reasons, self-transfer, 2^80 and invalid amounts OK")


def rollback():
    # 実際に発行した UPDATE と SQL の取引境界を検査する。取り消し後の値だけでは
    # 二番目の操作まで進んだか、手数料まで引いた後の失敗かを区別できない。
    for before, unavailable, reason, updates in (
        (CLOSED, False, "Closed", 1),
        (Accounts({"A": 3, "B": 2}), False, "Insufficient", 2),
        (START, True, "Unavailable", 3),
    ):
        with Bank() as bank:
            bank.seed(before)
            log = []
            bank.db.set_trace_callback(log.append)
            bank.submit(T, unavailable=unavailable)
            assert bank.accounts() == before and bank.history() == ()
            assert sum(s.startswith("UPDATE accounts") for s in log) == updates
            assert "ROLLBACK" in log and "COMMIT" not in log
            for event in ((FIRST, None, True), (SECOND, "commit", True), (FIRST, "abort", False)):
                bank.notice(*event[:2], whole=event[2])
                assert bank.submit(T) == Status(FIRST) and bank.history() == ()
            bank.notice(FIRST, "abort")
            assert bank.history() == ((T, reason, 0),)
            bank.notice(FIRST, "abort")
            bank.notice(SECOND, "commit", whole=False)
            assert bank.submit(T) == Status(SECOND)
            bank.notice(SECOND, "commit")
            bank.notice(SECOND, "commit")
            assert bank.submit(T) == Status(SECOND, normal(reason))
            assert bank.accounts() == before and len(bank.history()) == 1
            assert log.count("BEGIN IMMEDIATE") == 2 and log.count("COMMIT") == 1
    print("rollback after 1/2/3 balance updates: late, incomplete and repeated notifications OK")


def confirmations():
    # 本体が正常でも確定できなかったら呼び出しを打ち切る。新たな Err は作らない。
    for before, execution in ((START, FIRST), (CLOSED, SECOND)):
        with Bank() as bank:
            bank.seed(before)
            bank.submit(T, abort=execution[1])
            if execution == SECOND:
                bank.notice(FIRST, "abort")
            expect_error(Stopped, "commit failed", bank.notice, execution, "abort")
            bank.notice(execution, "commit")
            assert bank.submit(T) == Status(execution)
            assert bank.accounts() == before and not bank.history() and not bank.pending
    with Bank() as bank:
        bank.seed(CLOSED)
        bank.submit(T)
        expect_error(Stopped, "provider contradiction", bank.notice, FIRST, "commit")
        assert bank.status(T) == Status(FIRST) and not bank.history()
    print("failed commit and contradictory provider response: stopped without Reply")


def reopen(directory):
    # 未確認のまま閉じる三か所と、応答を保存済みの二か所を比較する。
    for index, (before, notices, expected_status, result) in enumerate((
        (START, (), Status(FIRST), "Ok"),
        (CLOSED, (), Status(FIRST), None),
        (CLOSED, ((FIRST, "abort"),), Status(SECOND), "Closed"),
        (START, ((FIRST, "commit"),), Status(FIRST, normal("Ok")), "Ok"),
        (CLOSED, ((FIRST, "abort"), (SECOND, "commit")), Status(SECOND, normal("Closed")), "Closed"),
    )):
        path = directory / f"reopen{index}.sqlite"
        with Bank(path) as bank:
            bank.seed(before)
            bank.submit(T)
            for event in notices:
                bank.notice(*event)
            if not expected_status.reply:
                expect_error(Stopped, "unconfirmed", bank.stop, T.ticket)
            assert bank.status(T) == expected_status
            after, history = bank.accounts(), bank.history()
            assert history == (() if result is None else ((T, result, int(result == "Ok")),))
        with Bank(path) as bank:
            for event in ((FIRST, "commit"), (FIRST, "abort"), (SECOND, "commit")):
                bank.notice(*event)
                assert bank.submit(T) == expected_status and not bank.pending
            for changed in (replace(T, source="C"), replace(T, target="C"), replace(T, amount=4)):
                expect_error(Stopped, "request mismatch", bank.submit, changed)
            assert bank.history() == history and bank.accounts() == after
    print("reopened 5 SQLite files: only 2 saved replies returned, 15 conflicting requests rejected")


def simultaneous(directory):
    # 同じ番号を二度届ける場合と、別の番号で同じ残高を使う場合を分ける。
    for same in (True, False):
        path = directory / f"clients{same}.sqlite"
        with Bank(path) as bank:
            bank.seed(START)
        barrier = Barrier(2, timeout=5)

        def client(request):
            with Bank(path) as bank:
                barrier.wait()
                bank.submit(request)
                owner = request.ticket in bank.pending
                while request.ticket in bank.pending:
                    item = bank.pending[request.ticket]
                    bank.notice(item.waiting.execution, item.decision)
                return int(owner)

        first = replace(T, amount=6)
        second = first if same else replace(first, ticket=43)
        with ThreadPoolExecutor(max_workers=2) as workers:
            count = sum(workers.map(client, (first, second)))
        with Bank(path) as bank:
            assert bank.accounts() == Accounts({"A": 3, "B": 8, "C": 19})
            history = bank.history()
            assert count == len(history) == (1 if same else 2)
            assert {t for t, _, _ in history} == {first, second}
            assert [(v, fee) for _, v, fee in history] == (
                [("Ok", 1)] if same else [("Ok", 1), ("Insufficient", 0)])
            for t, result, _ in history:
                assert bank.submit(t).reply == normal(result)
    print("two SQLite clients: one execution per ticket, one funded transfer in both runs")


def demo():
    with TemporaryDirectory() as temp:
        path = Path(temp) / "demo.sqlite"
        other = replace(T, ticket=43, target="C")

        def show(label, bank, t):
            status = bank.status(t)
            answer = "確認待ち" if status.reply is None else status.reply.values[0]
            events = [(r.ticket, value, fee) for r, value, fee in bank.history()]
            print(label, status.execution, answer, bank.accounts().balance, events)

        with Bank(path) as bank:
            bank.seed(replace(START, closed=frozenset({"C"})))
            bank.submit(T)
            show("確定通知の前", bank, T)
            bank.notice(FIRST, "commit")
            show("確定通知の後", bank, T)
            bank.submit(other)
            show("取り消し通知の前", bank, other)
            bank.notice((43, "transfer"), "abort")
            show("拒否記録の確定通知の前", bank, other)
            bank.notice((43, "reject"), "commit")
            show("拒否記録の確定通知の後", bank, other)
        with Bank(path) as bank:
            bank.submit(T)
            show("再接続後に同じ依頼を再送", bank, T)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--demo", action="store_true", help="一時 DB に二件の依頼を送る")
    if parser.parse_args().demo:
        demo()
    else:
        for program, fee in interfaces():
            payments(program, fee)
        boundaries()
        rollback()
        confirmations()
        with TemporaryDirectory() as temp:
            reopen(Path(temp))
            simultaneous(Path(temp))
