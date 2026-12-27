"""第18章。提供者が決めた結果と、tx が確認できた結果を分けて照合する。"""
from dataclasses import dataclass
from itertools import product

from check_transactions import Exit, State, Store, fail, normal, submit, transfer


class Stopped(Exception):
    """テストのプラットフォームだけが受け取る報告。wheel の出口には含めない。"""


@dataclass
class Waiting:
    execution: tuple
    end: Exit
    closed: bool = False

    def stop(self, reason):
        self.closed = True
        raise Stopped(self.execution, reason)

    def receive(self, execution, decision, whole):
        # Python の None は通知による続行がないこと。ret none にも Exit がある。
        if self.closed or execution != self.execution or not whole or decision is None:
            return None
        assert decision in ("commit", "abort")
        if self.end.failed and decision == "commit":
            self.stop("provider contradiction")
        if not self.end.failed and decision == "abort":
            self.stop("commit failed")
        self.closed = True
        return self.end


# 同じ受付番号で開始した二つの取引。二番目の項目はこのモデルでの実行番号。
FIRST, SECOND = (42, 1), (42, 2)


def schedules():
    checked = 0
    for end in (normal("Err"), fail("Ok"), normal(), fail()):
        decision = "abort" if end.failed else "commit"
        proof = (FIRST, decision, True)
        events = (proof, (FIRST, None, True), (FIRST, decision, False), (SECOND, decision, True))
        for size in range(4):
            for notices in product(events, repeat=size):
                pending = Waiting(FIRST, end)
                for i, event in enumerate(notices):
                    expected = end if event == proof and proof not in notices[:i] else None
                    assert pending.receive(*event) == expected
                if proof not in notices:
                    try:
                        pending.stop("unconfirmed")
                    except Stopped as report:
                        assert report.args == (FIRST, "unconfirmed")
                assert pending.closed and pending.receive(*proof) is None
                checked += 1
    try:
        Waiting(FIRST, fail("Closed")).receive(FIRST, "commit", True)
    except Stopped as report:
        assert report.args == (FIRST, "provider contradiction")
    else:
        raise AssertionError("commit after fail")
    print(f"{checked} schedules: four exits, partial, stale, late and duplicate notices OK")


class Ledger(Store):
    def __init__(self, plans):
        super().__init__(State(10, 2))
        self.plans = plans
        self.executions = []
        self.confirmed = []

    def finish(self, end):
        index = len(self.executions)
        execution = (42, index + 1)
        self.executions.append(execution)
        actual, notices = self.plans[index]
        # 外界には実際の結果を反映する。呼び出し側は届いた通知だけで判断する。
        start_history = self.visible.history
        if actual == "commit":
            assert not end.failed
            super().finish(end)
        else:
            assert actual == "abort"
        pending = Waiting(execution, end)
        for event in notices:
            reply = pending.receive(*event)
            if reply is not None:
                assert event[1] == actual
                # 記録の内容はモック内の照合用。この例の履歴では共通の依頼を省略する。
                added = self.work.history[len(start_history):] if actual == "commit" else ()
                self.confirmed.append((execution, actual, reply, added))
                return reply
        pending.stop("unconfirmed")


def transfers():
    initial = State(10, 2)
    accepted = State(7, 5, ("accepted",))
    rejected = State(10, 2, (("rejected", "Closed"),))
    unavailable = State(10, 2, (("rejected", "Unavailable"),))
    commit = (FIRST, "commit", True)
    abort = (FIRST, "abort", True)
    recorded = (SECOND, "commit", True)
    declined = ("abort", [abort])
    lost = (FIRST, "unconfirmed")
    cases = (
        # 同じ無応答でも外界の状態は異なる。どちらも submit には戻らない。
        ("Ok", [("commit", [])], lost, accepted),
        ("Ok", [("abort", [])], lost, initial),
        ("Ok", [("abort", [abort])], (FIRST, "commit failed"), initial),
        ("Ok", [("commit", [(FIRST, "commit", False), commit])], normal("Ok"), accepted),
        # 取り消しの確認前に拒否記録を始めない。古い通知で次の取引を終えない。
        ("Closed", [("abort", [])], lost, initial),
        ("Closed", [declined, ("commit", [abort])], (SECOND, "unconfirmed"), rejected),
        ("Closed", [declined, ("abort", [abort])], (SECOND, "unconfirmed"), initial),
        ("Closed", [declined, ("abort", [(SECOND, "abort", True)])],
         (SECOND, "commit failed"), initial),
        ("Closed", [declined, ("commit", [abort, recorded])], normal("Closed"), rejected),
        # record が明示した Unavailable は、取り消しの確認後に拒否の理由になる。
        ("Unavailable", [("abort", [])], lost, initial),
        ("Unavailable", [declined, ("commit", [recorded])], normal("Unavailable"), unavailable),
    )
    for condition, plans, expected, state in cases:
        db = Ledger(plans)
        attempts = 0

        def attempt():
            nonlocal attempts
            attempts += 1
            return transfer(db, 3, condition == "Closed", condition == "Unavailable")

        try:
            result = submit(db, attempt)
        except Stopped as report:
            result = report.args
        assert result == expected and attempts == 1
        assert db.executions == [FIRST, SECOND][:len(plans)]
        assert not db.active and db.visible == db.work == state
        assert db.publications == ([] if state == initial else [state])
    print(f"{len(cases)} submissions: balances, history, reports and execution counts OK")


