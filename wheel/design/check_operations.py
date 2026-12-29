"""仕様06の演算表、公開宣言と実際の .wh の式を照合する。"""
from fractions import Fraction
from itertools import product
import re

from check_expressions import parse
from check_inference import apply
from check_names import EXAMPLES, provide, public, reject, source_files
from check_notation import BLOCK
from check_review import document
from check_typing import run
from names import BUILTINS, Scope
from operations import plain
from type_rules import Check, locals_of


SPEC = document("spec/06-operations")
MIX, SIZES, HELPERS, HEALTH = BLOCK.findall(SPEC)
SCOPE = Scope(public({"m.spec.wh": ""}), "m.spec.wh")


def evaluate(source, scope=SCOPE):
    check = Check(scope)
    value = check.expr(scope.term(parse(source), {}), {})
    check.finish()
    assert not check.residual, (source, check.residual)
    return apply(value.shape, check.subst), plain(value)


def expect(source, answer):
    shape, data = evaluate(source)
    assert data == answer, (source, shape, data, answer)
    if isinstance(answer, bool):
        assert shape == "Bool" and data is answer


def numbers():
    for a, b in product(("3", "3.0"), ("2", "2.0")):
        for op, answer in (("+", 5), ("−", 1), ("×", 6), ("÷", Fraction(3, 2))):
            typ = "ℚ" if op == "÷" or "." in a + b else "ℤ"
            assert evaluate(f"{a} {op} {b}") == (typ, answer)
        for op in ("=", "≠", "<", "≤", ">", "≥"):
            expression = f"{a} {op} {b}"
            if ("." in a) == ("." in b):
                expect(expression, op in ("≠", ">", "≥"))
            else:
                reject("type mismatch", evaluate, expression)
    expect("0.10 + 0.20 = 0.30", True)
    expect("1 ÷ 3 × 3 = 1.0", True)
    expect("−0.75 × 4", -3)
    expect("−1 ∉ ℕ", True)
    expect("99999999999999999999 + 1", 10**20)
    reject("counterexample at ÷", evaluate, "1 ÷ 0")
    reject("counterexample at ÷", evaluate, "0.0 ÷ 0.00")
    reject("type mismatch", evaluate, "6 ÷ 3 = 2")
    reject("numeric operands", evaluate, '"a" < "b"')
    header = ("type Octet ≔ { n ∈ ℕ | n < 256 }\n"
              "type Position ≔ 10⁻² × ℤ\nfn read(): ℤ")
    scope = Scope(public({"m.spec.wh": header}), "m.spec.wh")
    assert not run(scope, "let n: Octet ≔ (255 + 1) − 1\nn").residual
    reject("counterexample at let", run, scope, "let n: Octet ≔ 255 + 1\nn − 1")
    assert not run(scope, "let x: Position ≔ (0.33 ÷ 2) × 2\n0").residual
    reject("counterexample at let", run, scope, "let x: Position ≔ 0.33 ÷ 2\n0")
    check = run(scope, "let n: ℤ ≔ read()\n1 ÷ n", "ℚ")
    (place, _, reason), = check.residual
    assert (place, reason) == ("÷", "pre")
    for grid, reason in (("0", "nonpositive step"), ("−1", "nonpositive step"),
                         ("(1 ÷ 0)", "zero divisor")):
        reject(f"{reason} {grid}", public, {"m.spec.wh": f"type Bad ≔ {grid} × ℤ"})
    for grid in ("(1 ÷ 128)", "0.0078125"):
        provide({"m.spec.wh": "fn level(x: 2⁻⁷ × ℤ): ℚ",
                 "m.wh": f"impl fn level(x: {grid} × ℤ): ℚ ≔ x"})
    reject("type mismatch", run, scope, "let x: (2 ÷ 1) × ℤ ≔ 2\n0")
    print("numbers: 16 arithmetic and 24 comparison cases, exact quotients, grids and ranges OK")


