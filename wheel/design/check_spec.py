"""仕様から選んだ境界例。--compiler は同じファイルを実際の check にも渡す。"""
import argparse
from itertools import product
from pathlib import Path
import subprocess
import tempfile

from check_lexical import Invalid, scan
from check_modules import InvalidModule
from check_names import provide, public
from check_operations import evaluate
from check_transactions import Violation, normal
from evaluation import Case, bind
from names import Scope
from spec_io import boundary, rationals
from type_rules import Check
from verification import Fork, Incomplete, Program, Run


def function(signature, body, decl="", clauses=""):
    return {"m.spec.wh": decl + signature + "\n" + clauses,
            "m.wh": "impl " + signature + " {\n" + body + "\n}"}


def accepts(files):
    provide(files)


def cases():
    # 名称、全入力、設計側で調べること、拒否する場合は理由の先頭。
    yield "badUtf8", {"m.spec.wh": "日\r\n\t".encode() + b"\xe6\x97"}, lexical, "UTF-8"
    yield "badEscape", {"m.spec.wh": 'fn f(): Text\n    post result = "a\\\r'}, lexical, "escape"
    yield "missingHeader", {"m.wh": "fn f(): Bool ≔ true"}, accepts, "missing m.spec.wh"
    cycle = "type U ≔ { x ∈ V | true }\ntype V ≔ { x ∈ U | true }"
    yield "baseCycle", {"m.spec.wh": cycle}, accepts, "cyclic type"
    for name, decl in (("nestedCycle", "type U ≔ { x ∈ Seq[U] | true }"),
                       ("genericCycle", "type U[T] ≔ { x ∈ U[T] | true }")):
        yield name, {"m.spec.wh": decl}, accepts, "cyclic type"
    identity = "type Id[T] ≔ { x ∈ T | true }\ntype U ≔ { x ∈ Id[Id[ℕ]] | true }"
    yield "nestedBase", {"m.spec.wh": identity}, accepts, None
    yield "nestedType", function("fn f(x: Seq[Seq[ℕ]]): Bool", "x ∈ Seq[Seq[ℕ]]"), accepts, None
    yield "twoTypeArgs", function("fn f(x: Pair[ℕ, ℕ]): Bool", "x ∈ Pair[ℕ, ℕ]",
                                  "type Pair[A, B] ≔ Both(A, B)\n"), accepts, "expected ']'"
    yield "noFields", function("fn f(): R", "R {}", "record R { a ≔ 1 }\n"), accepts, "expected"
    op = "effect A\nfn A!read(x: Bool): ℕ\n"
    yield "duplicateOp", {"io.effect.wh": op + "fn A!read(x: ℕ): ℕ"}, accepts, "duplicate A!read"
    yield "differentOp", {"io.effect.wh": op + "effect B\nfn B!read(x: ℕ): ℕ"}, accepts, None

    for name, expr, typ, expected in (
        ("membershipList", '[i ∈ {1} | i ∈ indices("日ab")]', "Seq[Bool]", (False, True, False)),
        ("filter", "{i ∈ {0, 1} | i ∈ {1, 2}}", "Set[ℕ]", {1}),
        ("membershipSet", "{1 ∈ {1} | i ∈ {0, 1}}", "Set[Bool]", {True}),
        ("conditions", '[i | i ∈ indices("日ab") ∧ i ≥ 1 ∧ i < 2]', "Seq[ℕ]", (1,)),
        ("charLast", "Code(1114111)", "Char", chr(1114111)),
        ("surrogate", "Code(55296)", "Char", None),
    ):
        def expression(files, expr=expr, expected=expected):
            provide(files)
            assert evaluate(expr)[1] == expected
        yield name, function("fn f(): " + typ, expr), expression, (
            "counterexample at Code" if expected is None else None)

    record = "record R { a: ℕ, b: ℕ, sum ≔ a + b }\n"
    for name, fields, error in (
        ("permutation", "b ≔ 1, a ≔ 2", None),
        ("twice", "a ≔ 2, b ≔ 1, a ≔ 3", "duplicate field a"),
        ("computed", "a ≔ 2, b ≔ 1, sum ≔ 3", "record fields"),
        ("missing", "a ≔ 2", "record fields"),
        ("extra", "a ≔ 2, b ≔ 1, c ≔ 0", "record fields"),
    ):
        yield name, function("fn f(): R", "R { " + fields + " }", record), accepts, error
    for name, fields in (("disjoint", "m[0] ≔ 1, m[1] ≔ 2"), ("mixed", "m ≔ x.m, m[0] ≔ 1")):
        yield name, function("fn f(x: R): R", "x with { " + fields + " }",
                             "record R { m: ℕ ⇀ ℕ }\n"), accepts, "duplicate field m"

    for name, leaf, error in (("recursiveEq", "ℕ", None), ("functionLeaf", "fn(ℕ): ℕ", "Eq required")):
        decl = "type Tree ≔ Branch(Seq[Tree]) | Leaf(" + leaf + ")\n"
        yield name, function("fn f(x: Tree, y: Tree): Bool", "x = y", decl), comparable, error
    for name, arg, error in (("growingEq", "Seq[T]", None), ("growingFn", "fn(T): T", "Eq required")):
        decl = "type Tree[T] ≔ Branch(Tree[" + arg + "]) | Leaf(T)\n"
        yield name, function("fn f(x: Tree[ℕ], y: Tree[ℕ]): Bool", "x = y", decl), comparable, error

    doors = "type Door ≔ Open | Closed\n"
    first = "(Open, _) ↦ 1\n(_, Open) ↦ 2"
    arms = first + "\n(Closed, Closed) ↦ 3"
    for name, patterns, error in (
        ("partial", arms, None), ("hole", first, "uncovered"),
        ("hidden", "_ ↦ 4\n" + arms, "unreachable"),
        ("redundant", arms + "\n_ ↦ 4", "unreachable"),
    ):
        yield name, function("fn f(x: (Door, Door)): ℕ", "match x {\n" + patterns + "\n}", doors), coverage, error
    yield "knownValue", function("fn f(): ℕ", "match Open { Open ↦ 1 }", doors), coverage, "uncovered"
    for name, last, error in (("nested", "\nMore(More(_)) ↦ 2", None), ("nestedHole", "", "uncovered")):
        yield name, function("fn f(x: Chain): ℕ", "match x {\nEnd ↦ 0\nMore(End) ↦ 1" + last + "\n}",
                             "type Chain ≔ End | More(Chain)\n"), coverage, error

    for name, body, clauses, error in (
        ("definedFirst", "fail none", "failed ⇔ false\ndefined ⇔ true", "defined"),
        ("failedFirst", "fail 1", "post false\nfailed ⇔ false", "failed"),
        ("secondPost", "1", "post true\npost false", "post[2]"),
        ("noPost", "none", "post false\nfailed ⇔ false", None),
        ("repeat", "1", "failed ⇔ false\nfailed ⇔ false", None),
        ("defaultValue", "fail 1", "", "failed"),
        ("defaultNone", "fail none", "", "failed"),
        ("defaultAbsent", "none", "", None),
        ("mayReturn", "1", "may fail", None),
        ("mayValue", "fail 1", "may fail", None),
        ("mayNone", "fail none", "may fail\npost ¬failed", None),
        ("postOnly", "fail 1", "post failed ⇔ result = 1", "failed"),
        ("mayPost", "fail 1", "may fail\npost failed ⇔ result = 1", None),
        ("mayWrongPost", "1", "may fail\npost failed ⇔ result = 1", "post[1]"),
        ("mustFail", "fail none", "failed ⇔ ¬defined", None),
        ("mustFailNormal", "none", "failed ⇔ ¬defined", "failed"),
    ):
        yield name, function("fn f(): ℕ or none", body, clauses=clauses), exit_checks, error
    yield "switch", switch(False), readings, None
    yield "inTransaction", switch(True), readings, None
    yield "sumStops", function("fn f(n: ℕ): Bool", "(n + 1)↓"), addition_stops, None
    files = function("fn f(): ℕ", "g!()", "fn g(): ℕ\n")
    files["m.wh"] += "\nimpl fn g(): ℕ ≔ 1"
    yield "pureCall", files, pure_call, None


