"""引数なしで照合する。ファイルを渡すと、一つのソースの版として順にコンパイルする。"""

import argparse
from itertools import product
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from check_diagnostics import Problem
from check_fixed_points import graphs, reference, subsets
from check_modules import InvalidModule, check_imports, check_module, load_module, read_entry
from check_names import provide, public, source_files
from contracts import resolved
from examples.compiler.model import BODY, HEADER, ROOT, Compiler


def compare(compiler, source):
    result, work = compiler.compile(source)
    expected, _ = compiler.compile(source, full=True)
    if result != expected:
        raise AssertionError((source, result, expected))
    return result, work


def evaluate(result, **inputs):
    """停止するテスト用の命令列だけを実行し、呼び出しとスタックの形も調べる。"""
    def call(site, active):
        assert site not in active
        stack = []
        *body, end = result.code[site]
        assert end == ("ret",)
        for op, *args in body:
            if op == "push":
                stack.append(int(args[0]))
            elif op == "input":
                stack.append(inputs[args[0]])
            elif op == "call":
                stack.append(call(args[0], active | {site}))
            else:
                b, a = stack.pop(), stack.pop()
                stack.append({"+": a + b, "-": a - b, "*": a * b}[op])
        assert len(stack) == 1
        return stack[0]

    entry, = (p for p in result.live if result.declarations[p].name == "main")
    return call(entry, set())


def check_examples():
    compiler = Compiler()

    def sample(name):
        return compare(compiler, (ROOT / (name + ".txt")).read_text(encoding="utf-8"))

    main, a, b, x = ((i, 5) for i in range(1, 5))
    use = (1, 16)
    first, _ = sample("cycle")
    assert first.live == {main, a, b} and first.code[main][1] == ("input", "x")
    shadow, work = sample("shadow")
    assert shadow.live == {main, a, b, x} and shadow.code[main][1] == ("call", x)
    assert use in work.resolved and use in work.types_read and use not in work.compared
    assert work.emitted == {main, x} and work.revisited == {x}
    duplicate, work = sample("duplicate")
    assert duplicate.diagnostics == ((Problem("duplicate", (5, 6), "x", (x,)), (use,)),)
    assert use not in duplicate.references and not duplicate.live and not duplicate.code
    cut, work = sample("cut")
    assert work.revisited == {a, b} and work.emitted == {main}
    assert cut.live == {main, x} and evaluate(cut, n=4) == 10
    again, work = sample("cut")
    assert again == cut and not any(vars(work).values())

    errors, _ = sample("errors")
    assert errors.diagnostics == (
        (Problem("duplicate", a, "x", (main,)), ((4, 12), (5, 13))),
        (Problem("undefined", (4, 16), "missing"), ()),
        (Problem("wrong type", (5, 17), "flag", ((3, 6),)), ()),
    )
    assert errors.references.keys() == {(5, 17), (6, 10)} and errors.typed == {(6, 10)}
    print("examples: shadow, duplicate, recovery, cycle cut, unchanged, independent errors OK")


def check_edits():
    compiler = Compiler()
    source = "Int main = a + a\nInt a = n + 1"
    before, _ = compare(compiler, source)
    after, work = compare(compiler, source.replace("1", "2"))
    assert evaluate(before, n=4) == 10 and evaluate(after, n=4) == 12
    assert work.lines == {2} and work.emitted == {(2, 5)}
    assert not (work.resolved or work.types_read or work.compared or work.revisited)
    once, work = compare(compiler, "Int main = a\nInt a = n + 2")
    assert once.live == after.live and not work.revisited
    assert work.emitted == {(1, 5)} and evaluate(once, n=4) == 6

    good, _ = compare(compiler, "Int main = x\nInt  x = 1")
    bad, work = compare(compiler, "Int main = x\nBool x = true")
    assert good.references == bad.references == {(1, 12): (2, 6)}
    assert not work.resolved and work.compared == {(1, 12)}
    assert bad.diagnostics == ((Problem("wrong type", (1, 12), "x", ((2, 6),)), ()),)
    moved, _ = compare(compiler, "\nInt main = x\nInt x = 1")
    assert moved.references == {(2, 12): (3, 5)} and evaluate(moved) == 1
    math, _ = compare(compiler, "Int main = 20 - 3 - 2 * (x + 1)")
    assert evaluate(math, x=4) == 7

    for line, column, reason in [
        ("Int", 4, "name"), ("Int = 1", 5, "name"), ("Int a", 6, "="),
        ("Bool a = 1", 10, "boolean"), ("Int a = (x", 11, ")"),
        ("Int a = 1 = 2", 11, "EOF"), ("Int a = 1 +", 12, "operand"),
    ]:
        result, _ = compare(compiler, line + "\nInt main = missing")
        assert result.diagnostics == ((Problem("syntax", (1, column), reason), ()),
                                      (Problem("undefined", (2, 12), "missing"), ()))
    for source, problem in [
        ("", Problem("missing entry", (1, 1), "main")),
        ("Bool main = false", Problem("entry type", (1, 6), "main")),
        ("Int main = n\nInt main = x", Problem("duplicate", (2, 5), "main", ((1, 5),))),
        ("Int main = 1\nInt unused = missing", Problem("undefined", (2, 14), "missing")),
    ]:
        result, _ = compare(compiler, source)
        assert result.diagnostics == ((problem, ()),) and not result.code
    unicode, _ = compare(compiler, "Int main =\t日")
    assert unicode.diagnostics[1][0] == Problem("character", (1, 12), "日")
    assert unicode.diagnostics[0][0].rule == "missing entry"
    deep = "Int main = " + "(" * 2000 + "n" + ")" * 2000
    assert evaluate(compare(compiler, deep)[0], n=4) == 4
    broken, _ = compare(compiler, deep[:-1])
    assert broken.diagnostics[-1][0] == Problem("syntax", (1, len(deep)), ")")
    long = "Int main = " + "1 + " * 3000 + "n"
    assert evaluate(compare(compiler, long)[0], n=4) == 3004
    print("edits: body, repeated call, signature, line shift, operators, syntax, deep trees OK")


