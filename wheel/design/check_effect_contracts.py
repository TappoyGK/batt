"""第16〜18章。振込例の公開契約の一部から、残高の模擬操作と検査を組み立てる。"""
from dataclasses import dataclass
from pathlib import Path
import re

from check_effects import Rejected, reject


ROOT = Path(__file__).parent / "examples" / "transfer"


def compact(text):
    return " ".join(text.split())


def operation(source, name):
    receiver, op = name.split("!")
    model = re.search(r"^tx " + re.escape(receiver) + r" \{\n(.*?)^\}", source, re.M | re.S)
    if model:
        for part in re.split(r"^    fn ", model[1], flags=re.M)[1:]:
            if part.startswith(op + "("):
                return receiver + "!" + compact(part)
    raise Rejected("missing operation")


@dataclass(frozen=True)
class Accounts:
    balance: dict
    closed: frozenset = frozenset()


@dataclass(frozen=True)
class Change:
    """この例の条件式と、一点だけ更新する with に限る。"""
    limit: str | None
    sign: int

    def run(self, before, p, n):
        if type(n) is not int or n < 0:
            raise Rejected("not a natural number")
        if p not in before.balance or p in before.closed:
            return "Closed", None
        old = before.balance[p]
        if (self.limit == ">" and n > old) or (self.limit == "≥" and n >= old):
            return "Insufficient", None
        value = old + self.sign * n
        if value < 0:
            raise Rejected("negative balance")
        return "Ok", Accounts({**before.balance, p: value}, before.closed)

    def boundaries(self, before, p):
        # 自然数の下端と、残高との比較がある場合の等号およびその両側。
        cases = {0}
        if self.limit and p in before.balance and p not in before.closed:
            b = before.balance[p]
            cases.update(n for n in (b - 1, b, b + 1) if n >= 0)
        return sorted(cases)


def derive(source, name):
    # 外部のコードを読まず、対応している形の契約だけを丸ごと照合する。
    declaration = operation(source, name)
    if re.search(r"post result = Ok ∨ result = Err\(\w+\)$", declaration):
        raise Rejected("multiple results")
    model = "tx Ledger { balance: Account ⇀ ℕ closed: Set[Account] history: Seq[Event]"
    if model not in compact(source):
        raise Rejected("unsupported model")
    pattern = (
        r"Ledger!\w+\(p: Account, n: ℕ\): Reply may fail "
        r"post result = \( if p ∉ dom\(before\.balance\) ∨ p ∈ before\.closed then Err\(Closed\) "
        r"(?:else if n (>|≥) before\.balance\[p\] then Err\(Insufficient\) )?"
        r"else Ok \) post failed ⇔ result ≠ Ok "
        r"post result = Ok ⇒ after = before with \{ balance\[p\] ≔ before\.balance\[p\] ([+−]) n \}"
    )
    match = re.fullmatch(pattern, declaration)
    if not match:
        raise Rejected("unsupported or incomplete contract")
    limit, sign = match.groups()
    if sign == "−" and not limit:
        raise Rejected("missing lower bound")
    return Change(limit, 1 if sign == "+" else -1)


def recording_fee(ledger):
    """利用側で使えるのは、許可の名前だけでなく、成功時の状態全体の等式。"""
    declaration = operation(ledger, "Ledger!recordWithFee")
    update = re.search(
        r"history ≔ before\.history \+\+ \[Accepted\(t\)\], balance\[t\.source\] ≔ "
        r"before\.balance\[t\.source\] − (\d+) \}$", declaration)
    if not update:
        raise Rejected("missing account update")
    return int(update[1])


