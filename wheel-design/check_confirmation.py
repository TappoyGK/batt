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

    def finish(self, end):
        index = len(self.executions)
        execution = (42, index + 1)
        self.executions.append(execution)
        actual, notices = self.plans[index]
        # 外界には実際の結果を反映する。呼び出し側は届いた通知だけで判断する。
        if actual == "commit":
            assert not end.failed
            super().finish(end)
        else:
            assert actual == "abort"
        pending = Waiting(execution, end)
        for event in notices:
            reply = pending.receive(*event)
            if reply is not None:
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


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Run without -O so that assertions are checked.")
    schedules()
    transfers()
