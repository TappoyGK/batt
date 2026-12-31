"""通常関数版 least の提供者と利用者を一緒に検査し、到達集合を実行して照合する。"""
import argparse
from pathlib import Path
import re
import subprocess
from tempfile import TemporaryDirectory

from check_premises import HERE, build, snapshot
from check_reach import sources
from check_fixed_points import graphs, reference, subsets
from probe_control import invoke


def example():
    files, _ = sources()
    text = (HERE / "control-checks.md").read_text(encoding="utf-8")
    provider = dict(re.findall(r"^### 試作の (sets(?:\.spec)?\.wh)\n\n\x60{3}wheel\n(.*?)^\x60{3}$",
                               text, re.M | re.S))
    assert provider["sets.spec.wh"] == files["sets.spec.wh"]
    return provider, {k: v for k, v in files.items() if k.startswith("reach.")}


def check(wheel, files, status="accept", *, proofs=(), residual=(), location=None, clause="↓"):
    r = invoke(wheel, files)
    lines = r.stdout.splitlines()
    assert lines, (r.returncode, r.stderr)
    if status == "accept":
        assert r.returncode == 0 and lines[0] == status, (r.stdout, r.stderr)
        assert sorted(x.split()[1] for x in lines[1:] if x.startswith("proof ")) == sorted(proofs)
        kept = [x for x in lines[1:] if not x.startswith("proof ")]
        assert len(kept) == len(residual) and all(line.startswith(prefix) for line, prefix in zip(kept, residual)), kept
    else:
        assert r.returncode == 1 and lines[0].startswith("reject " + status + " "), (r.stdout, r.stderr)
        if location:
            assert lines[0].split()[2] == location, (r.stdout, r.stderr)
        if status == "contract":
            assert f"contract: {clause}" in r.stderr, r.stderr
    return lines


def provider_checks(wheel, provider, reach):
    check(wheel, provider, proofs=["sets.leastStops"])
    check(wheel, {**provider, **reach}, proofs=["reach.closureValue", "sets.leastStops"])
    client = {**sources()[0], **provider}
    proofs = ["reach.closureValue", "sets.leastStops"]
    check(wheel, client, proofs=proofs)
    # 到着点が辺の先にあるという前提を外すと、所属検査を消せない。
    edge = " ∧ calls[i].to ∈ edges[calls[i].from]"
    header = client["client.spec.wh"]
    assert header.count(edge) == 1
    check(wheel, {**client, "client.spec.wh": header.replace(edge, "")},
          proofs=proofs, residual=["check client.rounds argument "])
    renamed = {name: s.replace("least", "smallest").replace("advance", "grow") for name, s in provider.items()}
    check(wheel, renamed, proofs=["sets.smallestStops"])
    body = provider["sets.wh"]
    more = "advance(u, rule, y)"
    mutations = [
        ("advance(u, rule, ∅)", "advance(u, rule, u)", "unproven"),
        (more, "advance(u, rule, x)", "contract"),
        ("if y = x then x else ", "", "contract"),
        (more, "y", "unproven"),
        ("then x", "then u", "unproven"),
        ("≔ rule(x)", "≔ x", "unproven"),
        ("    pre x ⊆ rule(x)\n", "", "contract"),
        ("    pre ∀c ⊆ u. rule(c) ⊆ c ⇒ x ⊆ c\n", "", "unproven"),
        ("rule(c) ⊆ c ⇒ x ⊆ c", "c ⊆ rule(c) ⇒ x ⊆ c", "unproven"),
        ("    pre ∀s ⊆ u. rule(s)↓\n", "", "unproven"),
        ("    pre ∀s, t ⊆ u. s ⊆ t ⇒ rule(s) ⊆ rule(t)\n", "", "unproven"),
    ]
    for before, after, status in mutations:
        assert body.count(before) == 1
        check(wheel, {**provider, "sets.wh": body.replace(before, after)}, status)
    # 証明を外すと「戻った場合」の契約だけになる。
    raw = {k: v.split("proof " if k.endswith(".spec.wh") else "impl proof ")[0]
           for k, v in {**provider, **reach}.items()}
    check(wheel, {**raw, "sets.wh": raw["sets.wh"].replace(more, "advance(u, rule, x)")})
    early = {**raw, "sets.wh": raw["sets.wh"].replace(more, "y")}
    check(wheel, early, residual=["contract sets.advance post "])
    print(f"provider: both proofs, renaming, {len(mutations)} rejected changes, 2 controls without proofs")
    return early


def subset_checks(wheel, provider):
    # 同じ呼び出しを第5節の試作では実行時検査つきで受理した。
    call = {**provider,
            "demo.spec.wh": "fn one(u: Set[ℕ]): Set[u]",
            "demo.wh": "use sets\nimpl fn one(u: Set[ℕ]): Set[u] { sets.least(u, s ↦ u ∖ s) }"}
    check(wheel, call, "unproven", location="demo.wh")
    sig = "fn test(u: Set[ℤ]): Bool"
    def caller(condition, *, header=sig, argument="u", pre=""):
        return {"demo.spec.wh": header + pre,
                "demo.wh": f"impl {header} {{ takeIt({argument}) }}\nfn takeIt(u: Set[ℤ]): Bool\n    pre {condition}\n{{ true }}"}

    check(wheel, caller("∀s ⊆ u. s ⊆ u"))
    check(wheel, caller("∀s ⊆ u. s = u"), "unproven")
    check(wheel, caller("∀t ∈ u. ∀s ⊆ u. t ∈ s"), "unproven")
    positive = "∀x ∈ u. x > 0"
    mixed = f"(∀s ⊆ u. s ⊆ u) ∧ ({positive})"
    for condition in (positive, mixed):
        lines = check(wheel, caller(condition), "contract", clause="pre", location="demo.wh")
        witness, = (int(m[1]) for line in lines if (m := re.fullmatch(r"given u value \{(-?[0-9]+)\}", line)))
        assert witness <= 0, lines
    # 同じ条件でも {0} を渡せない場合と、どの集合が届くか分からない場合を分ける。
    check(wheel, caller(mixed, pre=f"\n    pre {positive}"))
    check(wheel, caller(mixed, header="fn test(read: fn(): Set[ℤ]): Bool", argument="read()"),
          residual=["contract demo.test pre "])
    check(wheel, {"demo.spec.wh": sig, "demo.wh": f"impl {sig} {{ ∀s ⊆ u. s = u }}"})
    print("subsets: nonpositive singleton rejected, positive input proven, unknown result checked, explicit quantifier allowed")


