"""第18章の振込例。宣言の照合と、値・出口・確定した状態の照合を分ける。"""
from dataclasses import dataclass, replace
from itertools import product
import re

from check_effect_contracts import Accounts, ROOT, check_success, derive, operation
from check_effects import Rejected, Tx, check_limit, effect_declarations, parse, reject, require_call
from check_modules import InvalidModule, module_sources, platform_name, read_declarations, read_entry


LEDGER = (ROOT / "ledger.effect.wh").read_text(encoding="utf-8")
DEBIT = derive(LEDGER, "Accounts!debit")
CREDIT = derive(LEDGER, "Accounts!credit")
FAILED_IFF_ERR = "failed ⇔ result ≠ ledger.Ok"
NORMAL = "¬failed"


# 提供者が明示した一組。この組の任意の部分集合でも確定と取り消しを保証する。
BANK_GROUPS = (frozenset({("ledger.Accounts", "bank"), ("ledger.Journal", "bank")}),)


def check_context(allowed, types, kinds, instances, inside, groups=()):
    # 実体は型とその型の中で一意な識別子で区別する。接続先の名前から組を補わない。
    if any(kinds.get(typ) not in ("tx", "final") for typ in types):
        raise Rejected("invalid effect classification")
    participants = set()
    for item in allowed:
        if isinstance(item, Tx):
            if inside:
                raise Rejected("nested tx")
            check_context(item.operations, types, kinds, instances, True, groups)
            continue
        i, _ = item
        if i is None:  # fresh は外部操作に含めない。
            continue
        if kinds[types[i]] == "tx":
            if not inside:
                raise Rejected("tx required")
            participants.add((types[i], instances[i]))
        elif inside:
            raise Rejected("cannot participate")
    if len(participants) > 1 and not any(participants <= group for group in groups):
        raise Rejected("no joint commit")


def signature_of(source, operations):
    lines = source.replace("\n    !{", " !{").splitlines()
    line, = [line for line in lines if line.startswith(("fn ", "impl fn ", "entry fn "))]
    return parse(line, operations, set())


