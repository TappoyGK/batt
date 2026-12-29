"""wheel 第14〜16章の例に必要な宣言とファイル構成を照合する小さなモデル。"""

import re
from dataclasses import dataclass
from fractions import Fraction
from itertools import product
from pathlib import Path


class InvalidModule(Exception):
    pass


NUMERIC_BASES = {"ℤ": "ℤ", "ℕ": "ℤ", "ℚ": "ℚ"}
SUPERSCRIPTS = "⁰¹²³⁴⁵⁶⁷⁸⁹"
TO_DIGITS = str.maketrans(SUPERSCRIPTS, "0123456789")


def resolution_step(expr, name):
    literal = expr.replace("−", "-")
    ratio = re.fullmatch(r"\((-?[0-9]+) ÷ (-?[0-9]+)\)", literal)
    power = re.fullmatch(rf"([0-9]+)⁻([{SUPERSCRIPTS}]+)", literal)
    if power:
        radix = int(power[1])
        exponent = int(power[2].translate(TO_DIGITS))
        if not radix:
            raise InvalidModule("zero divisor " + name)
        if not exponent:
            raise InvalidModule("unsupported step " + name)
        base, step = "ℚ", Fraction(1, radix ** exponent)
    elif ratio:
        a, b = map(int, ratio.groups())
        if not b:
            raise InvalidModule("zero divisor " + name)
        base, step = "ℚ", Fraction(a, b)
    elif re.fullmatch(r"-?[0-9]+(?:\.[0-9]+)?", literal):
        base = "ℚ" if "." in literal else "ℤ"
        step = Fraction(literal)
    else:
        raise InvalidModule("unsupported step " + name)
    if step <= 0:
        raise InvalidModule("nonpositive step " + name)
    return base, step


def resolution_types(source):
    """草案の「刻み × ℤ」を読む。基底型の選択と、値の所属に使う刻みを分ける。"""
    result = {}
    for name, expr in re.findall(r"^type (\w+) ≔ (.+) × ℤ$", source, re.M):
        result[name] = resolution_step(expr, name)
    return result


def numeric_bases(source):
    """一行の所属条件をたどり、数の名前を選択時の基底型に対応させる。"""
    bases = re.findall(r"^type (\w+) ≔ \{ \w+ ∈ (\w+) \| .+ \}$", source, re.M)
    known = NUMERIC_BASES.copy()
    known.update({name: base for name, (base, _) in resolution_types(source).items()})
    while True:
        more = {name: known[base] for name, base in bases if base in known and name not in known}
        if not more:
            return known
        known.update(more)


def selection_type(typ, ranges=None):
    """選択時だけ、列・集合・写像の中も含めて所属条件を外す。"""
    if not isinstance(typ, str):
        return typ
    bases = NUMERIC_BASES if ranges is None else ranges
    shape = re.sub(r"\bindices\((?:@\d+|\w+)\)", "ℤ", typ)
    # 修飾名や型パラメータは、同じ綴りの数値型の別名で置き換えない。
    shape = re.sub(r"(?<![\w.$@])\w+(?![\w.])", lambda m: bases.get(m[0], m[0]), shape)
    # 候補のキーでは有限写像を一律に → で表す。実際の定義域は元の宣言で調べる。
    return shape.replace(" ⇀ ", " → ")


@dataclass(frozen=True)
class Signature:
    parameters: int
    inputs: tuple
    result: str
    explicit_eq: bool = False  # このモデルの型パラメータは高々一つ。候補選択には使わない。

    def selection_types(self, ranges=None):
        # 例にある有限集合への所属と写像の定義域を、選択時だけ要素の型で見る。
        sets = {}
        inputs = []
        for i, typ in enumerate(self.inputs):
            # alive: Set[players] のように先行する集合を順にたどる。
            shape = re.sub(r"@\d+", lambda m: sets.get(m[0], m[0]), typ)
            if shape.startswith("Set[") and shape.endswith("]"):
                sets[f"@{i}"] = shape[4:-1]
            inputs.append(selection_type(shape, ranges))
        return tuple(inputs)