def logic_and_text():
    for x, y in product((False, True), repeat=2):
        for op, result in (("∧", x and y), ("∨", x or y), ("⇒", not x or y), ("⇔", x == y)):
            expect(f"{str(x).lower()} {op} {str(y).lower()}", result)
    for left, result in [("false ∧", False), ("true ∨", True), ("false ⇒", True)]:
        expect(left + " (1 ÷ 0 = 0.0)", result)
        reject("type mismatch", evaluate, left + " 1")
    reject("counterexample at ÷", evaluate, "false ⇔ (1 ÷ 0 = 0.0)")
    expect("¬false", True)
    expect('indices("車輪") = {0, 1}', True)
    expect('"日"[0] = Code(26085)', True)
    expect('"が" ≠ "か" ++ [Code(12441)]', True)
    expect('indices("\\0\\t\\n\\r\\\\\\"") = {0, 1, 2, 3, 4, 5}', True)
    for n in (0, 55295, 57344, 1114111):
        expect(f"Code({n})", chr(n))
    for n in ("−1", "55296", "57343", "1114112"):
        reject("counterexample at Code", evaluate, f"Code({n})")
    reject("input type indices", evaluate, "indices({1})")
    reject("input type dom", evaluate, "dom([1])")
    print("logic and text: truth tables, skipped expressions, scalar boundaries and escapes OK")


def containers():
    expect("∑(x ∈ {1, 1, 2}) 1", 2)
    expect("indices([4, 4]) = {1, 0}", True)
    expect("∑(j ∈ indices([4, 4])) [4, 4][j]", 8)
    expect("∑(j ∈ {1, 2} | j > 2) (1 ÷ 0) = 0.0", True)
    expect("∏(j ∈ {1, 2} | j > 2) j", 1)
    expect("∏(j ∈ {1, 2, 3}) (j ÷ 2)", Fraction(3, 4))
    expect("⋃(j ∈ {1, 2}) {j, 0}", {0, 1, 2})
    expect("⋂(j ∈ {1, 2}) {j, 0}", {0})
    reject("counterexample at ⋂", evaluate, "⋂(x ∈ {1} | x > 1) {x}")
    expect("∀x ⊆ {1, 2}. (∑(i ∈ x) 1) ≤ 2", True)
    expect('∃x ∈ indices(""). true', False)
    expect('∀x ∈ indices(""). false', True)
    expect("{1, 2} ∩ {2, 3} ⊆ {2}", True)
    expect("{1, 2} ∖ {2, 3} = {1}", True)
    expect("{1, 2} △ {2, 3} = {3, 1}", True)
    expect("{i ∈ {0, 1, 2} | i > 0}", {1, 2})
    expect('[i | i ∈ indices("車輪")]', (0, 1))
    reject("order required", evaluate, "[x | x ∈ {1, 2}]")
    expect("dom({1 ↦ 7} ∪ {2 ↦ 7}) = {1, 2}", True)
    expect("2 ∉ dom({1 ↦ 7}) ∨ {1 ↦ 7}[2] = 0", True)
    reject("counterexample at map index", evaluate, "{1 ↦ 7}[2]")
    for expr in ("{1 ↦ 7, 1 ↦ 7}", "{1 ↦ 7} ∪ {1 ↦ 8}", "{0 ↦ i | i ∈ {1, 2}}"):
        reject("counterexample at map keys", evaluate, expr)
    print("containers: set algebra, disjoint maps, quantifiers, sequence order and aggregates OK")


