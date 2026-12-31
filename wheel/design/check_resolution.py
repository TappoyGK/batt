"""第11章。刻みへの所属と、固定小数点で計算できる条件を有理数の式と照合する。"""

import re
from fractions import Fraction as Q
from itertools import product
from struct import Struct

from check_modules import (InvalidModule, check_module, numeric_bases, read_declarations,
                           resolution_types)
from check_notation import BLOCK
from check_overloads import reject, select
from check_precision import nearest, snap
from check_review import document
from check_static import decision


def rounding_calls(blocks, header, body):
    """中点の例の二引数の呼び出しを、各ファイルから見える宣言だけで照合する。"""
    spec, = (b for b in blocks if b.startswith("fn round("))
    impl, = (b for b in blocks if b.startswith("impl fn snap("))
    rounding = read_declarations(spec, header=True)
    snap_key = ("snap", ("ℚ", "ℚ"))
    assert rounding[snap_key][0] == read_declarations(impl, header=False)[snap_key][0]
    local = read_declarations(header, header=True)

    def resolve(source, name, modules):
        scope = local
        if "." in name:
            alias, name = name.split(".")
            uses = {a: m for m, a in re.findall(r"^use (\w+) as (\w+)$", source, re.M)}
            if alias not in uses:
                raise InvalidModule("unknown module " + alias)
            if uses[alias] not in modules:
                raise InvalidModule("missing header " + uses[alias])
            scope = modules[uses[alias]]
        return select(scope, name, ("ℚ", "ℚ"))

    modules = {"rounding": rounding}
    for source in (header, body):
        call, = re.findall(r"(\w+\.snap)\(\(a \+ b\) ÷ 2, 0\.01\)", source)
        assert resolve(source, call, modules) == snap_key
        reject("unknown module r", resolve, source.replace("use rounding as r", ""), call, modules)
        reject("missing header rounding", resolve, source, call, {})
        reject("no match snap", resolve, source, call, {"rounding": {}})
        reject("no match snap", resolve, source, "snap", modules)
    print("midpoint: explicit rounding dependency in both files, 8 invalid references rejected")


def power_steps():
    examples = (
        ("2⁻⁷", "0.0078125", 128),
        ("10⁻²", "0.01", 100),
        ("2⁻¹⁰", "0.0009765625", 1024),
    )
    for power, decimal, denominator in examples:
        for expr in (power, decimal, f"(1 ÷ {denominator})"):
            assert resolution_types(f"type Step ≔ {expr} × ℤ") == {
                "Step": ("ℚ", Q(1, denominator))
            }
    assert resolution_types("type Thirds ≔ 3⁻¹ × ℤ") == {"Thirds": ("ℚ", Q(1, 3))}
    reject("zero divisor Bad", resolution_types, "type Bad ≔ 0⁻² × ℤ")
    for expr in ("2⁻", "2⁻⁰", "2⁻7", "2−⁷", "2^-7", "2⁻ⁿ"):
        reject("unsupported step Bad", resolution_types, f"type Bad ≔ {expr} × ℤ")
    print("steps: exact powers, decimals and ratios agree, invalid exponents rejected")


def declarations():
    chapter = BLOCK.findall(document("11-operators"))
    types, = (b for b in chapter if b.startswith("type Position ≔"))
    blocks = BLOCK.findall(document("fixtures/numeric"))
    spec, = (b for b in blocks if "fn midpoint(" in b and "impl fn" not in b)
    impl, = (b for b in blocks if "impl fn midpoint(" in b)
    spec = spec.replace("type Offset", types + "\ntype Offset")
    rounding_calls(blocks, spec, impl)
    assert "−300.0 ≤ x ∧ x ≤ 300.0" in spec
    assert "post result = r.snap((a + b) ÷ 2, 0.01)" in spec
    steps = resolution_types(types)
    assert steps == {"Position": ("ℚ", Q(1, 100)), "Velocity": ("ℚ", Q(1, 1000)),
                     "Volume": ("ℚ", Q(1, 65536))}
    assert resolution_types("type Even ≔ 2 × ℤ\ntype Doubled ≔ (2 ÷ 1) × ℤ") == {
        "Even": ("ℤ", Q(2)), "Doubled": ("ℚ", Q(2))
    }
    for d in ("0.0", "−0.01", "(0 ÷ 3)"):
        reject("nonpositive step Bad", resolution_types, f"type Bad ≔ {d} × ℤ")
    reject("zero divisor Bad", resolution_types, "type Bad ≔ (1 ÷ 0) × ℤ")

    public = check_module(spec, impl)
    bases = numeric_bases(spec)
    key = select(public, "midpoint", ("Position", "Offset"), ranges=bases)
    assert key == ("midpoint", ("ℚ", "ℚ"))
    assert public[key].inputs == ("Offset", "Offset") and public[key].result == "Offset"
    for before, after in (("a: Offset", "a: Position"), ("): Offset", "): Position")):
        reject("signature mismatch midpoint", check_module, spec, impl.replace(before, after))
    for a, b in product(steps, repeat=2):
        if a != b:
            reject("duplicate formatValue", check_module,
                   types + f"fn formatValue(x: {a}): Text\nfn formatValue(x: {b}): Text")
    reject("signature mismatch formatValue", check_module, types + "fn formatValue(x: Position): Text",
           "impl fn formatValue(x: Velocity): Text {\n}\n")
    nominal = types + "type Location ≔ At(Position)\ntype Speed ≔ Rate(Velocity)\n"
    header = nominal + "fn formatValue(x: Location): Text\nfn formatValue(x: Speed): Text"
    names = check_module(header, "impl fn formatValue(x: Location): Text {\n}\n",
                         "impl fn formatValue(x: Speed): Text {\n}\n")
    assert len(names) == 2
    reject("no match formatValue", select, names, "formatValue", ("ℚ",))
    print("steps: declarations, invalid steps, selection, signatures and wrappers OK")
    return steps["Position"][1], steps["Velocity"][1], steps["Volume"][1]


