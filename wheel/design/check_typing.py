"""仕様 05。入力の型を手で与えず、.wh と草案の例を構文木から調べる。"""
from itertools import product
from pathlib import Path

from check_declarations import parse_file
from check_expressions import parse
from check_names import EXAMPLES, provide, public, reject, source_files
from check_notation import BLOCK
from check_review import document
from names import Scope
from type_rules import Check


def example(chapter, prefix):
    code, = (b for b in BLOCK.findall(document(chapter)) if b.startswith(prefix))
    return code


def health():
    sources = source_files(EXAMPLES / "overload", headers_only=True)
    file = "client.spec.wh"
    sources[file] = "use health as c"
    package = public(sources, file)
    assert set(package.units) == {file, "health.spec.wh"}
    scope = Scope(package, file)
    original = example("10-inference", "let start:") + "\nhealed"
    result = ("type", "health.spec.wh", "Health")
    check = run(scope, original, result)
    assert not check.residual
    chosen = [package.signatures[where].values[1][2] for where in check.calls]
    assert chosen == ["Damage", "Recovery"]
    for old, new, error in [
        ("hurt: c.Health", "hurt: c.Damage", "type mismatch at let"),
        ("c.Power(3)", "c.Hp(3)", "no match apply"),
        ("c.Heal(2)", "c.Heal(−2)", "counterexample at Heal(0)"),
    ]:
        reject(error, run, scope, original.replace(old, new, 1), result)
    print("health: caller + public header, apply", chosen, "and 3 rejected changes")


def header():
    first = example("06-errors", "fn first[")
    gather = example("10-inference", "fn gather(")
    cases = example("spec/05-types", "entity Player")
    extra = """type Positive ≔ { n ∈ ℕ | n > 0 }
type Position ≔ 10⁻² × ℤ
record Actor { act: fn(ℤ): Bool }
fn actors(): Seq[Actor]
    failed ⇔ false
fn eq[T: Eq](x: T): Bool
fn keep[T](x: T, y: T): T
fn countItems[T](xs: Seq[T]): ℕ
fn duplicate[T](xs: Seq[T]): (Seq[T], Seq[T])
    failed ⇔ false
fn choose(pair: (Seq[Player], Seq[Player])): ℕ
fn choose(pair: (Seq[Player], Seq[Bullet])): Text
fn read(): ℤ
"""
    return Scope(public({"m.spec.wh": first + gather + cases + extra}), "m.spec.wh")


def run(scope, source, result="ℤ"):
    check = Check(scope)
    body = scope.term(parse(source, body=True), {})
    check.block(body, result=result)
    return check


def text_alias(scope):
    header = "fn length(xs: Seq[Char]): ℕ"
    reject("duplicate length", public, {"m.spec.wh": header + "\nfn length(s: Text): ℕ"})
    provide({"m.spec.wh": header, "m.wh": "impl fn length(s: Text): ℕ ≔ ∑(i ∈ indices(s)) 1"})
    assert not run(scope, 'let xs: Seq[Char] ≔ "車輪"\nlet s: Text ≔ xs\ncountItems(s)').residual
    assert not run(scope, 'let emptyText: Text ≔ []\ncountItems(emptyText)').residual
    print("Text = Seq[Char]: duplicate rejected, impl, bindings and generic call OK")


def inference(scope):
    body = example("spec/05-types", "let xs: Seq[Player]")
    check = run(scope, body, ("or", ("type", "m.spec.wh", "Player"), "none"))
    assert [scope.pkg.signatures[where].returns[0] for where in check.calls] == [
        "ℕ", ("or", ("generic", 0), "none")]
    reject("ambiguous size", run, scope, "let n: ℕ ≔ size([])\nn")
    reject("need type", run, scope, "countItems([])")
    reject("value required", run, scope, "let n: ℤ ≔ first([])\nn")
    reject("cannot propagate", run, scope, body)
    assert not run(scope, "let n: ℤ ≔ first([]) or 0\nn").residual
    # 同じ T の内側だけが未知の場合。既知の矛盾まで消してはいけない。
    for a, b in [("[]", "[1]"), ("[1]", "[]")]:
        assert not run(scope, f"let ns: Seq[ℤ] ≔ keep({a}, {b})\n0").residual
    # duplicate の戻り型の二つの T は同じ。独立した二つの空列とは異なる。
    assert not run(scope, "choose(duplicate([]))").residual
    reject("ambiguous choose", run, scope, "choose(([], []))")
    take = "let (xs: Seq[Player], _: Seq[Player]) ≔ duplicate([])\nsize(xs)"
    assert not run(scope, take).residual
    reject("type mismatch", run, scope, take.replace("_: Seq[Player]", "_: Seq[Bullet]"))
    reject("no match keep", run, scope, 'let ns: Seq[ℤ] ≔ keep([1], ["x"])\n0')
    reject("type mismatch", run, scope, "let xs: Seq[Player] ≔ []\nlet _: Seq[Bullet] ≔ xs\n0")
    reject("Eq required", run, scope, "let _: Bool ≔ eq(actors())\n0")
    reject("Eq required", run, scope, "let _: Set[Actor] ≔ ∅\n0")
    assert not run(scope, "let _: Bool ≔ eq([1])\n0").residual
    print("inference: selection before expected result, or none, repeated T and Eq OK")