def size_functions():
    # 宣言がなければ名前解決で止まる。公開宣言だけで呼び先と結果の型が決まる。
    for name, arg in (("len", '"車輪"'), ("count", "{1, 2}")):
        reject(f"unknown value {name} ", evaluate, f"{name}({arg})")
    scope = Scope(public({"m.spec.wh": SIZES}), "m.spec.wh")
    reject("no match count", evaluate, "count([1])", scope)
    reject("no match len", evaluate, "len({1})", scope)
    actor = "record Actor { act: fn(ℤ): Bool }\nfn actor(): Actor\n    failed ⇔ false"
    actors = Scope(public({"m.spec.wh": SIZES + actor}), "m.spec.wh")
    reject("Eq required", evaluate, "[actor()] = [actor(), actor()]", actors)
    assert evaluate("1 ∈ indices([actor()])", actors) == ("Bool", False)
    assert evaluate("1 ∈ indices([actor(), actor()])", actors) == ("Bool", True)
    assert not run(actors, "let a: Actor ≔ actor()\nlet n: ℕ ≔ len([a, a])\nn").residual

    # 結果が常に 0 でも同じ型を持てる。名前だけで計算したり添字を保証したりしない。
    other = "fn len[T](xs: Seq[T]): ℕ\n    failed ⇔ false\n    post result = 0"
    different = Scope(public({"m.spec.wh": other}), "m.spec.wh")
    check = run(different, "let n: ℕ ≔ len([4, 4])\nn")
    assert check.calls == ["m.spec.wh:1"] and not check.residual
    assert evaluate("len([4, 4])", different) == ("ℤ", None)
    reject("counterexample at index", evaluate, "[4, 4][2]", different)

    # 実際の例の本体に具体的な入力を与える。宣言に対応した総和かも比較する。
    cases = {
        "len": (('""', 0), ('"車輪"', 2), ("[4, 4, 7]", 3)),
        "count": (('indices("")', 0), ("{4, 4, 7}", 2), ("dom({1 ↦ 7, 2 ↦ 7})", 2)),
    }
    compiler = provide(source_files(EXAMPLES / "compiler"))
    audio = provide(source_files(EXAMPLES / "audio"))
    for package, module, name in ((compiler, "syntax", "len"), (compiler, "compiler", "count"),
                                  (audio, "sound", "len")):
        header = Scope(package, module + ".spec.wh")
        impl = Scope(package, module + ".wh")
        declarations = {d.name: d for d in header.unit.declarations}
        implementations = {d.name: d for d in impl.unit.declarations}
        for example in scope.unit.declarations:
            if example.name in (name, name + "Value"):
                d = declarations[example.name]
                assert (d.signature, d.contracts) == (example.signature, example.contracts)
        fn, body = declarations[name], implementations[name]
        _, (_, term) = impl.term(body.body, impl.routine(body)[1])
        assert term == header.term(fn.contracts[-1][1][2], header.routine(fn)[1])
        proof = implementations[name + "Value"]
        steps = impl.term(proof.body, impl.routine(proof)[1])
        assert steps == ("steps", ("assert", ("≥", term, "0")))
        for source, expected in cases[name]:
            call = run(header, f"let n: ℕ ≔ {name}({source})\nn")
            assert call.calls == [f"{header.file}:{fn.line}"] and not call.residual
            check = Check(impl)
            arg = check.expr(impl.term(parse(source), {}), {})
            result = check.expr(term, locals_of([arg]))
            check.accept(result, "ℕ", "tail")
            check.finish()
            assert plain(result) == expected and not check.residual
    print("sizes: explicit declarations, ordinary calls, compiler and audio sums OK")


def builtin_boundary():
    # 同じ名前と型でも、空集合を返す宣言に全添字の保証はない。
    header = """fn indices[T](xs: Seq[T]): Set[ℕ]
    failed ⇔ false
    post result = ∅"""
    scope = Scope(public({"m.spec.wh": header}), "m.spec.wh")
    check = run(scope, "let positions: Set[ℕ] ≔ indices([4, 4])\n0")
    assert check.calls == ["m.spec.wh:1"]
    reject("order required", evaluate, "[i | i ∈ indices([4, 4])]", scope)
    assert evaluate("[4, 4][1]", scope) == ("ℤ", 4)
    reject("counterexample at index", evaluate, "[4, 4][2]", scope)
    print("builtin boundary: same-signature shadowing of indices OK")


def names():
    for label, space in (("型", "type"), ("構成子と演算", "value")):
        line, = (l for l in SPEC.splitlines() if l.startswith(f"| {label} |"))
        assert set(re.findall(r"`([^`]+)`", line)) == BUILTINS[space]
    for typ in ("Seq", "Set[ℤ, ℤ]", "Bool[ℕ]", "Text[Char]"):
        reject("type arity", public, {"m.spec.wh": f"fn f(x: {typ}): Bool"})
    for name in ("max", "empty", "only", "image", "first", "restrict", "round", "divRem", "foldSet"):
        reject(f"unknown value {name} ", evaluate, name + "(0)")
    shadow = Scope(public({"m.spec.wh": "fn indices(x: ℕ): ℕ"}), "m.spec.wh")
    reject("no match indices", evaluate, 'indices("車輪")', shadow)

    # 説明用の関数は実装ファイルの非公開関数として読む。
    package = provide({"m.spec.wh": "", "m.wh": HELPERS})
    scope = Scope(package, "m.wh")
    for d, source, expected in zip(scope.unit.declarations,
                                   ('""', '{1 ↦ 7, 2 ↦ 7}', '{"車輪"}'),
                                   (True, {7}, tuple("車輪")), strict=True):
        check = Check(scope)
        arg = check.expr(scope.term(parse(source), {}), {})
        _, local = scope.routine(d)
        body = scope.term(d.body, local)
        result = check.expr(body[1][1], locals_of([arg]))
        check.finish()
        assert plain(result) == expected and not check.residual
    print("names: builtin inventory, shadowing, explicit empty, image and only OK")


