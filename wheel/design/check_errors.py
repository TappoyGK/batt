"""wheel 草案 06。値がある出口と、引数を渡さない出口を別々に照合する。"""

from dataclasses import dataclass
from itertools import product

import check_control as control


@dataclass(frozen=True)
class Ok:
    value: object


@dataclass(frozen=True)
class Err:
    reason: object


@dataclass(frozen=True)
class Parsed:
    value: tuple


def bind(case, value, rest):
    """値を受け取った場合だけのパターン照合。"""
    if isinstance(value, case):
        return rest(value.value)
    if ((case is Ok and isinstance(value, Err))
            or (case is Parsed and isinstance(value, control.Error))):
        return value
    raise TypeError("case belongs to another sum")


def get(table, key, present, absent):
    if key in table:
        return present(table[key])
    return absent()


def keep(x):
    return x


def impossible(*args):
    raise AssertionError("unselected path ran")


def check_cache():
    searched = set()
    found = {}
    lookups = []
    declarations = {"x": 0}

    def lookup(key, present, absent):
        if key not in searched:
            lookups.append(key)
            searched.add(key)
            if key in declarations:
                found[key] = declarations[key]
        assert found.keys() <= searched
        return get(found, key, present, absent)

    for _ in range(2):
        assert lookup("absent", impossible, lambda: 42) == 42
        assert lookup("x", keep, impossible) == 0
    assert lookups == ["absent", "x"]
    assert searched.difference(found) == {"absent"}
    assert found == {"x": 0}
    for v in (False, 0, "", (), Err("duplicate")):
        assert get({"k": v}, "k", keep, impossible) is v
    assert bind(Ok, Err("duplicate"), impossible) == Err("duplicate")
    print("cache: no empty entry, one search per key, false/zero/empty/error are values")


def check_positives(inputs):
    skipped = 0
    for a, b in product(inputs, repeat=2):
        searches = []
        delivered = []
        exits = []

        def find(xs, present, absent):
            searches.append(xs)
            for x in xs:
                if x > 0:
                    return present(x)
            return absent()

        def absent():
            exits.append("no argument")

        def accept(x):
            return find(b, lambda y: delivered.append(x + y), absent)

        find(a, accept, absent)
        left = [x for x in a if x > 0]
        right = [y for y in b if y > 0]
        assert delivered == ([left[0] + right[0]] if left and right else [])
        assert len(delivered) + len(exits) == 1
        assert searches == ([a, b] if left else [a])
        skipped += int(not left)
    assert (len(inputs)**2, skipped) == (7225, 1275)
    print("positive pairs:", len(inputs)**2, "second search skipped:", skipped)


class Violation(Exception):
    pass


def first(xs, yes, no):
    return yes(xs[0]) if xs else no()


def checked_first(xs, body, present, absent):
    # 比較できる整数列で、実行時に事後条件を検査する場合。
    def deliver(x):
        if not xs:
            raise Violation("defined ⇔")
        if x != xs[0]:
            raise Violation("post")
        return present(x)

    def finish():
        if xs:
            raise Violation("defined ⇔")
        return absent()

    return body(xs, deliver, finish)


def check_first(inputs):
    def reject(xs, body, reason):
        try:
            checked_first(xs, body, impossible, impossible)
        except Violation as exc:
            assert str(exc) == reason
        else:
            raise AssertionError(reason)

    for xs in inputs:
        if xs:
            assert checked_first(xs, first, keep, impossible) == xs[0]
            reject(xs, lambda a, yes, no: no(), "defined ⇔")
            reject(xs, lambda a, yes, no: yes(a[0] + 1), "post")
        else:
            assert checked_first(xs, first, impossible, lambda: 42) == 42
            reject(xs, lambda a, yes, no: yes(0), "defined ⇔")
    print("first:", len(inputs), "inputs, wrong exits and wrong values rejected before fallback")


