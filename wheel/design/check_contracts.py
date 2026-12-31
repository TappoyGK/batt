"""仕様08。提供側を変更した例と、公開宣言だけから添字を調べる例。"""
from check_expressions import parse
from check_names import EXAMPLES, Scope, provide, public, reject, source_files
from check_notation import BLOCK
from check_review import document
from contracts import check_index, resolved, size_claims, verified_sizes


def check_by():
    header = """fn f(x: ℕ): ℕ
    pre x ≥ 0
fn value(x: ℕ): ℕ
proof f(x: ℕ)
    post x ≥ 0
proof bound(x: ℕ)
    post x ≥ 0"""
    pkg = public({"m.spec.wh": header, "c.spec.wh": "use m as s"}, "c.spec.wh")
    scope = Scope(pkg, "c.spec.wh")

    def resolve(expr):
        return scope.term(parse(expr), {None: 0})

    # f の二つの同名宣言を使い分ける。証明の実引数は普通の値。
    call = ("call", ("value", "m.spec.wh", "f"), "1")
    assert resolve("s.f(1) by s.f(s.f(1))") == (
        "by", call, ("proof", ("proof", "m.spec.wh", "f"), call))
    proof = ("proof", ("proof", "m.spec.wh", "bound"), ("local", 0))
    assert resolve("s.f(1) by x ↦ s.bound(x)") == (
        "by", call, ("lambda", 1, ("body", ("tail", proof))))
    reject("unknown proof value", resolve, "s.f(1) by s.value(1)")
    reject("unknown value bound", resolve, "s.bound(1)")
    reject("expected proof call", resolve, "s.f(1) by true")
    reject("expected proof name", resolve, "s.f(1) by p ↦ p(1)")
    print("by: direct and quantified proof names, separate value arguments, 4 rejections")


def check_provider():
    files = source_files(EXAMPLES / "compiler")
    pkg = provide(files)
    module = "syntax.spec.wh"
    length, = verified_sizes(pkg, module).claims
    count, = verified_sizes(pkg, "compiler.spec.wh").claims
    assert (length.kind, length.function, count.kind, count.function) == ("Seq", "len", "Set", "count")
    header, body = files[module].read_text(), files["syntax.wh"].read_text()
    reject("missing provider", verified_sizes, public({module: header}, module), module)

    def inspect(source, spec=header):
        package = provide({module: spec, "syntax.wh": source})
        return verified_sizes(package, module).claims

    total = "∑(i ∈ indices(xs)) 1"
    formula = "(" + total + ")"
    # 式の綴りが違っても同じ値になる。証明の手順に公開の結論を先に与えない。
    assert inspect(body.replace(total, formula + " + 0", 1)) == (length,)
    assert inspect(body.replace("len", "size"), header.replace("len", "size"))[0].function == "size"
    for replacement, reason in (
        (formula + " + 1", "function post: n = 0"),
        (total[:-1] + "2", "function post: n = 1"),
        (formula + " − 1", "result ∈ ℕ: n = 0"),
        ("fail " + formula, "failed ⇔ false violated"),
        ("len(xs)", "unproved value"),
    ):
        reject(reason, inspect, body.replace(total, replacement, 1))
    reject("assert: n = 0", inspect, body.replace("≥ 0", "> 0", 1))
    reject("assert: n = 0", inspect, body.replace(formula + " ≥ 0", "false", 1))
    # 関数が弱い契約を満たしていても、公開する等式そのものの検査は要る。
    weak = header.replace("post result = " + total, "post result ≥ 0", 1)
    reject("proof post: n = 0", inspect, body.replace(total, formula + " + 1", 1), weak)
    # auto でも、関数の post だけからは導けない証明の結論を調べる。
    auto = body.replace("{\n    assert " + formula + " ≥ 0\n}", "{ auto }")
    assert auto != body and inspect(auto) == (length,)
    reject("proof post: n = 0", inspect, auto.replace(total, formula + " + 1", 1), weak)
    print("providers: syntax.lenValue, compiler.countValue, equivalent implementation, renamed function")
    print("rejected: missing provider, wrong sum/offset, negative result, fail, recursion, assert, false lemma")


