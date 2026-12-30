"""停止、帰納法、by、before と after の検査。手で決めた答えと比べる。

    python3 -B wheel/wheel1/check_endings.py <wheel1 の実行ファイル>

WANT の答えは、受理、拒否する規則、未対応、受理したうえで残る検査（violation）の別。
"""
from concurrent.futures import ThreadPoolExecutor
import sys

from amount import CORES
from check_proofs import check

C = []
F = "\n    failed ⇔ false\n"


def add(name, spec, impl, want):
    C.append((name, {"m.spec.wh": spec, "m.wh": impl}, want))


TREE = "type Tree ≔ Leaf | Node(Tree, ℤ, Tree)\n"
def fn(sig, body, more=""): return f"fn {sig}{F}{more}", f"impl fn {sig} {{\n{body}\n}}\n"
def ends(name, sig, body, call, params, want, types="", steps="assert true", extra=("", "")):
    a, b = fn(sig, body)
    add(name, types+a+f"proof p({params})\n    post {call}↓\n"+extra[0], b+f"impl proof p({params}) {{\n{steps}\n}}\n"+extra[1], want)
ends("木の高さ", "f(t: Tree): ℤ", "match t {\nLeaf ↦ 0\nNode(a, n, b) ↦ f(a) + n + f(b)\n}", "f(t)", "t: Tree", "accept", TREE)
ends("木をそのまま", "f(t: Tree): ℤ", "match t {\nLeaf ↦ 0\nNode(a, n, _) ↦ f(a) + n + f(t)\n}", "f(t)", "t: Tree", "contract", TREE)
ends("木を作り直す", "f(t: Tree): ℤ", "match t {\nLeaf ↦ 0\nNode(a, n, b) ↦ f(Node(a, n, b))\n}", "f(t)", "t: Tree", "contract", TREE)
ends("孫", "f(t: Tree): ℤ", "match t {\nLeaf ↦ 0\nNode(Node(a, _, _), _, _) ↦ f(a)\n_ ↦ 1\n}", "f(t)", "t: Tree", "accept", TREE)
ends("集合から一つ除く", "f(s: Set[ℤ], k: ℤ): ℤ", "if k ∈ s then f(s ∖ {k}, k + 1) else 0", "f(s, k)", "s: Set[ℤ], k: ℤ", "accept")
ends("除いたか不明", "f(s: Set[ℤ], k: ℤ): ℤ", "if k > 0 then f(s ∖ {k}, k) else 0", "f(s, k)", "s: Set[ℤ], k: ℤ", "contract")
ends("自然数が減る", "f(n: ℕ): ℕ", "if n = 0 then 0 else f(n − 1)", "f(n)", "n: ℕ", "accept")
ends("自然数の帰納法", "f(n: ℕ): ℕ", "if n = 0 then 0 else f(n − 1)", "f(n)", "n: ℕ", "accept", steps="if n = 0 then assert true else p(n − 1)")
ends("減らない帰納法", "f(n: ℕ): ℕ", "f(n)", "f(n)", "n: ℕ", "proof", steps="p(n)")
ends("増える帰納法", "f(n: ℕ): ℕ", "f(n + 1)", "f(n)", "n: ℕ", "unproven", steps="p(n + 1)")
ends("失敗で終わる", "f(n: ℤ): ℤ", "n", "f(n)", "n: ℤ", "accept")
W = "u: Set[ℤ], x: Set[u], k: ℤ"
ends("残りが減る", f"f({W}): ℤ", "if k ∈ u ∧ k ∉ x then f(u, x ∪ {k}, k + 1) else 0", "f(u, x, k)", W, "accept")
ends("残りが減るか不明", f"f({W}): ℤ", "if k ∈ u then f(u, x ∪ {k}, k + 1) else 0", "f(u, x, k)", W, "contract")
ends("上限が変わる", f"f({W}): ℤ", "if k ∉ x then f(u ∪ {k}, x ∪ {k}, k + 1) else 0", "f(u, x, k)", W, "contract")
ends("上限のない集合", "f(u: Set[ℤ], x: Set[ℤ], k: ℤ): ℤ", "if k ∉ x then f(u, x ∪ {k}, k + 1) else 0", "f(u, x, k)", "u: Set[ℤ], x: Set[ℤ], k: ℤ", "contract")
ends("増えなければ止まる", "f(u: Set[ℤ], x: Set[u]): ℤ", "let more: Set[u] ≔ x ∪ { y ∈ u | y > 3 }\nif more = x then 0 else f(u, more)", "f(u, x)", "u: Set[ℤ], x: Set[u]", "accept")
ends("増えなくても続ける", "f(u: Set[ℤ], x: Set[u]): ℤ", "let more: Set[u] ≔ x ∪ { y ∈ u | y > 3 }\nf(u, more)", "f(u, x)", "u: Set[ℤ], x: Set[u]", "contract")
E2, O2 = "fn even(t: Tree): Bool"+F+"fn odd(t: Tree): Bool"+F, "impl fn even(t: Tree): Bool {\nmatch t {\nLeaf ↦ true\nNode(a, _, _) ↦ odd(a)\n}\n}\nimpl fn odd(t: Tree): Bool ≔ ¬even(t)\n"
add("相互再帰", TREE+E2+"proof p(t: Tree)\n    post odd(t)↓\n", O2+"impl proof p(t: Tree) {\nassert true\n}\n", "accept")
add("減らない相互再帰", TREE+E2+"proof p(t: Tree)\n    post odd(t)↓\n", O2.replace("odd(a)", "odd(t)").replace("Node(a,", "Node(_,")+"impl proof p(t: Tree) {\nassert true\n}\n", "contract")
add("値の帰納法", "fn f(n: ℕ): ℕ"+F+"proof p(n: ℕ)\n    post f(n) = n × 2\n", "impl fn f(n: ℕ): ℕ ≔ if n = 0 then 0 else f(n − 1) + 2\nimpl proof p(n: ℕ) {\nif n = 0 then assert f(n) = 0 else p(n − 1)\n}\n", "accept")
add("偽の値の帰納法", "fn f(n: ℕ): ℕ"+F+"proof p(n: ℕ)\n    post f(n) = n × 2\n", "impl fn f(n: ℕ): ℕ ≔ if n = 0 then 0 else f(n − 1) + 3\nimpl proof p(n: ℕ) {\nif n = 0 then assert f(n) = 0 else p(n − 1)\n}\n", "contract")
add("自分を仮定", "proof p(n: ℕ)\n    post n > 3\n", "impl proof p(n: ℕ) {\np(n)\n}\n", "proof")
add("増える自分を仮定", "proof p(n: ℕ)\n    post n + 1 > 3\n", "impl proof p(n: ℕ) {\np(n + 1)\n}\n", "contract")
add("整数で下がり続ける", "proof p(n: ℤ)\n    post n > 3\n", "impl proof p(n: ℤ) {\np(n − 1)\n}\n", "unproven")
add("補題の輪", "proof p(n: ℕ)\n    post n ≥ 0\nproof q(n: ℕ)\n    post n ≥ 0\n", "impl proof p(n: ℕ) {\nif n = 0 then assert true else q(n − 1)\n}\nimpl proof q(n: ℕ) {\np(n)\n}\n", "accept")
add("補題の輪で戻る", "proof p(n: ℕ)\n    post n ≥ 0\nproof q(n: ℕ)\n    post n ≥ 0\n", "impl proof p(n: ℕ) {\nif n = 0 then assert true else q(n − 1)\n}\nimpl proof q(n: ℕ) {\np(n + 1)\n}\n", "unproven")
P = "fn g(n: ℤ): ℤ"+F+"fn f(n: ℤ): ℤ"+F+"    pre g(n)↓\n"
add("pre の停止", P, "impl fn g(n: ℤ): ℤ ≔ n\nimpl fn f(n: ℤ): ℤ ≔ g(n)\n", "accept")
add("pre の停止を呼ぶ側で示せない", P+"fn h(n: ℤ): ℤ"+F, "impl fn g(n: ℤ): ℤ ≔ g(n + 1)\nimpl fn f(n: ℤ): ℤ ≔ n\nimpl fn h(n: ℤ): ℤ ≔ f(n)\n", "unproven")
add("pre の停止を引き継ぐ", P+"fn h(n: ℤ): ℤ"+F+"    pre g(n)↓\n", "impl fn g(n: ℤ): ℤ ≔ g(n + 1)\nimpl fn f(n: ℤ): ℤ ≔ n\nimpl fn h(n: ℤ): ℤ ≔ f(n)\n", "accept")
add("別の引数の停止", P+"fn h(n: ℤ): ℤ"+F+"    pre g(n)↓\n", "impl fn g(n: ℤ): ℤ ≔ g(n + 1)\nimpl fn f(n: ℤ): ℤ ≔ n\nimpl fn h(n: ℤ): ℤ ≔ f(n + 1)\n", "unproven")
K = "impl fn f(n: ℤ): ℤ ≔ g(h, n)\nfn h(n: ℤ): ℤ"+F+"≔ {}\nfn g(k: fn(n: ℤ): ℤ failed ⇔ false, n: ℤ): ℤ"+F+"    pre k(n)↓\n≔ {}\n"
add("受け取った関数の停止", "fn f(n: ℤ): ℤ"+F, K.format("n + 1", "k(n)"), "accept")
add("受け取った関数が止まらない", "fn f(n: ℤ): ℤ"+F, K.format("h(n + 1)", "k(n)"), "unproven")
add("受け取った関数の停止を引き継ぐ", "fn f(n: ℤ): ℤ"+F, K.format("n", "j(k, n)")+"fn j(k: fn(n: ℤ): ℤ failed ⇔ false, n: ℤ): ℤ"+F+"    pre k(n)↓\n≔ k(n)\n", "accept")
add("受け取った関数の別の引数の停止", "fn f(n: ℤ): ℤ"+F, K.format("n", "j(k, n + 1)")+"fn j(k: fn(n: ℤ): ℤ failed ⇔ false, n: ℤ): ℤ"+F+"    pre k(n)↓\n≔ k(n)\n", "unproven")
L = "fn len[T](xs: Seq[T]): ℕ"+F+"    post result = ∑(i ∈ indices(xs)) 1\n"+"fn tail[T](xs: Seq[T]): Seq[T]\n    pre len(xs) > 0"+F+"    post len(result) = len(xs) − 1\nfn merge(a: Seq[ℕ], b: Seq[ℕ]): Seq[ℕ]"+F+"proof p(a: Seq[ℕ], b: Seq[ℕ])\n    post merge(a, b)↓\n"
M = '''impl fn len[T](xs: Seq[T]): ℕ ≔ ∑(i ∈ indices(xs)) 1
impl fn tail[T](xs: Seq[T]): Seq[T] ≔ from(xs, 1, [])
fn from[T](xs: Seq[T], i: ℕ, out: Seq[T]): Seq[T]
    failed ⇔ false
{
    if i ∉ indices(xs) then out else from(xs, i + 1, out ++ [xs[i]])
}
impl fn merge(a: Seq[ℕ], b: Seq[ℕ]): Seq[ℕ] ≔
    if len(a) = 0 then b
    else if len(b) = 0 then a
    else if a[0] ≤ b[0] then [a[0]] ++ merge(tail(a), b)
    else [b[0]] ++ merge(a, tail(b))
impl proof p(a: Seq[ℕ], b: Seq[ℕ]) {
assert true
}
'''
add("merge と、添字を進める tail", L, M, "violation")
D = "impl fn drop(xs: Seq[ℤ], n: ℤ): ℤ ≔ if let k: ℕ ≔ last(xs) then drop([xs[i] | i ∈ indices(xs) ∧ i < k], n) else n\nfn last(xs: Seq[ℤ]): ℕ or none"+F+"≔ if 0 ∈ indices(xs) then 0 else none\nimpl proof p(xs: Seq[ℤ], n: ℤ) {\nassert true\n}\n"
S2 = "fn sub(xs: Seq[ℤ], ys: Seq[ℤ]): ℤ"+F+"proof p(xs: Seq[ℤ], ys: Seq[ℤ])\n    post sub(xs, ys)↓\n"
add("ケースの中の列", TREE.replace("Tree", "L").replace("Node(L, ℤ, L)", "More(ℤ, L)")+"fn len(t: L): ℕ"+F+"proof p(t: L)\n    post len(t)↓\n    post len(t) ≥ 0\n", "impl fn len(t: L): ℕ {\nmatch t {\nLeaf ↦ 0\nMore(_, r) ↦ len(r) + 1\n}\n}\nimpl proof p(t: L) {\nassert true\n}\n", "accept")
W = "fn sum(xs: Seq[ℤ], out: ℤ): ℤ"+F+"proof p(xs: Seq[ℤ], out: ℤ)\n    post sum(xs, out)↓\n"
W2 = "impl fn sum(xs: Seq[ℤ], out: ℤ): ℤ ≔ if 0 ∈ indices(xs) then sum(rest(xs), out + xs[0]) else out\nfn rest(xs: Seq[ℤ]): Seq[ℤ]"+F+"    post 0 ∈ indices(xs) ⇒ ∑(i ∈ indices(result)) 1 = (∑(i ∈ indices(xs)) 1) − 1\n≔ [xs[i] | i ∈ indices(xs) ∧ i > 0]\nimpl proof p(xs: Seq[ℤ], out: ℤ) {\nassert true\n}\n"
add("短くなる列", W, W2, "violation")
add("同じ列", W, W2.replace("sum(rest(xs)", "sum(xs").replace("fn rest(xs: Seq[ℤ]): Seq[ℤ]", "fn rest(xs: Seq[ℤ]): Seq[ℤ]"), "contract")
Q = "    pre n × n ≥ 0\n"
def by(name, call, want, post="n × n ≥ 0", pre="n × n ≥ 0", need="n", more="", steps="if n ≥ 0 then assert n × n ≥ 0 else assert n × n ≥ 0", ppre="", sig="n: ℤ", specmore=""):
    add("by "+name, "fn f(n: ℤ): ℤ"+F+specmore, f"impl fn f(n: ℤ): ℤ {{\n{call}\n}}\nfn need(n: ℤ): ℤ\n    pre {pre}{F}≔ {need}\n"+(f"proof p({sig})\n{ppre}    post {post}\n{{\n{steps}\n}}\n" if steps else "")+more, want)