def check_scopes():
    count = shadowed = stopped = 0
    # 各位置の宣言は空列または要素 1 個の列。空の位置に名前を割り当てない。
    for slots in product(((), ("x",), ("y",)), repeat=4):
        names = {i: name for i, slot in enumerate(slots) for name in slot}
        for x in ("x", "y"):
            log = []

            def probe(level, present, absent):
                log.append(level)
                matches = tuple(i for i in level if i in names and names[i] == x)
                if not matches:
                    return absent()
                if len(matches) > 1:
                    return present(Err(("duplicate", matches)))
                return present(Ok(matches[0]))

            inner, outer = (0, 1), (2, 3)

            def undefined():
                log.append("diagnose")
                return Err(("undefined", x))

            resolved = probe(inner, keep, lambda: probe(outer, keep, undefined))
            matches = [i for i in names if names[i] == x]
            if matches:
                nearest = tuple(i for i in matches if i // 2 == min(matches) // 2)
                expected = Ok(nearest[0]) if len(nearest) == 1 else Err(("duplicate", nearest))
                assert log == ([inner] if min(matches) < 2 else [inner, outer])
            else:
                expected = Err(("undefined", x))
                assert log == [inner, outer, "diagnose"]
            assert resolved == expected
            if matches[:2] == [0, 1] and len(matches) == 3:
                assert resolved == Err(("duplicate", inner))
                shadowed += 1
            stopped += int(len(log) == 1)
            count += 1
    assert (count, stopped, shadowed) == (162, 90, 8)
    print("scopes:", count, "no outer lookup:", stopped, "duplicate with outer hit:", shadowed)


def read_expression(tokens):
    def next_op(i, ops, present, absent):
        kind = tokens[i][0]
        if kind in ops:
            return present((kind, i + 1))
        return absent()

    def chain(i, item, ops):
        def more(pair):
            left, j = pair

            def extend(found):
                op, rest = found
                return bind(Parsed, item(rest), lambda right:
                            more(((op, left, right[0]), right[1])))

            return next_op(j, ops, extend, lambda: Parsed((left, j)))

        return bind(Parsed, item(i), more)

    def close(pair):
        tree, j = pair
        if tokens[j][0] == ")":
            return Parsed((tree, j + 1))
        return control.Error(tokens[j][2], ")")

    def atom(i):
        kind, text, pos = tokens[i]
        if kind in ("Num", "Name"):
            return Parsed(((kind, text), i + 1))
        if kind == "(":
            return bind(Parsed, expr(i + 1), close)
        return control.Error(pos, "operand")

    def term(i):
        return chain(i, atom, {"*"})

    def expr(i):
        return chain(i, term, {"+", "-"})

    return expr(0)


def check_parser():
    assert read_expression(control.lex("1)")) == Parsed((("Num", "1"), 1))
    assert read_expression(control.lex("1+")) == control.Error(2, "operand")
    assert read_expression(control.lex("1+*2")) == control.Error(2, "operand")
    ok = failed = excluded = 0
    for size in range(6):
        for chars in product("a1+-*() @", repeat=size):
            tokens = control.lex("".join(chars))
            if isinstance(tokens, control.Error):
                excluded += 1
                continue
            actual = read_expression(tokens)
            if isinstance(actual, Parsed):
                tree, rest = actual.value
                actual = tree if tokens[rest][0] == "EOF" else control.Error(tokens[rest][2], "EOF")
            assert actual == control.parse(tokens) == control.parse_reference(tokens), chars
            if isinstance(actual, control.Error):
                failed += 1
            else:
                ok += 1
    assert (ok, failed, excluded) == (741, 36708, 28981)
    print("syntax:", ok + failed, "trees:", ok, "diagnostics:", failed,
          "lexical failures excluded:", excluded)


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Run without -O so that assertions are checked.")
    inputs = [xs for n in range(4) for xs in product((-1, 0, 1, 2), repeat=n)]
    check_cache()
    check_positives(inputs)
    check_first(inputs)
    check_scopes()
    check_parser()