def drive_diagnostics(wheel, provider):
    """第9章の実装を別に観察する。未対応は成功例に数えない。"""
    def block(chapter, prefix):
        text = (HERE.parent / chapter).read_text(encoding="utf-8")
        return next(s for s in re.findall(r"^`{3}wheel\n(.*?)^`{3}$", text, re.M | re.S)
                    if s.startswith(prefix))

    drive = block("05-control.md", "type Step[S, R]")
    least = block("09-fixed-points.md", "impl fn least[T]")
    proof = "impl proof " + provider["sets.wh"].split("impl proof ")[1]
    inferred = least.replace("drive(∅, (known: Set[u]) ↦", "let empty: Set[u] ≔ ∅\n    drive(empty, known ↦")
    assert inferred != least
    for name, body in (("original", least), ("inferred", inferred)):
        r = invoke(wheel, {**provider, "sets.wh": "\n".join((body, drive, proof))})
        print("drive", name, r.returncode, r.stdout.strip(), r.stderr.strip())


def compile_program(wheel, files, folder, mode):
    with TemporaryDirectory() as package:
        for name, source in files.items():
            (Path(package) / name).write_text(source, encoding="utf-8")
        r = subprocess.run([wheel, "emit", *mode, package], text=True, capture_output=True, timeout=60)
        assert r.returncode == 0, (r.stdout[:160], r.stderr)
    # 実行時の共通部分には wh_subsets の定義が一つある。呼び出しは一つも許さない。
    assert not any("wh_subsets(" in line and "static size_t wh_subsets(" not in line
                   for line in r.stdout.splitlines())
    binary = folder / "closure"
    subprocess.run(["clang", "-std=c23", "-O0", "-x", "c", "-", "-o", binary],
                   input=r.stdout, text=True, check=True, timeout=60)
    return binary


def execute(binary, graph, roots):
    def literal(xs):
        return "{" + ", ".join(map(str, sorted(xs))) + "}"

    edges = "{" + ", ".join(f"{x} ↦ {literal(row)}" for x, row in graph.items()) + "}"
    return subprocess.run([binary, "reach.closure", edges, literal(roots)], capture_output=True,
                          text=True, timeout=5)


def expect(binary, graph, roots, expected):
    r = execute(binary, graph, roots)
    m = re.fullmatch(r"ret \{([0-9, ]*)\}\n", r.stdout)
    assert r.returncode == 0 and m, (r.args, r.returncode, r.stdout, r.stderr)
    actual = [int(s) for s in m[1].split(",")] if m[1] else []
    assert sorted(actual) == sorted(expected), (r.args, actual, expected)


def run(wheel, folder):
    provider, reach = example()
    early = provider_checks(wheel, provider, reach)
    subset_checks(wheel, provider)
    drive_diagnostics(wheel, provider)
    for mode in ([], ["--direct"]):
        binary = compile_program(wheel, {**provider, **reach}, folder, mode)
        count = 0
        for n in range(3):
            nodes = frozenset(range(n))
            for graph in graphs(tuple(range(n))):
                for roots in subsets(nodes):
                    # 独立に、閉じた集合をすべて求めて共通部分を取る。
                    expected = reference(nodes, lambda s: roots.union(*(graph[x] for x in s)))
                    expect(binary, graph, roots, expected)
                    count += 1
        # 64要素だと実行時の wh_subsets は停止する。二つの独立な閉路を作る。
        cycles = {x: {(x + 2) % 64} for x in range(64)}
        expect(binary, cycles, set(), set())
        expect(binary, cycles, {0}, set(range(0, 64, 2)))
        expect(binary, cycles, {0, 1}, set(range(64)))
        # 到達しない行の違反も入口で検出する。
        invalid = execute(binary, {0: {0}, 1: {2}}, {0})
        assert invalid.returncode == 4 and "no public function takes" in invalid.stderr
        bad = compile_program(wheel, early, folder, mode)
        expect(bad, {0: {0}}, {0}, {0})
        broken = execute(bad, {0: {1}, 1: {1}}, {0})
        assert broken.returncode == 1 and broken.stdout.startswith("violation post sets.wh "), broken
        print("emit", *mode, f"{count} small inputs, 3 cycle tests, 1 invalid input, 2 early return tests")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--wheel", type=Path, default=HERE.parents[2] / "tmp/wheel/wheel")
    parser.add_argument("--trial", action="store_true", help="一時コピーに第5、6節の差分を適用してビルドする")
    args = parser.parse_args()
    with TemporaryDirectory() as directory:
        dest = Path(directory)
        compiler = args.wheel.resolve()
        if args.trial:
            package = snapshot(dest)
            for patch in ("premises.patch", "least.patch"):
                subprocess.run(["git", "apply", HERE / patch], cwd=package, check=True)
            build(compiler, package, dest / "trial")
            compiler = dest / "trial"
        run(compiler, dest)