def membership(scope):
    reject("counterexample at let[1]", run, scope, "let (x: ℤ, _: Positive) ≔ (1, 0)\nx")
    reject("counterexample at let[1]", run, scope, "let xs: Seq[Positive] ≔ [1, 0]\n0")
    reject("type mismatch", run, scope, "let _: Position ≔ 1\n0")
    reject("counterexample", run, scope, "let _: Position ≔ 0.165\n0")
    assert not run(scope, "let _: Position ≔ 0.33\n0").residual
    # 既知の値に対する反例、外部から来る未知の値、静的な根拠が要る箇所。
    check = run(scope, "let n: ℤ ≔ read()\nlet x: ℕ ≔ n\nlet _: ℕ ≔ n\nx")
    (place, value, target), = check.residual
    assert (place, target) == ("let", "ℕ")
    reject("unproved", lambda: Check(scope).require_member(value, "ℕ", "proof", static=True))
    check = run(scope, "let x: Positive ≔ first([1, 0]) or 2\nx")
    assert all(place == "let" for place, _, _ in check.residual)
    # 根拠が入力側にあるときだけ、呼び出しの結果に所属が残る。
    take = "let xs: Seq[Positive] ≔ [1]\nlet x: Positive ≔ first(xs)?\nx"
    assert not run(scope, take, ("or", "ℤ", "none")).residual
    for args in ("p, n", "n, p"):
        mixed = f"let p: Positive ≔ 1\nlet n: ℕ ≔ 0\nlet x: Positive ≔ keep({args})\nx"
        conditions = run(scope, mixed).residual
        assert conditions and all(place == "let" for place, _, _ in conditions)
    assert not run(scope, "let p: Positive ≔ 1\nlet x: Positive ≔ keep(p, p)\nx").residual
    print("membership: tuple discard, positive elements, exact grid and residual vs proof OK")


def input_and_result():
    def check(source, *, pre=""):
        files = {
            "m.spec.wh": "fn f(x: ℤ): ℕ" + pre,
            "m.wh": "use other\nimpl fn f(n: ℤ): ℕ {\n" + source + "\n}",
            "other.spec.wh": "fn read(n: ℤ): ℤ\nfn acceptNatural(n: ℕ): ℕ",
        }
        scope = Scope(public(files, "m.wh"), "m.wh")
        test = Check(scope)
        test.block(*test.function(scope.unit.declarations[0]))
        return test

    for body, place in (("let v: ℕ ≔ n\nv", "let"), ("let _: ℕ ≔ n\n0", "let"),
                        ("let v: ℤ ≔ n\nv", "tail"), ("ret n", "ret"), ("fail n", "fail"),
                        ("other.acceptNatural(n)", "acceptNatural(0)")):
        reject(f"counterexample at {place}: n = −1", check, body)

    # 公開宣言の pre、分岐、先行する呼び出しを無視した −1 は反例にならない。
    check("n", pre="\n    pre x ≥ 0")
    check("if n = 3 then n else 0")
    check("let _: ℤ ≔ other.read(n)\nn")

    same = check("let a: ℕ ≔ other.read(n)\nlet b: ℕ ≔ other.read(n)\nb")
    assert len(same.calls) == 2 and len(same.residual) == 1
    other = check("let a: ℕ ≔ other.read(n)\nlet b: ℕ ≔ other.read(0)\nb")
    assert len(other.residual) == 2
    discard = check("let v: ℤ ≔ other.read(n)\nlet _: ℕ ≔ v\nlet x: ℕ ≔ v\nx")
    assert len(discard.residual) == 1
    branches = check("let v: ℤ ≔ other.read(n)\nif n = 0 then let _: ℕ ≔ v\n0 else v")
    assert [place for place, _, _ in branches.residual] == ["let", "tail"]
    print("membership: free integer witnesses, opaque calls, discard and branch isolation OK")


def indices(scope):
    guarded = example("10-inference", "fn tryGather(")

    def inspect(source):
        decl, = parse_file(Path("m.wh"), source.encode()).declarations
        check = Check(scope)
        check.guarded(decl)
        return check.residual

    assert not inspect(guarded)
    read = guarded.replace("Text or none", "Char or none").replace(
        "gather(s, order)", "s[order[0]]")
    # order が空でない保証だけが欠ける。取り出した要素には s の添字の保証がある。
    (place, _, condition), = inspect(read)
    assert place == "index" and condition[2].shape == ("apply", "Seq", "ℤ")
    other = guarded.replace("s: Text,", "s: Text, t: Text,").replace("then gather(s,", "then gather(t,")
    (place, _, condition), = inspect(other)
    assert place == "gather(1)" and condition[:2] == ("apply", "Seq")
    assert inspect(guarded.replace("else none", "else gather(s, order)"))
    assert scope.term(parse("a ∈ buckets[i]"), {"a": "a", "buckets": "b", "i": "i"})[2] == ("index", "b", "i")
    assert not run(scope, 'let s: Text ≔ "車輪"\nlet i: indices(s) ≔ 1\ns[i]', "Char").residual
    reject("counterexample at index", run, scope, '"車輪"[2]', "Char")
    ok = bad = 0
    for text in ("", "車", "車輪"):
        for n in range(3):
            for xs in product(range(-1, 3), repeat=n):
                order = ", ".join(str(i).replace("-", "−") for i in xs)
                expr = f'gather("{text}", [{order}])'
                i = next((j for j, x in enumerate(xs) if not 0 <= x < len(text)), None)
                if i is None:
                    assert not run(scope, expr, "Text").residual
                    ok += 1
                else:
                    reject(f"counterexample at gather(1)[{i}]", run, scope, expr, "Text")
                    bad += 1
    print(f"indices: {ok} valid, {bad} invalid at first bad element, guard scope OK")


if __name__ == "__main__":
    health()
    scope = header()
    text_alias(scope)
    inference(scope)
    membership(scope)
    input_and_result()
    indices(scope)
