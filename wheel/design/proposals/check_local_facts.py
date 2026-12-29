"""局所 fn の宣言位置で使える事実を、展開後の検査と照合する。"""
import argparse
from itertools import product
from pathlib import Path
import re
import subprocess
from tempfile import TemporaryDirectory

from check_local_fn import (HERE, REV, LocalReader, build, check, invoke, lift, local_scope,
                            parameters, run, snapshot, testfile, type_name)


def examples():
    doc = (HERE / "local-facts.md").read_text(encoding="utf-8")
    return dict(re.findall(r"^### \x60(\w+)\x60[^\n]*\n\n\x60{3}wheel\n(.*?)^\x60{3}$", doc, re.M | re.S))


def goals(decl):
    """小例の本体から必要な条件を拾う。まだ正しいとは仮定しない。"""
    match decl.body:
        case ("body", ("tail", str() as value)):
            if decl.signature[2][1] == "ℕ" and not value.isdecimal():
                yield value, "{} ∈ ℕ"
            for clause in decl.contracts:
                match clause:
                    case ("post", ("=", "result", str() as name)) if value.isdecimal():
                        yield name, "{} = " + value
        case _:
            pass

    def indices(node):
        match node:
            case ("index", str() as name, str() as i) if i.isdecimal():
                yield name, i + " ∈ indices({})"
            case tuple():
                for sub in node[1:]:
                    yield from indices(sub)
    yield from indices(decl.body)


def files(code, header):
    return {**testfile("visit", code), **header}


def evidence(wheel, source, header):
    """宣言の直前で必要な条件が静的に確認できるか調べる。試験用の呼び出しは実行しない。"""
    parser = LocalReader(source)
    outer, = parser.unit(".wh").declarations
    prior, group, _, _ = local_scope(outer)
    _, captures = lift(source)
    params = parameters(outer)[1] + [binding for _, binding, _ in prior]
    types = {n: t for _, n, t in params if n != "_"}
    start = parser.spans[group[0].name.byte][0]
    prefix = parser.raw[:start].decode()
    # この実験の各 visit は ℤ を返す。末尾 if の場合は then のみを調べる。
    end = "" if group[0] in outer.body else "\n    else 0"
    assert "probe" not in {t.spelling for t in parser.tokens}

    def try_fact(var, goal):
        def inspect(clause):
            # ここから先にある本物の呼び出し、局所関数の本体・契約は一切渡さない。
            code = f"""{prefix}probe({var}){end}
}}
fn probe(a: {type_name(types[var], {})}): ℤ
{clause}{{
    0
}}
"""
            return invoke(wheel, files(code, header), "pair.wh")
        base = inspect("")
        assert base.returncode == 0, base.stderr
        result = inspect("    pre " + goal.format("a") + "\n")
        if result.returncode == 1:
            assert "contract: pre" in result.stderr, result.stderr
            return "rejected"
        assert result.returncode == 0, result.stderr
        if result.stdout == base.stdout:
            return "shown"
        assert "contract pair.visit pre " in result.stdout, result.stdout
        return "residual"

    # 捕捉した値と同じ綴りでも、局所関数自身の仮引数には適用しない。
    requests = {(var, goal) for d in group for var, goal in goals(d)
                if var in captures[d.name] and var not in {p[1] for p in parameters(d)[1]}}
    verdict = {(v, g): try_fact(v, g) for v, g in sorted(requests)}
    # 相互再帰で呼び出し先だけが使う条件も、同じ値を運ぶ各関数で使える。
    proven = {name: [g.format("{" + v + "}") for (v, g), r in verdict.items()
                     if v in values and r == "shown"] for name, values in captures.items()}
    return verdict, proven


def translate(wheel, src, header, expected):
    verdict, facts = evidence(wheel, src, header)
    assert list(verdict.values()) == [expected], (src, verdict)
    code, captures = lift(src, proven=facts)
    assert captures == lift(src)[1]
    return files(code, header)


def inlined(unverified):
    # count() は仮引数なしで n をそのまま返す。二か所の戻り型への所属を元の枝で調べる。
    prefix, tail = unverified.split("    fn count(): ℕ {\n        n\n    }\n")
    assert tail.strip() == "if 0 ∈ indices(xs) then count() + count() else 0\n}"
    return prefix + """    if 0 ∈ indices(xs) then
        let first: ℕ ≔ n
        let second: ℕ ≔ n
        first + second
    else 0
}
"""

def inputs():
    for n in range(7):
        yield from product((-2, 0, 3), repeat=n)

def run_all(wheel, package, result):
    rows = [(xs, "ret " + str(result(xs))) for xs in inputs()]
    for direct in (False, True):
        run(wheel, package, rows, direct)


