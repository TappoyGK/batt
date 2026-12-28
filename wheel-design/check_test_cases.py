"""仕様10。公開仕様と実装の境界、テストの手順、実際の停止位置を照合する。"""
from check_declarations import example as parse_example
from check_effects import reject as reject_effect
from check_names import EXAMPLES, provide, public, reject, source_files
from check_notation import BLOCK
from check_review import document
from check_transactions import normal
from testing import Case, Result, Suite, execute, outcome


def examples():
    total = files = 0
    for folder in ("overload", "platform", "compiler", "database"):
        directory = EXAMPLES / folder
        assert not any(f.endswith(".test.wh") for f in source_files(directory))
        pkg = provide(source_files(directory, tests=True))
        suite = Suite(pkg)
        total += len(pkg.tests)
        files += sum(u.role == ".test.wh" for u in pkg.units.values())
        if folder == "database":
            key, = pkg.tests
            instances = tuple((t, "mock") for t in pkg.tests[key].effects)
            reject_effect("no joint commit", suite.prepare, key, instances)
            suite.prepare(key, instances, (frozenset(instances),))
    assert (files, total) == (6, 10)
    print(f"static: {files} files, {total} cases, database requires joint commit")


def assertions():
    example, = (block for block in BLOCK.findall(document("spec/10-tests")) if block.startswith("fn inspect"))
    file = "tests/count.test.wh"
    key = (file, "読み取れた件数は 3")

    def plan(source):
        return Suite(provide({file: source}))

    suite = plan(example)
    assert execute(suite, key, values=(True, 3)) == Result(True, 1, ("returned",))
    assert execute(suite, key, values=(False, 3)) == Result(False, 0, ("returned",))
    assert execute(suite, key, values=(True, 4)) == Result(False, 1, ("violation", "assert"))
    reject("missing test inputs", execute, suite, key)
    reject("test input 0 requires Bool", lambda: execute(suite, key, values=(1, 3)))
    reject("test input 1 requires ℕ", lambda: execute(suite, key, values=(True, -1)))
    reject("assertion policy", plan, example.replace('test "', 'smoke "'))
    trapped = example.replace('test "', 'trap "').replace('n: ℕ) {\n    let check', 'n: ℕ), pre guard {\n    let check')
    reject("assertion policy", plan, trapped + "\nfn guard(x: Bool): Bool\n    pre x\n{ x }")
    reject("assertion policy", plan, example.replace("check(ready, n)", "ready"))
    reject("assert true", plan, example.replace("assert n = 3", "assert true"))
    reject("assert requires Bool", plan, 'test "number" { assert 1 }')
    reject("duplicate test", plan, 'test "x\\ty" { assert 1 = 1 }\nsmoke "x\ty" { let _: ℕ ≔ 1 }')
    # 呼び先の契約を満たしても、テスト自身の確認には数えない。
    regular = {"n.spec.wh": "fn check(x: ℕ): ℕ\n    pre x = 1", "n.wh": "impl fn check(x: ℕ): ℕ { x }"}
    smoke = 'use n\nsmoke "normal" { let _: ℕ ≔ n.check(1) }'
    run = Suite(provide({**regular, file: smoke}))
    assert execute(run, (file, "normal")) == Result(True, 0, ("returned",))
    reject("assertion policy", Suite, provide({**regular, file: smoke.replace("smoke", "test")}))
    print("assert: direct and indirect calls, 0 reached, 1 passed or failed, title and assertion policy")