def fits(x, step):
    return (x / step).denominator == 1


def binding(step):
    x = Q("0.33")
    half = x / 2
    assert fits(x, step) and x * 100 == 33 and fits(x * 100, step)
    assert half == Q("0.165") and not fits(half, step)
    assert half * 2 == x
    assert snap(half, step) == Q("0.16")
    assert snap(half, step) * 2 == Q("0.32")
    third = Q(1, 3)
    assert not fits(third, step)
    assert snap(third, step) * 100 == 33
    assert snap(third * 100, step) == Q("33.33")


def transfer(source, target, *, witness=None, static=False):
    """witness はその場所に到達する入力の係数。包含が示せないだけでは拒否しない。"""
    divisor = (source / target).denominator
    violation = witness is not None and witness % divisor != 0
    return decision(divisor == 1, violation=violation, executable=True, static=static)


def transfers(coarse, fine, binary):
    assert transfer(coarse, fine) == "proved"
    assert transfer(fine, coarse) == "runtime"
    assert transfer(fine, coarse, static=True) == "unproved"
    assert transfer(fine, coarse, witness=331) == "counterexample"
    assert not fits(coarse, binary) and fits(25 * coarse, binary)
    steps = (coarse, fine, binary, Q(1, 3))
    passed = total = 0
    for source, target in product(steps, repeat=2):
        ratio = source / target
        for k in range(-256, 257):
            x = k * source
            converted, remainder = divmod(k * ratio.numerator, ratio.denominator)
            assert (remainder == 0) == fits(x, target)
            if remainder == 0:
                assert converted * target == x
                passed += 1
            else:
                assert transfer(source, target, witness=k) == "counterexample"
            total += 1
    assert (passed, total) == (3164, 8208)
    print(f"transfer: {passed}/{total} exact")


def external_values(step):
    """第16章。外部形式を経た値の所属と、元の値との等しさを別々に調べる。"""
    binary32 = Struct("!f")

    def read_back(x):
        value, = binary32.unpack(binary32.pack(float(x)))
        return Q.from_float(value)

    assert read_back(Q("0.1")) == Q(13421773, 134217728)
    assert read_back(Q("0.25")) == Q("0.25")
    exact = 0
    for k in range(-30000, 30001):
        x = k * step
        y = read_back(x)
        assert (x == y) == (k % 25 == 0)
        assert fits(y, step) == (x == y)
        exact += x == y
    assert exact == 2401

    x = Q("262144.01")
    y = read_back(x)
    assert y == Q("262144.0") and x != y and fits(x, step) and fits(y, step)
    print(f"binary32: {exact}/60001 exact in [-300, 300], distinct positions can coincide")


def midpoints(step):
    limit = 30000
    assert limit * step == 300
    # どの和にも、指定範囲の二つの係数を選べる。中点は和だけで決まる。
    count = ties = overflow = 0
    for total in range(-2 * limit, 2 * limit + 1):
        i = total // 2
        j = total - i
        assert -limit <= i <= limit and -limit <= j <= limit
        mean = (step * i + step * j) / 2
        assert fits(mean, step) == (total % 2 == 0)
        rounded = nearest(total, 2)
        assert -limit <= rounded <= limit
        assert rounded * step == snap(mean, step)
        if total % 2:
            assert rounded % 2 == 0
            ties += 1
        if not -(2**15) <= total < 2**15:
            overflow += 1
        count += 1
    assert (count, ties, overflow) == (120001, 60000, 54465)
    wrapped = 2 * limit - 2**16
    assert nearest(wrapped, 2) * step == Q("-27.68")
    print(f"midpoint: {count} sums, {ties} ties, {overflow} outside signed 16-bit range")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Run without -O so that assertions are checked.")
    power_steps()
    position, velocity, volume = declarations()
    binding(position)
    transfers(position, velocity, volume)
    external_values(position)
    midpoints(position)
