"""wheel 草案 11。演算の型、集計の順序と括り方、最終 HP だけを求める変換を照合する。"""

from dataclasses import dataclass
from itertools import permutations, product

from check_examples import alive, impact


@dataclass(frozen=True)
class Health:
    points: int


@dataclass(frozen=True)
class Damage:
    points: int


@dataclass(frozen=True)
class Spot:
    line: int
    column: int


@dataclass(frozen=True)
class Advance:
    breaks: int
    tail: int


@dataclass(frozen=True)
class ByteCount:
    value: int


class Player:
    pass


class Bullet:
    pass


def hurt(h, d):
    return Health(max(0, h.points - d.points))


def combine(a, b):
    return Damage(a.points + b.points)


def move(s, d):
    return Spot(s.line + d.breaks, (1 if d.breaks else s.column) + d.tail)


def append(a, b):
    return Advance(a.breaks + b.breaks, b.tail if b.breaks else a.tail + b.tail)


# 模型では型ごとに定義元を区別する。返り型と本体は検索キーに含めない。
def declare(table, owner, left, op, right, result, body):
    key = left, op, right
    if owner != left or key in table:
        raise TypeError(key)
    table[key] = result, body


OPS = {}
declare(OPS, Health, Health, "−", Damage, Health, hurt)
declare(OPS, Damage, Damage, "+", Damage, Damage, combine)
declare(OPS, Spot, Spot, "+", Advance, Spot, move)
declare(OPS, Advance, Advance, "+", Advance, Advance, append)


def binary(a, op, b):
    key = type(a), op, type(b)
    if key not in OPS:
        raise TypeError(key)
    result, body = OPS[key]
    value = body(a, b)
    assert type(value) is result
    return value


def check_types():
    samples = (Health(2), Damage(2), Spot(1, 2), Advance(0, 2),
               ByteCount(2), Player(), Bullet(), 2)
    allowed = {(Health, "−", Damage): Health, (Damage, "+", Damage): Damage,
               (Spot, "+", Advance): Spot, (Advance, "+", Advance): Advance}
    accepted = tested = 0
    for a, op, b in product(samples, ("+", "−"), samples):
        if type(a) is type(b) is int:
            continue  # 組み込み整数の演算はこの利用者定義の表の外。
        tested += 1
        key = type(a), op, type(b)
        try:
            result = binary(a, op, b)
        except TypeError as err:
            assert key not in allowed and err.args == (key,)
        else:
            assert type(result) is allowed[key]
            accepted += 1
    assert (tested, accepted) == (126, 4)
    for owner, left in ((Health, Health), (Damage, Health)):
        table = OPS.copy()
        op = "−" if owner == left else "+"
        try:
            declare(table, owner, left, op, Damage, Damage, combine)
        except TypeError:
            assert table == OPS
        else:
            raise AssertionError("duplicate or foreign declaration accepted")
    print("types:", accepted, "of", tested, "accepted, duplicate and foreign declarations rejected")


def check_laws():
    values = (0, 1, 2, 3, 10, 254, 255, 10**100)
    zero = Damage(0)
    for x, y, z in product(values, repeat=3):
        h = Health(x)
        a, b, c = Damage(x), Damage(y), Damage(z)
        assert combine(zero, a) == combine(a, zero) == a
        assert combine(a, b) == combine(b, a)
        assert combine(combine(a, b), c) == combine(a, combine(b, c))
        assert hurt(h, zero) == h
        assert hurt(hurt(h, b), c) == hurt(h, combine(b, c))
    assert hurt(Health(1), Damage(3)) == hurt(Health(2), Damage(3)) == Health(0)
    print("laws:", len(values)**3, "triples, zero, regrouping and hit composition OK")


def check_hits():
    cases = orders = 0
    for x, y in product((0, 1, 5, 10), repeat=2):
        hp = {"p": x, "q": y}
        for n in range(4):
            for dest, amounts in product(product(alive(hp), repeat=n),
                                         product((0, 1, 3), repeat=n)):
                hits = range(n)
                target = dict(enumerate(dest))
                power = dict(enumerate(amounts))
                full = impact(hp, set(hits), target, power)
                expected = {p: Health(full[p]) for p in hp}
                cases += 1
                for order in permutations(hits):
                    totals = {p: Damage(0) for p in hp}
                    direct = {p: Health(hp[p]) for p in hp}
                    for k in order:
                        p, d = target[k], Damage(power[k])
                        totals[p] = binary(totals[p], "+", d)
                        direct[p] = binary(direct[p], "−", d)
                    grouped = {p: binary(Health(hp[p]), "−", totals[p]) for p in hp}
                    assert grouped == direct == expected
                    orders += 1
    assert (cases, orders) == (2572, 13480)
    print("hits:", cases, "inputs,", orders, "orders agree with draft 01")


def guarded(h, shots):
    for d in shots:
        if d >= h:
            return 0
        h -= d
    return h


def check_bounds():
    cases = wraps = 0
    for h in range(256):
        for n in range(4):
            for shots in product((0, 1, 3, 127, 254, 255), repeat=n):
                total = sum(shots)
                expected = max(0, h - total)
                assert guarded(h, shots) == expected
                wraps += max(0, h - total % 256) != expected
                cases += 1
    assert guarded(10, (254, 5)) == 0 and (254 + 5) % 256 == 3
    assert (cases, wraps) == (66304, 22131)
    # 1 発につき防御力 1 を差し引く。先にまとめると防御を 1 回しか適用できない。
    def armored(h, d):
        return hurt(h, Damage(max(0, d.points - 1)))

    h, a = Health(10), Damage(3)
    assert armored(armored(h, a), a) == Health(6)
    assert armored(h, combine(a, a)) == Health(5)
    print("bounded HP:", cases, "inputs OK,", wraps, "mismatches if total wraps, armor example OK")


def measure(text):
    return Advance(text.count("\n"), len(text.rpartition("\n")[2]))


def reference(start, text):
    # batt の spot_after と同じく、UTF-8 の継続バイトでは列を進めない。
    line, col = start.line, start.column
    for byte in text.encode("utf-8"):
        if byte == 10:
            line, col = line + 1, 1
        elif not 128 <= byte <= 191:
            col += 1
    return Spot(line, col)


def check_text():
    start = Spot(7, 9)
    assert ByteCount(len("日本".encode("utf-8"))) == ByteCount(6)
    assert binary(start, "+", measure("日本")) == Spot(7, 11)
    inputs = splits = 0
    for n in range(6):
        for units in product(("a", "日", "🍎", "\n", "\r\n"), repeat=n):
            text = "".join(units)
            expected = reference(start, text)
            assert move(start, measure(text)) == expected
            inputs += 1
            for i in range(n + 1):
                for j in range(i, n + 1):
                    a, b, c = (measure("".join(xs))
                               for xs in (units[:i], units[i:j], units[j:]))
                    assert append(append(a, b), c) == append(a, append(b, c)) == measure(text)
                    assert move(move(move(start, a), b), c) == expected
                    splits += 1
    a, b = measure("あ\n"), measure("い")
    assert move(Spot(1, 1), append(a, b)) == Spot(2, 2)
    assert move(Spot(1, 1), append(b, a)) == Spot(2, 1)
    assert (inputs, splits) == (3906, 76416)
    print("positions:", inputs, "texts,", splits, "splits OK, reversed order changes column")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Run without -O so that assertions are checked.")
    check_types()
    check_laws()
    check_hits()
    check_bounds()
    check_text()