def declarations():
    ledger = LEDGER
    kinds, operations = effect_declarations(ledger, "ledger")
    assert kinds == {"ledger.Accounts": "tx", "ledger.Journal": "tx", "ledger.Numbers": "final"}
    reject("multiple results", derive, ledger, "Journal!record")
    assert operation(ledger, "Journal!reject") == (
        "Journal!reject(t: Request, reason: Reason): Entry post ¬failed "
        "post after = before with { history ≔ before.history ++ [Rejected(t, reason)] }")

    def signature(source):
        return signature_of(source, operations)

    header, (body,) = module_sources(ROOT, "payment")
    check_success(ledger, header, body)
    platform, main = read_entry(ROOT / "main.entry.wh", "bank")
    assert platform_name(header) == platform_name(body) == "bank"
    assert "use ledger" in platform.splitlines() and "use payment" in main.splitlines()
    transfer, _, _ = signature(header)
    submit, _, _ = signature(platform)
    instances = ("bank", "bank")
    for decl, source, implementation, guarantee in (
        (transfer, header, body, FAILED_IFF_ERR), (submit, platform, main, NORMAL)
    ):
        impl, names, resolve = signature(implementation)
        assert impl == decl and impl.result == "ledger.Reply"
        clauses = re.findall(r"^    post (.*)$", source, re.M)
        assert clauses[0] == guarantee
        if decl == submit:
            assert clauses == [NORMAL]
        assert "post " not in implementation
        code = implementation.split("\n{\n", 1)[1]
        if decl == transfer:
            assert "tx {" not in code
            required = {resolve(op) for op in re.findall(r"(\w+!\w+)\(", code)}
            assert "ledger.Err(e) ↦ fail ledger.Err(e)" in code
        else:
            # この例の各 tx は一つの呼び出しのみを含む。
            first, second = re.findall(r"tx \{ (.*?) \}", code)
            assert "!" not in re.sub(r"tx \{ .*? \}", "", code)
            args, = re.fullmatch(r"payment\.transfer!\(([^;]+); t\)", first).groups()
            op, = re.fullmatch(r"(\w+!reject)\(t, e\)", second).groups()
            required = {Tx(require_call(impl, names, transfer, args.split(", "))),
                        Tx(frozenset({resolve(op)}))}
            assert " ".join(code.split()) == (
                f"let reply: ledger.Reply ≔ tx {{ {first} }} match reply {{ "
                "ledger.Ok ↦ ret ledger.Ok ledger.Err(e) ↦ "
                f"let _: ledger.Entry ≔ tx {{ {second} }} ret ledger.Err(e) }} }}")
        check_limit(required, decl.allowed)
        assert required == decl.allowed
        inside = decl == transfer
        check_context(decl.allowed, decl.effects, kinds, instances, inside, BANK_GROUPS)
        reject("no joint commit", check_context, decl.allowed, decl.effects, kinds, instances, inside)

    reject("tx required", check_context, transfer.allowed, transfer.effects, kinds, instances, False)
    reject("nested tx", check_context, submit.allowed, submit.effects, kinds, instances, True)
    reject("cannot participate", check_context, transfer.allowed, transfer.effects,
           {**kinds, "ledger.Journal": "final"}, instances, True)
    reject("expected tx effect or final effect", effect_declarations,
           ledger.replace("tx effect Journal", "effect Journal"), "ledger")
    reject("effect exceeds limit", check_limit, transfer.allowed, submit.allowed)
    reject("effect exceeds limit", check_limit, submit.allowed, transfer.allowed)
    split = {Tx(frozenset({op})) for op in transfer.allowed}
    check_context(split, transfer.effects, kinds, ("a", "b"), False)
    reject("effect exceeds limit", check_limit, {Tx(transfer.allowed)}, split)
    check_limit(split, {Tx(transfer.allowed)})
    reject("invalid tx group", signature, platform.replace("tx(j!reject)", "tx(tx(j!reject))"))

    # 実引数を入れ替えた呼び出しでも、取引の境界とその内側の操作を保存する。
    wrapper, names, resolve = signature(
        "fn run(log: ledger.Journal, src: ledger.Accounts, n: ledger.Numbers; t: ledger.Request): "
        "ledger.Reply !{tx(src!debit, src!credit, log!record), tx(log!reject), n!issue}")
    grouped = require_call(wrapper, names, submit, ("src", "log"))
    issuance = resolve("n!issue")
    required = grouped | {issuance}
    assert required == wrapper.allowed
    ordered = ("bank", "bank", "seq")
    check_context(required, wrapper.effects, kinds, ordered, False, BANK_GROUPS)
    reject("nested tx", check_context, grouped, wrapper.effects, kinds, ordered, True)
    direct = require_call(wrapper, names, transfer, ("src", "log"))
    reject("cannot participate", check_context, {Tx(direct | {issuance})}, wrapper.effects,
           kinds, ordered, False, BANK_GROUPS)
    print("headers: 2 pairs, tx groups, forwarding, provider and context checks OK")


@dataclass(frozen=True)
class Exit:
    # 0 個か 1 個を渡す。値のタプルは照合用で、wheel の値には露出しない。
    failed: bool
    values: tuple

    def check(self, guarantee=None, defined=None, failed_iff=None):
        if defined is not None and defined != bool(self.values):
            raise Violation("defined")
        if failed_iff is not None and self.failed != failed_iff(bool(self.values)):
            raise Violation("failed")
        if callable(guarantee):
            guarantee(self)
        elif self.values and guarantee:
            value, = self.values
            if guarantee == NORMAL:
                valid = not self.failed
            else:
                assert guarantee == FAILED_IFF_ERR
                valid = self.failed == (value != "Ok")
            if not valid:
                raise Violation("post")


def normal(*values):
    return Exit(False, values)


def fail(*values):
    return Exit(True, values)


class Violation(Exception):
    pass


@dataclass(frozen=True)
class State:
    source: int
    target: int
    history: tuple = ()


class Propagate(Exception):
    """詰め替えた出口を次の関数境界へ渡す。取引中は tx に届くまで続く。"""


