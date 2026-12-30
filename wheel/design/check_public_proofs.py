"""第13・14章。正の整数の例で、提供側の証明と利用側の導出を別々に検査する。"""

import argparse
from functools import cache
from graphlib import CycleError, TopologicalSorter
from pathlib import Path
import re
import subprocess
from tempfile import TemporaryDirectory

from check_arithmetic import negate, sub, witness
from check_modules import InvalidModule, check_module, module_sources, read_declarations
from check_names import provide, reject
from check_notation import BLOCK


def match(pattern, source):
    parsed = re.fullmatch(pattern, " ".join(source.split()))
    if not parsed:
        raise InvalidModule("unsupported example")
    return parsed.groups()


def require(given, goal, reason):
    # (c, a) は c + a h ≥ 0。反例の有無を全整数について調べる。
    point = witness((*given, negate(goal)))
    if point is not None:
        raise InvalidModule(f"{reason} at h = {point[0]}")


def obligations(header):
    lower, result, pre, value = match(
        r"type Positive ≔ \{ n ∈ ℕ \| n > (\d+) \} "
        r"fn dec\(h: Positive\): ℕ failed ⇔ false post result = h − (\d+) "
        r"proof decValue\(h: Positive\) (?:pre h > (\d+) )?post dec\(h\)↓"
        r"(?: post dec\(h\) = h − (\d+))?", header)
    positive = (-int(lower) - 1, 1)
    premise = (-int(pre or 0) - 1, 1)
    return positive, (-int(result), 1), premise, (-int(value), 1) if value else None


def equal(given, actual, expected, reason):
    require(given, sub(actual, expected), reason)
    require(given, sub(expected, actual), reason)


def provider(header, body):
    check_module(header, body)
    positive, post, pre, value = obligations(header)
    expression, bound = match(
        r"impl fn dec\(h: Positive\): ℕ \{ (.+?) \} "
        r"impl proof decValue\(h: Positive\) \{ *(?:auto|assert h ≥ (\d+)) *\}", body)
    if expression == "dec(h)":
        raise InvalidModule("termination unproved")
    # この例の非再帰の本体は有限の整数加減算だけ。元の関数の契約も検査する。
    n, op, k = match(r"(?:h|\(h \+ (\d+)\)) (−|\+) (\d+)", expression)
    result = (int(n or 0) + (-1 if op == "−" else 1) * int(k), 1)
    require([positive], result, "natural result")
    equal([positive], result, post, "dec post")
    if bound is not None:
        require([positive, pre], (-int(bound), 1), "assert")
    if value is not None:
        equal([positive, pre], result, value, "decValue post")


def consumer(header, body, public):
    """counter の入力はヘッダーだけ。提供側の検査の成否は呼び出し元が確認する。"""
    check_module(header, body)
    lower, = match(r"use counter as c proof smaller\(h: ℕ\) pre h > (\d+) "
                   r"post c.dec\(h\) < h", header)
    proof, = match(r"use counter as c impl proof smaller\(h: ℕ\) \{ c\.(\w+)\(h\) \}", body)
    declarations = read_declarations(public, header=True)
    if ("proof " + proof, ("ℤ",)) not in declarations:
        raise InvalidModule("unknown public proof")
    positive, _, pre, value = obligations(public)
    given = [(-int(lower) - 1, 1)]
    require(given, positive, "Positive")
    require(given, pre, "decValue pre")
    if value is None:
        raise InvalidModule("normal value unproved")
    # 公開されている値の等式を代入し、h − 1 ≥ dec(h) を確認する。
    require(given, sub((-1, 1), value), "smaller post")


def proof_order(modules):
    """例に現れる別モジュールの証明の適用だけを追う。各手順は一重の波括弧。"""
    graph = {}
    for module, source in modules.items():
        aliases = {alias or name: name for name, alias in
                   re.findall(r"^use (\w+)(?: as (\w+))?$", source, re.M)}
        for name, body in re.findall(r"impl proof (\w+)\(.*?\) \{([^{}]*)\}", source):
            calls = re.findall(r"^ +(\w+)\.(\w+)\(h\)$", body, re.M)
            graph[module, name] = [(aliases[alias], target) for alias, target in calls]
    if any(dep not in graph for deps in graph.values() for dep in deps):
        raise InvalidModule("missing proof")
    return tuple(TopologicalSorter(graph).static_order())