def payment_path(ledger, body):
    """この例の成功経路から、順に使う口座、金額と末尾の記録操作を得る。"""
    if "type Amount ≔ Yen({ n ∈ ℕ | n > 0 })" not in ledger:
        raise Rejected("expected positive amount")
    code = compact(body.split("\n{\n", 1)[1])
    call = r"let ledger\.Ok ≔ s!(\w+)\(t\.(source|target), n(?: ([+−]) (\d+))?\)\? "
    prefix = "let ledger.Yen(n) ≔ t.amount "
    if not code.startswith(prefix):
        raise Rejected("unsupported payment")
    rest = code[len(prefix):]
    changes = []
    while match := re.match(call, rest):
        name, account, operator, number = match.groups()
        change = derive(ledger, "Ledger!" + name)
        offset = int(number or 0) * (-1 if operator == "−" else 1)
        if offset < -1:
            raise Rejected("amount may be negative")
        changes.append((account, change, offset))
        rest = rest[match.end():]

    if rest == "s!recordWithFee(t) }":
        if not any(account == "source" for account, _, _ in changes):
            raise Rejected("unknown source account")
        return changes, "recordWithFee", recording_fee(ledger)
    if rest == ("match s!accept(t) { ledger.Ok ↦ ret ledger.Ok "
                "ledger.Err(e) ↦ fail ledger.Err(e) } }"):
        # 通常の記録は履歴だけを変更する。
        if not operation(ledger, "Ledger!accept").startswith("Ledger!accept(t: Request): Reply "):
            raise Rejected("changed record signature")
        return changes, "accept", 0
    raise Rejected("unsupported payment")


def check_total(ledger, spec, body):
    """この実装の成功経路で総和の増分を n の係数と定数項で計算する。"""
    goal = re.search(
        r"post result = ledger\.Ok ⇒ ∑\(p ∈ dom\(after\.s\.balance\)\) after\.s\.balance\[p\]"
        r"(?: \+ (\d+))? = ∑\(p ∈ dom\(before\.s\.balance\)\) before\.s\.balance\[p\]$",
        compact(spec))
    if not goal:
        raise Rejected("missing total")
    changes, writer, fee = payment_path(ledger, body)
    coefficient = sum(change.sign for _, change, _ in changes)
    constant = int(goal[1] or 0) - fee + sum(change.sign * offset for _, change, offset in changes)
    if (coefficient, constant) != (0, 0):
        raise Rejected(f"unbalanced: {coefficient}n{constant:+d}")
    return changes, writer, fee


def check_success(ledger, spec, body):
    """総和に加え、同じ口座も含めて各キーの差分と履歴の末尾を確認する。"""
    changes, writer, fee = check_total(ledger, spec, body)
    goal = re.search(
        r"post result = ledger\.Ok ⇒ \{t\.source, t\.target\} ⊆ \(dom\(before\.s\.balance\) ∖ before\.s\.closed\) "
        r"post result = ledger\.Ok ⇒ \(match t\.amount \{ ledger\.Yen\(n\) ↦ "
        r"before\.s\.balance\[t\.source\] ≥ n ∧ after\.s = before\.s with \{ "
        r"balance\[p ∈ \{t\.source, t\.target\}\] ≔ before\.s\.balance\[p\] "
        r"\+ \(if p = t\.target then n else 0\) − \(if p = t\.source then n(?: \+ (\d+))? else 0\), "
        r"history ≔ before\.s\.history \+\+ \[ledger\.Accepted\(t\)\] \} \}\)", compact(spec))
    if not goal:
        raise Rejected("missing transfer guarantee")
    # 最初の出金成功から開始時の資金を、両操作の成功から二口座の存在と未閉鎖を得る。
    if not changes or changes[0] != ("source", Change(">", -1), 0):
        raise Rejected("missing initial funds check")
    for same in (False, True):
        for p in ("source", "target", "other"):
            keys = {"source", "target"} if same and p != "other" else {p}
            local = [(change.sign, offset) for account, change, offset in changes if account in keys]
            coefficient = sum(sign for sign, _ in local)
            constant = sum(sign * offset for sign, offset in local) - (fee if "source" in keys else 0)
            expected = (int("target" in keys) - int("source" in keys),
                        -int(goal[1] or 0) if "source" in keys else 0)
            if (coefficient, constant) != expected:
                raise Rejected("wrong account update")
    expected_update = "post result = Ok ⇒ after = before with { history ≔ before.history ++ [Accepted(t)]"
    if writer == "recordWithFee":
        expected_update += f", balance[t.source] ≔ before.balance[t.source] − {fee}"
    if ("history: Seq[Event]" not in compact(ledger)
            or expected_update + " }" not in operation(ledger, "Ledger!" + writer)):
        raise Rejected("missing accepted entry")