class Store:
    def __init__(self, initial):
        self.visible = self.work = initial
        self.publications = []
        self.active = False

    def call(self, body, guarantee=None, defined=True, *, repack=None):
        try:
            end = body()
        except Propagate as signal:
            end = signal.args[0]
        # 呼び出された関数の契約を先に調べる。詰め替え後は呼び出し側の出口。
        end.check(guarantee, defined)
        if end.failed and repack is not None:
            raise Propagate(fail(*repack(end.values)))
        if end.failed and self.active:
            raise Propagate(end)
        return end

    def tx(self, body):
        if self.active:
            raise Rejected("nested tx")
        self.active = True
        self.work = self.visible
        try:
            try:
                end = self.call(body, defined=None)
            except Propagate as signal:
                end = signal.args[0]
            return self.finish(end)
        finally:
            self.work = self.visible
            self.active = False

    def finish(self, end):
        # このモデルでは確定と取り消しを直ちに確認できる。
        if not end.failed:
            self.visible = self.work
            self.publications.append(self.visible)
        return end


def transfer(db, amount, closed, unavailable):
    if not db.active:
        raise Rejected("tx required")

    def change(operation, account):
        # 出金と入金は公開契約から得た模擬操作。閉鎖中の口座にも残高はある。
        balances = {"A": db.work.source, "B": db.work.target}
        before = Accounts(balances, frozenset({"B"}) if closed else frozenset())
        reason, after = operation.run(before, account, amount)
        if reason != "Ok":
            return fail(reason)
        db.work = replace(db.work, source=after.balance["A"], target=after.balance["B"])
        return normal("Ok")

    # 契約だけで結果が一意に定まらないため、テストごとに環境を指定する。
    def record():
        if unavailable:
            return normal("Unavailable")
        db.work = replace(db.work, history=db.work.history + ("accepted",))
        return normal("Ok")

    for operation, account in ((DEBIT, "A"), (CREDIT, "B")):
        reply = db.call(lambda: change(operation, account), FAILED_IFF_ERR)
        assert reply == normal("Ok")
    reply = db.call(record, NORMAL)
    return normal("Ok") if reply.values == ("Ok",) else fail(*reply.values)


def submit(db, attempt):
    before = db.visible
    published = len(db.publications)
    reply = db.tx(lambda: db.call(attempt, FAILED_IFF_ERR))
    if reply.values == ("Ok",):
        return normal("Ok")
    assert not db.active and db.work == db.visible == before
    assert len(db.publications) == published
    reason, = reply.values

    def reject_request():
        db.work = replace(db.work, history=db.work.history + (("rejected", reason),))
        return normal("Recorded")

    db.tx(lambda: db.call(reject_request, NORMAL))
    return normal(reason)


def absence():
    outcomes = (normal("Found"), fail("Found"), normal(), fail())
    for rule, expected in (
        (lambda defined: False, (True, False, True, False)),
        (lambda defined: not defined, (True, False, False, True)),
    ):
        for end, valid in zip(outcomes, expected):
            try:
                end.check(failed_iff=rule)
            except Violation as exc:
                assert not valid and exc.args == ("failed",)
            else:
                assert valid
    # 値がない出口では結果の契約を検査しない。
    fail().check(guarantee=NORMAL, defined=False)
    try:
        read_declarations("impl fn find(): Text or none\n    failed ⇔ false", header=False)
    except InvalidModule as exc:
        assert exc.args == ("contract on impl",)
    else:
        raise AssertionError("implementation-only guarantee")
    print("absence: 2 contracts × 4 exits OK, implementation-only guarantee rejected")


def withdrawals():
    # 契約から選んだ境界を、取引の外から見える結果と独立に照合する。
    initial = Accounts({"A": 100})
    expected = {0: 100, 99: 1, 100: 0, 101: 100}
    amounts = DEBIT.boundaries(initial, "A")
    assert amounts == list(expected)
    for amount in amounts:
        db = Store(initial)

        def withdraw():
            reason, after = DEBIT.run(db.work, "A", amount)
            if reason != "Ok":
                return fail(reason)
            db.work = after
            return normal("Ok")

        reply = db.tx(lambda: db.call(withdraw, FAILED_IFF_ERR))
        assert db.visible.balance == {"A": expected[amount]}
        assert reply == (fail("Insufficient") if amount == 101 else normal("Ok"))
        assert db.publications == ([] if amount == 101 else [db.visible])
    print(f"tx debit: {amounts}, final balances {list(expected.values())}")