def check_order(impl, client_impl):
    # 参照するファイルの順番と use の相互参照は証明順を決めない。
    provider_impl = "use client as other\n" + impl
    sources = {"client": client_impl, "counter": provider_impl}
    assert proof_order(sources) == (("counter", "decValue"), ("client", "smaller"))
    sources["counter"] = provider_impl.replace("assert h ≥ 1", "other.smaller(h)")
    try:
        proof_order(sources)
    except CycleError:
        print("mutual imports OK, mutual dependence of the two proofs rejected")
    else:
        raise AssertionError("circular proof accepted")


def receiver():
    # この例ではファイル単位で保存する。受け取り側ごとに空の記録から始める。
    @cache
    def check(checker, rules, *sources):
        checker(*sources)

    def verify(spec, impl, client_spec, client_impl, rules=1):
        start = check.cache_info().misses
        try:
            check(provider, rules, spec, impl)
            check(consumer, rules, client_spec, client_impl, spec)
            result = "ok"
        except InvalidModule as error:
            result = str(error)
        return result, check.cache_info().misses - start

    return verify


def check_signatures(spec, impl):
    head, steps = impl.split("impl proof ")
    proof = "impl proof " + steps
    check_module(spec, head, proof.replace("h", "x"))
    bad = [
        (spec, [head], "missing impl proof decValue"),
        (spec, [impl, proof], "duplicate proof decValue"),
        (spec, [head, proof.removeprefix("impl ")], "missing impl proof decValue"),
        (spec, [head, proof.replace("Positive", "ℕ")], "signature mismatch proof decValue"),
        (spec, [head, proof.replace(" {", "\n    pre h > 0\n{")], "contract on impl"),
        (spec, [head, proof.replace(" {", "\n    post dec(h)↓\n{")], "contract on impl"),
        (spec, [head, "impl fn decValue(h: Positive): ℕ { h }"], "missing impl proof decValue"),
        (spec + "{ assert h ≥ 1 }\n", [impl], "implementation in header"),
        (spec, [impl, proof.replace("decValue", "other")], "undeclared impl proof other"),
    ]
    for header, bodies, expected in bad:
        try:
            check_module(header, *bodies)
        except InvalidModule as error:
            assert str(error) == expected, (error, expected)
        else:
            raise AssertionError(expected)
    print(f"public proof: split implementation and renamed argument OK, {len(bad)} errors rejected")


def check_changes(spec, impl, client_spec, client_impl):
    verify = receiver()
    stricter = spec.replace("    post dec(h)↓", "    pre h > 1\n    post dec(h)↓")
    restricted = spec.replace("n > 0", "n > 1")
    # 各行の最後は今回実際に検査する側の数。失敗した検査の結果は保存しない。
    cases = [
        (spec, impl, "ok", 2),
        (spec, impl, "ok", 0),
        (spec, impl.replace("h − 1", "(h + 1) − 2"), "ok", 1),
        (spec, impl.replace("≥ 1", "≥ 2"), "assert at h = 1", 1),
        (spec, impl.replace("h − 1", "dec(h)"), "termination unproved", 1),
        (spec, impl.replace("h − 1", "h + 1"), "dec post at h = 1", 1),
        (spec, "", "missing impl dec", 1),
        (stricter, impl, "decValue pre at h = 1", 2),
        (restricted, impl, "Positive at h = 1", 2),
        (spec.replace("dec(h) = h − 1", "dec(h) = h − 0"), impl, "decValue post at h = 1", 1),
        (spec.replace("    post dec(h) = h − 1", ""), impl, "normal value unproved", 2),
        (spec.replace("− 1", "− 0"), impl.replace("− 1", "− 0"), "smaller post at h = 1", 2),
        (spec, impl, "ok", 0),
    ]
    for header, body, expected, count in cases:
        sources = header, body, client_spec, client_impl
        fresh, _ = receiver()(*sources)
        actual = verify(*sources)
        assert actual == (expected, count) and fresh == expected, (actual, fresh, expected)
    print(f"recheck: {len(cases)} incremental decisions agree with a fresh receiver")
    assert verify(spec, impl, client_spec, client_impl, rules=2) == ("ok", 2)
    assert verify(stricter, impl, client_spec.replace("h > 0", "h > 1"), client_impl) == ("ok", 1)
    hidden = client_impl.replace("decValue", "privateLemma")
    assert verify(spec, impl, client_spec, hidden) == ("unknown public proof", 1)
    print("changed rules, strengthened caller premise and unavailable proof checked")


