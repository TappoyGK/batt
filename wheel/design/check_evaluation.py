"""第2章。引数に直接書ける呼び出し、取引の内外での束縛、評価順を照合する。"""

from itertools import product
import re

from check_declarations import example
from check_functions import issue
from check_notation import BLOCK, ROOT
from check_review import document
from check_transactions import Store, Violation, fail, normal
from names import effective_contracts


def direct(signature, clauses, *, fallback=False):
    """単純な宣言に限り、契約が許す出口を列挙する。代替値は純粋な定数。"""
    optional = " or none" in signature
    if "!" in signature or (optional and not fallback):
        return False
    # 戻り値の具体的な内容を捨象し、値がある場合の代表として 1 を使う。
    declaration, = example(".spec.wh", signature + "\n" + clauses).declarations
    conditions = effective_contracts(declaration.contracts)
    guarantee = "¬failed" if ("post", ("¬", "failed")) in conditions else None
    rule = (lambda defined: False) if ("failed", "false") in conditions else None
    for end in (normal(1), fail(1), normal(), fail()):
        try:
            end.check(guarantee, defined=None if optional else True, failed_iff=rule)
        except Violation:
            continue
        if end.failed or not (end.values or fallback):
            return False
    return True


def permissions():
    # 作用と出口は別に調べる。値の等式は異常終了を除かない。
    checked = accepted = 0
    for effect, optional, fallback, clause in product(
        (False, True), (False, True), (False, True),
        ("", "post result = 1", "failed ⇔ false", "may fail",
         "may fail\npost result = 1", "may fail\npost ¬failed"),
    ):
        if fallback and not optional:
            continue
        sig = "fn read(): ℕ" + (" or none" if optional else "") + (" !{fresh Item}" if effect else "")
        actual = direct(sig, clause, fallback=fallback)
        guaranteed = clause in ("", "post result = 1", "failed ⇔ false") or (
            not optional and clause == "may fail\npost ¬failed")
        expected = not effect and guaranteed and (not optional or fallback)
        assert actual == expected, (sig, clause, fallback)
        checked += 1
        accepted += actual

    def declarations(source, name):
        return re.findall(rf"^(fn {name}\b[^\n]*)\n((?:    (?:may fail|post |failed ⇔ |defined ⇔ ).*\n)*)",
                          source, re.M)

    def wheel(chapter):
        return "\n".join(BLOCK.findall(document(chapter))) + "\n"

    chapter = wheel("02-functions")
    hit, = declarations(chapter, "hit")
    assert direct(*hit)
    for name in ("g", "h"):
        weak, = declarations(chapter, name)
        assert not direct(*weak)
    first, = declarations(wheel("06-errors"), "first")
    assert not direct(*first) and direct(*first, fallback=True)
    header = (ROOT / "examples/overload/health.spec.wh").read_text(encoding="utf-8")
    damage, recovery = declarations(header, "apply")
    assert "Damage" in damage[0] and "Recovery" in recovery[0]
    assert direct(*damage) and direct(*recovery)
    assert not direct(damage[0], damage[1] + "    may fail\n")
    print("arguments:", accepted, "direct of", checked, "forms; hit, g, h, first, apply OK")


def bindings():
    # g と h は純粋。呼び出し元による先行更新を取り消すかどうかも調べる。
    count = 0
    for active, left, right in product((False, True), (normal(1), fail(1)), (normal(2), fail(2))):
        db = Store(0)
        trace = []

        def combine():
            trace.append("g")
            x, = db.call(lambda: left).values
            trace.append("h")
            y, = db.call(lambda: right).values
            trace.append("f")
            return normal(x + y)

        def body():
            db.work = 1
            return db.call(combine)

        result = db.tx(body) if active else db.call(combine)
        if active and left.failed:
            assert result == fail(1) and trace == ["g"]
        elif active and right.failed:
            assert result == fail(2) and trace == ["g", "h"]
        else:
            assert result == normal(3) and trace == ["g", "h", "f"]
        assert db.visible == int(active and not left.failed and not right.failed)
        count += 1

    # 取引の外で末尾呼び出しを let と変数の返却に分けると出口が変わる。
    db = Store(0)
    assert db.call(lambda: db.call(lambda: fail(1))) == fail(1)
    assert db.call(lambda: normal(*db.call(lambda: fail(1)).values)) == normal(1)
    first = issue(5)
    second = issue(5)
    assert len({x.player for x in (first, first)}) == 1
    assert len({x.player for x in (first, second)}) == 2
    print("let:", count, "exit pairs with/without tx, tail call and fresh OK")


class Diverges(Exception):
    """以降の計算に進まない場合を表す。wheel の出口には含めない。"""


def pick(run):
    fn = run("callee")
    s = run("s")
    i = run("i")
    if i not in range(len(s)):
        raise Violation("indices")
    n = run("n")
    if n < i:
        raise Violation("pre")
    return fn(s, i, n)


def annotation():
    # i が範囲外のままなら、limit が戻らない場合に検査の位置が観測できる。
    for narrow, loops in product((False, True), repeat=2):
        trace = []

        def limit():
            trace.append("limit")
            if loops:
                raise Diverges("limit")
            return 2

        try:
            s = "車輪"
            i = 2
            if narrow and i not in range(len(s)):
                raise Violation("indices")
            n = limit()
            args = {"callee": lambda s, i, n: s[i], "s": s, "i": i, "n": n}
            pick(args.__getitem__)
        except (Violation, Diverges) as exc:
            assert isinstance(exc, Diverges) == (loops and not narrow)
            assert trace == ([] if narrow else ["limit"])
        else:
            raise AssertionError("invalid index accepted")
    print("let: index type versus natural number, terminating and diverging limit OK")


def order():
    # pick(s: Text, i: indices(s), n: ℕ) で pre n ≥ i。成功時の本体は n を読まない。
    checked = 0
    steps = ("callee", "s", "i", "n")
    for outcomes, i, n in product(product(("ok", "violation", "loop"), repeat=4), (1, 2), (0, 2)):
        status = dict(zip(steps, outcomes, strict=True))
        trace = []

        def body(s, index, unused):
            trace.append("body")
            return s[index]

        def run(name):
            trace.append(name)
            if status[name] == "violation":
                raise Violation(name)
            if status[name] == "loop":
                raise Diverges(name)
            return {"callee": body, "s": "車輪", "i": i, "n": n}[name]

        try:
            actual = ("value", pick(run))
        except Violation as exc:
            actual = ("violation", str(exc))
        except Diverges as exc:
            actual = ("loop", str(exc))

        # 各位置で起こり得る打ち切りを並べ、最初のものを独立に選ぶ。
        events = [(k + 1, (status[name], name)) for k, name in enumerate(steps)
                  if status[name] != "ok"]
        if i >= 2:
            events.append((3, ("violation", "indices")))
        if n < i:
            events.append((4, ("violation", "pre")))
        stop, expected = min(events, key=lambda event: event[0], default=(5, ("value", "輪")))
        assert actual == expected and tuple(trace) == (steps + ("body",))[:stop]
        checked += 1
    assert checked == 324
    print("evaluation:", checked, "callee, argument, membership, precondition and body traces OK")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Run without -O so that assertions are checked.")
    permissions()
    bindings()
    annotation()
    order()