by("そのまま", "need(n) by p(n)", "accept")
by("引数の式", "need(n + 1) by p(n + 1)", "accept")
by("let の値", "let m: ℤ ≔ n + 1\nneed(m) by p(n + 1)", "accept")
by("結論の中の式", "need(n + 1) by p(n)", "accept", post="(n + 1) × (n + 1) ≥ 0", steps="if n + 1 ≥ 0 then assert (n + 1) × (n + 1) ≥ 0 else assert (n + 1) × (n + 1) ≥ 0")
by("別の値", "need(n) by p(n + 1)", "contract")
by("別の結論", "need(n) by p(n)", "contract", post="n × n ≥ −1")
by("既に分かるが一致しない", "need(3) by p(n)", "contract")
by("証明の前提", "need(n) by p(n)", "unproven", ppre="    pre n > 0\n")
by("証明の前提が分かる", "if n > 0 then need(n) by p(n) else 0", "accept", ppre="    pre n > 0\n")
by("全称", "need(n) by k ↦ p(k)", "accept", pre="∀k ∈ ℤ. k × k ≥ 0")
by("全称を二つ", "need(n) by (a, b) ↦ p(a + b)", "accept", pre="∀a, b ∈ ℤ. (a + b) × (a + b) ≥ 0")
by("全称の順が逆", "need(n) by (a, b) ↦ p(b + a)", "contract", pre="∀a, b ∈ ℤ. (a + b) × (a + b) ≥ 0")
by("全称の範囲", "need(n) by a ↦ p(a)", "accept", pre="∀a ∈ {1, 2}. a × a ≥ 0", ppre="    pre n > 0\n")
by("全称の範囲が足りない", "need(n) by a ↦ p(a)", "unproven", pre="∀a ∈ {0, 2}. a × a ≥ 0", ppre="    pre n > 0\n")
by("変数が多すぎる", "need(n) by (a, b) ↦ p(a)", "contract", pre="∀a ∈ ℤ. a × a ≥ 0")
add("by 関数に戻る証明", "fn f(n: ℕ): ℕ\n    failed ⇔ false\n    post result = 7\n", "impl fn f(n: ℕ): ℕ ≔ need(n) by p(n)\nfn need(n: ℕ): ℕ\n    pre f(n) = 7\n    failed ⇔ false\n    post result = 7\n≔ 7\nproof p(n: ℕ)\n    post f(n) = 7\n{\nassert f(n) = 7\n}\n", "unproven")