def read_declarations(source, *, header, ranges=None):
    """本文の一行の関数と証明の宣言を読む。引数は単純な型と集合・写像を扱う。"""
    if ranges is None:
        ranges = numeric_bases(source)
    imports = {}
    declarations = {}
    public_body = False
    for line in source.splitlines():
        text = line.strip()
        if text.startswith("use "):
            module, _, alias = text[4:].partition(" as ")
            imports[alias or module] = module
            continue
        if text == "may fail" or text.startswith(("pre ", "post ", "defined ⇔ ", "failed ⇔ ", "trace ")):
            if public_body:
                raise InvalidModule("contract on impl")
            continue
        if header and text.startswith("{"):
            raise InvalidModule("implementation in header")
        if not text.startswith(("fn ", "impl fn ", "proof ", "impl proof ")):
            continue
        public_body = text.startswith("impl ")
        head, brace, _ = text.partition(" {")
        if header and (public_body or brace):
            raise InvalidModule("implementation in header")
        signature = re.fullmatch(
            r"(?:impl )?(fn|proof) (\w+)(?:\[(\w+)(: Eq)?\])?\((.*?)\)(?:: (.+))?", head)
        if not signature:
            raise InvalidModule("malformed signature")
        kind, name, generic, eq, args, result = signature.groups()
        if (kind == "fn") != bool(result):
            raise InvalidModule("malformed signature")
        if kind == "proof":
            name = "proof " + name
            result = ""
        # このモデルで扱う型に停止の命題は置けない。
        if "↓" in args or "↓" in result:
            raise InvalidModule("termination predicate in type")
        positions = {generic: "$T"} if generic else {}

        def resolve(expr):
            def qualify(match):
                alias = match.group(1)
                # dom(r.decls) の r は仮引数。フィールド名は改名の対象に含めない。
                if alias in positions:
                    return positions[alias] + "." + match.group(2)
                if alias not in imports:
                    raise InvalidModule("unknown module " + alias)
                return imports[alias] + "." + match.group(2)

            expr = re.sub(r"\b(\w+)\.(\w+)", qualify, expr)
            return re.sub(r"(?<![\w.])\w+(?![\w.])",
                          lambda m: positions.get(m[0], m[0]), expr)

        types = []
        for i, arg in enumerate(args.split(", ") if args else []):
            param, typ = arg.split(": ")
            # この例では indices の対象は先に宣言した列の仮引数。
            for dep in re.finditer(r"\bindices\((\w+)\)", typ):
                ref = positions.get(dep[1], "")
                seq = types[int(ref[1:])] if ref.startswith("@") else ""
                if seq != "Text" and not seq.startswith("Seq["):
                    raise InvalidModule("invalid index source " + dep[1])
            types.append(resolve(typ))
            positions[param] = f"@{i}"
        sig = Signature(int(bool(generic)), tuple(types), resolve(result), bool(eq))
        key = name, sig.selection_types(ranges)
        if key in declarations:
            raise InvalidModule("duplicate " + name)
        declarations[key] = sig, public_body
    return declarations


def check_module(header, *implementations):
    declarations = read_declarations(header, header=True)
    public = {key: sig for key, (sig, _) in declarations.items()}
    all_bodies = {}
    ranges = numeric_bases("\n".join((header, *implementations)))
    for source in implementations:
        for key, body in read_declarations(source, header=False, ranges=ranges).items():
            if key in all_bodies:
                raise InvalidModule("duplicate " + key[0])
            all_bodies[key] = body

    bodies = {key: sig for key, (sig, marked) in all_bodies.items() if marked}
    for key, signature in public.items():
        name, _ = key
        if key not in bodies:
            if any(extra[0] == name for extra in bodies.keys() - public.keys()):
                raise InvalidModule("signature mismatch " + name)
            raise InvalidModule("missing impl " + name)
        if bodies[key] != signature:
            raise InvalidModule("signature mismatch " + name)
    for name, _ in bodies.keys() - public.keys():
        raise InvalidModule("undeclared impl " + name)
    return public


SPECIAL = (".spec.wh", ".entry.wh", ".platform.wh", ".effect.wh", ".tx.wh")


def platform_name(source):
    lines = [line.strip() for line in source.splitlines() if line.strip()]
    if any(line.startswith("platform ") for line in lines):
        raise InvalidModule("invalid platform declaration")
    clauses = [i for i, line in enumerate(lines) if line.startswith("on ")]
    if not clauses:
        return None
    if clauses != [0] or not re.fullmatch(r"on \w+", lines[0]):
        raise InvalidModule("invalid platform declaration")
    return lines[0].split()[1]


def check_dependency(owner, dependency):
    if dependency is not None and owner != dependency:
        raise InvalidModule("platform mismatch")


def read_spec(directory, name):
    header = directory / f"{name}.spec.wh"
    if not header.is_file():
        raise InvalidModule(f"missing header {header.name}")
    return header.read_text()


def check_imports(directory, source):
    # 利用側で開くのは依存先の公開仕様だけ。
    owner = platform_name(source)
    for name in re.findall(r"^use (\w+)\b", source, re.M):
        check_dependency(owner, platform_name(read_spec(directory, name)))


def read_entry(path, target):
    if not path.name.endswith(".entry.wh"):
        raise InvalidModule("expected .entry.wh")
    source = path.read_text()
    if platform_name(source) != target:
        raise InvalidModule("entry platform mismatch")
    check_imports(path.parent, source)
    return (path.parent / f"{target}.platform.wh").read_text(), source