def check_consumer():
    files = source_files(EXAMPLES / "audio")
    module = "sound.spec.wh"
    header = files[module].read_text()
    declarations, current, exits = BLOCK.findall(document("spec/08-contracts").split("## 2　")[0])
    # この四つの公開宣言だけで、許される出口を区別する。
    spec = public({"m.spec.wh": exits})
    rules = {d.name: spec.contracts[f"m.spec.wh:{d.line}"]
             for d in spec.units["m.spec.wh"].declarations if d.kind == "fn"}
    assert rules["next"][0] == ("failed", "false")
    assert rules["read"] == ()
    assert [kind for kind, _ in rules["transfer"]] == ["post"]
    assert rules["lookup"] == (("failed", ("local", 0)),)
    assert declarations in header and current in header
    facts = verified_sizes(provide(files), module)
    assert len(facts.claims) == 1

    def inspect(source, evidence=facts):
        # current の post は検査対象。この呼び出し側には実装ファイルを渡さない。
        pkg = public({module: source}, module)
        assert set(pkg.units) == {module}
        scope = Scope(pkg, module)
        current, = (d for d in scope.unit.declarations if d.name == "current")
        sig, _ = scope.routine(current)
        _, (_, equation) = resolved(pkg, f"{module}:{current.line}")
        assert equation[:2] == ("=", "result")
        check_index(scope, evidence, sig.values[0], equation[2])

    inspect(header)
    reject("index ∈ indices: n = 1", inspect, header.replace("len(published) − 1", "len(published)"))
    reject("index ∈ indices: n = 1", inspect, header.replace("len(published) − 1", "len(published) − 2"))
    claims = tuple(size_claims(Scope(public({module: header}, module), module)))
    assert claims == facts.claims
    reject("missing provider verification", inspect, header, claims)
    reject("missing verified size", inspect, header.replace("    post len(xs)↓\n", ""))
    reject("missing verified size", inspect, header.replace("    post len(xs) = ∑(i ∈ indices(xs)) 1\n", ""))
    reject("missing verified size", inspect, header.replace("post result = ∑(i ∈ indices(xs)) 1", "post result = 0"))
    print("consumer: audio.current post, public declarations only, 0 ≤ n − 1 < n for every n > 0")
    print("rejected: both index bounds at n = 1, unverified claims, each missing post, changed contract")


def check_witness_names():
    example, = (s for s in BLOCK.findall(document("spec/08-contracts")) if s.startswith("proof evenNext"))
    header, steps = example.split("\n{")
    body = "impl " + header.splitlines()[0] + " {" + steps
    files = {"m.spec.wh": header, "m.wh": body}
    private = provide({"m.spec.wh": "", "m.wh": example})
    named = resolved(private, "m.wh:1")
    assert named == resolved(provide(files), "m.wh:1")
    assert named[1][:4] == ("take", "∈", ("local", 1), "ℕ")
    assert named[2] == ("show", 1, ("+", ("local", 1), "1"))
    # 指定は公開宣言の量化名。show の右辺には、その名前を導入しない。
    reject("unknown proof goal", provide, {**files, "m.wh": body.replace("show j", "show k")})
    reject("ambiguous proof goal", provide, {**files, "m.spec.wh": header + "\n    post ∃j ∈ ℕ. j = n"})
    reject("unknown value j", provide, {**files, "m.wh": body.replace("≔ k", "≔ j")})
    reject("unknown value k", provide, {**files, "m.wh": body.replace("k ∈ ℕ.", "k ∈ k.")})
    subset = "proof p(u: Set[ℕ])\n    post ∃s ⊆ u. s = u\n{ take v ⊆ u. v = u\nshow s ≔ v }"
    provide({"m.spec.wh": "", "m.wh": subset})
    print("witness names: private and public goals, subset, unknown, ambiguous and out of scope")


if __name__ == "__main__":
    check_by()
    check_provider()
    check_consumer()
    check_witness_names()
