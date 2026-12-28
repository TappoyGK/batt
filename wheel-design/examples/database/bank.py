"""この例の bank と ledger を SQLite で動かす。通知はテスト側が届ける。"""

from dataclasses import dataclass
import sqlite3

from check_confirmation import Stopped, Waiting
from check_effect_contracts import Accounts
from check_transactions import FAILED_IFF_ERR, Exit, fail, normal
from .program import load


@dataclass(frozen=True)
class Request:
    ticket: int
    source: str
    target: str
    amount: int

    def __post_init__(self):
        if type(self.ticket) is not int or self.ticket < 0:
            raise ValueError("ticket")
        if type(self.amount) is not int or self.amount <= 0:
            raise ValueError("amount")
        if not all(isinstance(p, str) and p for p in (self.source, self.target)):
            raise ValueError("account")

    def fields(self):
        return str(self.ticket), self.source, self.target, str(self.amount)


@dataclass(frozen=True)
class Status:
    # プラットフォームの状況表示。reply があるときだけ wheel の入口が正常終了した。
    execution: tuple
    reply: Exit | None = None


@dataclass
class Pending:
    request: Request
    waiting: Waiting
    decision: str
    reason: str | None
    abort_rejection: bool


class Bank:
    def __init__(self, path=":memory:", *, program=None):
        self.program = program or load()
        self.pending = {}
        # 金額、受付番号は十進の文字列で保存し、演算と比較は Python の整数で行う。
        self.db = sqlite3.connect(path, isolation_level=None)
        self.db.executescript("""
            PRAGMA foreign_keys = ON;
            CREATE TABLE IF NOT EXISTS accounts(
                name TEXT PRIMARY KEY, balance TEXT NOT NULL, closed INTEGER NOT NULL);
            CREATE TABLE IF NOT EXISTS requests(
                ticket TEXT PRIMARY KEY, source TEXT NOT NULL, target TEXT NOT NULL,
                amount TEXT NOT NULL, phase TEXT NOT NULL, answer TEXT);
            CREATE TABLE IF NOT EXISTS journal(
                seq INTEGER PRIMARY KEY, ticket TEXT UNIQUE NOT NULL REFERENCES requests(ticket),
                result TEXT NOT NULL, fee TEXT NOT NULL);
        """)

    def __enter__(self):
        return self

    def __exit__(self, *args):
        self.db.close()
        self.pending.clear()

    def seed(self, accounts):
        self.db.executemany("INSERT INTO accounts VALUES (?, ?, ?)",
                            [(p, str(n), p in accounts.closed) for p, n in accounts.balance.items()])

    def accounts(self):
        rows = self.db.execute("SELECT name, balance, closed FROM accounts").fetchall()
        return Accounts({p: int(n) for p, n, _ in rows}, frozenset(p for p, _, closed in rows if closed))

    def history(self):
        rows = self.db.execute("""
            SELECT ticket, source, target, amount, result, fee
            FROM journal JOIN requests USING (ticket) ORDER BY seq
        """)
        return tuple((Request(int(i), s, t, int(n)), result, int(fee)) for i, s, t, n, result, fee in rows)

    def status(self, request):
        ticket, *content = request.fields()
        row = self.db.execute("SELECT source, target, amount, phase, answer FROM requests WHERE ticket=?",
                              (ticket,)).fetchone()
        if row is None:
            raise KeyError(request.ticket)
        if list(row[:3]) != content:
            raise Stopped(request.ticket, "request mismatch")
        return Status((request.ticket, row[3]), normal(row[4]) if row[4] is not None else None)

    def submit(self, request, *, unavailable=False, abort=None):
        # 受付番号を確保できた一回だけ入口を呼ぶ。再送時に journal から応答を作らない。
        inserted = self.db.execute("""
            INSERT INTO requests(ticket, source, target, amount, phase) VALUES (?, ?, ?, ?, 'transfer')
            ON CONFLICT(ticket) DO NOTHING
        """, request.fields())
        if inserted.rowcount:
            self._run(request, None, unavailable, abort)
        return self.status(request)

    def _change(self, change, account, amount):
        reason, state = change.run(self.accounts(), account, amount)
        if reason == "Ok":
            self.db.execute("UPDATE accounts SET balance=? WHERE name=?",
                            (str(state.balance[account]), account))
        return reason

    def _transfer(self, t, unavailable):
        for field, change, offset in self.program.changes:
            reason = self._change(change, getattr(t, field), t.amount + offset)
            if reason != "Ok":
                return fail(reason)
        # recordWithFee は同じ取引で入金後の残高を読み直す。記録不能は徴収後に起こす。
        reason = self._change(self.program.debit, t.source, self.program.fee)
        if reason != "Ok":
            return fail(reason)
        if unavailable:
            return fail("Unavailable")
        self.db.execute("INSERT INTO journal(ticket,result,fee) VALUES (?, 'Ok', ?)",
                        (str(t.ticket), str(self.program.fee)))
        return normal("Ok")

    def _run(self, t, reason, unavailable, abort):
        phase = "transfer" if reason is None else "reject"
        execution = t.ticket, phase
        if reason is not None:
            self.db.execute("UPDATE requests SET phase='reject' WHERE ticket=?", (str(t.ticket),))
        self.db.execute("BEGIN IMMEDIATE")
        try:
            if reason is None:
                end = self._transfer(t, unavailable)
                end.check(FAILED_IFF_ERR, defined=True)
            else:
                self.db.execute("INSERT INTO journal(ticket,result,fee) VALUES (?, ?, '0')",
                                (str(t.ticket), reason))
                end = normal("Recorded")
            # abort は本体が正常終了した後、提供者が確定できない場合の試験用。
            decision = "abort" if end.failed or abort == phase else "commit"
            if decision == "commit":
                self.db.commit()
            else:
                self.db.rollback()
        except BaseException:
            self.db.rollback()
            raise
        self.pending[t.ticket] = Pending(t, Waiting(execution, end), decision, reason, abort == "reject")

    def notice(self, execution, decision, *, whole=True):
        """実行が一致し、取引全体について結果が確認できた場合だけ次に進む。"""
        ticket, phase = execution
        current = self.pending.get(ticket)
        if current is None or execution != current.waiting.execution or not whole or decision is None:
            return
        if decision != current.decision:
            self.stop(ticket, "provider contradiction")
        del self.pending[ticket]
        end = current.waiting.receive(execution, decision, whole)
        if phase == "transfer":
            value, = end.values
            if end.failed:
                if not self.program.record_rejection:
                    raise Stopped(execution, "missing rejection")
                self._run(current.request, value, False, "reject" if current.abort_rejection else None)
                return
        else:
            value = current.reason
        # match の枝の末尾で Ok または Err(e) を正常に返したところで初めて保存する。
        self.db.execute("UPDATE requests SET answer=? WHERE ticket=? AND phase=? AND answer IS NULL",
                        (value, str(ticket), phase))

    def stop(self, ticket, reason="unconfirmed"):
        self.pending.pop(ticket).waiting.stop(reason)