def payments():
    cases = 0
    for a, b, amount, closed, unavailable in product(
        range(11), range(4), range(1, 6), (False, True), (False, True)
    ):
        initial = State(a, b)
        reason = ("Insufficient" if a < amount else "Closed" if closed
                  else "Unavailable" if unavailable else "Ok")
        success = State(a - amount, b + amount, ("accepted",))
        denied = State(a, b, (("rejected", reason),))
        for handled in (False, True):
            db = Store(initial)

            def attempt():
                return transfer(db, amount, closed, unavailable)

            if handled:
                end = db.call(lambda: submit(db, attempt), NORMAL)
            else:
                end = db.tx(lambda: db.call(attempt, FAILED_IFF_ERR))
            expected = success if reason == "Ok" else denied if handled else initial
            rolled_back = reason != "Ok" and not handled
            assert end == Exit(rolled_back, (reason,))
            assert db.visible == db.work == expected
            assert db.publications == ([] if rolled_back else [expected])
            cases += 1
    print(f"transfer and submit: {cases} exits, balances, histories and publication counts OK")


def shared_exits():
    initial = State(10, 2)
    prefix = replace(initial, history=("before",))
    after = replace(prefix, source=7, target=5)
    for child in (normal("Closed"), fail("Closed"), normal(), fail()):
        db = Store(initial)

        def inside():
            assert db.work == prefix and db.visible == initial
            db.work = after
            return child

        def outer():
            db.work = prefix
            result = db.call(inside, defined=None)
            assert not child.failed
            assert db.work == after and db.visible == initial and not db.publications
            return result

        assert db.tx(outer) == child
        assert db.visible == db.work == (initial if child.failed else after)
        assert db.publications == ([] if child.failed else [after])
    # 振込が Ok で戻った後でも、同じ取引の fail は残高と履歴を一緒に取り消す。
    before = State(10, 2, ("prior",))
    db = Store(before)

    def cancel():
        assert db.call(lambda: transfer(db, 3, False, False), FAILED_IFF_ERR) == normal("Ok")
        assert db.work == State(7, 5, ("prior", "accepted"))
        assert db.visible == before and not db.publications
        return fail("Closed")

    assert db.tx(cancel) == fail("Closed")
    assert db.visible == db.work == before and not db.publications
    db = Store(initial)
    reject("tx required", transfer, db, 3, False, False)
    reject("nested tx", db.tx, lambda: db.tx(lambda: normal("Ok")))
    assert not db.active and not db.publications

    def outside():
        db.tx(lambda: transfer(db, 3, False, False))
        return fail("Closed")

    assert db.call(outside) == fail("Closed")
    assert db.visible == State(7, 5, ("accepted",)) and db.publications == [db.visible]
    print("shared tx: 4 exits, nesting and failures before and after commit OK")


def violations():
    initial = State(10, 2)
    cases = (
        (normal("Closed"), FAILED_IFF_ERR, True, "post"),
        (fail("Ok"), FAILED_IFF_ERR, True, "post"),
        (fail("Closed"), NORMAL, True, "post"),
        (normal(), NORMAL, True, "defined"),
        (fail(), None, True, "defined"),
        (fail("Closed"), None, False, "defined"),
    )
    for end, guarantee, defined, reason in cases:
        db = Store(initial)

        def outer():
            db.work = replace(initial, source=7)
            db.call(lambda: end, guarantee, defined)
            return normal("Ok")

        try:
            db.tx(outer)
        except Violation as exc:
            assert exc.args == (reason,)
        else:
            raise AssertionError("violation hidden")
        assert db.visible == db.work == initial and not db.publications

    # 子の成功後でも、親の事後条件を調べ終えるまで外部には確定しない。
    db = Store(initial)
    try:
        db.tx(lambda: db.call(lambda: transfer(db, 3, False, False), defined=False))
    except Violation as exc:
        assert exc.args == ("defined",)
    else:
        raise AssertionError("published before outer check")
    assert db.visible == db.work == initial and not db.publications
    print(f"contracts: {len(cases) + 1} invalid exits stopped before publication")


if __name__ == "__main__":
    declarations()
    absence()
    withdrawals()
    payments()
    shared_exits()
    violations()