def check_auto(root, spec, impl, client_spec, client_impl, compiler):
    # 手順の有無は公開宣言を変えない。利用側は同じまま再検査する。
    auto = impl.replace("{\n    assert h ≥ 1\n}", "{ auto }")
    assert auto != impl
    verify = receiver()
    assert verify(spec, impl, client_spec, client_impl) == ("ok", 2)
    assert verify(spec, auto, client_spec, client_impl) == ("ok", 1)
    wrong = spec.replace("dec(h) = h − 1", "dec(h) = h − 0")
    assert verify(wrong, auto, client_spec, client_impl) == ("decValue post at h = 1", 1)

    chapter = (root / "spec/03-declarations.md").read_text()
    header, body = (block for block in BLOCK.findall(chapter) if "proof positive(" in block)
    files = {"bounds.spec.wh": header, "bounds.wh": body}
    pkg = provide(files)
    assert pkg.units["bounds.wh"].declarations[0].body == ("steps",)
    assert len(pkg.pairs) == 1
    reject("missing impl positive", provide, {"bounds.spec.wh": header})
    reject("duplicate positive", provide, {**files, "bounds.wh": body + body})
    reject("signature mismatch positive", provide, {**files, "bounds.wh": body.replace("ℕ", "ℤ")})
    print("auto: unchanged client, false conclusion, pairing and signature OK")
    if compiler is None:
        return

    extra = "    post n ≥ 2\n"
    cases = (
        ("public", header, body, "accept"),
        ("explicit", header, body.replace("auto", "assert true"), "accept"),
        ("private", "", header + "{ auto }", "accept"),
        ("second post", header + extra, body, "reject contract bounds.spec.wh"),
        ("private post", "", header + extra + "{ auto }", "reject contract bounds.wh"),
        ("missing", header, "", "reject implementation"),
        ("duplicate", header, body + body, "reject duplicate"),
        ("signature", header, body.replace("ℕ", "ℤ"), "reject signature"),
        ("empty", header, body.replace("auto", ""), "reject syntax"),
        ("comment", header, body.replace("auto", "// TODO\n"), "reject syntax"),
        ("mixed", header, body.replace("auto", "auto\nassert true"), "reject syntax"),
        ("branch", header, body.replace("auto", "if true then auto else assert true"), "reject syntax"),
        ("function", "fn f(): ℕ", "impl fn f(): ℕ { auto }", "reject expression"),
        ("reserved", "", "fn auto(): ℕ ≔ 1", "reject syntax"),
    )
    failures = 0
    with TemporaryDirectory() as folder:
        for label, public, source, expected in cases:
            Path(folder, "bounds.spec.wh").write_text(public)
            Path(folder, "bounds.wh").write_text(source)
            result = subprocess.run([compiler, "check", folder], capture_output=True, text=True, timeout=10)
            lines = result.stdout.splitlines()
            ok = result.returncode == int(expected != "accept") and result.stdout.startswith(expected)
            if expected == "accept":
                ok = ok and len(lines) == 2 and lines[1].startswith("proof bounds.positive ")
            if expected.startswith("reject contract"):
                ok = ok and lines[0].split()[4] == "4" and "given n value 1" in lines
            if not ok:
                print(label, "expected", expected, "got", *lines, result.stderr.strip())
                failures += 1
    print(f"auto: {len(cases) - failures}/{len(cases)} compiler decisions matched")
    if failures:
        raise SystemExit(1)


if __name__ == "__main__":
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument("--compiler", type=Path)
    args = cli.parse_args()
    root = Path(__file__).parent
    spec, (impl,) = module_sources(root / "examples/proofs", "counter")
    client_spec, (client_impl,) = module_sources(root / "examples/proofs", "client")
    chapter = (root / "13-proofs.md").read_text()
    for source in (spec, impl, client_spec, client_impl):
        assert source in chapter
    check_signatures(spec, impl)
    check_order(impl, client_impl)
    check_changes(spec, impl, client_spec, client_impl)
    check_auto(root, spec, impl, client_spec, client_impl, args.compiler)
