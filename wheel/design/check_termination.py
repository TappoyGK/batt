"""第13章の停止の規則。本文の決まった形から呼び出しごとの大きさを取り出す。"""

import argparse
from collections import Counter
from itertools import combinations, permutations, product
from pathlib import Path
import re
import subprocess
import tempfile

from check_arithmetic import negate, sub, witness as counterexample
from check_names import EXAMPLES, provide, public
from check_notation import BLOCK
from check_review import document
from contracts import size_claims, verified_sizes
from names import Scope


def size_names(header):
    """仕様06の宣言の形と、宣言を変えたときの候補だけを比較する。"""
    scope = Scope(public({"m.spec.wh": header}), "m.spec.wh")
    sizes = {"Seq": set(), "Set": set()}
    for claim in size_claims(scope):
        sizes[claim.kind].add(claim.function)
    return sizes


SIZE_HEADER, = (s for s in BLOCK.findall(document("spec/06-operations")) if s.startswith("fn ") and "\nproof " in s)
SYNTAX = {f: EXAMPLES / "compiler" / f for f in ("syntax.spec.wh", "syntax.wh")}
LENGTHS = {c.function for c in verified_sizes(provide(SYNTAX), "syntax.spec.wh").claims if c.kind == "Seq"}


def shorter_functions(chapter, lengths=LENGTHS):
    """この例で検査済みとする、非空の列を一つ短くする公開宣言を読む。"""
    matches = re.findall(
        r"^fn (\w+)\[T\]\(xs: Seq\[T\]\): Seq\[T\]\n"
        r"    pre (\w+)\(xs\) > 0\n    failed ⇔ false\n"
        r"    post \2\(result\) = \2\(xs\) − 1$", chapter, re.M)
    return {fn for fn, size in matches if size in lengths}


def relation(expr, *, nonempty=(), shorter=(), members=(), rests=None):
    """(どの仮引数から来たか, 必ず減るか)。None は比較の根拠なし。"""
    if expr.isidentifier():
        if rests and expr in rests:
            return rests[expr], True
        return expr, False
    if match := re.fullmatch(r"(\w+)\((\w+)\)", expr):
        fn, seq = match.groups()
        return (seq, True) if fn in shorter and seq in nonempty else None
    if match := re.fullmatch(r"(\w+) ∖ \{(\w+)\}", expr):
        keys, key = match.groups()
        return keys, (key, keys) in members
    return None


def remaining(chosen, calls):
    """対応がなければ None。増えないことを示したら、必ず減る辺だけを除く。"""
    weak = []
    for caller, callee, args in calls:
        origins = []
        strict = False
        for param in chosen[callee]:
            fact = args.get(param)
            if fact is None:
                return None
            origin, smaller = fact
            origins.append(origin)
            strict |= smaller
        # 同じ元の引数を二度使うと和の上限が崩れる。
        if Counter(origins) != Counter(chosen[caller]):
            return None
        if not strict:
            weak.append((caller, callee, args))
    return weak


def cycles(calls):
    """小さい照合例の推移閉包から、相互に到達できる組の内部だけを取り出す。"""
    reach = {(a, b) for a, b, _ in calls}
    nodes = {a for a, _ in reach}
    for k in nodes:
        reach |= {(a, b) for a, v in reach if v == k for w, b in reach if w == k}
    cyclic = {a for a in nodes if (a, a) in reach}
    while cyclic:
        a = next(iter(cyclic))
        group = {b for b in cyclic if (a, b) in reach and (b, a) in reach}
        cyclic -= group
        yield group, [e for e in calls if e[0] in group and e[1] in group]


def witness(params, calls, *, needed=(), known=(), bounds=None, positions=None, heights=None):
    """再帰する一組の関数を受け取る。検査済みの外側の停止条件だけを仮定する。"""
    if not set(needed) <= set(known):
        return None

    def measures(fn, width):
        # Set[u] の x では、要素数 x と残りの数 (u, x) から一方だけを選ぶ。
        upper = (bounds or {}).get(fn, {})
        for names in combinations(params[fn], width):
            yield from product(*[
                (x, (upper[x], x)) if x in upper else
                (x, ("height", x)) if x in (heights or {}).get(fn, ()) else
                (x, *(("remaining", xs, x) for xs in (positions or {}).get(fn, {}).get(x, ())))
                for x in names])

    # 一つの和で示せるときはその証拠を優先する。循環の残る選択を後から試す。
    retry = []
    for width in range(1, min(map(len, params.values())) + 1):
        choices = [measures(fn, width) for fn in params]
        for selected in product(*choices):
            chosen = dict(zip(params, selected))
            weak = remaining(chosen, calls)
            if weak is None:
                continue
            groups = list(cycles(weak))
            if not groups:
                return chosen
            if len(weak) < len(calls):
                retry.append((chosen, groups))
    for chosen, groups in retry:
        if all(witness({f: params[f] for f in group}, edges, bounds=bounds,
                       positions=positions, heights=heights) is not None
               for group, edges in groups):
            return chosen
    return None


