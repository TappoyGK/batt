"""公開宣言と利用側の式から、第9章の探索と循環判定を選べる範囲を調べる。"""
import argparse
from pathlib import Path
import re
import sys

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent))

from check_fixed_points import graphs, reachable, subsets
from check_frontier import KNOWN, Rows, run, split
from check_names import public
from check_review import document
from contracts import resolved
from names import Signature


def sources():
    text = (HERE / "control-checks.md").read_text(encoding="utf-8")
    files = dict(re.findall(r"^### (\S+\.wh)\n\n\x60{3}wheel\n(.*?)^\x60{3}$", text, re.M | re.S))
    header, = re.findall(r"^\x60{3}wheel\n(fn least\[.*?)^\x60{3}$", document("09-fixed-points"), re.M | re.S)
    old = "post rule(least(u, rule)) = least(u, rule)"
    new = "post least(u, rule) = rule(least(u, rule))"
    assert old in header or new in header
    return {**files, "sets.spec.wh": header.replace(old, new)}, header.replace(new, old)


# 名前解決済みの木で照合する。束縛は導入順に番号で参照する。
A, B, C, D = (("local", i) for i in range(4))
PURE = ("limit", frozenset())
NORMAL = ("failed", "false")
DOMAIN = ("call", "dom", A)
CLOSED = ("pre", ("∀", "∈", 1, DOMAIN, ("⊆", ("index", A, C), DOMAIN)))
GRAPH = ("⇀", "ℕ", ("apply", "Set", "ℕ"))


def equation(left, right):
    return "post", ("=", left, right)


def properties(upper, step):
    # step(集合, 次の束縛番号)。任意の閉じた c と比較する節では c が番号2を使う。
    return (equation("result", step("result", 2)),
            ("post", ("∀", "⊆", 1, upper, ("⇒", ("⊆", step(C, 3), C), ("⊆", "result", C)))))


def certified(pkg, module, signature, pre, upper, step):
    """提供者の証明が検査済みという仮定の下で、自動適用できる宣言対を探す。"""
    proof = Signature(signature.requirements, (), signature.values, ())
    candidates = [(kind, name, pkg.signatures[loc], pkg.contracts[loc])
                  for (unit, kind, name, _), loc in pkg.declared.items() if unit == module]
    for kind, name, sig, clauses in candidates:
        if (kind, sig) != ("fn", signature):
            continue
        fixed, minimal = properties(upper, step)
        # 受け取った値についての等式は対称。公開証明の自動適用は左辺を要求する。
        reverse = equation(step("result", 2), "result")
        if clauses not in ((NORMAL, *pre, fixed, minimal), (NORMAL, *pre, reverse, minimal)):
            continue
        ref = ("value", module, name)
        call = ("call", ref, A, B)
        lemma = (*pre, ("post", ("↓", call)), equation(call, step(call, 2)))
        if any(k == "proof" and s == proof and cs == lemma for k, _, s, cs in candidates):
            return ref
    return None


def least_ref(pkg):
    def rule(s, _):
        return "call", B, s

    subset = ("apply", "Set", A)
    fn = ("fn", (), (subset,), (subset, PURE), (NORMAL,))
    sig = Signature((False,), (), (("apply", "Set", ("generic", 0)), fn), (subset, PURE))
    pre = (("pre", ("∀", "⊆", 1, A, ("↓", rule(C, 3)))),
           ("pre", ("∀", "⊆", 2, A, ("⇒", ("⊆", C, D), ("⊆", rule(C, 4), rule(D, 4))))))
    return certified(pkg, "sets.spec.wh", sig, pre, A, rule)


def expand(known, slot):
    return "∪", B, ("⋃", known, ("index", A, ("local", slot)))


def closure_ref(pkg):
    subset = ("apply", "Set", DOMAIN)
    sig = Signature((), (), (GRAPH, subset), (subset, PURE))
    return certified(pkg, "reach.spec.wh", sig, (CLOSED,), DOMAIN, expand)


def worklist(graph, starts):
    # 契約を満たす入力について、行を開いた回数も返す。
    rows = Rows(graph)
    plan = split(("∪", starts, ("⋃", KNOWN, rows)))
    return run(plan), rows.reads


def derive(files):
    """検査済みと仮定するのは sets の契約だけ。reach.wh にその帰結を適用する。"""
    pkg = public(files, "reach.wh")
    assert set(pkg.units) == {"sets.spec.wh", "reach.spec.wh", "reach.wh"}
    least, closure = least_ref(pkg), closure_ref(pkg)
    if not least or not closure:
        return None
    # この実験で示せる証明本体は追加の補題や主張を含まないものに限る。
    _, module, name = closure
    where = pkg.select(module, name, (GRAPH, ("apply", "Set", DOMAIN)))
    proof, = (loc for key, loc in pkg.pairs.items() if key != where)
    if resolved(pkg, proof) != ("steps", ("assert", "true")):
        return None
    body = resolved(pkg, pkg.pairs[where])
    # この形なら、各添字は定義域内、各行は上界内、包含は行の和で保存される。
    # 従って rule は任意の部分集合で値を渡し、単調。二つの post に代入すると
    # closure_ref が照合した式を得る。量化の下では行の束縛番号が一つずれる。
    rule = ("lambda", 1, ("body", ("tail", expand(C, 3))))
    if body == ("body", ("tail", ("call", least, DOMAIN, rule))):
        return worklist
    return None


