"""高階関数の前提と到達集合の照合。--trial は一時ディレクトリだけで比較版と試作版を作る。"""
import argparse
from dataclasses import dataclass
from pathlib import Path
import re
import subprocess
from tempfile import TemporaryDirectory

from check_reach import HERE, sources
from probe_control import invoke

# wheel1 の変更中でも、元の版と試作の差を一つに保つ。
REVISION = "df3b9559d6b91b7f12ccfcdd1e92dfca0633c918"
ARGS = "u: Set[ℕ], s: Set[u], rule: fn(Set[u]): Set[u]"
ALL = "∀x ⊆ u. rule(x)↓"
END = "rule(s)↓"
VALUE = "rule(s) = s"
ACCEPT = "accept"
REJECT = "reject unproven"


@dataclass
class Case:
    name: str
    files: dict[str, str]
    expected: str
    root: str | None = None
    failure: str | None = None


def step(name, pre, post, expected, args=ARGS):
    decl = f"proof step({args})"
    return Case(name, {
        "test.spec.wh": f"{decl}\n    pre {pre}\n    post {post}",
        "test.wh": f"impl {decl} {{ assert true }}",
    }, expected)


def relay(pre, required):
    # 証明を呼ぶ側では、渡す前提をその場で示す。両モジュールの実装を一緒に調べる。
    first = f"proof relay({ARGS})"
    user = f"proof client({ARGS})"
    return {
        "first.spec.wh": f"{first}\n    pre {required}\n    post {required}",
        "first.wh": f"impl {first} {{ assert true }}",
        "test.spec.wh": f"{user}\n    pre {pre}\n    post true",
        "test.wh": f"use first\nimpl {user} {{ first.relay(u, s, rule) }}",
    }


def premises():
    for pre in (END, ALL, "true"):
        expected = REJECT if pre == "true" else ACCEPT
        yield step(f"proof {pre}", pre, END, expected)
        decl = f"fn useRule({ARGS}): ℕ"
        yield Case(f"fn {pre}", {
            "test.spec.wh": f"{decl}\n    pre {pre}",
            "test.wh": (f"impl {decl} {{ demand(u, s, rule) }}\n"
                        f"fn demand({ARGS}): ℕ\n    pre {END}\n{{ 1 }}"),
        }, expected)
        yield Case(f"relay {pre}", relay(pre, END), expected)
    yield step("other argument", END, "rule(t)↓", REJECT, ARGS + ", t: Set[u]")
    yield step("other function", ALL, "other(s)↓", REJECT, ARGS + ", other: fn(Set[u]): Set[u]")
    yield step("swapped", "rule(s, t)↓", "rule(t, s)↓", REJECT, "s: ℕ, t: ℕ, rule: fn(ℕ, ℕ): ℕ")
    yield step("argument type", END, "true", REJECT, ARGS.replace("s: Set[u]", "s: Set[ℕ]"))
    wide = "u: Set[ℕ], s: Set[ℕ], rule: fn(Set[ℕ]): Set[ℕ]"
    yield step("outside", ALL, END, REJECT, wide)
    yield step("subset", "s ⊆ u\n    pre " + ALL, END, ACCEPT, wide)
    yield step("superset", "u ⊆ s\n    pre " + ALL, END, REJECT, wide)
    yield step("negated", "¬(s ⊆ u)\n    pre " + ALL, END, REJECT, wide)
    for pre in (END, ALL):
        yield step(f"no value {pre}", pre, "rule(s) = rule(s)", REJECT)
        yield Case(f"relay no value {pre}", relay(pre, VALUE), REJECT)
    yield step("given value", VALUE, VALUE, ACCEPT)
    yield Case("relay given value", relay(VALUE, VALUE), ACCEPT)
    yield step("wrong result", "rule(s) = t", VALUE, REJECT, ARGS + ", t: Set[u]")
    yield step("nested argument", "rule(rule(s))↓", "true", REJECT)


def provider():
    text = (HERE / "control-checks.md").read_text(encoding="utf-8")
    files = dict(re.findall(r"^#### (\S+\.wh)\n\n\x60{3}wheel\n(.*?)^\x60{3}$", text, re.M | re.S))
    assert set(files) == {"rules.spec.wh", "rules.wh", "usecase.spec.wh", "usecase.wh"}
    yield Case("both modules", files, ACCEPT)
    spec = files["rules.spec.wh"]
    mono = "∀s, t ⊆ u. s ⊆ t ⇒ rule(s) ⊆ rule(t)"
    assert mono in spec
    for label, name, before, after, failure in (
        ("missing monotonicity", "rules.spec.wh", "    pre " + mono, "", "rules.spec.wh"),
        ("identity", "rules.spec.wh", "∀s ⊆ u. rule(s) = rule(s)", "rule(u) = u", "rules.spec.wh"),
        ("decreasing proof", "usecase.wh", "roots ∪ ⋃(x ∈ s) edges[x]", "dom(edges) ∖ s", "usecase.wh"),
        ("unsafe rule", "usecase.spec.wh", "∀x ∈ dom(edges). edges[x] ⊆ dom(edges)", "true", "rules.spec.wh"),
    ):
        assert files[name].count(before) == 1
        data = {**files, name: files[name].replace(before, after)}
        yield Case(label, data, REJECT, failure=failure)
    args = "u: Set[ℕ], a: Set[u], b: Set[u], rule: fn(Set[u]): Set[u]"
    both = ALL + "\n    pre " + mono
    yield step("apply pair", both, "a ⊆ b ⇒ rule(a) ⊆ rule(b)", ACCEPT, args)
    yield step("missing order", both, "rule(a) ⊆ rule(b)", REJECT, args)
    yield step("wrong order", both, "a ⊆ b ⇒ rule(b) ⊆ rule(a)", REJECT, args)
    yield step("other value", both + "\n    pre other(u)↓", "other(u) = other(u)",
               REJECT, args + ", other: fn(Set[u]): Set[u]")
    yield step("larger input", both + "\n    pre rule(v)↓", "rule(v) = rule(v)", REJECT,
               "u: Set[ℕ], v: Set[ℕ], rule: fn(Set[ℕ]): Set[ℕ]")