def confirmed_reply(confirmed, reply):
    """この受付で利用者に伝えられるのは、実行と元の出口が一致する結果だけ。"""
    if reply == normal("Ok"):
        return confirmed == [(FIRST, "commit", normal("Ok"), ("accepted",))]
    if reply not in (normal("Closed"), normal("Insufficient"), normal("Unavailable")):
        return False
    reason, = reply.values
    return confirmed == [(FIRST, "abort", fail(reason), ()),
                         (SECOND, "commit", normal("Recorded"), (("rejected", reason),))]


class Receipt:
    """bank の一つの受付番号のモデル。再送にもこの記録を使う。"""
    def __init__(self, request):
        self.request = request
        self.started = False
        self.answer = None

    def receive(self, request, db, attempt):
        if request != self.request:
            raise Stopped(FIRST[0], "request mismatch")
        if self.started:
            if self.answer is None:
                raise Stopped(FIRST[0], "no saved reply")
            return self.answer
        self.started = True
        reply = submit(db, attempt)
        if not confirmed_reply(db.confirmed, reply):
            raise Stopped(FIRST[0], "missing confirmation")
        self.answer = reply
        return reply


def repeated_requests():
    # 同じ受付番号 42。口座と額も同じときだけ、保存した応答を返してよい。
    cases = saved = 0
    for condition in ("Ok", "Closed", "Insufficient", "Unavailable"):
        amount = 11 if condition == "Insufficient" else 3
        request = ("A", "B", amount)
        for actual, first_seen, second_seen in product(("commit", "abort"), (False, True), (False, True)):
            accepted = condition == "Ok"
            if accepted and second_seen:
                continue  # 成立する経路では拒否記録自体がない。
            if not accepted and not first_seen and (second_seen or actual != "abort"):
                continue  # 取り消しの確認前なら、二つ目の取引の計画は区別しない。
            abort = (FIRST, "abort", True)
            if accepted:
                plans = [(actual, [(FIRST, actual, True)] if first_seen else [])]
            else:
                # 振込の取り消し通知がもう一度届いても、拒否記録は確認できない。
                second = [abort] + ([(SECOND, actual, True)] if second_seen else [])
                plans = [("abort", [abort] if first_seen else []), (actual, second)]
            db = Ledger(plans)
            receipt = Receipt(request)

            def attempt():
                return transfer(db, amount, condition == "Closed", condition == "Unavailable")

            # 最初の応答を受け取れず、同じ依頼を再送する。
            ready = first_seen and (accepted or second_seen) and actual == "commit"
            for retry in (False, True):
                try:
                    result = receipt.receive(request, db, attempt)
                except Stopped as report:
                    assert not ready
                    if retry:
                        assert report.args == (42, "no saved reply")
                else:
                    assert ready and result == normal(condition)
            for other in (("B", "A", amount), ("A", "B", amount + 1)):
                try:
                    receipt.receive(other, db, attempt)
                except Stopped as report:
                    assert report.args == (42, "request mismatch")
                else:
                    raise AssertionError("ticket reused for another request")
            assert db.executions == ([FIRST, SECOND] if first_seen and not accepted else [FIRST])
            # 失われた通知にかかわらず、外界に出た変更だけを数える。
            changed = actual == "commit" and (accepted or first_seen)
            assert len(db.publications) == int(changed)
            expected = State(10, 2)
            if changed:
                expected = (State(7, 5, ("accepted",)) if accepted
                            else State(10, 2, (("rejected", condition),)))
            assert db.visible == expected
            saved += ready
            cases += 1
    assert not confirmed_reply([], normal("Ok"))
    assert (cases, saved) == (19, 4)
    aborted = (FIRST, "abort", fail("Closed"), ())
    wrong = (SECOND, "commit", normal("Recorded"), (("rejected", "Unavailable"),))
    assert not confirmed_reply([aborted], normal("Closed"))
    assert not confirmed_reply([aborted, wrong], normal("Closed"))
    assert not confirmed_reply([aborted, wrong], normal("Unavailable"))
    print(f"bank: {cases} retries, {saved} saved replies, no second submission")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Run without -O so that assertions are checked.")
    schedules()
    transfers()
    repeated_requests()