def check_transitions():
    sources = [f"Int main = {expr}\nInt a = b\n{b}\n{x}"
               for expr, b, x in product(
                   ("a + x", "a + a", "x", "1", "(n"),
                   ("Int b = a", "Int b = n", ""),
                   ("", "Int x = 2", "Bool x = false", "Int x = n\nInt x = 3"))]
    compiler = Compiler()
    for left, right in product(sources, repeat=2):
        compare(compiler, left)
        compare(compiler, right)
    print(f"edits: {len(sources)} versions, {len(sources)**2} ordered pairs match full rebuilds")


def check_contract():
    # 呼び出し側は公開仕様の集合、提供側は実装の集合を使う。
    source = "Int main = z"
    old, new = '{"x", "n"}', '{"x", "n", "z"}'
    original, _ = compare(Compiler(), source)
    assert original.diagnostics == ((Problem("undefined", (1, 12), "z"), ()),)
    body = BODY.replace(old, new)
    check_module(HEADER, body)
    inconsistent = Compiler(HEADER, body)
    assert not inconsistent.compile(source)[0].diagnostics
    assert inconsistent.compile(source, full=True)[0] == original
    header = HEADER.replace(old, new)
    check_module(header, body)
    consistent = Compiler(header, body)
    added, _ = compare(consistent, source)
    assert evaluate(added, z=7) == 7
    local, _ = compare(consistent, source + "\nInt z = 2")
    assert evaluate(local, z=7) == 2
    assert compare(consistent, source)[0] == added
    print("contract: implementation-only input z disagrees, matching spec and shadowing OK")