def main():
    ledger = (ROOT / "ledger.tx.wh").read_text(encoding="utf-8")
    spec = (ROOT / "payment.spec.wh").read_text(encoding="utf-8")
    body = (ROOT / "payment.wh").read_text(encoding="utf-8")
    debit = derive(ledger, "Ledger!debit")
    credit = derive(ledger, "Ledger!credit")
    initial = Accounts({"A": 100, "B": 10, "C": 7}, frozenset({"C"}))
    cases = debit.boundaries(initial, "A")
    assert cases == [0, 99, 100, 101]
    expected = [("Ok", 100), ("Ok", 1), ("Ok", 0), ("Insufficient", None)]
    for value, (reason, balance) in zip(cases, expected):
        result, after = debit.run(initial, "A", value)
        assert result == reason
        assert after == (None if balance is None else
                         Accounts({"A": balance, "B": 10, "C": 7}, initial.closed))
    assert debit.boundaries(Accounts({"A": 0}), "A") == [0, 1]
    for change in (debit, credit):
        for p in ("C", "unknown"):
            assert change.run(initial, p, 1) == ("Closed", None)
        reject("not a natural number", change.run, initial, "A", -1)
    print(f"debit: generated {cases}; balances, closed and missing accounts OK")

    check_success(ledger, spec, body)
    bad = body.replace("credit(t.target, n)", "credit(t.target, n − 1)")
    reject("unbalanced: 0n-1", check_total, ledger, spec, bad)
    reject("unbalanced: 0n+2", check_total, ledger, spec, bad.replace("n − 1", "n + 2"))
    reject("amount may be negative", check_total, ledger, spec, bad.replace("n − 1", "n − 2"))
    # 総額の保存だけなら、誤って出金元に戻す実装も満たしてしまう。
    wrong = body.replace("t.target", "t.source")
    check_total(ledger, spec, wrong)
    reject("wrong account update", check_success, ledger, spec, wrong)
    for change in ("before.history", "before.history ++ [Accepted(t), Accepted(t)]"):
        altered = ledger.replace("before.history ++ [Accepted(t)]", change)
        reject("missing accepted entry", check_success, altered, spec, body)
    # 履歴の追加だけが一致しても、別の項目も変える契約から残高の保存は導けない。
    altered = ledger.replace("[Accepted(t)] }", "[Accepted(t)], balance ≔ other }")
    reject("missing accepted entry", check_success, altered, spec, body)
    reject("missing transfer guarantee", check_success, ledger,
           spec.replace("ledger.Accepted(t)", "ledger.Accepted(other)"), body)
    print("success: wrong destination, missing, duplicate and unrelated journal entries rejected")
    ok, mid = debit.run(initial, "A", 30)
    assert ok == "Ok" and mid.balance["A"] == 70
    ok, paid = credit.run(mid, "B", 30)
    assert ok == "Ok" and paid.balance == {"A": 70, "B": 40, "C": 7}
    assert credit.run(mid, "B", 29)[1].balance["B"] == 39
    _, wrong_account = credit.run(mid, "A", 30)
    assert wrong_account == initial and wrong_account != paid
    assert initial.balance == {"A": 100, "B": 10, "C": 7}
    print("total: −n + n = 0; −n + (n − 1) rejected, witness 70 + 39 ≠ 100 + 10")

    # モックは宣言の違いに従う。生成したモック自身を期待値の根拠にしない。
    strict = ledger.replace("n > before.balance[p]", "n ≥ before.balance[p]")
    assert derive(strict, "Ledger!debit").run(initial, "A", 100) == ("Insufficient", None)
    weak = ledger.replace("after = before with { balance[p] ≔ before.balance[p] − n }",
                          "after.balance[p] = before.balance[p] − n")
    reject("unsupported or incomplete contract", derive, weak, "Ledger!debit")
    reject("unsupported or incomplete contract", check_total, weak, spec, body)
    reject("multiple results", derive, ledger, "Ledger!accept")
    print("changed threshold reflected; incomplete state and ambiguous result not generated")


if __name__ == "__main__":
    main()