def state(name, want, contract="    post after.total = before.total + n\n", state="    total: ℕ\n", body="io!add(n)", fails=F[1:], post="", outer=F[1:]):
    C.append((name, {
        "port.effect.wh": f"effect Io {{\n{state}}}\n\nfn Io!add(n: ℕ): ℕ\n{fails}{contract}",
        "sys.platform.wh": f"use port\n\nentry fn main(io: port.Io; n: ℕ): ℕ !{{io!add}}\n{outer}{post}",
        "main.entry.wh": f"on sys\n\nimpl fn main(io: port.Io; n: ℕ): ℕ !{{io!add}} {{\n{body}\n}}\n"}, want))


state("足した値", "accept")
state("値と状態", "accept", contract="    post result = before.total + n\n    post after.total = result\n    post before.total ≥ 3\n", post="    post result ≥ n + 3\n")
state("自然数の項目", "accept", contract="    post result = before.total + n\n", post="    post result ≥ n\n")
state("状態を通して示す", "accept", contract="    post after.total = before.total + n\n    post after.total ≤ 9\n    post result = before.total\n", post="    post result ≤ 9\n    post result + n ≤ 9\n")
state("操作の間に続くとは限らない", "violation", contract="    post result = before.total\n    post after.total = before.total\n", body="let a: ℕ ≔ io!add(n)\nlet b: ℕ ≔ io!add(n)\nif a = b then 0 else 1", post="    post result = 0\n")
state("保存の等式", "accept", state="    total: ℕ\n    others: ℕ → ℕ\n", contract="    post after = before with { total ≔ before.total + n }\n")
state("pre が状態による", "unproven", contract="    pre before.total > n\n")
state("pre に after", "name", contract="    pre after.total > n\n")
state("失敗した経路の after", "contract", contract="    post after.total = n\n", fails="    may fail\n    post result = 0 ⇒ failed\n", body="let x: ℕ ≔ io!add(n)\nx")
state("失敗しないときの after", "accept", contract="    post ¬failed ⇒ after.total = n\n", fails="    may fail\n", outer="    may fail\n")
state("ない項目", "type", contract="    post after.other = n\n")
state("型が違う", "type", contract="    post after.total = true\n")
state("状態にエフェクト", "effect", state="    total: Io\n")
state("関数の契約の before", "name", post="    post before.io.total = n\n")