def check_syntax_proofs():
    """仕様08の自動適用に必要な形と前提を照合する。証明の真偽は処理系が検査する。"""
    module = "syntax.spec.wh"
    files = source_files(ROOT)
    header = files[module].read_text()

    def claims(source):
        # 利用側には二枚のヘッダーしか渡さない。
        pkg = public({"compiler.spec.wh": HEADER, module: source}, "compiler.spec.wh")
        found = {}
        for d in pkg.units[module].declarations:
            if d.kind != "proof":
                continue
            where = f"{module}:{d.line}"
            sig = pkg.signatures[where]
            clauses = resolved(pkg, where)
            posts = [expr for kind, expr in clauses if kind == "post"]
            for name in ("uses", "read"):
                call = ("call", ("value", module, name), *(("local", i) for i in range(len(sig.values))))
                if ("↓", call) not in posts:
                    continue
                fn = pkg.select(module, name, sig.values)
                if sig.values != pkg.signatures[fn].values:
                    continue
                contract = resolved(pkg, fn)
                pre = [expr for kind, expr in contract if kind == "pre"]
                # check は i ∈ indices(rows) で i + 1 を渡す。先頭行は 1 になる。
                if pre != ([(">", ("local", 0), "0")] if name == "read" else []):
                    continue
                if pre != [expr for kind, expr in clauses if kind == "pre"]:
                    continue
                if ("failed", "false") not in contract or pkg.signatures[fn].returns[0][0] == "or":
                    continue
                equations = [term[2] for term in posts if term[:2] == ("=", call)]
                if equations:
                    found[name] = (where, fn, equations)
        return found

    available = claims(header)
    assert set(available) == {"uses", "read"}
    assert set(claims(header.replace("    failed ⇔ false\n", ""))) == set(available)
    provider = provide({module: header, "syntax.wh": files["syntax.wh"]})
    for proof, fn, _ in available.values():
        assert proof in provider.pairs and fn in provider.pairs
    # uses の等式が実際に返す式と同じで、左右両方の子が帰納の対象になる。
    proof, fn, equations = available["uses"]
    _, (_, body) = resolved(provider, provider.pairs[fn])
    assert body in equations and ("post", ("=", "result", body)) in resolved(provider, fn)
    _, *steps = resolved(provider, provider.pairs[proof])
    children = set()
    for _, subject, *branches in steps:
        assert subject == ("local", 0)
        for _, pattern, action in branches:
            if pattern[:2] == ("case", ("value", module, "Binary")):
                assert action == ("proof", ("proof", module, "usesValue"), ("local", 1))
                children.add(pattern[2:].index(("bind", 0)))
    assert children == {1, 2}  # Binary(op, left, right)

    def branch(tree, case):
        tag, _, *arms = tree
        assert tag == "match"
        action, = (action for _, pattern, action in arms
                   if pattern[:2] == ("case", ("value", module, case)))
        return action

    # read の有効な宣言では、その宣言の本文に対して uses の証明を使う。
    read, _, _ = available["read"]
    steps = resolved(provider, provider.pairs[read])
    # 同じ行と列の範囲を保証するのは scan の Illegal の枝。
    # 位置 p の束縛番号は scan の引数が四つ、readValue は二つなので異なる。
    def site(n):
        row, src, p = ("local", 0), ("local", 1), ("local", n)
        col = (".", p, "column")
        return ("∧", ("∧", ("=", (".", p, "row"), row), ("≤", "1", col)),
                ("≤", col, ("call", ("value", module, "len"), src)))

    scan, = (d for d in provider.units["syntax.wh"].declarations if d.name == "scan")
    post, = (e for k, e in provider.contracts[f"syntax.wh:{scan.line}"] if k == "post")
    assert post[1] == "result" and branch(post, "Illegal") == ("body", ("tail", site(4)))
    assert branch(steps[-1], "Illegal") == ("assert", site(2))
    valid = branch(branch(steps[-1], "Tokens"), "Valid")
    assert valid == ("proof", ("proof", module, "usesValue"), (".", ("local", 4), "body"))
    for name, call in (("uses", "uses(e)"), ("read", "read(row, src)")):
        # 不等号への変更なら右辺が複数行でも文法を保って等式の欠落を試せる。
        for old, new in ((f"post {call}↓", ""), (f"post {call} =", f"post {call} ≠")):
            assert set(claims(header.replace(old, new))) == set(available) - {name}
    assert set(claims(header.replace("pre row > 0\n    post read", "pre row > 1\n    post read"))) == {"uses"}
    assert set(claims(header.replace("pre row > 0", "pre row > 1"))) == {"uses"}
    print("syntax: public uses/read claims, scan Illegal contract, both children and preconditions OK")


def check_growth():
    """3 頂点の全グラフで、再帰の一段と三つの事後条件を照合する。"""
    nodes = frozenset(range(3))
    sets = tuple(subsets(nodes))
    cases = 0
    for edges in graphs(nodes):
        def step(s):
            return frozenset(q for p in s for q in edges[p])

        closed = [s for s in sets if all(edges[p] <= s for p in s)]
        for roots in sets:
            known = roots
            while True:
                more = known | step(known)
                assert all(more <= s for s in closed if known <= s)
                if more == known:
                    break
                assert len(nodes - more) < len(nodes - known)
                known = more
            assert roots <= known and known in closed
            assert known == reference(nodes, lambda s: roots | step(s))
            cases += 1
    print("grow:", cases, "graphs with roots, descent, closure and minimality OK")