def batch(files):
    """client の検査には reach の公開宣言だけを渡し、問い合わせの形まで確かめる。"""
    pkg = public(files, "client.wh")
    assert set(pkg.units) == {"reach.spec.wh", "client.spec.wh", "client.wh"}
    closure = closure_ref(pkg)
    if not closure:
        return None
    where, = pkg.pairs
    calls = ("apply", "Seq", ("type", "client.spec.wh", "Call"))
    if pkg.signatures[where] != Signature((), (), (GRAPH, calls), (calls, PURE)):
        return None
    domain = ("call", "indices", B)
    item = ("index", B, C)
    src, dst = ((".", item, name) for name in ("from", "to"))
    edge = ("∧", ("∈", src, DOMAIN), ("∈", dst, ("index", A, src)))
    if pkg.contracts[where] != (NORMAL, CLOSED, ("pre", ("∀", "∈", 1, domain, edge))):
        return None
    test = ("∈", src, ("call", closure, A, ("set", dst)))
    expr = ("seq", "build", item, ("∧", ("∈", domain), test))
    if resolved(pkg, pkg.pairs[where]) == ("body", ("tail", expr)):
        return select
    return None


def components(graph):
    """小さな入力を照合するための Tarjan の強連結成分分解。"""
    order, low, group, pending = {}, {}, {}, []

    def visit(x):
        order[x] = low[x] = len(order)
        pending.append(x)
        for y in graph[x]:
            if y not in order:
                visit(y)
                low[x] = min(low[x], low[y])
            elif y not in group:
                low[x] = min(low[x], order[y])
        if low[x] == order[x]:
            while True:
                y = pending.pop()
                group[y] = x
                if y == x:
                    break

    for x in graph:
        if x not in order:
            visit(x)
    return group


def select(graph, calls):
    # 到達しない行の違反も、問い合わせに存在しない辺も先に検出する。
    if any(not row <= graph.keys() for row in graph.values()):
        raise ValueError("outside")
    if any(a not in graph or b not in graph[a] for a, b, _ in calls):
        raise ValueError("missing")
    groups = components(graph)
    return [call for call in calls if groups[call[0]] == groups[call[1]]]


def boundaries(files, old):
    assert derive(files) is worklist and batch(files) is select
    assert not derive({**files, "sets.spec.wh": old})
    # 関数名を変えても、束縛先と契約だけを使える。非公開部分は渡さない。
    renamed = {k: v.replace("least", "solve").replace("closure", "walk").replace("roots", "start")
               for k, v in files.items()}
    assert derive(renamed) and batch(renamed)
    assert derive({**files, "sets.wh": "@"})
    assert batch({**files, "reach.wh": "@", "sets.spec.wh": "@"})

    def changed(filename, before, after):
        assert files[filename].count(before) == 1
        return {**files, filename: files[filename].replace(before, after)}

    mutations = [
        (derive, "sets.spec.wh", "post rule(result) = result", "post true"),
        (derive, "sets.spec.wh", "⇒ result ⊆ c", "⇒ c ⊆ result"),
        (derive, "sets.spec.wh", "post least(u, rule)↓", "post true"),
        (derive, "reach.wh", "roots ∪ ⋃(x ∈ s)", "roots ∪ ⋃(x ∈ dom(edges) ∖ s)"),
        (derive, "reach.wh", "sets.least(dom(edges), s ↦ roots ∪ ⋃(x ∈ s) edges[x])", "roots"),
        (derive, "reach.wh", "assert true", "assert false"),
        (batch, "reach.spec.wh", "⇒ result ⊆ c", "⇒ true"),
        (batch, "reach.spec.wh", "post closure(edges, roots) =", "post roots ="),
        (batch, "reach.spec.wh", "post closure(edges, roots)↓", "post true"),
        (batch, "client.spec.wh", "calls[i].to ∈ edges[calls[i].from]", "calls[i].to ∈ dom(edges)"),
        (batch, "client.wh", "calls[i].from ∈", "calls[i].to ∈"),
    ]
    for stage, path, before, after in mutations:
        assert not stage(changed(path, before, after)), (path, before)

    # 1 → 0 はあるが 0 → 1 はない。戻れることだけから同じ組とは言えない。
    missing = {0: set(), 1: {0}}
    assert 0 in reachable(frozenset(missing), missing, {1})
    assert components(missing)[0] != components(missing)[1]
    for graph, calls, error in [({0: set(), 1: {2}}, [], "outside"), (missing, [(0, 1, 2)], "missing")]:
        try:
            select(graph, calls)
        except ValueError as exc:
            assert str(exc) == error
        else:
            raise AssertionError(error)
    print(f"contracts: renamed declarations OK, reversed proof, {len(mutations)} mutations and 2 invalid inputs blocked")


def compare(files, full):
    solve = derive(files)
    rounds = batch(files)
    assert solve and rounds
    total = edges = roots = 0
    for size in range(5 if full else 4):
        nodes = frozenset(range(size))
        for graph in graphs(nodes):
            total += 1
            # 第9章の既存の変換に接続する。全出発集合は3節点まで。
            if size <= 3:
                for starts in subsets(nodes):
                    answer, reads = solve(graph, starts)
                    assert answer == reachable(nodes, graph, starts)
                    assert set(reads) == answer and all(n == 1 for n in reads.values())
                    roots += 1
            # 同じ辺を異なる箇所から呼ぶ。調べる順と重複の両方を保つ。
            pairs = [(a, b) for a in nodes for b in graph[a]]
            calls = [(a, b, k) for k, (a, b) in enumerate(pairs + pairs[::-1])]
            back = {x: reachable(nodes, graph, {x}) for x in nodes}
            expected = [call for call in calls if call[0] in back[call[1]]]
            assert rounds(graph, calls) == expected
            edges += len(calls)
    print(f"plans: {roots} root sets, {total} graphs, {edges} call sites")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Run without -O.")
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--full", action="store_true", help="4節点の全グラフでも循環判定を照合")
    args = parser.parse_args()
    package, previous = sources()
    boundaries(package, previous)
    compare(package, args.full)