def entails(rows, result):
    """整数の一次不等式。反例がない場合だけ使う。"""
    return counterexample([*rows, negate(result)]) is None


def integer_relation(name, entry, branch, old, new):
    facts = [*entry, *branch]
    if entails(entry, old) and entails(facts, new) and entails(facts, sub(old, new)):
        return name, entails(facts, negate(sub(new, old)))
    return None


def position_relation(xs, name, facts, length, next_length, i, j):
    # 残りの位置数。現在の添字だけが範囲内ならよい。
    if not all(entails(facts, r) for r in
               (sub(length, next_length), sub(next_length, length), sub(j, i))):
        return None
    strict = all(entails(facts, r) for r in (i, negate(sub(i, length)), negate(sub(i, j))))
    return ("remaining", xs, name), strict


def numbers():
    chapter = document("13-proofs")
    assert "if n = 0 then 0 else down(n − 1)" in chapter
    assert "if i ∉ indices(xs) then i else scan(xs, i + 1)" in chapter
    # (定数, n の係数)。入口で自然数、分岐で n ≠ 0。
    n = (0, 1)
    positive = (-1, 1)
    def down(delta, entry=(n,), branch=(positive,)):
        relation = integer_relation("n", entry, branch, n, (delta, 1))
        return witness({"down": ("n",)}, [("down", "down", {"n": relation})])

    assert down(-1) and down(-2, branch=((-2, 1),))
    assert not down(-2) and not down(-1, branch=()) and not down(-1, entry=())
    assert not down(0) and not down(1)
    # (定数, i, L, 次の列の長さ)。同じ長さは両向きに調べる。
    i, length, other = (0, 1, 0, 0), (0, 0, 1, 0), (0, 0, 0, 1)
    inside = (i, negate(sub(i, length)))
    equal = (sub(length, other), sub(other, length))
    def edge(delta, facts=inside, size=length, source="scan", target="scan", origin="xs"):
        fact = position_relation(origin, "i", facts, length, size, i, (delta, 1, 0, 0))
        return source, target, {("remaining", "xs", "i"): fact}

    def scan(*edges):
        names = {f for e in edges for f in e[:2]}
        return witness({f: ("xs", "ys", "i") for f in names}, edges,
                       positions={f: {"i": ("xs", "ys")} for f in names})

    assert scan(edge(1)) and scan(edge(7)) and scan(edge(1, inside + equal, other))
    assert not scan(edge(1, size=other)) and not scan(edge(1, size=(1, 0, 1, 0)))
    assert not scan(edge(1, facts=(i,))) and not scan(edge(0)) and not scan(edge(-1))
    assert not scan(edge(1), edge(0)) and not scan(edge(1, origin="ys"))
    assert scan(edge(0, target="step"), edge(1, source="step"))
    assert not scan(edge(0, target="step"), edge(0, source="step"))
    print("termination: natural descent, remaining positions, guards and mutual calls")


def compare(compiler):
    """同じ下書きから本体を取り、作者による帰納の手順を一つも置かない。"""
    example, = (x for x in BLOCK.findall(document("13-proofs")) if x.startswith("fn down("))
    functions = example.strip().split("\n\n")
    assert len(functions) == 2
    cases = []
    for source, args, variant in zip(functions, ("n", "xs, i"), ("down(n)", "scan(xs ++ [1], i + 1)")):
        signature, body = source.split("\n≔\n")
        name, params = re.match(r"fn (\w+)\((.*)\): ℕ", signature).groups()
        decl = f"{signature}\nproof stops({params})\n    post {name}({args})↓\n"
        for expected, expr in [(0, body), (1, body.split("else ")[0] + "else " + variant)]:
            cases.append((decl, f"impl fn {name}({params}): ℕ ≔ {expr.strip()}\n"
                          f"impl proof stops({params}) {{\n    assert true\n}}\n", expected))
    decl = """record Input { tokens: Seq[ℕ] }
fn scan(t: Input, i: ℕ): ℕ
proof stops(t: Input, i: ℕ)
    post scan(t, i)↓
"""
    scan = "if i ∉ indices(t.tokens) then i else scan(t, i + 1)"
    growing = scan.replace("scan(t,", "scan(t with { tokens ≔ t.tokens ++ [0] },")
    captured = "fn walk(j: ℕ): ℕ ≔ if j ∉ indices(t.tokens) then j else walk(j + 1)\n    walk(i)"
    for expr, expected in ((scan, 0), (growing, 1), (captured, 0)):
        cases.append((decl, f"impl fn scan(t: Input, i: ℕ): ℕ {{\n    {expr}\n}}\n"
                      "impl proof stops(t: Input, i: ℕ) { assert true }\n", expected))
    failed = 0
    for decl, code, expected in cases:
        with tempfile.TemporaryDirectory() as folder:
            d = Path(folder)
            (d / "m.spec.wh").write_text(decl)
            (d / "m.wh").write_text(code)
            result = subprocess.run([compiler, "check", d], capture_output=True, text=True, timeout=10)
            if result.returncode != expected or (expected and "↓" not in result.stderr):
                failed += 1
                print(code, "expected", ("accept", "reject ↓")[expected],
                      "got", result.returncode, (result.stderr or result.stdout).strip())
    print(f"termination: {len(cases) - failed}/{len(cases)} matched, {failed} differences")
    return bool(failed)


