"""第5・6章。短絡で省く計算と、取引が返した出口を区別する。"""
from itertools import product
import re

from check_callback_contracts import LOOP, TRAP
from check_confirmation import Stopped, Waiting
from check_effects import Tx, check_limit, parse, reject
from check_evaluation import direct
from check_review import document
from check_transactions import Store, Violation, check_context, fail, normal


def conditions():
    checked = 0
    for op, p, q in product(("∧", "∨"), (True, False, TRAP, LOOP), (True, False, TRAP, LOOP)):
        trace = []

        def evaluate(name, value):
            trace.append(name)
            if value in (TRAP, LOOP):
                raise InterruptedError(value)  # モデルでだけ使う「次へ進まない」印。
            return value

        try:
            left = evaluate("p", p)
            if op == "∧":
                result = evaluate("q", q) if left else False
            else:
                result = True if left else evaluate("q", q)
        except InterruptedError as stop:
            result, = stop.args
        need_q = (op == "∧" and p is True) or (op == "∨" and p is False)
        assert trace == (["p", "q"] if need_q else ["p"])
        assert result == (q if need_q else p)
        checked += 1

    for m in ({}, {"k": False}, {"k": True}):
        assert ("k" in m and m["k"]) == m.get("k", False)
        assert ("k" not in m or m["k"]) == m.get("k", True)
    assert direct("fn ready(): Bool", "post ¬failed")
    assert direct("fn ready(): Bool", "")
    assert not direct("fn ready(): Bool", "may fail")
    assert not direct("fn send(out: Alerts; message: Text): Bool !{out!send}", "post ¬failed")
    print(f"logic: {checked} cases, partial map guards, operand contracts")


def permissions():
    chapter = document("06-errors")
    assert ("tx Settings {\n    fn read(key: Text): Bool or none\n        may fail\n"
            "    fn fallback(key: Text): Bool or none\n        may fail\n}") in chapter
    assert "post key ∈ dom(local) ⇒ (¬failed ∧ result = local[key])" in chapter
    assert "tx s as r { r!read(key) or r!fallback(key) }" in chapter
    assert "tx s as r { r!read(key) } or tx s as r { r!fallback(key) }" in chapter
    operations = {"Settings": {"read"}}
    header, body = re.findall(r"^(?:impl )?fn enabled\(.*$", chapter, re.M)
    spec, _, _ = parse(header, operations, set())
    impl, _, resolve = parse(body, operations, set())
    assert spec == impl and impl.result == "Bool"
    branch, = re.findall(r"^    get\(local, key\) or tx s as r \{ r!(\w+)\(key\) \} or false$", chapter, re.M)
    need = {Tx(frozenset({resolve("s!" + branch)}))}
    check_limit(need, spec.allowed)
    reject("effect exceeds limit", check_limit, need, set())
    reject("nested tx", check_context, need, spec.effects, {"Settings": "tx"}, ("db",), True)

    a, b = (0, "read"), (0, "fallback")
    together = {Tx(frozenset({a, b}))}
    separate = {Tx(frozenset({a})), Tx(frozenset({b}))}
    check_limit(separate, together)
    reject("effect exceeds limit", check_limit, together, separate)
    context = (("Settings", "Settings"), {"Settings": "tx"}, ("db1", "db2"), False)
    check_context(separate, *context)
    check_context(together, *context)
    other = Tx(frozenset({a, (1, "fallback")}))
    reject("multiple tx owners", check_context, {other}, *context)
    print("enabled: signatures and limits match, missing permission, nesting and joint commit checked")


EXITS = (normal(False), normal(True), normal(), fail(False), fail(True), fail())


def otherwise(left, right):
    end = left()
    return end if end.values else right()


class Settings(Store):
    """各取引で読んだ実体と、その取引の決定を記録する。lost は通知が届かない取引番号。"""

    def __init__(self, lost):
        super().__init__(())
        self.lost = lost
        self.log = []

    def read(self, name, reply):
        assert self.active
        self.work += (name,)
        return self.call(lambda: reply, defined=None)

    def finish(self, end):
        decision = "abort" if end.failed else "commit"
        # ログで毎回の呼び出しを調べる。取り消された分も残す。
        self.log.append((self.work[len(self.visible):], end))
        super().finish(end)
        execution = (42, len(self.log))
        pending = Waiting(execution, end)
        if self.lost == len(self.log):
            assert pending.receive(execution, None, True) is None
            pending.stop("unconfirmed")
        return pending.receive(execution, decision, True)


def enabled():
    checked = 0
    for local, remote, lost in product(EXITS[:3], EXITS, (0, 1)):
        s = Settings(lost)
        calls = []

        def read():
            return s.tx(lambda: s.read("s", remote))

        def default():
            calls.append("default")
            return normal(False)

        try:
            end = otherwise(lambda: local, lambda: otherwise(read, default))
        except Stopped:
            end = None
        assert s.log == ([] if local.values else [(("s",), remote)])
        if local.values:
            assert end == local and calls == []
        elif lost:
            assert end is None and calls == []
        elif remote.values:
            assert end == remote and calls == []
        else:
            assert end == normal(False) and calls == ["default"]
        checked += 1

    # 手元が偽のとき、余計な読み取りの有無は enabled の事後条件から判断できない。
    s = Settings(0)
    local = normal(False)
    lazy = otherwise(lambda: local, lambda: s.tx(lambda: s.read("s", normal(True))))
    assert not s.log
    fetched = s.tx(lambda: s.read("s", normal(True)))
    eager = otherwise(lambda: local, lambda: fetched)
    assert lazy == eager == normal(False) and len(s.log) == 1

    # 左辺の出口の検査で違反。不在を受け取ったことにはならない。
    calls = []
    try:
        otherwise(lambda: Store(0).call(normal, defined=True), lambda: calls.append("default"))
    except Violation as error:
        assert error.args == ("defined",) and not calls
    else:
        raise AssertionError("missed defined violation")
    print(f"enabled: {checked} cases, false, absent, fail, lost notice and contract violation")


def transactions():
    checked = 0
    for a, b, joint in product(EXITS, EXITS, (True, False)):
        # 二つの式に対し、a の出口から予想する取引の区切りと各出口。
        if joint and a == normal():
            expected = [(("a", "b"), b)]
        elif not joint and not a.values:
            expected = [(("a",), a), (("b",), b)]
        else:
            expected = [(("a",), a)]
        for lost in range(len(expected) + 1):
            db = Settings(lost)

            def first():
                return db.read("a", a)

            def second():
                return db.read("b", b)

            try:
                if joint:
                    result = db.tx(lambda: otherwise(first, second))
                else:
                    result = otherwise(lambda: db.tx(first), lambda: db.tx(second))
            except Stopped:
                result = None
            assert result == (None if lost else expected[-1][1])
            assert db.log == (expected[:lost] if lost else expected)
            checked += 1
    assert checked == 156
    print(f"or and tx: {checked} cases, operation order, transaction boundaries and exits")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Run without -O so that assertions are checked.")
    conditions()
    permissions()
    enabled()
    transactions()