def reach():
    files, _ = sources()
    args = "edges: ℕ ⇀ Set[ℕ], roots: Set[dom(edges)]"
    closed = "∀x ∈ dom(edges). edges[x] ⊆ dom(edges)"
    rule = "roots ∪ ⋃(x ∈ s) edges[x]"
    larger = "roots ∪ ⋃(y ∈ t) edges[y]"
    mono = "∀s, t ⊆ dom(edges). s ⊆ t ⇒ "
    bound = f"∀s ⊆ dom(edges). {rule} ⊆ dom(edges)"
    yield step("monotone", closed, f"{mono}{rule} ⊆ {larger}", ACCEPT, args)
    yield step("reverse", closed, f"{mono}{larger} ⊆ {rule}", REJECT, args)
    yield step("different rows", closed, f"{mono}{rule} ⊆ roots ∪ ⋃(y ∈ t) roots", REJECT, args)
    yield step("range", closed, bound, ACCEPT, args)
    yield step("open rows", "true", bound, REJECT, args)
    yield step("other bound", closed.replace("⊆ dom(edges)", "⊆ other"), bound,
               REJECT, args + ", other: Set[ℕ]")

    # 第2節から公開証明だけを外す。関数の pre と二つの post は残す。
    spec, marker, _ = files["reach.spec.wh"].partition("proof closureValue(")
    body, impl, _ = files["reach.wh"].partition("impl proof closureValue(")
    assert marker and impl and spec.count("    post ") == 2 and closed in spec
    function = {**files, "reach.spec.wh": spec, "reach.wh": body}
    yield Case("closure", function, ACCEPT, "reach.wh")
    yield Case("no edge bound", {**function, "reach.spec.wh": spec.replace("    pre " + closed, "")},
               REJECT, "reach.wh")
    loose = {name: data.replace("roots: Set[dom(edges)]", "roots: Set[ℕ]")
             for name, data in function.items()}
    yield Case("no root bound", loose, REJECT, "reach.wh")


def verdict(result):
    lines = result.stdout.splitlines()
    if result.returncode == 0 and lines and lines[0] == ACCEPT:
        if all(line.startswith("proof ") for line in lines[1:]):
            return ACCEPT
        return "checks remain"
    if result.returncode == 1 and len(lines) == 1 and lines[0].startswith(REJECT + " "):
        return REJECT
    return "unexpected"


def run(wheel, baseline=None):
    errors = 0
    cases = [*premises(), *provider(), *reach()]
    for case in cases:
        result = invoke(wheel, case.files, case.root)
        got = verdict(result)
        if baseline:
            old = verdict(invoke(baseline, case.files, case.root))
            print(f"{case.name}: {old} → {got}")
        if got != case.expected or (case.failure and not result.stdout.startswith(REJECT + " " + case.failure + " ")):
            errors += 1
            print(case.name, "expected", case.expected, "got", result.returncode,
                  result.stdout.strip(), result.stderr.strip())
    print(f"{len(cases)} cases, {errors} differences")
    # 未解決の診断は別枠。未対応や実行時検査の残存を、証明の成功に数えない。
    files, _ = sources()
    other = {
        "sets.spec.wh": files["sets.spec.wh"],
        "probe.spec.wh": "fn one(u: Set[ℕ]): Set[u]",
        "probe.wh": "use sets\nimpl fn one(u: Set[ℕ]): Set[u] { sets.least(u, s ↦ u ∖ s) }",
    }
    for name, data, root in (("decreasing", other, "probe.wh"), ("closureValue", files, "reach.wh")):
        result = invoke(wheel, data, root)
        print(name, result.returncode, result.stdout.strip(), result.stderr.strip())
        if name == "decreasing" and verdict(result) == ACCEPT:
            raise SystemExit("a decreasing rule passed without any check")
    if errors:
        raise SystemExit(1)


def build(seed, package, target):
    c = subprocess.run([seed, "emit", package], stdout=subprocess.PIPE, check=True, timeout=180)
    subprocess.run(["clang", "-std=c23", "-O0", "-DWHEEL_HOST", "-I" + str(package),
                    "-x", "c", "-", "-o", target], input=c.stdout + b'\n#include "host.c"\n',
                   check=True, timeout=180)


def snapshot(dest, revision=REVISION):
    package = dest / "wheel1"
    package.mkdir()
    tree = revision + ":wheel/wheel1"
    names = subprocess.check_output(["git", "ls-tree", "--full-tree", "--name-only", tree],
                                    cwd=HERE, text=True)
    for name in names.splitlines():
        if name.endswith((".wh", ".c")):
            data = subprocess.check_output(["git", "show", tree + "/" + name], cwd=HERE)
            (package / name).write_bytes(data)
    return package


def compare(seed):
    with TemporaryDirectory() as folder:
        dest = Path(folder)
        package = snapshot(dest)
        build(seed, package, dest / "base")
        subprocess.run(["git", "apply", HERE / "premises.patch"], cwd=package, check=True)
        build(seed, package, dest / "trial")
        run(dest / "trial", dest / "base")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--wheel", type=Path, default=HERE.parents[2] / "tmp/wheel/wheel")
    parser.add_argument("--trial", action="store_true", help="指定の処理系で元の版と試作をビルドして比較する")
    args = parser.parse_args()
    (compare if args.trial else run)(args.wheel.resolve())
