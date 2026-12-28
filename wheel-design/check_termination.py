"""第13章の停止の規則。本文の決まった形から呼び出しごとの大きさを取り出す。"""

from collections import Counter
from graphlib import CycleError, TopologicalSorter
from itertools import combinations, permutations, product
import re

from check_names import public
from check_notation import BLOCK
from check_review import document
from names import Scope


def size_names(header):
    """仕様06の形の公開証明に限る。証明の提供側は検査済みとする。"""
    scope = Scope(public({"m.spec.wh": header}), "m.spec.wh")
    sizes = {"Seq": set(), "Set": set()}
    arg = ("local", 0)
    domains = {"Seq": ("call", "indices", arg), "Set": arg}
    for d in scope.unit.declarations:
        if d.kind != "proof":
            continue
        sig, local = scope.routine(d)
        if sig.effects or sig.requirements != (False,):
            continue
        match sig.values:
            case (("apply", kind, ("generic", 0)),) if kind in domains:
                domain = domains[kind]
            case _:
                continue
        # 同名の indices を定義すると、総和の範囲は組み込みと別の参照になる。
        clauses = tuple((tag, scope.term(expr, local)) for tag, expr in d.contracts)
        for fn in scope.unit.declarations:
            if fn.kind != "fn":
                continue
            call = ("call", ("value", scope.module, fn.name), arg)
            if clauses == (("post", ("↓", call)), ("post", ("=", call, ("∑", domain, "1")))):
                sizes[kind].add(fn.name)
    return sizes


SIZE_HEADER, = (s for s in BLOCK.findall(document("spec/06-operations")) if s.startswith("fn ") and "\nproof " in s)
LENGTHS = size_names(SIZE_HEADER)["Seq"]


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


def decreases(chosen, calls):
    """必ず減る辺を除いた図に循環が残らないかを調べる。"""
    weak = TopologicalSorter()
    for caller, callee, args in calls:
        origins = []
        strict = False
        for param in chosen[callee]:
            fact = args.get(param)
            if fact is None:
                return False
            origin, smaller = fact
            origins.append(origin)
            strict |= smaller
        # 同じ元の引数を二度使うと和の上限が崩れる。
        if Counter(origins) != Counter(chosen[caller]):
            return False
        if not strict:
            weak.add(callee, caller)
    try:
        weak.prepare()
    except CycleError:
        return False
    return True


def witness(params, calls, *, needed=(), known=(), bounds=None):
    """再帰する一組の関数を受け取る。検査済みの外側の停止条件だけを仮定する。"""
    if not set(needed) <= set(known):
        return None

    def measures(fn, width):
        # Set[u] の x では、要素数 x と残りの数 (u, x) から一方だけを選ぶ。
        upper = (bounds or {}).get(fn, {})
        for names in combinations(params[fn], width):
            yield from product(*[(x, (upper[x], x)) if x in upper else (x,) for x in names])

    # 一対一の対応を求めるので、組の中で選ぶ引数の個数は共通。
    for width in range(1, min(map(len, params.values())) + 1):
        choices = [measures(fn, width) for fn in params]
        for selected in product(*choices):
            chosen = dict(zip(params, selected))
            if decreases(chosen, calls):
                return chosen
    return None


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
    sequences()
    callbacks()
    mutual()