def lexical(files):
    source = files["m.spec.wh"]
    scan(source if isinstance(source, bytes) else source.encode())


def comparable(files):
    pkg = provide(files)
    checker = Check(Scope(pkg, "m.wh"))
    routine, = Program(pkg).functions.values()
    checker.equality.append((routine.signature.values[0], "x = y"))
    checker.finish()


def addition_stops(files):
    """この例では引数・十進整数と加算だけを帰納的に検査する。"""
    routine, = Program(provide(files)).functions.values()
    def stops(node):
        if isinstance(node, str):
            return node.isdigit()
        if node[0] == "local":
            return routine.signature.values[node[1]] in ("ℤ", "ℕ")
        return node[0] == "+" and stops(node[1]) and stops(node[2])
    op, term = routine.body[-1][1]
    assert op == "↓" and stops(term)


def pure_call(files):
    program = Program(provide(files))
    result = Run(program).call_routine(program.select(("value", "m.spec.wh", "f")), ())
    assert result == normal(1)


def shapes(program, typ, tests):
    """パターンが調べる深さまでだけケースを展開する。未検査の中身は一つで代表する。"""
    if not tests or all(p == "_" or p[0] == "bind" for p in tests):
        yield object()
    elif typ[0] == "tuple":
        yield from product(*(shapes(program, t, [p[i] for p in tests if p[0] == "tuple"])
                             for i, t in enumerate(typ[1:], 1)))
    else:
        for ref, fields in program.variants(typ):
            args = [shapes(program, t, [p[i] for p in tests if p[:2] == ("case", ref)])
                    for i, t in enumerate(fields, 2)]
            for values in product(*args):
                yield Case(ref, values)