def sequences():
    chapter = document("13-proofs")
    source, = re.findall(r"^fn merge\(.*?(?=^\x60{3})", chapter, re.M | re.S)
    assert "if empty(a) then b\n    else if empty(b) then a" in source
    assert "proof mergeStops(a: Seq[ℕ], b: Seq[ℕ])\n    post merge(a, b)↓" in chapter
    args = re.findall(r"\+\+ merge\((.+?), (.+)\)$", source, re.M)
    assert len(args) == 2
    params = {"merge": ("a", "b")}

    shorter = shorter_functions(chapter)
    assert "tail" in shorter
    assert size_names(SIZE_HEADER) == {"Seq": {"len"}, "Set": {"count"}}
    renamed_sizes = size_names(SIZE_HEADER.replace("len", "length").replace("count", "size"))
    assert renamed_sizes == {"Seq": {"length"}, "Set": {"size"}}
    assert size_names(SIZE_HEADER.replace("xs", "items"))["Seq"] == LENGTHS
    assert shorter_functions(chapter.replace("len(", "length("), renamed_sizes["Seq"]) == shorter
    for header in (SIZE_HEADER.replace("    post len(xs)↓\n", ""),
                   SIZE_HEADER.replace("∑(i ∈ indices(xs)) 1", "0"),
                   SIZE_HEADER.replace("∑(i ∈ indices(xs)) 1", "∑(i ∈ indices(xs) | i > 0) 1"),
                   "fn indices[T](xs: Seq[T]): Set[ℕ]\n" + SIZE_HEADER):
        assert not shorter_functions(chapter, size_names(header)["Seq"])
    assert not size_names(SIZE_HEADER.replace("∑(x ∈ s) 1", "∑(x ∈ s) 2"))["Set"]
    print("sizes: public conclusions survive renaming, missing or altered evidence excluded")
    renamed = shorter_functions(chapter.replace("fn tail[", "fn rest["))
    assert relation("rest(a)", nonempty={"a"}, shorter=renamed) == ("a", True)
    unchanged = shorter_functions(chapter.replace("len(result) = len(xs) − 1", "len(result) = len(xs)"))
    assert relation("tail(a)", nonempty={"a"}, shorter=unchanged) is None

    def branch(left, right):
        return ("merge", "merge", {
            name: relation(arg, nonempty={"a", "b"}, shorter=shorter)
            for name, arg in zip(params["merge"], (left, right))
        })

    calls = [branch(*pair) for pair in args]
    assert witness(params, calls) == params
    assert witness(params, calls[::-1]) == params
    assert witness(params, calls + [branch("a", "b")]) is None
    assert witness(params, [branch("tail(b)", "a")]) == params
    assert relation("tail(a)", shorter=shorter) is None
    # 選ばなかった引数は増えてもよい。式の評価自体は停止するとする。
    assert witness(params, [branch("tail(a)", "b ++ [0]")]) == {"merge": ("a",)}
    assert witness(params, [branch("a ++ [0]", "b")]) is None

    # どちらの枝でも片方を短くするが、他方を元の長さまで戻せる。
    assert witness(params, [branch("tail(a)", "a"), branch("b", "tail(b)")]) is None

    def reset(a, b):
        return (a - 1, a) if a > b else (b, b - 1)

    assert reset(2, 1) == (1, 2) and reset(1, 2) == (2, 1)

    # 入力の値や比較の結果に依存せず、全分岐で短くなるかを照合する。
    checked = 0
    for a, b in product(range(7), repeat=2):
        if a and b:
            for pair in args:
                size = {"a": a, "b": b, "tail(a)": a - 1, "tail(b)": b - 1}
                assert sum(size[x] for x in pair) == a + b - 1
                checked += 1
    assert checked == 72
    print("merge: both arguments needed, 72 transitions, reset cycle excluded")


