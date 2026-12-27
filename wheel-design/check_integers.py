"""第11章の整数と所属、およびテスト用の分配関数を有限例で照合する。"""

import re
from itertools import product
from operator import add, mul, sub

from check_errors import impossible
from check_modules import check_module
from check_review import document
from check_static import decision


def bounds(op, left, right):
    lo, hi = left
    low, high = right
    if op is add:
        return lo + low, hi + high
    if op is sub:
        return lo - high, hi - low
    if op is mul:
        ends = [a * b for a, b in product(left, right)]
        return min(ends), max(ends)
    raise ValueError(op)


def membership(actual, required, *, witness=None, static=False):
    low, high = actual
    a, b = required
    if witness is not None:
        assert low <= witness <= high
    violation = witness is not None and not a <= witness <= b
    return decision(a <= low and high <= b, executable=True, violation=violation, static=static)


def intervals():
    points = range(-4, 5)
    ranges = [(l, h) for l in points for h in points if l <= h]
    checked = 0
    for op, a, b in product((add, sub, mul), ranges, ranges):
        xs = range(a[0], a[1] + 1)
        ys = range(b[0], b[1] + 1)
        values = [op(x, y) for x, y in product(xs, ys)]
        assert bounds(op, a, b) == (min(values), max(values))
        checked += 1
    assert checked == 6075
    # 同じ変数が二度現れる。広い上限を取るだけでは反例にならない。
    octet = (0, 255)
    wide = bounds(sub, octet, octet)
    assert wide == (-255, 255)
    assert all(x - x == 0 for x in range(256))
    assert membership(wide, octet) == "runtime"
    assert membership(wide, octet, static=True) == "unproved"
    assert membership((0, 0), octet) == "proved"
    print(f"intervals: {checked} pairs with operations, repeated input OK")


def octet(value):
    if not 0 <= value < 256:
        raise ValueError("Octet")
    return value


def bindings():
    # 二つの入力を独立に変え、途中で Octet を要求した場合だけ制約が増える。
    total = violations = 0
    for a, b in product(range(256), repeat=2):
        assert octet((a + b) - b) == a
        try:
            tmp = octet(a + b)
        except ValueError:
            assert a > 255 - b
            violations += 1
        else:
            assert a <= 255 - b and octet(tmp - b) == a
        total += 1
    assert (total, violations) == (65536, 32640)
    overflow = bounds(add, (255, 255), (1, 1))
    assert overflow == (256, 256)
    assert membership(overflow, (0, 255), witness=255 + 1) == "counterexample"
    assert sub(3, 5) == -2 and max(0, sub(3, 5)) == 0
    huge = 10**100
    assert octet(255 + huge - huge) == 255
    print(f"octets: {total} final values, {violations} violations with intermediate check")


def div_rem(a, b):
    if b == 0:
        raise ValueError("b ≠ 0")
    q, r = divmod(a, abs(b))
    return (q if b > 0 else -q), r


def share(total, people, present, absent):
    if people == 0:
        return absent()
    return present(div_rem(total, people))


def division():
    fixture = document("fixtures/numeric")
    assert "fn divRem(a: ℤ, b: ℤ): (ℤ, ℕ)\n    pre b ≠ 0" in fixture
    assert "(q, r) ↦ a = b × q + r ∧ r < max(b, −b)" in fixture
    spec, impl = re.findall(r"```wheel\n((?:impl )?fn share\(.*?\n)```", fixture, re.S)
    assert "defined ⇔ people > 0" in spec
    public = check_module(spec, impl)
    signature = public["share", ("ℤ", "ℤ")]
    assert signature.inputs == ("ℕ", "ℕ") and signature.result == "(ℕ, ℕ) or none"
    checked = zeros = 0
    for a, b in product(range(-32, 33), range(-12, 13)):
        if b == 0:
            try:
                div_rem(a, b)
            except ValueError as error:
                assert str(error) == "b ≠ 0"
                zeros += 1
                continue
            raise AssertionError("zero divisor accepted")
        # 余りを列挙する代わりに、契約から各商の候補に対する余りを求める。
        candidates = [(q, a - b * q) for q in range(-33, 34) if 0 <= a - b * q < abs(b)]
        assert candidates == [div_rem(a, b)]
        checked += 1
    assert (checked, zeros) == (1560, 65)
    assert div_rem(-(2**63), -1) == (2**63, 0)
    for total in range(33):
        # 値を受け取る枝には組を渡す。不在の枝には何も渡さない。
        assert share(total, 0, impossible, lambda: True)
        for people in range(1, 13):
            q, r = share(total, people, lambda value: value, impossible)
            assert q >= 0 and 0 <= r < people and total == people * q + r
    print(f"divRem: {checked} unique pairs, {zeros} zero divisors, share: 396 pairs, 33 absent")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Run without -O so that assertions are checked.")
    intervals()
    bindings()
    division()