def coverage(files):
    program = Program(provide(files))
    routine, = program.functions.values()
    _, _, *arms = routine.body[-1][1]
    types = routine.signature.values
    typ = types[0] if types else ("type", "m.spec.wh", "Door")
    pending = set(shapes(program, typ, [p for _, p, _ in arms]))
    for _, pattern, _ in arms:
        hits = {v for v in pending if bind(pattern, normal(v)) is not None}
        if not hits:
            raise InvalidModule("unreachable")
        pending -= hits
    if pending:
        raise InvalidModule("uncovered")
    if typ[0] == "tuple":
        opened, closed = (Case(("value", "m.spec.wh", word)) for word in ("Open", "Closed"))
        for pair, n in zip(product((opened, closed), repeat=2), (1, 1, 2, 3), strict=True):
            assert Run(program).call_routine(routine, (pair,)) == normal(n)


def exit_checks(files):
    program = Program(provide(files))
    routine, = program.functions.values()
    Run(program).call_routine(routine, ())


def switch(tx):
    method = """read(): Bool
    post result = before.onoff
    post after = before
    failed ⇔ false"""
    if tx:
        source = {"panel.tx.wh": "tx Switch {\nonoff: Bool\nfn " + method + "\n}"}
    else:
        source = {"panel.effect.wh": "effect Switch { onoff: Bool }\nfn Switch!" + method}
    receiver = "tx panel.Switch" if tx else "panel.Switch"
    decl = f"fn both(s: {receiver};): (Bool, Bool)\n    !{{s!read}}"
    return source | {
        "sample.platform.wh": "use panel",
        "m.spec.wh": "on sample\n" + decl + "\n    failed ⇔ false",
        "m.wh": "on sample\nimpl " + decl + """
{
    let a: Bool ≔ s!read()
    let b: Bool ≔ s!read()
    (a, b)
}"""}


def readings(files):
    program = Program(provide(files))
    routine, = program.functions.values()
    active = "panel.tx.wh" in files
    bits = (False, True)
    results = []
    for bit in bits:
        pending = [()]
        while pending:
            run = Run(program, {"s": {"onoff": bit}}, pending.pop())
            def read():
                return run.call_routine(routine, ("s",))
            try:
                end = run.store.tx(read) if active else read()
            except Fork as fork:
                prefix = tuple(t[0] for t in run.trace)
                pending.extend((*prefix, i) for i in fork.args[0])
                continue
            assert len(run.trace) == 2 and not end.failed
            results.append(end.values[0])
    assert sorted(results) == ([(False, False), (True, True)] if active else list(product(bits, repeat=2)))


