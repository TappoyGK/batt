"""仕様08の証明例と仕様10の関数引数を検査する。--compiler で wheel1 の判定も照合する。"""
import argparse
from fractions import Fraction
from pathlib import Path
import subprocess
import sys
from tempfile import TemporaryDirectory

from check_expressions import parse
from check_names import provide
from check_notation import BLOCK, ROOT
from check_review import document


def block(prefix, chapter="13-proofs"):
    source, = (s for s in BLOCK.findall(document(chapter)) if s.startswith(prefix))
    return source


def polynomial(expr):
    """数値の式だけを受け取り、単項式を変数の順序付きの組で表す。"""
    if isinstance(expr, str):
        return {(): Fraction(expr)} if expr[0].isdigit() else {(expr,): 1}
    if len(expr) == 2 and expr[0] == "−":
        return {m: -v for m, v in polynomial(expr[1]).items()}
    op, x, y = expr
    a, b = polynomial(x), polynomial(y)
    if op in ("+", "−"):
        sign = 1 if op == "+" else -1
        return {m: a.get(m, 0) + sign * b.get(m, 0) for m in a.keys() | b.keys()}
    if op == "÷":
        assert b.keys() == {()} and b[()] != 0
        return {m: v / b[()] for m, v in a.items()}
    assert op == "×"
    result = {}
    for m, x in a.items():
        for n, y in b.items():
            key = tuple(sorted(m + n))
            result[key] = result.get(key, 0) + x * y
    return result


def identity(claim):
    op, left, right = parse(claim)
    assert op == "="
    return not any(polynomial(("−", left, right)).values())


def cases():
    yield "15 countdown", block("fn countDown("), True
    yield "15 cycle", block("fn countDown(").replace("a − 1, 42", "a, 42"), False
    yield "15 tree", """type Tree ≔ Leaf | Node(Seq[Tree])
fn visit(t: Tree): ℕ
≔ match t {
    Leaf ↦ 1
    Node(xs) ↦ children(xs)
}
fn children(xs: Seq[Tree]): ℕ
≔ if 0 ∈ indices(xs) then visit(xs[0]) else 0
proof stops(t: Tree)
    post visit(t)↓
{ auto }
""", True
    for op, join in (("∑", "+"), ("∏", "×")):
        def proof(pre, goal):
            return f"proof parts(s: Set[ℤ], u: Set[ℤ])\n{pre}    post {goal}\n{{ auto }}\n"

        def total(domain):
            return f"({op}(i ∈ {domain}) i)"

        union = f"{total('(s ∪ u)')} = {total('s')} {join} {total('u')}"
        split = f"{total('s')} = {total('s | i > 1')} {join} {total('s | ¬(i > 1)')}"
        yield f"16 {op} disjoint", proof("    pre s ∩ u = ∅\n", union), True
        yield f"16 {op} overlap", proof("", union), False
        yield f"16 {op} filter", proof("", split), True
    for name, goal, valid in (
        ("expanded", "n × (n + 1) = n × n + n", True),
        ("four terms", "(n + x + y + z) × n = n × n + n × x + n × y + n × z", True),
        ("rational", "(x + y) × (x − y) = x × x − y × y", True),
        ("false", "(n + 1) × (n + 1) = n × n + 1", False),
    ):
        assert identity(goal) == valid
        ty = "ℚ" if name == "rational" else "ℤ"
        yield "18 " + name, f"proof p(n: {ty}, x: {ty}, y: {ty}, z: {ty})\n    post {goal}\n{{ auto }}", valid
    even = block("proof evenNext(", "spec/08-contracts")
    yield "18 witness", even, True
    yield "18 wrong witness", even.replace("≔ k + 1", "≔ k"), False
    yield "18 no premise", even.replace("    pre ∃k ∈ ℕ. n = k + k\n", ""), False
    reverse = block("fn reverse(")
    yield "19 append", reverse, True
    for size in (8, 9):
        items = list(range(size))
        literal = f"reverse({items}) = {items[::-1]}"
        yield f"19 literal {size}", reverse.replace("reverse(xs ++ [x]) = [x] ++ reverse(xs)", literal), True
    yield "19 false", reverse.replace("[x] ++ reverse(xs)", "reverse(xs) ++ [x]"), False


def check_search(compiler, folder):
    search = ROOT.parent / "wheel1/search.py"
    failures = 0
    for label, contract in (("restricted", " post result > x"), ("plain", "")):
        source = f"fn f(g: fn(x: ℤ): ℤ{contract}, x: ℤ): ℤ\n    post result > x + 1\n≔ g(x)\n"
        (folder / "m.wh").write_text(source)
        result = subprocess.run([sys.executable, "-B", search, "--inputs", "100", compiler, "m.f", folder],
                                text=True, capture_output=True, timeout=30)
        assumed = any(line.startswith("assumed ") for line in result.stdout.splitlines())
        status = result.stdout.partition(" ")[0]
        if (status != ("conditional" if assumed else "counterexample") or
                (not contract and assumed) or "call fn" not in result.stdout):
            print("17", label, "assumed", assumed, "got", (result.stdout or result.stderr)[:240])
            failures += 1
    return failures


def compare(compiler, examples):
    failed = 0
    with TemporaryDirectory() as name:
        folder = Path(name)
        (folder / "m.spec.wh").write_text("")
        for label, source, expected in examples:
            (folder / "m.wh").write_text(source)
            result = subprocess.run([compiler, "check", folder], text=True, capture_output=True, timeout=15)
            if expected:
                matches = result.returncode == 0 and result.stdout.startswith("accept\n")
            else:
                # 構文エラーや未対応を、誤った証明を退けた成功と数えない。
                matches = result.returncode == 1 and result.stdout.startswith(("reject unproven ", "reject contract "))
            if not matches:
                print(label, "expected", "accept" if expected else "reject proof",
                      "got", (result.stdout or result.stderr).splitlines()[:1])
                failed += 1
        failed += check_search(compiler, folder)
    print(f"wheel1: {len(examples) + 2} cases, {failed} differences")
    return bool(failed)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--compiler", type=Path)
    args = parser.parse_args()
    for line in block("proof expand(").splitlines():
        if line.startswith("    post "):
            assert identity(line.strip().removeprefix("post "))
    assert identity("(x + x) ÷ 2 = x")
    assert identity("−(x × 0.25) = (−x) ÷ 4")
    examples = list(cases())
    for _, source, _ in examples:
        provide({"m.spec.wh": "", "m.wh": source})
    print(f"design: {len(examples)} proof examples parsed and resolved, polynomial identities checked")
    if args.compiler:
        raise SystemExit(compare(args.compiler.resolve(), examples))