def compare(wheel, cases):
    seven, first, later, mutual, checked, unknown = (
        cases[k] for k in ("seven", "first", "later", "mutual", "checked", "unknown")
    )
    assert len(cases) == 6
    after = first.replace("        here()", "        let xs: Seq[ℤ] ≔ []\n        here()")
    for src, result in (
        (seven, lambda xs: 7),
        (first, lambda xs: xs[0] if xs else 0),
        (after, lambda xs: xs[0] if xs else 0),
        (mutual, lambda xs: xs[0] + len(xs) if xs else 0),
    ):
        package = translate(wheel, src, {}, "shown")
        assert check(wheel, package) == "accept\n"
        run_all(wheel, package, result)
    print("seven, first, shadow after, mutual: 1093 × 2 each")

    # 呼び出し側だけにある条件、合流前の片方だけの条件、別の束縛を使わない。
    join = later.replace("    fn here", "    let _: ℤ ≔ if 0 ∈ indices(xs) then xs[0] else 0\n    fn here")
    before = first.replace("        fn here", "        let xs: Seq[ℤ] ≔ []\n        fn here")
    for bad in (before, join, later):
        translate(wheel, bad, {}, "rejected")
    both = seven.replace("≔ 7", "≔ if 0 ∈ indices(xs) then 7 else 7")
    assert check(wheel, translate(wheel, both, {}, "shown")) == "accept\n"
    translate(wheel, both.replace("else 7", "else 8"), {}, "rejected")
    wrong = translate(wheel, seven.replace("≔ 7", "≔ 8"), {}, "rejected")
    check(wheel, wrong, "contract", diagnostic="contract: post")
    param = seven.replace("fn seven()", "fn seven(bound: ℤ)").replace("    seven()", "    seven(8)")
    assert not evidence(wheel, param, {})[0]
    check(wheel, files(lift(param)[0], {}), "contract", diagnostic="contract: post")

    # 呼ぶ場所で初めて成立する条件は明示的な pre にすればよい。
    explicit = later.replace("fn here(): ℤ {", "fn here(): ℤ\n        pre 0 ∈ indices(xs)\n    {")
    assert check(wheel, translate(wheel, explicit, {}, "rejected")) == "accept\n"
    # step 自身は xs を読まないが、walk を呼ぶ時に同じ条件を使う。
    _, proven = evidence(wheel, mutual, {})
    assert proven["step"] == proven["walk"] == ["0 ∈ indices({xs})"]
    wrong, _ = lift(mutual, proven={"walk": proven["walk"]})
    check(wheel, files(wrong, {}), "contract", diagnostic="contract: pre")
    print("scope, join, explicit pre, mutual recursion: OK")

    # ここでは依存先の実装を渡さない。
    header = {"source.spec.wh": "fn next(xs: Seq[ℤ]): ℤ\n"}
    stronger = {"source.spec.wh": header["source.spec.wh"] + "    post result ≥ 0\n"}
    code = translate(wheel, checked, header, "shown")
    offset = checked.encode().index(b"let _")
    assert check(wheel, code, root="pair.wh") == f"accept\ncheck pair.visit let ℕ pair.wh {offset}\n"
    with_post = translate(wheel, checked.replace("    let _: ℕ ≔ n\n", ""), stronger, "shown")
    assert check(wheel, with_post, root="pair.wh") == "accept\n"

    # 未確認の条件は仮定にしない。独立の引数にすると誤った反例が出る。
    plain = translate(wheel, unknown, header, "residual")
    check(wheel, plain, "membership", "pair.wh", "membership: tail")
    expanded = inlined(unknown)
    package = files(expanded, header)
    offset = expanded.encode().index(b"let first")
    assert check(wheel, package, root="pair.wh") == f"accept\ncheck pair.visit let ℕ pair.wh {offset}\n"
    print("one prior check, public post, lost origin, one check in branch: OK")

    # 実行だけに使う依存先。空列で返す負数を、局所関数を呼ぶ前に検査してはならない。
    package["source.wh"] = """impl fn next(xs: Seq[ℤ]): ℤ {
    if 0 ∈ indices(xs) then 3 else −1
}
"""
    run_all(wheel, package, lambda xs: 6 if xs else 0)
    print("unknown (expanded in branch): 1093 × 2")
    # 意図的な誤変換。条件を宣言位置に移すと、空列だけで違いが観測できる。
    guard = "    if 0 ∈ indices(xs) then"
    early = expanded.replace(guard, "    let _: ℕ ≔ n\n" + guard)
    offset = early.encode().index(b"let _")
    for direct in (False, True):
        try:
            run(wheel, {**package, "pair.wh": early}, [((), "ret 0")], direct)
        except subprocess.CalledProcessError as error:
            assert error.returncode == 1 and error.output == f"violation ℕ pair.wh {offset}\n", error
        else:
            raise AssertionError("empty input should detect the premature check")
    print("early check on empty input: violation × 2")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--wheel", type=Path, default=HERE.parents[2] / "tmp/wheel/wheel",
                        help="固定版のビルドに使う wheel1")
    args = parser.parse_args()
    with TemporaryDirectory() as tmp:
        root = Path(tmp)
        build(args.wheel.resolve(), snapshot(root, REV), root / "trial")
        compare(root / "trial", examples())