def boundaries():
    # 公開側と非公開側で別々に既定を適用する。末尾委譲は許可を引き継がない。
    for permit_outer, permit_inner in product((False, True), repeat=2):
        clause = "\n    may fail"
        files = function("fn f(): ℕ", "g()", clauses=clause if permit_outer else "")
        files["m.wh"] += "\nfn g(): ℕ" + (clause if permit_inner else "") + "\n{ fail 1 }"
        program = Program(provide(files))
        outer, inner = sorted(program.functions.values(), key=lambda r: r.name)
        try:
            end = Run(program).call_routine(outer, ())
        except Violation as error:
            assert not (permit_inner and permit_outer)
            assert error.args == ("failed", outer.where if permit_inner else inner.where)
        else:
            assert permit_inner and permit_outer and end.failed and end.values == (1,)
    # 操作と取引メソッドの既定でも応答候補から異常終了が消える。
    for tx in (True, False):
        sources = switch(tx)
        file = "panel.tx.wh" if tx else "panel.effect.wh"
        sources[file] = sources[file].replace("\n    failed ⇔ false", "")
        readings(sources)
    # 同じパスをファイルとディレクトリにできるのは論理入力だけ。
    files = {"m.spec.wh": "", "m.wh": "fn a(): ℕ ≔ 1", "m.wh/b.wh": "fn b(): ℕ ≔ 2"}
    assert set(public(files).units) == {"m.spec.wh"}
    reject("mixed implementations", provide, files)
    # 無限再帰による打ち切りや応答候補の消滅を「全数完了」に数えない。
    program = Program(public({"m.spec.wh": "type Chain ≔ End | More(Chain)"}))
    reject("recursive domain", program.domain, ("type", "m.spec.wh", "Chain"))
    sources = switch(False)
    sources["panel.effect.wh"] += "\n    failed ⇔ true"
    reject("no admissible response", readings, sources)


def reject(reason, test, *args):
    try:
        test(*args)
    except (InvalidModule, Invalid, Violation, Incomplete) as exc:
        actual = exc.reason if isinstance(exc, Invalid) else exc.args[0]
        assert actual.startswith(reason), (reason, exc)
        return
    raise AssertionError(reason)


def compare(compiler, name, files, error):
    with tempfile.TemporaryDirectory() as d:
        for file, contents in files.items():
            Path(d, file).write_bytes(contents if isinstance(contents, bytes) else contents.encode())
        try:
            done = subprocess.run([compiler, "check", d], capture_output=True, text=True, timeout=3)
        except subprocess.TimeoutExpired as e:
            print(name, "check timed out after", e.timeout, "seconds")
            return "timeout"
    message = (done.stderr or done.stdout).strip()
    if done.returncode != int(error is not None):
        print(name, "expected", error or "accept", "got", done.returncode, message)
        return "decision"
    if name in ("defaultValue", "defaultNone", "postOnly", "mayWrongPost", "mustFailNormal") and "contract" not in message:
        print(name, "expected contract violation", error, "got", message)
        return "reason"
    # この三例では同じ経路に複数の節があり、どの行を指したかも調べる。
    if name in ("definedFirst", "failedFirst", "secondPost") and "m.spec.wh:3:" not in message:
        print(name, "expected m.spec.wh:3", error, "got", message)
        return "position"
    return "matched"


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--compiler", type=Path)
    parser.add_argument("--show", help="指定例のファイル内容を表示する")
    args = parser.parse_args()
    examples = list(cases())
    if args.show:
        selected = [files for name, files, _, _ in examples if name == args.show]
        if not selected:
            parser.error("unknown example " + args.show)
        for path, text in selected[0].items():
            print(path, text, sep="\n")
        return
    boundaries()
    results = []
    for name, files, test, error in examples:
        if error:
            reject(error, test, files)
        else:
            test(files)
        if args.compiler:
            results.append(compare(args.compiler, name, files, error))
    print(f"spec: {len(examples)} examples, header isolation, recursive domain and empty response OK")
    if args.compiler:
        print(f"compiler check: {len(results) - results.count('decision') - results.count('timeout')}/{len(results)}"
              f" accept/reject matched, {results.count('reason')} different rejection reasons,"
              f" {results.count('position')} different contract positions,"
              f" {results.count('timeout')} timeouts")
        rationals(args.compiler)
        boundary(args.compiler)
        raise SystemExit(any(r != "matched" for r in results))


if __name__ == "__main__":
    main()