def operators():
    package = public({"health.spec.wh": HEALTH, "m.spec.wh": "use health as h"}, "m.spec.wh")
    scope = Scope(package, "m.spec.wh")
    source = "h.Hp(2) − h.Power(3)"
    check = run(scope, source, ("type", "health.spec.wh", "Health"))
    assert check.calls == ["health.spec.wh:4"]
    reject("type mismatch", run, scope, source, ("type", "health.spec.wh", "Damage"))
    for expr in ("h.Power(3) − h.Hp(2)", "h.Hp(2) − 3", "h.Hp(2) + h.Hp(2)"):
        reject("no match", evaluate, expr, scope)
    reject("numeric terms", evaluate, "∑(i ∈ {1, 2}) h.Power(i)", scope)
    reject("operator owner", public, {"m.spec.wh": "fn (+)(a: ℤ, b: ℤ): ℤ"})
    reject("operator owner", public, {"health.spec.wh": HEALTH,
           "m.spec.wh": "use health as h\nfn (+)(x: h.Health, y: h.Health): h.Health"})
    for old, new, error in (
        ("h: Health, d: Damage", "h: Health, d: Damage, k: ℕ", "operator inputs"),
        ("): Health", "): Health or none", "operator result"),
        ("): Health", "): Health !{fresh P}", "operator result"),
        ("failed ⇔ false", "failed ⇔ true", "operator failure"),
        ("failed ⇔ false", "may fail", "operator failure"),
    ):
        reject(error, public, {"m.spec.wh": "entity P\n" + HEALTH.replace(old, new)})
    expression = "≔ match (h, d) { (Hp(n), Power(x)) ↦ Hp(if n < x then 0 else n − x) }"
    body = "impl fn (−)(h: Health, d: Damage): Health " + expression
    # ここで検査するのはシグネチャ。契約を満たす実装の証明は対象外。
    provide({"m.spec.wh": HEALTH, "m.wh": body})
    provide({"m.spec.wh": HEALTH.replace("failed ⇔ false", ""), "m.wh": body})
    local = provide({"health.spec.wh": HEALTH.split("fn")[0],
                     "health.wh": HEALTH[HEALTH.index("fn"):] + expression,
                     "m.spec.wh": "use health as h"})
    reject("no match", evaluate, source, Scope(local, "m.spec.wh"))
    assert evaluate("Hp(2) − Power(3)", Scope(local, "health.wh"))[0][2] == "Health"
    print("operators: owner, visibility, two inputs, effects and return conditions OK")


def game():
    files = source_files(EXAMPLES / "game")
    package = public(files, "main.entry.wh")
    scope = Scope(package, "main.entry.wh")
    mix, = (d for d in scope.unit.declarations if d.name == "mix")
    # 仕様の抜粋と実際の gain 束縛、末尾の写像が同じ構文木であることも調べる。
    assert parse(MIX, body=True)[1:] == mix.body[-2:]
    local = {name: ("local", i) for i, name in enumerate(("alarm", "events", "block"))}
    local[None] = 3
    _, (_, target, gain), (_, output) = scope.term(("body", *mix.body[-2:]), local)
    count = 0
    for alarm, events, block in product((0, 1), ((), (4, 4), (7, 3)), ((), (-2, 0, 3))):
        check = Check(scope)
        def literal(x):
            source = str(list(x) if isinstance(x, tuple) else x).replace("-", "−")
            v = check.expr(parse(source), {})
            check.accept(v, ("apply", "Seq", "ℤ") if isinstance(x, tuple) else "ℤ", "input")
            return v

        env = locals_of(map(literal, (alarm, events, block)))
        volume = check.expr(gain, env)
        check.accept(volume, target[2], "gain")
        env["local", 3] = volume
        samples = check.expr(output, env)
        check.finish()
        assert not check.residual and volume.data == alarm + sum(events)
        assert dict(plain(samples)) == {i: (alarm + sum(events)) * x for i, x in enumerate(block)}
        count += 1
    print(f"game: mix gain and output map from main.entry.wh, {count} inputs OK")


if __name__ == "__main__":
    names()
    size_functions()
    builtin_boundary()
    numbers()
    logic_and_text()
    containers()
    operators()
    game()
