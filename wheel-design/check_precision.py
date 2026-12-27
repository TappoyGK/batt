"""テスト用の丸め方について、分数の参照計算と整数による手順を照合する。"""

import re
from fractions import Fraction as Q
from itertools import permutations, product

from check_errors import impossible
from check_integers import div_rem
from check_modules import check_module
from check_review import document


def declarations():
    text = document("fixtures/numeric")
    for name in ("decay", "position"):
        pattern = rf"```wheel\n((?:impl )?fn {name}\(.*?\n)```"
        spec, impl = re.findall(pattern, text, re.S)
        check_module(spec, impl)
        assert "failed ⇔ false" in spec
        if name == "decay":
            assert "post abs(result − v × 0.99) ≤ 0.0001" in spec
            assert "snap(v × 0.99, 0.0002)" in impl
        else:
            assert "post abs(result − 100.0 × (1.0 − pow(0.99, n))) ≤ 0.01" in spec
            assert "snap(100.0 × (1.0 − pow(0.99, n)), 0.02)" in impl
    assert "post abs(x − result) = 0.5 ⇒ even(result)" in text
    assert "post result = step × round(x ÷ step)" in text
    assert "post result = round(width × i ÷ parts)" in text
    assert "defined ⇔ x.value + x.error < limit ∨ x.value − x.error ≥ limit" in text
    assert "post result = (x.value + x.error < limit)" in text


def snap(x, step):
    if step <= 0:
        raise ValueError("step > 0")
    return step * round(x / step)


def nearest(a, b):
    """分母は正。負の分子にも同じ規則を使う。"""
    assert b > 0
    q, r = div_rem(a, b)
    if 2 * r > b or (2 * r == b and q % 2 != 0):
        return q + 1
    return q


def rounding():
    assert Q("0.10") + Q("0.20") == Q("0.30")
    assert Q("0.99") == Q(99, 100)
    for a, b in product(range(-128, 129), range(1, 65)):
        x = Q(a, b)
        assert nearest(a, b) == round(x)
        assert abs(nearest(a, b) - x) <= Q(1, 2)
    for step in (Q(0), Q(-1)):
        try:
            snap(Q(1), step)
        except ValueError:
            continue
        raise AssertionError("nonpositive step accepted")
    assert [nearest(100 * i, 3) for i in range(4)] == [0, 33, 67, 100]
    cases = 0
    for width, parts in product(range(256), range(1, 33)):
        edges = [nearest(width * i, parts) for i in range(parts + 1)]
        assert edges == [round(Q(width * i, parts)) for i in range(parts + 1)]
        widths = [b - a for a, b in zip(edges, edges[1:])]
        assert edges[0] == 0 and edges[-1] == width
        assert min(widths) >= 0 and sum(widths) == width
        cases += 1
    print(f"round: {257 * 64} ratios, {cases} pixel layouts")


RATE = Q("0.99")
STEP = Q("0.02")


def drift():
    speed = Q(1)
    position = Q(0)
    first_fixed = None
    ideal = Q(1)
    ideal_position = Q(0)
    for i in range(1000):
        position += speed
        ideal_position += ideal
        ideal *= RATE
        assert ideal_position == 100 * (1 - ideal)
        new = snap(speed * RATE, Q("0.0002"))
        assert abs(new - speed * RATE) <= Q("0.0001")
        assert abs(new - ideal) <= Q("0.01")
        if new == speed and first_fixed is None:
            first_fixed = i
        speed = new
    assert (first_fixed, speed) == (446, Q("0.01"))
    assert position == Q("104.4898") and position - ideal_position > 4
    print(f"velocity: stable at {speed} after {first_fixed} steps, position after 1000 = {position}")


def positions():
    # 残りの距離を整数で囲む。刻みは 1/50 ピクセル。
    for scale in (10**6, 10**8):
        lo = hi = 100 * scale
        uncertain = []
        gap = Q(100)
        for n in range(918):
            assert lo <= gap * scale <= hi
            assert (gap <= STEP / 2) == (n == 917)
            target = 100 - gap
            exact = snap(target, STEP)
            assert abs(exact - target) <= Q("0.01")
            low = nearest(50 * (100 * scale - hi), scale)
            high = nearest(50 * (100 * scale - lo), scale)
            assert low <= 50 * exact <= high
            if low == high:
                assert low * STEP == exact
            else:
                uncertain.append(n)
            if n == 917:
                assert hi * 100 < scale and low == high == 5000
                if scale == 10**8:
                    assert hi == 994250
            lo, hi = 99 * lo // 100, (99 * hi + 99) // 100
            gap *= RATE
        assert len(uncertain) == (8 if scale == 10**6 else 0)
        print(f"position: scale {scale}, {918 - len(uncertain)}/918 determined, retry {uncertain}")


def below(value, error, limit, present, absent):
    assert error >= 0
    if value + error < limit:
        return present(True)
    if value - error >= limit:
        return present(False)
    return absent()


def comparisons():
    # 半径 0 と両端の一致を含む。区間内に真・偽の両方がある場合だけ不在。
    counts = [0, 0, 0]
    for v, r, t in product(range(-10, 11), range(6), range(-10, 11)):
        choices = {x < t for x in range(v - r, v + r + 1)}
        if len(choices) == 1:
            expected, = choices
            assert below(v, r, t, lambda b: b, impossible) is expected
            counts[int(expected)] += 1
        else:
            assert below(v, r, t, impossible, lambda: True)
            counts[2] += 1
    exact = RATE * RATE
    limit = Q("0.9801")
    results = set()
    for step in (Q("0.0002"), Q("0.0001")):
        value = snap(exact, step)
        assert abs(value - exact) <= Q("0.0001")
        results.add(value < limit)
        assert not below(value, Q("0.0001"), limit, impossible, lambda: exact < limit)
    assert results == {False, True}
    print(f"below: false, true, absent = {counts}; exact fallback OK")


def mixing():
    samples = (Q("0.01"), Q("0.005"))
    step = Q("0.01")
    rounded = set()
    for order in permutations(samples):
        state = Q(0)
        for x in order:
            state = snap(state + x, step)
        rounded.add(state)
        assert snap(sum(order), step) == Q("0.02")
    assert rounded == {Q("0.01"), Q("0.02")}
    print("audio: rounding each update changes the answer in one of two orders")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Run without -O so that assertions are checked.")
    declarations()
    rounding()
    drift()
    positions()
    comparisons()
    mixing()