# 部分型の基底をたどって同じ定義に戻る宣言。使わなくても拒否する。
for name, types, want in [
    ("自分の部分型", "type U ≔ { x ∈ U | true }", "type"),
    ("互いの部分型", "type A ≔ { x ∈ B | true }\n\ntype B ≔ { x ∈ A | true }", "type"),
    ("自分の列の部分型", "type U ≔ { x ∈ Seq[U] | true }", "type"),
    ("型引数のある自分の部分型", "type U[T] ≔ { x ∈ U[T] | true }", "type"),
    ("型引数が伸び続ける部分型", "type U[T] ≔ { x ∈ U[Seq[T]] | true }", "type"),
    ("型引数に自分を渡す使い方", "type Id[T] ≔ { x ∈ T | true }\n\ntype Two ≔ { x ∈ Id[Id[ℤ]] | true }", "accept"),
]:
    add(name, "fn f(n: ℤ): ℤ"+F, types+"\n\nimpl fn f(n: ℤ): ℤ ≔ n\n", want)

# 二つのモジュールが互いを呼ぶ。どちらの停止も、相手の停止の証明を根拠にする。
RING = {}
for a, b, f, g, p in ("abfgp", "bagfq"):
    RING[f"{a}.spec.wh"] = f"fn {f}(n: ℤ): ℤ{F}proof {p}(n: ℤ)\n    post {f}(n)↓\n"
    RING[f"{a}.wh"] = f"use {b}\n\nimpl fn {f}(n: ℤ): ℤ ≔ {b}.{g}(n)\nimpl proof {p}(n: ℤ) {{\n    assert true\n}}\n"
C.append(("モジュールをまたぐ停止の輪", RING, "proof"))


def tried(item):
    name, files, want = item
    kind, lines, given = check(sys.argv[1], files)
    if kind == "accept" and any(x[0] == "contract" for x in lines):
        kind = "violation"
    return None if kind == want else f"{name}: expected {want}, got {kind} {lines} {given}"


def main():
    with ThreadPoolExecutor(CORES) as pool:
        wrong = [x for x in pool.map(tried, C) if x]
    print("\n".join(wrong))
    print(f"wheel1 endings: {len(C)} examples, {len(wrong)} problems")
    return bool(wrong)


if __name__ == "__main__":
    sys.exit(main())
