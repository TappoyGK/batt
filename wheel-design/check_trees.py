"""第4・5・10・13章の Expr。解析結果の比較、走査、再帰の停止条件を照合する。"""

from dataclasses import dataclass
from itertools import product
from typing import Callable
import re

from check_control import Error, lex, parse
from check_inference import Conflict, Var, rejects, solve
from check_notation import BLOCK
from check_review import document
from check_termination import relation, witness


def declarations():
    examples = BLOCK.findall(document("05-control"))
    decl, = (s for s in examples if s.startswith("type Expr ≔"))
    cases = dict(re.findall(r"(\w+)\(([^)]+)\)", decl.splitlines()[0]))
    assert cases == {"Var": "Text", "Literal": "Text", "Binary": "Token, Expr, Expr"}
    # 宣言済みの型名は単一の項。型変数への循環した代入とは区別する。
    t = Var()
    assert solve([(t, "Expr")])[t] == "Expr"
    rejects(Conflict, [(t, ("Set", t))])
    rejects(Conflict, [(t, "Expr"), (t, "Token")])

    fold, = (s for s in examples if s.startswith("record ExprCases["))
    assert set(re.findall(r"^ +(\w+)\(.*?\) ↦", fold, re.M)) == cases.keys()
    pattern, branch = re.search(r"Binary\((.*?)\) ↦\n(.*?)\n    }", fold, re.S).groups()
    fields = zip(pattern.split(", "), cases["Binary"].split(", "), strict=True)
    children = {name: "e" for name, typ in fields if typ == "Expr"}
    args = re.findall(r"foldExpr\((\w+), f\)", branch)
    assert args == ["left", "right"] and set(args) == children.keys()
    assert "f.binary(op, a, b)" in branch and "f.binary(op, b, a)" not in branch
    names, = (s for s in examples if s.startswith("fn names("))
    assert "binary ≔ (op, a, b) ↦ a ++ b" in names
    proof, = (s for s in BLOCK.findall(document("13-proofs")) if s.startswith("proof foldExprStops["))
    needed = set(re.findall(r"f\.(\w+)\(", fold))
    known = set(re.findall(r"f\.(\w+)\([^)]*\)↓", proof))
    assert needed == known == {"variable", "literal", "binary"}

    def stops(pair, premises):
        calls = [("foldExpr", "foldExpr", {"e": relation(arg, rests=children)}) for arg in pair]
        return witness({"foldExpr": ("e",)}, calls, needed=needed, known=premises) is not None

    for pair in product(["e", *children], repeat=2):
        assert stops(pair, known) == ("e" not in pair)
    for name in known:
        assert not stops(args, known - {name})
    print("foldExpr: case fields, 9 recursive argument pairs, 3 missing callback premises OK")


# 第5章の既存モデルの木を使う。トークンの位置は省略されている。
def fold(e, variable, literal, binary):
    if e[0] == "Name":
        return variable(e[1])
    if e[0] == "Num":
        return literal(e[1])
    a = fold(e[1], variable, literal, binary)
    b = fold(e[2], variable, literal, binary)
    return binary(e[0], a, b)


def collect(tree):
    """names に特化し、未処理の右の子を保持して左から順に出力する。"""
    pending, out = [tree], []
    while pending:
        node = pending.pop()
        if node[0] == "Name":
            out.append(node[1])
        elif node[0] != "Num":
            pending.extend((node[2], node[1]))
    return out


NAMES = (lambda x: [x], lambda s: [], lambda op, a, b: a + b)
COUNT = (lambda x: 1, lambda s: 0, lambda op, a, b: a + b)


def traversals():
    total = parsed = 0
    for size in range(6):
        for chars in product("a1+-*() @", repeat=size):
            tokens = lex("".join(chars))
            total += 1
            if isinstance(tokens, Error):
                continue
            tree = parse(tokens)
            if isinstance(tree, Error):
                continue
            expected = [s for kind, s, _ in tokens if kind == "Name"]
            assert fold(tree, *NAMES) == collect(tree) == expected
            assert fold(tree, *COUNT) == len(expected)
            parsed += 1
    assert (total, parsed) == (66430, 741)
    tree = parse(lex("x + x * y"))
    assert fold(tree, *NAMES) == collect(tree) == ["x", "x", "y"]
    assert fold(tree, *NAMES[:2], lambda op, a, b: b + a) == ["y", "x", "x"]
    # 左の子だけを二度使うと高さは減るが結果は誤る。
    left_twice = (tree[0], tree[1], tree[1])
    assert fold(left_twice, *NAMES) == collect(left_twice) == ["x", "x"]
    assert fold(tree, *NAMES) != fold(left_twice, *NAMES)
    n = 20000
    deep = parse(lex("x" + "-y" * n))
    assert collect(deep) == ["x"] + ["y"] * n
    print(f"names: {parsed}/{total} parsed, order and duplicates OK, {n} subtractions iterative")


@dataclass(frozen=True, eq=False)
class Analysis:
    cases: tuple
    size: Callable


@dataclass(frozen=True, eq=False)
class Report:
    display: Callable
    same: Callable


def agrees(analysis, x, y):
    return fold(x, *analysis.cases) == fold(y, *analysis.cases)


def report(analysis):
    return Report(lambda e: analysis.size(fold(e, *analysis.cases)),
                  lambda x, y: agrees(analysis, x, y))


def comparisons():
    # 葉は x, y, 1。子の順序と重複を残し、二項式の深さを 2 までにする。
    leaves = [parse(lex(s)) for s in ("x", "y", "1")]
    trees = leaves
    for _ in range(2):
        trees = leaves + [("+", a, b) for a, b in product(trees, repeat=2)]
    assert len(set(trees)) == 147
    by_count = report(Analysis(COUNT, lambda n: n))
    by_names = report(Analysis(NAMES, len))
    expected = {tree: collect(tree) for tree in trees}
    for e in trees:
        assert by_count.display(e) == by_names.display(e) == len(expected[e])
    different = 0
    for x, y in product(trees, repeat=2):
        equal_count = len(expected[x]) == len(expected[y])
        equal_names = expected[x] == expected[y]
        assert by_count.same(x, y) == equal_count
        assert by_names.same(x, y) == equal_names
        different += equal_count != equal_names
    x, y = parse(lex("x + x")), parse(lex("x + y"))
    assert by_count.same(x, y) and not by_names.same(x, y)
    assert by_names.display(x) == by_names.display(y) == 2
    assert different == 4622
    print("reports:", len(trees), "trees,", len(trees) ** 2, "pairs,", different, "disagreements")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Run without -O so that assertions are checked.")
    declarations()
    traversals()
    comparisons()
