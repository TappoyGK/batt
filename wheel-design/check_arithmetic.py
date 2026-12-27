"""第13章。型検査済みの整数と有理数の一次不等式と、分岐ごとの反例を照合する。"""
from collections import deque
from fractions import Fraction
from itertools import product

from check_review import document
from check_static import decision


# 行 (c, a, b, …) は c + ax + by + … ≥ 0。変数の位置は束縛で決める。
def add(left, right):
    assert len(left) == len(right)
    return tuple(a + b for a, b in zip(left, right))


def sub(left, right):
    return add(left, tuple(-a for a in right))


def negate(row):
    # 整数では t < 0 と −1 − t ≥ 0 が同値。
    return sub((-1,) + (0,) * (len(row) - 1), row)


def satisfies(rows, point):
    return all(row[0] + sum(a * x for a, x in zip(row[1:], point)) >= 0 for row in rows)


def witness(rows):
    """全行を満たす整数の組を返す。残った定数項が同じなら解の有無も同じ。"""
    width = len(rows[0]) - 1
    assert all(len(row) == width + 1 and all(type(c) is int for c in row) for row in rows)
    start = tuple(row[0] for row in rows)
    digits = []
    for bits in product((0, 1), repeat=width):
        shifts = tuple(sum(a * bit for a, bit in zip(row[1:], bits)) for row in rows)
        digits.append((bits, shifts))
    pending = deque([(start, (0,) * width, 1)])
    seen = {start}
    while pending:
        constants, low, weight = pending.popleft()
        for bits, shifts in digits:
            # 残りの整数を各々 0 か −1 にすれば終われるか。
            if all(c >= d for c, d in zip(constants, shifts)):
                point = tuple(x - weight * b for x, b in zip(low, bits))
                assert satisfies(rows, point)
                return point
            # x = 2y + b を各行に代入する。負数も含めて床方向に丸める。
            rest = tuple((c + d) // 2 for c, d in zip(constants, shifts))
            if rest not in seen:
                seen.add(rest)
                prefix = tuple(x + weight * b for x, b in zip(low, bits))
                pending.append((rest, prefix, 2 * weight))
    return None


def mixed(rows, rationals):
    """正の共通分母を払った (整数係数の行, 厳密な不等号か) の組。末尾が有理数。"""
    if not rationals:
        return witness([(row[0] - int(strict), *row[1:]) for row, strict in rows])
    lower = [(r, s) for r, s in rows if r[-1] > 0]
    upper = [(r, s) for r, s in rows if r[-1] < 0]
    projected = [(r[:-1], s) for r, s in rows if not r[-1]]
    for (a, sa), (b, sb) in product(lower, upper):
        # 下限と上限を一つずつ選んで末尾の係数を消す。片方が開いていれば等号は許さない。
        row = tuple(a[-1] * y - b[-1] * x for x, y in zip(a[:-1], b[:-1]))
        projected.append((row, sa or sb))
    if not projected:
        projected.append(((0,) * (len(rows[0][0]) - 1), False))
    point = mixed(projected, rationals - 1)
    if point is None:
        return None

    def boundary(row):
        return -(row[0] + sum(a * x for a, x in zip(row[1:-1], point))) / Fraction(row[-1])

    lo = max((boundary(r) for r, _ in lower), default=None)
    hi = min((boundary(r) for r, _ in upper), default=None)
    if lo is None:
        y = hi - 1 if hi is not None else Fraction(0)
    else:
        y = lo + 1 if hi is None else (lo + hi) / 2
    result = (*point, y)
    for row, strict in rows:
        value = row[0] + sum(a * x for a, x in zip(row[1:], result))
        assert value > 0 if strict else value >= 0
    return result


def different(left, right, conditions):
    """左右は (経路の条件, 結果の一次式) の列。それぞれの枝を同じ入力で比較する。"""
    for (p, a), (q, b) in product(left, right):
        for diff in (sub(a, b), sub(b, a)):
            point = witness((*conditions, *p, *q, negate(diff)))
            if point is not None:
                return point
    return None


def hit(paths, damage):
    # 第11章の定義と第1章の max の本体を展開した後の二つの枝。
    zero = (0,) * len(damage)
    result = []
    for guards, hp in paths:
        remaining = sub(hp, damage)
        guard = sub(zero, remaining)
        result.append(((*guards, guard), zero))
        result.append(((*guards, negate(guard)), remaining))
    return result


def examples():
    assert "≔ if a ≥ b then a else b" in document("README")
    assert "Hp(max(0, points(h) − amount(d)))" in document("11-operators")
    assert "post (h − x) − y = (h − y) − x" in document("13-proofs")
    h, x, y = (0, 1, 0, 0), (0, 0, 1, 0), (0, 0, 0, 1)
    start = [((), h)]
    xy = hit(hit(start, x), y)
    yx = hit(hit(start, y), x)
    assert different(xy, yx, (h, x, y)) is None
    assert different(xy, hit(start, add(x, y)), (h, x, y)) is None
    point = different(xy, yx, (h, x))
    n, a, b = point
    assert n >= 0 and a >= 0 and b < 0
    assert max(0, max(0, n - a) - b) != max(0, max(0, n - b) - a)
    # 同じ不等式でも y が外部の操作結果なら、代入した値を得られる根拠は別に要る。
    for reached, static, expected in ((True, True, "counterexample"),
                                      (False, False, "runtime"), (False, True, "unproved")):
        assert decision(False, violation=reached and point is not None,
                        executable=True, static=static) == expected
    print("HP: exchange and sum proved, signed second damage gives", point)

    # i ∈ indices(xs), len(xs) ≤ len(ys) なら 0 ≤ i < len(ys)。
    i, size, other = h, x, y
    valid = (i, negate(sub(i, size)), sub(other, size))
    assert witness((*valid, sub(i, other))) is None
    assert witness((*valid, sub(add(i, (1, 0, 0, 0)), other))) is not None
    # 同じ変数なら係数を相殺できる。別の束縛に置き換えると同じ範囲でも成立しない。
    octets = (x, y, (255, 0, -1, 0), (255, 0, 0, -1))
    assert witness((*octets, negate(sub(x, x)))) is None
    assert witness((*octets, negate(sub(x, y)))) is not None
    assert witness(((-1, 2), (1, -2))) is None  # 2x = 1
    assert witness(((0,),)) == () and witness(((-1,),)) is None
    for value in (0, 1, -1, 2**80 + 1, -(2**80 + 1)):
        assert witness(((-value, 1), (value, -1))) == (value,)
    print("indices: upper bound and off-by-one, parity, constants and signed large inputs OK")


def fractions():
    # 0 < x < 1 は整数解を持たず、有理数なら 1/2 を取れる。
    interval = [((0, 1), True), ((1, -1), True)]
    assert mixed(interval, 0) is None and mixed(interval, 1) == (Fraction(1, 2),)
    assert mixed([((0, 1), True), ((0, -1), False)], 1) is None
    assert mixed([((0, 1), False), ((0, -1), False)], 1) == (0,)
    assert mixed([((0, 1), True)], 1)[0] > 0
    assert mixed([((0, -1), True)], 1)[0] < 0

    # k, n は整数。x = k/100、2y = x、n < 100y < n + 1 を同時に満たせるか。
    equations = [(0, -1, 0, 100, 0), (0, 0, 0, -1, 2)]
    rows = [(tuple(sign * a for a in row), False) for row in equations for sign in (-1, 1)]
    off_grid = [((0, 0, -1, 0, 100), True), ((1, 0, 1, 0, -100), True)]
    # k を任意の偶数 2m に置き換えれば、m の上下限がなくても刻みを外れない。
    even = [((c, 2 * k, n, x, y), strict) for (c, k, n, x, y), strict in rows]
    assert mixed(even + off_grid, 2) is None
    assert mixed(rows + off_grid, 2)[0] % 2 == 1
    for k in range(-40, 41):
        given = [((-k, 1, 0, 0, 0), False), ((k, -1, 0, 0, 0), False)]
        result = mixed(rows + off_grid + given, 2)
        if k % 2:
            assert result == (k, k // 2, Fraction(k, 100), Fraction(k, 200))
        else:
            assert result is None
    print("rationals: strict bounds, parity and 81 halves on a decimal grid OK")


def compare():
    # 参照側は範囲内の全点で直接評価する。照合側には範囲も不等式として渡す。
    box = ((2, 1, 0), (2, -1, 0), (2, 0, 1), (2, 0, -1))
    points = list(product(range(-2, 3), repeat=2))
    constraints = list(product(range(-2, 3), repeat=3))
    valid = 0
    for a, b in product(constraints, repeat=2):
        expected = {p for p in points if satisfies((a, b), p)}
        found = witness((*box, a, b))
        assert (found in expected if expected else found is None), (a, b, found)
        valid += bool(expected)
    assert valid == 14265
    print(f"integers: {len(constraints)**2} pairs over {len(points)} points, {valid} feasible")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Run without -O so that assertions are checked.")
    examples()
    fractions()
    compare()