def compare_growth(compiler):
    """部分集合の全称、存在の証拠、再帰を切り分け、期待に合わなければ失敗する。"""
    step = """proof expand(edges: ℕ ⇀ Set[ℕ], known: Set[dom(edges)], s: Set[dom(edges)])
    pre known ⊆ s
    pre ∀p ∈ s. edges[p] ⊆ s
    post known ∪ ⋃(p ∈ known) edges[p] ⊆ s
{ auto }"""
    arbitrary = """proof expand(edges: ℕ ⇀ Set[ℕ], known: Set[dom(edges)])
    post ∀s ⊆ dom(edges). known ⊆ s ∧ (∀p ∈ s. edges[p] ⊆ s) ⇒ known ∪ ⋃(p ∈ known) edges[p] ⊆ s
{ auto }"""
    witness = """proof inside(a: Set[ℕ], b: Set[ℕ], f: a → ℕ, q: ℕ)
    pre ∀x ∈ a. f[x] ∈ b
    pre ∃x ∈ a. f[x] = q
    post q ∈ b
{ auto }"""
    grow = BODY[BODY.index("fn grow("):BODY.index("impl fn reachable(")].replace("syntax.Site", "ℕ")
    cases = (
        ("fixed", step, True),
        ("missing closure", step.replace("    pre ∀p ∈ s. edges[p] ⊆ s\n", ""), False),
        ("arbitrary", arbitrary, True),
        ("missing roots", arbitrary.replace("known ⊆ s ∧ ", ""), False),
        ("witness", witness, True),
        ("other value", witness.replace("q: ℕ)", "q: ℕ, r: ℕ)").replace("post q", "post r"), False),
        ("grow", grow, True),
        ("too large", grow.replace("then known", "then dom(edges)"), False),
    )
    failed = 0
    with TemporaryDirectory() as folder:
        Path(folder, "m.spec.wh").write_text("")
        for name, source, accept in cases:
            Path(folder, "m.wh").write_text(source)
            run = subprocess.run([compiler, "check", folder], capture_output=True, text=True, timeout=30)
            lines = run.stdout.splitlines()
            if accept:
                expected = ["accept"]
                if source.startswith("proof "):
                    expected.append("proof m." + source.split("(")[0].split()[1] + " ")
                ok = (run.returncode == 0 and len(lines) == len(expected) and
                      all(line.startswith(prefix) for line, prefix in zip(lines, expected)))
            else:
                ok = run.returncode == 1 and run.stdout.startswith(("reject unproven ", "reject contract "))
            if not ok:
                failed += 1
                print(name, "expected", "accept" if accept else "reject", "got", *lines, run.stderr.strip())
    print(f"grow: {len(cases) - failed}/{len(cases)} matched, {failed} differences")
    return bool(failed)


def check_sources():
    for name in ("syntax", "compiler"):
        load_module(ROOT, name)
    header, impl = HEADER, BODY
    signature = "reachable(r: Report): Set[dom(r.decls)]"
    renamed = "reachable(report: Report): Set[dom(report.decls)]"
    assert signature in impl
    start = impl.index(signature)
    end = impl.index("\n}", start)
    renamed_body = impl[start:end].replace(signature, renamed).replace("r.", "report.")
    check_module(header, impl[:start] + renamed_body + impl[end:])
    try:
        check_module(header, impl.replace(signature, signature.replace(".decls", ".bound")))
    except InvalidModule as error:
        assert str(error) == "signature mismatch reachable"
    else:
        raise AssertionError("wrong result domain")
    platform, entry = read_entry(ROOT / "main.entry.wh", "batch")
    check_imports(ROOT, platform)
    check_module(platform.replace("entry fn ", "fn "), entry)
    print("wheel: module and entry signatures, platform imports OK")


def position(site):
    if isinstance(site, str):
        return "input " + site
    return f"{site[0]}:{site[1]}"


def sites(items):
    return " ".join(map(position, sorted(items))) or "∅"


def show(result, work):
    for use, dest in sorted(result.references.items()):
        print(" ", position(use), "→", position(dest), "Int" if use in result.typed else "Bool")
    for d, affected in result.diagnostics:
        print(" ", position(d.position), d.rule, repr(d.name),
              "related", sites(d.related), "affected", sites(affected))
    for p, code in result.code.items():
        def instruction(item):
            return "call " + position(item[1]) if item[0] == "call" else " ".join(item)
        print(" ", result.declarations[p].name, position(p), " ".join(map(instruction, code)))
    print("  live", sites(result.live), "  revisited", sites(work.revisited), "  emitted", sites(work.emitted))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--compiler", type=Path, help="到達集合の証明を処理系と照合する")
    parser.add_argument("versions", nargs="*", type=Path)
    args = parser.parse_args()
    if args.compiler:
        if args.versions:
            parser.error("--compiler cannot be combined with versions")
        return compare_growth(args.compiler.resolve())
    if not args.versions:
        check_sources()
        check_syntax_proofs()
        check_growth()
        check_contract()
        check_examples()
        check_edits()
        check_transitions()
        return 0
    compiler = Compiler()
    for path in args.versions:
        try:
            source = path.read_bytes().decode("utf-8").replace("\r\n", "\n")
        except UnicodeDecodeError as error:
            parser.error(f"{path}: invalid UTF-8 at byte {error.start}")
        except OSError as error:
            parser.error(str(error))
        print(path)
        result, work = compare(compiler, source)
        show(result, work)
    return int(bool(result.diagnostics))


if __name__ == "__main__":
    raise SystemExit(main())