def module_sources(directory, name):
    header = read_spec(directory, name)
    check_imports(directory, header)
    path = directory / f"{name}.wh"
    files = []
    if path.is_file() and not path.name.endswith(SPECIAL):
        files = [path]
    elif path.is_dir():
        files = sorted(p for p in path.glob("*.wh")
                       if p.is_file() and not p.name.endswith(SPECIAL))
    target = platform_name(header)
    sources = []
    for file in files:
        source = file.read_text()
        check_dependency(target, platform_name(source))
        check_imports(directory, source)
        sources.append(source)
    return header, sources


def load_module(directory, name):
    header, sources = module_sources(directory, name)
    return check_module(header, *sources)


def examples():
    document = Path(__file__).with_name("14-modules.md").read_text()
    sections = re.findall(r"^```wheel\n(.*?)^```$", document, re.M | re.S)
    header, implementation = [s for s in sections if s.startswith("use world\n")]
    return header, implementation


def check_signatures():
    header, impl = examples()
    # 利用者が調べるシグネチャはヘッダーを読むだけで決まる。
    public = read_declarations(header, header=True)
    assert {name for name, _ in public} == {"points", "loss", "remaining"}
    sig, _ = public["remaining", ("Health", "Set[world.Bullet]", "world.Bullet → Damage")]
    assert sig == Signature(0, ("Health", "Set[world.Bullet]", "@1 → Damage"), "Health")
    check_module(header, impl)
    check_module(header, impl.replace("use world", "use world as w")
                 .replace("world.Bullet", "w.Bullet").replace("hits", "bs"))
    check_module(header, impl + "\nfn local(x: ℕ): ℕ { x }\n")

    mismatch = "signature mismatch remaining"
    entry = "impl fn remaining"
    before, _, tail = impl.partition(entry)
    other = impl.replace("use world", "use another as world")
    post = next(line for line in header.splitlines() if "post result = Hp(" in line)
    cases = [
        (header + "\n" + entry + tail, impl, "implementation in header"),
        (header, before, "missing impl remaining"),
        (header, impl.replace(entry, "fn remaining"), "missing impl remaining"),
        (header, impl + entry + tail, "duplicate remaining"),
        (header, impl + "\nimpl fn helper(): ℕ {\n    0\n}\n", "undeclared impl helper"),
        (header, impl.replace("): Health {", "): Damage {"), mismatch),
        (header.replace("): Health\n", "): Damage\n"), impl, mismatch),
        (header, impl.replace("power: hits →", "power: h →"), mismatch),
        (header, impl.replace("h: Health, hits", "h: Damage, hits"), mismatch),
        (header, impl.replace("): Health {", "): Health or none {"), mismatch),
        (header, impl.replace("): Health {", "): Health !{Clock} {"), mismatch),
        (header, other, mismatch),
        (header, impl.replace("use world\n", ""), "unknown module world"),
    ]
    for clause in ("    pre ¬empty(hits)", post, "    defined ⇔ ¬empty(hits)", "    may fail", "    trace result = []"):
        changed = impl.replace("): Health {", "): Health\n" + clause + "\n{")
        cases.append((header, changed, "contract on impl"))
    for number, (h, body, reason) in enumerate(cases, 1):
        try:
            check_module(h, body)
        except InvalidModule as exc:
            assert str(exc) == reason, (number, exc, reason)
        else:
            raise AssertionError((number, reason))
    print(f"combat: 3 valid pairs, {len(cases)} invalid pairs rejected as expected")


def check_damage():
    # 明示した条件分岐、数式での下限、各弾を一発ずつ引く別実装を比較する。
    for source in examples():
        assert "max(" not in source
        assert "if n = 0 then 0 else n − 1" in source
        assert "if n < total then 0 else n − total" in source
    checked = 0
    for count in range(4):
        for powers in product(range(5), repeat=count):
            for hp in range(11):
                expected = max(0, hp - sum(max(0, d - 1) for d in powers))
                total = sum(0 if d == 0 else d - 1 for d in powers)
                assert (0 if hp < total else hp - total) == expected
                remaining = hp
                for d in powers:
                    remaining = max(0, remaining - max(0, d - 1))
                assert remaining == expected
                checked += 1
    powers = (3, 4)
    assert [max(0, 10 - sum(max(0, d - a) for d in powers)) for a in (1, 2)] == [5, 7]
    assert max(0, 10 - max(0, sum(powers) - 1)) == 4
    print(f"damage: {checked} inputs agree, armor 1 and 2 give 5 and 7, wrong order gives 4")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Run without -O so that assertions are checked.")
    check_signatures()
    check_damage()