def callbacks():
    source = document("12-laws")
    binder, keys, arg, state, key = re.search(
        r"else ⋃\((\w+) ∈ (\w+)\)\n +outcomes\((.+?), step\((\w+), (\w+)\), step\)",
        source).groups()
    assert state == "start" and key == binder and keys == "keys"
    assert "pre ∀s ∈ S. ∀k ∈ keys. step(s, k)↓" in source.split("fn outcomes[", 1)[1].split("≔", 1)[0]

    def outcomes(members, stops):
        call = ("outcomes", "outcomes", {keys: relation(arg, members=members)})
        return witness({"outcomes": (keys,)}, [call], needed={"step"}, known=stops)

    member = {(binder, keys)}
    assert outcomes(member, {"step"}) == {"outcomes": (keys,)}
    assert outcomes(member, set()) is None
    assert outcomes(set(), {"step"}) is None
    assert outcomes({(binder, "other")}, {"step"}) is None
    assert outcomes({("other", keys)}, {"step"}) is None
    assert {1} - {2} == {1}
    # 所属が未確認の集合差は、増えないことだけを保証する。
    assert relation(arg) == ("keys", False)

    source = document("04-interfaces")
    rest, passed = re.search(
        r"mapAccum\(s, \[a\] \+\+ (\w+), f\) ≔\n +let \(t: S, d: D\) ≔ f\(s, a\)\n"
        r" +let \(u: S, ds: Seq\[D\]\) ≔ mapAccum\(t, (\w+), f\)", source).groups()
    call = ("mapAccum", "mapAccum", {"xs": relation(passed, rests={rest: "xs"})})
    params = {"mapAccum": ("xs",)}
    assert witness(params, [call], needed={"f"}) is None
    assert witness(params, [call], needed={"f"}, known={"f"}) == params
    print("outcomes and mapAccum: membership, residual sequence and callback premises OK")


def nested():
    # b を 42 に戻す辺では a が減る。残る辺だけなら b が毎回減る。
    params = {"f": ("a", "b")}
    step = ("f", "f", {"a": ("a", False), "b": ("b", True)})
    reset = ("f", "f", {"a": ("a", True)})
    assert witness(params, [step, reset]) == {"f": ("a",)}
    assert witness(params, [step, ("f", "f", {"a": ("a", False)})]) is None
    # 子の列を返す枝とその列の一要素に進む枝。列の長さでは親の高さと比べられない。
    params = {"tree": ("t",), "children": ("xs",)}
    height = ("height", "xs")
    calls = [("tree", "children", {height: ("t", True)}),
             ("children", "tree", {"t": (height, True)})]
    assert witness(params, calls) is None
    assert witness(params, calls, heights={"children": ("xs",)}) == {"tree": ("t",), "children": (height,)}
    print("termination: choose again after strict descent, tree through child sequence")


def mutual():
    source = document("13-proofs")
    args = re.search(r"if empty\(xs\) then true else oddCount\(([^\n]+)\)\n.*?"
                     r"^    ¬evenCount\(([^\n]+)\)$", source, re.M | re.S).groups()
    params = {"even": ("xs",), "odd": ("xs",)}
    same = relation("xs")
    shorter = shorter_functions(source)
    calls = [("even", "odd", {"xs": relation(args[0], nonempty={"xs"}, shorter=shorter)}),
             ("odd", "even", {"xs": relation(args[1])})]
    assert witness(params, calls) == params
    assert witness(params, calls + [("even", "odd", {"xs": same})]) is None
    assert witness(params, calls + [("odd", "odd", {"xs": same})]) is None

    # 3 頂点に各 1 引数。辺なし、増えない、必ず減るの三通り。
    # 独立した基準として、単純な循環を直接列挙する。
    nodes = range(3)
    params = {i: ("xs",) for i in nodes}
    edges = tuple(product(nodes, repeat=2))
    cycles = [tuple(zip(path, path[1:] + path[:1])) for n in range(1, 4)
              for path in permutations(nodes, n)]
    checked = proved = 0
    for labels in product(range(3), repeat=len(edges)):
        graph = dict(zip(edges, labels))
        calls = [(a, b, {"xs": ("xs", label == 2)})
                 for (a, b), label in graph.items() if label]
        expected = not any(all(graph[edge] == 1 for edge in cycle) for cycle in cycles)
        assert (witness(params, calls) is not None) == expected
        checked += 1
        proved += expected
    assert (checked, proved) == (19683, 3968)
    print(f"mutual: {checked} call graphs, {proved} with strict descent on every cycle")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Run without -O so that assertions are checked.")
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--compiler", type=Path)
    args = parser.parse_args()
    numbers()
    sequences()
    callbacks()
    nested()
    mutual()
    if args.compiler:
        raise SystemExit(compare(args.compiler.resolve()))