def platform():
    files = source_files(EXAMPLES / "platform", tests=True)
    file = "tests/source.test.wh"
    source = files[file].read_text()
    trap_code, = (code for code in BLOCK.findall(document("spec/10-tests")) if code.startswith("fn requireFound"))
    # 原本では補助関数と trap の間に test と smoke がある。宣言ごとに照合する。
    expected = parse_example(".test.wh", trap_code).declarations
    # 外部テストの名前と許可は実装を読まずに確認できる。
    view = public(files, file)
    assert set(view.units) == {file, "source.spec.wh", "viewer.platform.wh", "fs.effect.wh"}
    assert expected == tuple(d for d in view.units[file].declarations if d.kind in ("fn", "trap"))
    suite = Suite(provide(files))
    headers = Suite(view)
    assert headers.limits.items() <= suite.limits.items()
    test, smoke, trap = (k for k in view.tests)
    fresh, = (k for k in suite.pkg.tests if k[0] == "tests/players.test.wh")
    assert execute(suite, fresh) == Result(True, 1, ("returned",))
    reject("missing implementations", execute, headers, test)
    case = suite.pkg.tests[trap]
    instance = (case.effects[0], "mock")
    args = (instance,)
    reject_effect("missing or incompatible mock", execute, suite, test)
    calls = []

    def disk():
        contents = {"empty": ""}

        def read(path):
            name, = path.fields
            calls.append(name)
            if name not in contents:
                return normal(Case(("value", "fs.effect.wh", "NotFound")))
            return normal(Case(("value", "fs.effect.wh", "Data"), (contents[name],)))
        return {(instance, "readFile"): read}

    def run(model, key, setup=disk):
        return execute(model, key, instances=args, mocks=setup)

    impure = source.replace("assert readResult = fs.NotFound",
                            'assert source.load!(disk; fs.File("missing")) = fs.NotFound')
    reject_effect("effect in assertion", Suite, public({**files, file: impure}, file))
    reject_effect("missing mock operation", run, suite, smoke, dict)
    assert run(suite, test) == Result(True, 1, ("returned",))
    assert run(suite, smoke) == Result(True, 0, ("returned",))
    helper, = (d for d in view.units[file].declarations if d.name == "requireFound")
    assert run(suite, trap) == Result(True, 0, ("contract", "pre", f"{file}:{helper.line}"))
    assert calls == ["missing", "empty", "missing"]
    # 同じ指定でも NotFound が返らなければ trap は正常終了して失敗する。
    def present():
        data = Case(("value", "fs.effect.wh", "Data"), ("x",))
        return {(instance, "readFile"): lambda path: normal(data)}

    assert run(suite, trap, present) == Result(False, 0, ("returned",))
    assert run(suite, smoke).passed
    reject_effect("effect exceeds limit", Suite, public({**files, file: source.replace("!{disk!readFile}", "", 1)}, file))
    reject("missing post", public, {**files, file: source.replace(", pre requireFound", ", post requireFound")}, file)
    reject("ambiguous trap target", public, {**files, file: source + "\nfn requireFound(x: ℕ): ℕ { x }"}, file)
    # 同じ名前、同じ種類の違反を別モジュールで起こす。
    other = {"other.spec.wh": "on viewer\nfn requireFound(r: fs.ReadResult): fs.ReadResult\n    pre r ≠ fs.NotFound",
             "other.wh": "on viewer\nimpl fn requireFound(r: fs.ReadResult): fs.ReadResult { r }"}
    moved = source.replace("use source", "use source\nuse other as a").replace("≔ requireFound(", "≔ a.requireFound(")
    wrong = Suite(provide({**files, **other, file: moved}))
    assert run(wrong, trap) == Result(False, 0, ("contract", "pre", "other.spec.wh:2"))
    correct = moved.replace(", pre requireFound", ", pre a.requireFound")
    assert run(Suite(provide({**files, **other, file: correct})), trap).passed
    for event in (("returned",), ("contract", "post", case.target[1]), ("timeout",), ("fault",), ("static",)):
        assert not outcome(case, 0, event)
    for key in (test, smoke, trap):
        assert not outcome(suite.pkg.tests[key], int(key == test), ("unconfirmed",))
    print("platform: 4 cases executed, mock required, trap checked by declaration and clause")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Run without -O so that assertions are checked.")
    examples()
    assertions()
    platform()
