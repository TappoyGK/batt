"""第6・18章。let の ? が受け取った出口と、取引中に先に伝播する出口を照合する。"""

from itertools import product
import re

from check_effects import reject
from check_errors import Err, Ok, impossible
from check_propagation import Contract, plan
from check_review import document
from check_transactions import Store, Violation, fail, normal


def bind(end, case, rest):
    """case は Ok または値全体を受ける名前。ここに届く前の伝播は Store.call が担う。"""
    if not end.values:
        return end
    value, = end.values
    if case is Ok:
        if not isinstance(value, Ok):
            return end
        return rest(value.value)
    return rest(value)


def execute(place, form, source):
    db = Store(0)
    trace = []

    def read():
        trace.append("read")
        if db.active:
            db.work = 1
        return source

    def finish(x):
        trace.append("next")
        return normal(x if form == "name" else Ok(x + 1))

    def use():
        end = db.tx(read) if place == "after" else db.call(read, defined=None)
        if form == "split":
            return bind(end, "name", lambda r: bind(normal(r), Ok, finish))
        return bind(end, Ok if form == "case" else "name", finish)

    result = db.tx(use) if place == "inside" else db.call(use, defined=None)
    return result, trace, db.visible


def exits():
    ok, err = Ok(3), Err("missing")
    rows = (
        # 元の出口、取引の外で名前に受けて返す場合、Ok を取り出して 1 を足す場合
        (normal(), normal(), normal()),
        (fail(), fail(), fail()),
        (normal(ok), normal(ok), normal(Ok(4))),
        (fail(ok), normal(ok), normal(Ok(4))),
        (normal(err), normal(err), normal(err)),
        (fail(err), normal(err), fail(err)),
    )
    count = 0
    differences = set()
    for (source, named, matched), place in product(rows, ("outside", "inside", "after")):
        stopped = place == "inside" and source.failed
        committed = int(place != "outside" and not source.failed)
        direct = execute(place, "case", source)
        for form, expected, observed in (("name", named, execute(place, "name", source)),
                                         ("case", matched, direct)):
            actual, trace, visible = observed
            assert actual == (source if stopped else expected)
            reached = source.values in ((ok,), (err,)) if form == "name" else source.values == (ok,)
            assert trace == (["read", "next"] if reached and not stopped else ["read"])
            assert visible == committed
            count += 1
        split = execute(place, "split", source)
        assert split[1:] == direct[1:]
        if split[0] != direct[0]:
            assert direct[0] == fail(err) and split[0] == normal(err)
            differences.add((place, source))
    assert differences == {("outside", fail(err)), ("after", fail(err))}
    print("?:", count, "exits and traces, 18 split comparisons, 2 changed exits")


def nearest():
    # 匿名関数ならその一回だけを終える。取引本体でも通常の不在は取り消しを選ばない。
    def one(end):
        return bind(end, Ok, lambda x: normal(Ok(x + 1)))

    assert list(map(one, (normal(Err("bad")), normal(Ok(4))))) == [
        normal(Err("bad")), normal(Ok(5))]
    for nested, end in product((False, True), (normal(), fail())):
        db = Store(0)

        def inner():
            db.work = 1
            return bind(db.call(lambda: end, defined=None), "name", impossible)

        def outer():
            received = db.call(inner, defined=None)
            assert received == normal()
            db.work = 2
            return normal(7)

        result = db.tx(outer if nested else inner)
        assert result == (normal(7) if nested and not end.failed else end)
        assert db.visible == (0 if end.failed else 2 if nested else 1)
    print("?: callback, tx body and function inside tx OK")


def contracts():
    # 正常な不在、値を受けるときの所属違反、呼び出し元の出口の違反は別々に扱う。
    def positive(n):
        if n <= 0:
            raise Violation("Positive")
        return normal(n)

    assert bind(normal(), "name", positive) == normal()
    assert bind(normal(1), "name", positive) == normal(1)
    for name, action in (
        ("Positive", lambda: bind(normal(0), "name", positive)),
        ("defined", lambda: bind(normal(), Ok, impossible).check(defined=True)),
        ("failed", lambda: bind(fail(), Ok, impossible).check(failed_iff=lambda d: False)),
        ("post", lambda: bind(fail(Err("bad")), Ok, impossible).check(guarantee="¬failed")),
    ):
        try:
            action()
        except Violation as exc:
            assert exc.args == (name,)
        else:
            raise AssertionError(name)
    print("?: membership and three exit contracts OK")


def locate():
    # 二つの章で同じ公開条件を使い、三つの探索結果と位置の読み取りを照合する。
    chapter = document("06-errors")
    pattern = r"^fn probe\(.*?^≔$"
    header, = re.findall(pattern, chapter, re.M | re.S)
    assert header in document("08-dependencies")
    assert "Result[Decl, Diagnostic] or none" in header and "failed ⇔ false" in header
    assert "Ok(d) ↦ d ∈ s.decls" in header
    assert "let Ok(d) ≔ probe(s, x)?\n    Ok(s.span[d])" in chapter
    count = 0
    for slots in product(("", "x", "y"), repeat=3):
        for x in ("x", "y"):
            span = {i: (i, i + 1) for i, key in enumerate(slots) if key}
            ds = tuple(i for i in span if slots[i] == x)
            result = normal() if not ds else normal(Ok(ds[0]) if len(ds) == 1 else Err(ds))
            reads = []

            def position(d):
                reads.append(d)
                return normal(Ok(span[d]))

            found = bind(result, Ok, position)
            found.check(defined=x in slots, failed_iff=lambda defined: False)
            if slots.count(x) == 1:
                i = slots.index(x)
                assert found == normal(Ok((i, i + 1))) and reads == [i]
            else:
                assert found == result and not reads
            count += 1

    # 同じ診断を持っていても異常終了で型が違う場合は第18章の規則に戻る。
    reason = Err("duplicate")
    source = Contract("Result[Decl, Diagnostic]", frozenset({fail(reason)}))
    target = Contract("Result[Span, Diagnostic]", frozenset({fail(reason)}))
    reject("missing conversion", plan, source, target)
    assert plan(source, target, {(reason,): (reason,)})((reason,)) == (reason,)
    print("locate:", count, "inputs, span access and failure conversion OK")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Run without -O so that assertions are checked.")
    exits()
    nearest()
    contracts()
    locate()
