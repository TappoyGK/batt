"""仕様 01〜10 の規則ごとの、最小の例。check_features.py が動かして一覧を作る。

例は、f の仮引数、戻り型、本体、呼び出しと答え。答えのない例は check の判定だけを見る。
"""

FAILS = "failed ⇔ false"


def f(params, returns, body, *calls, types="", more="", contract=FAILS, public="", generics="", limit="", want="accept"):
    """一つのモジュールの公開関数 f。types は公開の型、public は公開のほかの宣言、more は実装のほかの宣言。"""
    head = f"fn f{generics}({params}): {returns}{limit}"
    lines = "".join(f"    {c}\n" for c in contract.split("; ") if c)
    body = body if body.startswith("{\n") else "≔ " + body
    # 列、文字、直和型はコマンドの引数で渡せないので、引数を書き込んだ公開関数を通して呼ぶ。
    if calls and any(x in params for x in ("Seq", "Text", "Char", "Tree", "Health", "Door", "Event", "Full")):
        ended = f"    {FAILS}\n" if FAILS in contract else "    may fail\n" if "may fail" in contract else ""
        for i, (args, answer) in enumerate(calls):
            public += f"fn run{i}(): {returns}\n{ended}"
            more += f"impl fn run{i}(): {returns} ≔ f({args})\n"
        calls = [("", answer, f"run{i}") for i, (_, answer) in enumerate(calls)]
    return {"m.spec.wh": f"{types}\n{head}\n{lines}{public}", "m.wh": f"impl {head} {body}\n{more}"}, calls, want


def files(want="accept", **named):
    """ファイルをそのまま書く例。名前の _ は . に読み替える。"""
    return {k.replace("_", ".") + ".wh": v for k, v in named.items()}, (), want


def rounds(params, returns, post, state, step, first, *calls, out="out", want="proved"):
    """一つずつ進む反復 go で書いた f。post は節を ; で区切って書く。"""
    names = f"i: ℕ, {state}" if state else "i: ℕ"
    begin = f"0, {first}" if first else "0"
    body = f"{{\n    fn go({names}): {returns}\n    {{\n        if i ∉ indices(xs) then {out} else {step}\n    }}\n    go({begin})\n}}"
    return f(params, returns, body, *calls, contract=f"failed ⇔ false; {post}", want=want)


HALF = "fn g(n: ℤ): ℤ or none\n    failed ⇔ false\n{\n    if n > 0 then n else none\n}\n"
FALL = "fn g(n: ℤ): ℤ\n    failed ⇔ n < 0\n{\n    if n < 0 then fail n else n\n}\n"
UP = "fn g(n: ℤ): ℤ\n    failed ⇔ false\n    post result = n + 1\n≔ n + 1\n"
BOUNDED = "record W {\n    a: ℕ\n    b: { x ∈ ℕ | x < a }\n}\n"
GRIDS = "type Position ≔ 10⁻² × ℤ\ntype Velocity ≔ 10⁻³ × ℤ\n"
SAME = "fn g(n: ℤ): ℤ\n    failed ⇔ false\n≔ n\n"
DOOR = "type Door ≔ Open | Closed | Locked(ℕ)\ntype Event ≔ Changed(Door)\nrecord Box { k: ℕ }\n"
HEALTH = "type Health ≔ Hp(ℕ)\ntype Damage ≔ Power(ℕ)\n"
OUT = "type Reply ≔ Ok | Err(ℤ)\ntype Out ≔ Paid | Declined(ℤ)\n"
SETTLE = "fn g(n: ℤ): Reply\n    may fail\n    post failed ⇔ result ≠ Ok\n{\n    if n < 0 then fail Err(n) else Ok\n}\n"
FOUR = "fn g(n: ℤ): ℤ or none\n    may fail\n{\n    if n = 0 then fail none else if n = 1 then none else if n = 2 then fail n else n\n}\n"
# 参照の行き先をたどり、入口を含み辺で閉じた最小の集合を返す。キーの存在は、要素ごとの和集合と pre から分かる。
LINKS = """record R {
    decls: ℕ ⇀ Set[ℕ]
    uses ≔ ⋃(p ∈ dom(decls)) decls[p]
    bound: uses ⇀ ℕ
}

fn grow(edges: ℕ ⇀ Set[ℕ], known: Set[dom(edges)]): Set[dom(edges)]
    pre ∀p ∈ dom(edges). edges[p] ⊆ dom(edges)
    failed ⇔ false
    post known ⊆ result
    post ∀p ∈ result. edges[p] ⊆ result
    post ∀s ⊆ dom(edges). known ⊆ s ∧ (∀p ∈ s. edges[p] ⊆ s) ⇒ result ⊆ s
{
    let next: Set[dom(edges)] ≔ known ∪ ⋃(p ∈ known) edges[p]
    if next = known then known else grow(edges, next)
}

fn f(r: R, start: Set[dom(r.decls)]): Set[dom(r.decls)]
    pre %s
    failed ⇔ false
    post ∀p ∈ result. ∀u ∈ r.decls[p]. ∀q ∈ dom(r.decls). r.bound[u] = q ⇒ q ∈ result
    post ∀s ⊆ dom(r.decls). %s(∀p ∈ s. ∀u ∈ r.decls[p]. ∀q ∈ dom(r.decls). r.bound[u] = q ⇒ q ∈ s) ⇒ result ⊆ s
{
    let edges: dom(r.decls) → Set[dom(r.decls)] ≔
        { p ↦ { q ∈ dom(r.decls) | ∃u ∈ r.decls[p]. r.bound[u] = q } | p ∈ dom(r.decls) }
    grow(edges, start)
}
"""
TREE = "type Tree ≔ Leaf | Fork(Tree, ℤ, Tree)\n"
OUTSIDE = {"port_effect": "effect Io\n\nfn Io!get(n: ℤ): ℤ\n    failed ⇔ false\nfn Io!put(n: ℤ): ℤ\n    failed ⇔ false\n",
           "sys_platform": "use port\n\nentry fn main(io: port.Io; n: ℤ): ℤ !{io!get, io!put}\n"}
LEDGER = """tx Ledger {
    total: ℕ

    fn add(n: ℕ): ℕ
        post ¬failed
        post after = before with { total ≔ before.total + n }
}
"""

# 第12章の foldSet。一つずつの更新が交換できるときだけ呼べる。
FOLD = """fn max(a: ℤ, b: ℤ): ℤ
    failed ⇔ false
≔ if a ≥ b then a else b

fn only[T](s: Set[T]): T
    pre (∑(x ∈ s) 1) = 1
    failed ⇔ false
    post result ∈ s
≔ { 0 ↦ x | x ∈ s }[0]

fn outcomes[K, S](keys: Set[K], start: S, step: fn(S, keys): S
        failed ⇔ false): Set[S]
    pre ∀s ∈ S. ∀k ∈ keys. step(s, k)↓
    failed ⇔ false
≔
    if keys = ∅ then {start}
    else ⋃(k ∈ keys) outcomes(keys ∖ {k}, step(start, k), step)

fn commuteAt[S: Eq, K](step: fn(S, K): S
        failed ⇔ false, s: S, a: K, b: K): Bool
    failed ⇔ false
≔ step(step(s, a), b) = step(step(s, b), a)

fn foldSet[K, S: Eq](keys: Set[K], start: S, step: fn(S, keys): S
        failed ⇔ false): S
    pre ∀s ∈ S. ∀k ∈ keys. step(s, k)↓
    pre ∀s ∈ S. ∀a, b ∈ keys. commuteAt(step, s, a, b)
    failed ⇔ false
≔ only(outcomes(keys, start, step))

fn effective(d: ℕ): ℕ
    failed ⇔ false
≔ max(0, d − 1)

fn remaining(h: ℕ, hits: Set[ℕ], power: hits → ℕ): ℕ
    failed ⇔ false
≔ foldSet(hits, h, (s, b) ↦ STEP)
"""


# 渡した関数が止まるなら止まる関数と、それを使う関数
PASSED = """fn mk(n: ℤ): (fn(x: ℤ): ℤ
    post result ≥ x + n) ≔ x ↦ x + n
fn risky(n: ℤ): (fn(x: ℤ): ℤ
    may fail
    post result ≥ x + n) ≔ x ↦ x + n
fn rare(n: ℤ): (fn(x: ℤ): ℤ or none
    post result ≥ x + n) ≔ x ↦ x + n
type O[T] ≔ N | S(T)
fn pack(n: ℤ): O[(fn(x: ℤ): ℤ
    post result ≥ x + n)] ≔ S(x ↦ x + n)
record Box[T] {
    v: T
}
fn box(n: ℤ): Box[(fn(x: ℤ): ℤ
    post result ≥ x + n)] ≔ Box { v ≔ x ↦ x + n }
fn id[A](a: A): A ≔ a
fn two[A](a: A, t: fn(x: ℤ): Bool): A ≔ if t(2) then a else a
fn pick[A](a: A, b: A, t: fn(x: ℤ): Bool): A ≔ if t(2) then a else b
"""
MAYBE = """record R[T] {
    v: Seq[T]
}
type O[T] ≔ N | S(T)
fn mk(n: ℤ): R[(fn(x: ℤ): ℤ or none)] ≔ R { v ≔ [x ↦ x + n] }
fn pick(n: ℤ): O[(fn(x: ℤ): ℤ or none
    post result ≥ x + n)] ≔ S(x ↦ x + n)
"""

ENDING = {
    "m.spec.wh": "fn g(n: ℕ): ℕ\n\nproof ends(n: ℕ)\n    post g(n)↓\n",
    "k.spec.wh": "fn ap[A](x: A, f: fn(x: A): A): A\n\nproof apEnds[A](x: A, f: fn(x: A): A)\n    pre ∀y ∈ A. f(y)↓\n    post ap(x, f)↓\n",
    "k.wh": "impl fn ap[A](x: A, f: fn(x: A): A): A\n≔ f(x)\n\nimpl proof apEnds[A](x: A, f: fn(x: A): A) {\n    auto\n}\n"}
ENDED = "use k\n\nimpl fn g(n: ℕ): ℕ\n≔ k.ap(n, x ↦ x + 1)\n\n"


# 型引数が伸び続ける型と、その値を作る関数
GROWING = "type Tree[T] ≔ Branch(Tree[Seq[T]]) | Leaf(T)\n"
NEST = "fn nest[T](n: ℕ, x: T): Tree[T]\n    failed ⇔ false\n≔ if n = 0 then Leaf(x) else Branch(nest(n − 1, [x, x]))\n"

# 受け取った関数を列の要素ごとに一回ずつ呼ぶ関数
EACH_HEAD = "impl fn each[A, B, E](xs: Seq[A], f: fn(A): B !E\n        failed ⇔ false): Seq[B] !E"
EACH_SPEC = EACH_HEAD[5:] + "\n    failed ⇔ false\n    trace result = [ f!(xs[i]) | i ∈ indices(xs) ]\n"
EACH_BODY = EACH_HEAD + " {\n    if 0 ∉ indices(xs) then []\n    else\n        let b: B ≔ f!(xs[0])\n        let rest: Seq[B] ≔ each!([ xs[i] | i ∈ indices(xs) ∧ i > 0 ], f)\n        [b] ++ rest\n}\n"
EACH_K = {"k.spec.wh": EACH_SPEC, "k.wh": EACH_BODY}
# trace を持つ関数を受け取る関数
WALK_HEAD = ("fn walk(\n    xs: Seq[ℤ],\n    g: fn(ys: Seq[ℤ], f: fn(ℤ): ℤ\n            failed ⇔ false): Seq[ℤ]\n        failed ⇔ false\n"
             "        trace result = [ f(ys[i]) | i ∈ indices(ys) ]\n): Seq[ℤ]")
WALK_SPEC = WALK_HEAD + "\n    failed ⇔ false\n"


def traced(body, want="accept", more={}):
    """each を、body で実装する。"""
    return {"m.spec.wh": EACH_SPEC, "m.wh": body, **more}, (), want


PURE = "fn each[A, B](xs: Seq[A], f: fn(A): B\n        failed ⇔ false): Seq[B]"


def turning(item, given, call, clause=None, want="accept", types="", ends="go!(0, [])"):
    """列を反復でたどり、要素ごとに call で呼ぶ関数。契約には clause を書く。"""
    head = f"fn each[A, B, E](xs: Seq[{item}], f: fn({given}): B !E\n        failed ⇔ false): Seq[B] !E"
    body = (" {\n    fn go(i: ℕ, out: Seq[B]): Seq[B] !E\n    {\n        if i ∉ indices(xs) then out\n        else\n            let y: B ≔ " + call
            + f"\n            go!(i + 1, out ++ [y])\n    }}\n    {ends}\n}}\n")
    return {"m.spec.wh": f"{types}{head}\n    failed ⇔ false\n    trace result = [ {clause or call} | i ∈ indices(xs) ]\n", "m.wh": "impl " + head + body}, (), want


def walk(returns, states, step, start, end, xs="xs"):
    """列 xs を順にたどる局所関数だけの本体"""
    return (f"{{\n    fn go(i: ℕ{', ' + states if states else ''}): {returns}\n    {{\n        if i ∉ indices({xs}) then {end}\n        else {step}\n    }}\n"
            f"    go(0{', ' + start if start else ''})\n}}")


JOINED = "fn all(rows: Seq[Text]): Text\n    failed ⇔ false\n" + walk("Text", "t: Text", "go(i + 1, t ++ rows[i] ++ \";\")", "\"\"", "t", "rows") + "\n"


def fold(step, want="accept", *calls):
    return f("n: ℕ", "ℕ", "{\n    let empty: Set[ℕ] ≔ ∅\n    let some: Set[ℕ] ≔ {1, 2}\n    remaining(n, some, { k ↦ k + 2 | k ∈ some }) + remaining(n, empty, { k ↦ k | k ∈ empty })\n}", *calls, contract="", more=FOLD.replace("STEP", step), want=want)


TURN = "fn(j: port.Io; k: ℤ): ℤ !{j!get}"
PICKED = "impl fn one(io: port.Io; n: ℤ): ℤ !{io!get} ≔ io!get(n)\nimpl fn two(io: port.Io; n: ℤ): ℤ !{io!get} ≔ io!get(n + 1)\n"


RANGES = "fn h(xs: Seq[ℤ]): Seq[ℤ]\n    failed ⇔ false\n≔ xs ++ [7]\nfn e(k: ℤ): Set[ℤ]\n    failed ⇔ false\n≔ {k, k + 2}\n"

OPEN = ("record Free {\n    act: fn(x: ℤ): ℤ\n        failed ⇔ false\n}\n"
        "fn above(g: fn(x: ℤ): ℤ\n        failed ⇔ false\n        post result > x): ℤ\n    failed ⇔ false\n≔ g(1)\n"
        "fn shift(n: ℤ): (fn(x: ℤ): ℤ\n        failed ⇔ false)\n    failed ⇔ false\n≔ x ↦ x + hidden(n)\n"
        "fn higher(n: ℤ): (fn(x: ℤ): ℤ\n        failed ⇔ false\n        post result > x)\n    failed ⇔ false\n≔ shift(n)\n"
        "fn hidden(n: ℤ): ℤ\n    failed ⇔ false\n≔ ∑(i ∈ {n}) i\n")
TIED = ("record Fun {\n    k: ℤ\n    act: fn(x: ℤ): ℤ\n        failed ⇔ false\n        post result = x + k\n}\n"
        "record Funs {\n    k: ℤ\n    acts: Seq[fn(x: ℤ): ℤ\n        failed ⇔ false\n        post result = x + k]\n}\n"
        "fn hidden(n: ℤ): ℤ\n    failed ⇔ false\n≔ ∑(i ∈ {n}) i\n")

# hidden は、値についての契約がないので、受け取る側に検査が残る。
REGIONS = ("fn h(xs: Seq[ℕ]): Seq[ℕ]\n    failed ⇔ false\n≔ xs ++ [7, 8]\nfn e(n: ℕ): Set[ℕ]\n    failed ⇔ false\n≔ {n, n + 2}\n"
           "fn hidden(k: ℕ): ℕ\n    failed ⇔ false\n≔ total({k})\nfn total(s: Set[ℕ]): ℕ\n    failed ⇔ false\n≔ ∑(x ∈ s) x\n")

# 中の関数型の契約が、同じ宣言の仮引数 n を使う
HELD = ("type O[T] ≔ N | S(T)\nrecord R[T] {\n    v: T\n}\n"
        "fn us(n: ℤ, gs: Seq[(fn(x: ℤ): ℤ\n    post result ≥ n)]): ℤ\n    post result ≥ n\n≔ if 0 ∈ indices(gs) then gs[0](n) else n\n"
        "fn mk(n: ℤ): Seq[(fn(x: ℤ): ℤ\n    post result ≥ n)] ≔ [x ↦ n]\n"
        "fn ou(n: ℤ, o: O[(fn(x: ℤ): ℤ\n    post result ≥ n)]): ℤ\n    post result ≥ n\n≔ match o {\n    N ↦ n\n    S(g) ↦ g(0)\n}\n"
        "fn ru(n: ℤ, o: R[(fn(x: ℤ): ℤ\n    post result ≥ n)]): ℤ\n    post result ≥ n\n≔ o.v(0)\n")

FALLS = "fn h(n: ℕ): ℕ\n    failed ⇔ n = 0\n≔ if n = 0 then fail 1 else n\n"
LACKS = "fn h(n: ℕ): ℕ or none\n    failed ⇔ false\n≔ if n > 0 then n else none\n"


def proof(text, want="accept"):
    """公開しない関数と証明だけのモジュール。"""
    return {"m.spec.wh": "", "m.wh": text + "{ auto }\n"}, (), want


FIRST = "fn first[T](xs: Seq[T]): T or none\n    defined ⇔ 0 ∈ indices(xs)\n    failed ⇔ false\n    post result = xs[0]\n"

LENGTHS = {
    "seqs.spec.wh": "// 要素の数\nfn len[A](xs: Seq[A]): ℕ\n    post result = ∑(i ∈ indices(xs)) 1\nfn isEmpty[A](xs: Seq[A]): Bool\n    post result ⇔ 0 ∉ indices(xs)\n"
        "proof lenValue[A](xs: Seq[A])\n    post len(xs)↓\n    post len(xs) = ∑(i ∈ indices(xs)) 1\nproof emptyValue[A](xs: Seq[A])\n    post isEmpty(xs)↓\n    post isEmpty(xs) = (0 ∉ indices(xs))\n",
    "seqs.wh": "impl fn len[A](xs: Seq[A]): ℕ ≔ ∑(i ∈ indices(xs)) 1\nimpl fn isEmpty[A](xs: Seq[A]): Bool ≔ 0 ∉ indices(xs)\nimpl proof lenValue[A](xs: Seq[A]) { auto }\nimpl proof emptyValue[A](xs: Seq[A]) { auto }\n",
}


def fields(body, want="proved"):
    """種類ごとに要素の数が決まるレコードの項目を読む。"""
    formed = "fn formed(k: K, xs: Seq[ℕ]): Bool\n    post result = (match k {\n        A ↦ true\n        B ↦ 0 ∈ indices(xs)\n        C ↦ 1 ∈ indices(xs)\n    })\n≔ match k {\n    A ↦ true\n    B ↦ 0 ∈ indices(xs)\n    C ↦ 1 ∈ indices(xs)\n}\n"
    types = "type K ≔ A | B | C\nrecord E {\n    kind: K\n    parts: { ps ∈ Seq[ℕ] | formed(kind, ps) }\n}\n"
    return ({"m.spec.wh": "", "m.wh": types + formed + f"fn f(e: E, n: ℕ): ℕ\n{'' if body[0] == '{' else '≔ '}{body}\n"}, (), want)


def taking(body, *runs):
    """型引数の結果を、契約のある関数型で受け取る。first は最初の要素。"""
    return ({"m.spec.wh": "fn first[T](xs: Seq[T]): T or none\n    defined ⇔ 0 ∈ indices(xs)\nfn f(n: ℤ): ℤ\n",
             "m.wh": "impl fn first[T](xs: Seq[T]): T or none ≔ if 0 ∈ indices(xs) then xs[0] else none\nfn up(x: ℤ): ℤ\n≔ x + 1\n"
                     f"impl fn f(n: ℤ): ℤ {body}\n"}, runs, "accept")


def loop(body, *runs, state="", want="accept"):
    """空でない列では go の値を返す関数。go は末尾で自分を呼び、反復になる。"""
    more = ", a: ℤ" if state else ""
    return ({"m.spec.wh": "fn f(xs: Seq[ℤ]): ℤ\n    post result = 7\n",
             "m.wh": f"fn go(xs: Seq[ℤ], i: ℕ{more}): ℤ\n≔ {body}\nimpl fn f(xs: Seq[ℤ]): ℤ ≔ if 0 ∈ indices(xs) then go(xs, 0{state}) else 7\n"}, runs, want)


def sized(text, want="proved"):
    """別のモジュールの seqs.len と seqs.isEmpty を使う、公開しない宣言だけのモジュール。"""
    return {**LENGTHS, "m.spec.wh": "", "m.wh": "use seqs\n\n" + text + "\n"}, (), want


def induction(text, step, want="accept"):
    return {"m.spec.wh": "", "m.wh": text + "{\n" + step + "}\n"}, (), want


def rows(state, step, start, claim, want="accept", item="ℕ"):
    """列 xs を順にたどる反復 g についての証明。"""
    return proof(f"fn g(xs: Seq[{item}]): {state}\n    {FAILS}\n{{\n    fn go(i: ℕ, out: {state}): {state}\n    {{\n        if i ∉ indices(xs) then out else go(i + 1, {step})\n    }}\n    go(0, {start})\n}}\n"
                 f"proof p(xs: Seq[{item}], x: {item})\n    post {claim}\n", want)


def performing(given, body, value, limit=" !{io!get}", want="accept", types=""):
    """作用のある関数を given で受け、body の式で呼ぶ関数 g。入口が value を渡して呼ぶ。"""
    head = f"fn g(io: port.Io; {given}, n: ℤ): ℤ{limit}"
    return files(want, **OUTSIDE, main_entry="on sys\nuse m\n\nimpl fn main(io: port.Io; n: ℤ): ℤ !{io!get, io!put} {\n    m.g!(io; " + value + ", n)\n}\n",
                 m_spec=f"on sys\n\n{types}fn one(io: port.Io; n: ℤ): ℤ !{{io!get}}\nfn two(io: port.Io; n: ℤ): ℤ !{{io!get}}\n{head}\n", m=f"on sys\n\n{PICKED}impl {head} ≔ {body}\n")


SUM = f"fn sum(n: ℕ): ℕ\n    {FAILS}\n≔ if n = 0 then 0 else n + sum(n − 1)\n"
FLIPS = f"type T ≔ L | N(T, ℕ, T)\nfn flip(t: T): T\n    {FAILS}\n≔ match t {{\n    L ↦ L\n    N(a, x, b) ↦ N(flip(b), x, flip(a))\n}}\n"
BOTH = "    match t {\n        L ↦ assert flip(L) = L\n        N(a, _, _) ↦ p(a)\n    }\n    match t {\n        L ↦ assert flip(L) = L\n        N(_, _, b) ↦ p(b)\n    }\n"
SEQS = "proof p(xs: Seq[ℕ], ys: Seq[ℕ], zs: Seq[ℕ], x: ℕ, n: ℕ)\n"

FEATURES = [
    # 01 ソースと字句
    ("01§3", "名前、予約語、コメント", [f("aB2: ℤ", "ℤ", "aB2 // 説明", ("3", "ret 3"))]),
    ("01§4", "整数、小数の数", [f("", "ℤ", "007", ("", "ret 7")), f("", "Bool", "0.50 = 0.5", ("", "ret true"))]),
    ("01§5", "文字列とエスケープ", [f("", "Text", '"日\\n\\"" ++ "\\t"', ("", 'ret "日\\n\\"\\t"'))]),

    # 02 式と末尾式
    ("02§1", "改行をまたぐ式", [f("a: ℤ, b: ℤ", "ℤ", "{\n    let x: ℤ ≔ a −\n        b\n    x\n}", ("5, 2", "ret 3"))]),
    ("02§2", "演算子の優先順位", [f("a: ℤ, b: ℤ", "ℤ", "a − b × 2 + −a", ("1, 2", "ret -4"))]),
    ("02§3", "式の中の if", [f("n: ℤ", "ℤ", "(if n > 0 then n else 0) + 1", ("3", "ret 4"))]),
    ("02§3", "枝の中の let", [
        f("n: ℤ", "ℤ", "{\n    if n > 0 then\n        let m: ℤ ≔ n + 1\n        m × 2\n    else 0\n}", ("3", "ret 8")),
        f("n: ℤ", "ℤ", "{\n    let v: ℤ ≔ if n > 0 then\n        let m: ℤ ≔ n + 1\n        m × 2\n    else 0\n    v + 1\n}", ("3", "ret 9"))]),
    ("02§3", "if let", [
        f("n: ℤ", "ℤ", "if let x: ℤ ≔ g(n) then x else 0", ("3", "ret 3"), ("-1", "ret 0"), more=HALF),
        f("n: ℤ", "ℤ", "{\n    let v: ℤ ≔ if let x: ℤ ≔ g(n) then x else 0\n    v + 1\n}", ("3", "ret 4"), more=HALF),
        f("n: ℤ", "ℤ", "if let x: ℤ ≔ g(n) or g(n + 5) then x else 0", ("-1", "ret 4"), more=HALF)]),
    ("02§3", "匿名関数", [
        f("n: ℤ", "ℤ", "{\n    let h: fn(x: ℤ): ℤ failed ⇔ false ≔ x ↦ x + n\n    h(1)\n}", ("2", "ret 3")),
        f("n: ℤ", "ℤ", "{\n    let h: fn(x: ℤ, y: ℤ): ℤ failed ⇔ false ≔ (x, y) ↦ x − y\n    h(n, 1)\n}", ("2", "ret 1")),
        # 囲む関数を呼ぶ。匿名関数の先頭へは戻らない。
        f("n: ℕ", "ℤ", "g(n, 1)", ("3", "ret 6"),
          more="fn g(n: ℤ, m: ℤ): ℤ\n    failed ⇔ false\n≔ if n ≤ 0 then m else twice(n, m, (a, b) ↦ g(a − 1, a × b))\n"
               "fn twice(a: ℤ, b: ℤ, h: fn(a: ℤ, b: ℤ): ℤ failed ⇔ false): ℤ\n    failed ⇔ false\n≔ h(a, b)\n")]),
    ("02§3", "組", [
        f("n: ℤ", "(ℤ, Bool)", "(n, n > 0)", ("2", "ret (2, true)")),
        f("n: ℤ", "ℤ", "{\n    let (x: ℤ, y: ℤ) ≔ (n, n + 1)\n    x × y\n}", ("2", "ret 6")),
        f("n: ℤ", "ℤ", "{\n    let p: (ℤ, ℤ) ≔ (n, 1)\n    let (x: ℤ, _: ℤ) ≔ p\n    x\n}", ("2", "ret 2")),
        f("n: ℤ", "ℤ", "{\n    let (x: ℕ, _: ℤ) ≔ (n, 1)\n    x\n}", want="reject"),
        f("n: ℤ", "ℤ", "{\n    let (x: ℤ, y: ℤ) ≔ if n > 0 then (n, 1) else (1, n)\n    x − y\n}", ("3", "ret 2"), ("-3", "ret 4"))]),
    ("02§3", "match", [
        f("h: Health", "ℕ", "match h { Hp(n) ↦ n }", ("Hp(3)", "ret 3"), types=HEALTH),
        f("t: Tree", "ℤ", "match t {\n    Fork(_, n, _) ↦ n\n    _ ↦ 0\n}", ("Fork(Leaf, 4, Leaf)", "ret 4"), types=TREE),
        f("t: Tree", "ℤ", "{\n    let v: ℤ ≔ match t {\n        Fork(_, n, _) ↦ n\n        Leaf ↦ 0\n    }\n    v + 1\n}", ("Leaf", "ret 1"), types=TREE)]),
    ("02§4", "入れ子のパターン", [
        f("t: Tree", "ℤ", "match t {\n    Fork(Fork(_, n, _), _, _) ↦ n\n    _ ↦ 0\n}", ("Fork(Fork(Leaf, 4, Leaf), 1, Leaf)", "ret 4"), ("Leaf", "ret 0"), types=TREE),
        f("t: Tree", "Tree", "{\n    let Fork(Fork(_, n, _), _, _) ≔ t?\n    Fork(Leaf, n, Leaf)\n}", ("Fork(Fork(Leaf, 4, Leaf), 1, Leaf)", "ret Fork(Leaf, 4, Leaf)"), types=TREE)]),
    ("02§4", "パターンのケース名と変数", [
        f("d: Door, n: ℕ", "Bool", "match (d, n) {\n    (Open, _) ↦ true\n    (Closed, _) ↦ false\n    (Locked(k), m) ↦ k = m\n}",
          ("Open, 3", "ret true"), ("Closed, 3", "ret false"), ("Locked(2), 2", "ret true"), ("Locked(2), 3", "ret false"), types=DOOR),
        f("d: Door, n: ℕ", "Bool", "match (d, n) {\n    (Open, _) ↦ true\n    (Locked(k), m) ↦ k = m\n}", want="reject", types=DOOR),
        f("d: Door, n: ℕ", "Bool", "match (d, n) { (Open, _) ↦ true }", want="reject", types=DOOR),  # Closed と Locked(_) が残る
        f("d: Door, n: ℕ", "Bool", "match (d, n) { (Opne, _) ↦ true }", want="reject", types=DOOR),  # Opne というケースはない
        f("d: Door, n: ℕ", "Bool", "match (d, n) { (Locked, _) ↦ true }", want="reject", types=DOOR),  # 中身のパターンが要る
        f("d: Door, n: ℕ", "Bool", "match (d, n) { (_, Open) ↦ true }", want="reject", types=DOOR),  # ℕ の位置にあるケース
        f("d: Door, n: ℕ", "Bool", "match (d, n) { (open, _) ↦ true }", want="reject", types=DOOR),  # open を使わない
        f("d: Door, n: ℕ", "Bool", "match (d, n) { (door, _) ↦ door = Open }", ("Open, 3", "ret true"), ("Closed, 3", "ret false"), types=DOOR),
        f("d: Door, n: ℕ", "Bool", "match (d, n) { pair ↦ pair = (Open, 3) }", ("Open, 3", "ret true"), ("Open, 2", "ret false"), types=DOOR),
        f("d: Door, n: ℕ", "Bool", "match (d, n) { (_, _) ↦ true }", ("Closed, 3", "ret true"), types=DOOR),
        f("e: Event", "ℕ", "match e {\n    Changed(Open) ↦ 1\n    Changed(door) ↦ if door = Closed then 2 else 3\n}",
          ("Changed(Open)", "ret 1"), ("Changed(Closed)", "ret 2"), ("Changed(Locked(0))", "ret 3"), types=DOOR)]),
    ("03§5", "ケース名は大文字で始める", [
        f("n: ℤ", "ℤ", "n", want="reject", types="type Door ≔ open | Closed\n"),
        f("n: ℤ", "ℤ", "n", want="reject", types="type Door ≔ Open | closed(ℕ)\n")]),
    ("04§4", "パターンの変数の使用と重複", [
        f("d: Door", "ℕ", "match d {\n    Locked(k) ↦ 0\n    _ ↦ 1\n}", want="reject", types=DOOR),
        f("p: (ℕ, ℕ)", "ℕ", "match p { (x, x) ↦ x }", want="reject"),
        # 外側と同じ名前は、比べずに新しく束縛する。
        f("d: Door, k: ℕ", "ℕ", "match d {\n    Locked(k) ↦ k\n    _ ↦ k + 1\n}", ("Locked(2), 5", "ret 2"), ("Open, 5", "ret 6"), types=DOOR),
        # 項目名と、束縛し直した同じ名前は、使ったことにならない。
        f("d: Door, b: Box", "ℕ", "match d {\n    Locked(k) ↦ b.k\n    _ ↦ 1\n}", want="reject", types=DOOR),
        f("d: Door", "ℕ", "match d {\n    Locked(k) ↦\n        let k: ℕ ≔ 3\n        k\n    _ ↦ 1\n}", want="reject", types=DOOR),
        f("d: Door", "ℕ", "{\n    let Locked(k) ≔ d?\n    0\n}".replace("ℕ", "ℕ"), want="reject", types=DOOR),
        f("c: Char", "ℤ", "{\n    let Code(n) ≔ c\n    0\n}", want="reject"),
        # 型を書いた変数は、使わなくてもよい。
        f("n: ℤ", "ℤ", "{\n    let x: ℤ ≔ n\n    let (y: ℤ, z: ℤ) ≔ (n, 1)\n    n\n}", ("2", "ret 2"))]),
    ("02§4", "組に対する match", [
        f("h: Health, d: Damage", "ℤ", "match (h, d) { (Hp(n), Power(x)) ↦ n − x }", ("Hp(5), Power(2)", "ret 3"), types=HEALTH)]),
    ("02§3", "失敗の詰め替え fail { … }", [
        f("n: ℤ", "ℕ", "{\n    let x: ℤ ≔ g(n) fail { _ ↦ 7 }\n    if x < 0 then 0 else x\n}", ("3", "ret 3"), ("-1", "fail 7"), more=FALL, contract="may fail"),
        f("n: ℤ", "Out", "{\n    let _: Reply ≔ g(n) fail { Err(e) ↦ Declined(e) }\n    ret Paid\n}", ("3", "ret Paid"), ("-1", "fail Declined(-1)"), types=OUT, more=SETTLE, contract="may fail; post failed ⇔ result ≠ Paid"),
        f("n: ℤ", "Out", "{\n    let _: Reply ≔ g(n) fail { Err(e) ↦ Declined(e) }\n    ret Paid\n}", types=OUT, more=SETTLE.replace("    post failed ⇔ result ≠ Ok\n", ""), contract="may fail", want="reject"),
        f("n: ℤ", "ℤ", "g(n) fail { j ↦ h(x ↦ x + j, 9) }", ("3", "ret 3"), ("-1", "fail 8"), more=FALL + "fn h(k: fn(ℤ): ℤ, x: ℤ): ℤ ≔ k(x)\n", contract="may fail"),
        f("n: ℤ", "ℤ", "g(n) fail { none ↦ 5 } or 6", ("0", "fail 5"), ("1", "ret 6"), ("2", "fail 2"), ("3", "ret 3"), more=FOUR, contract="may fail"),
        f("n: ℤ", "ℤ", "g(n) or 6", ("0", "ret 6"), ("1", "ret 6"), ("2", "fail 2"), more=FOUR, contract="may fail"),
        f("n: ℤ", "ℤ", "g(n) fail { _ ↦ 1 }", more=FOUR, contract="may fail", want="reject")]),
    ("02§3", "or", [
        f("n: ℤ", "ℤ", "g(n) or 0", ("3", "ret 3"), ("-1", "ret 0"), more=HALF),
        f("n: ℤ", "ℤ", "{\n    let v: ℤ ≔ g(n) or 0\n    v\n}", ("-1", "ret 0"), more=HALF),
        f("n: ℤ", "ℤ", "(g(n) or 0) + 1", ("-1", "ret 1"), more=HALF),
        f("n: ℤ", "ℤ or none", "g(n) or g(−n)", ("-2", "ret 2"), ("0", "ret none"), more=HALF),
        f("n: ℤ", "ℕ", "{\n    let xs: Seq[ℕ] ≔ g(n) or []\n    if 0 ∈ indices(xs) then xs[0] else 7\n}", ("3", "ret 3"), ("-1", "ret 7"),
            more="fn g(n: ℤ): Seq[ℕ] or none\n    failed ⇔ false\n{\n    if n ≥ 0 then [n] else none\n}\n"),
        f("n: ℤ", "ℤ", "n or 0", want="reject")]),

    # 03 ファイルと宣言
    ("03§2", "モジュールの分割", [({"m.spec.wh": f"fn f(n: ℤ): ℤ\n    {FAILS}\n", "m.wh/a.wh": "impl fn f(n: ℤ): ℤ ≔ g(n)\n", "m.wh/b.wh": UP}, (("1", "ret 2"),), "accept")]),
    ("03§2", "use と as", [({"m.spec.wh": f"fn f(n: ℤ): ℤ\n    {FAILS}\n", "m.wh": "use k as j\n\nimpl fn f(n: ℤ): ℤ ≔ j.g(n)\n",
                             "k.spec.wh": f"fn g(n: ℤ): ℤ\n    {FAILS}\n", "k.wh": "impl fn g(n: ℤ): ℤ ≔ n + 1\n"}, (("1", "ret 2"),), "accept")]),
    ("03§4", "関数型の仮引数", [
        f("n: ℤ, h: fn(x: ℤ): ℤ failed ⇔ false", "ℤ", "h(n)"),
        f("n: ℤ", "ℤ", "apply(n, g)", ("2", "ret 3"), more=UP + "fn apply(n: ℤ, h: fn(x: ℤ): ℤ failed ⇔ false): ℤ\n    failed ⇔ false\n≔ h(n)\n")]),
    ("03§1", "関数を返す関数", [
        f("n: ℤ", "ℤ", "{\n    let h: fn(x: ℤ): ℤ failed ⇔ false ≔ make(n)\n    h(1)\n}", ("2", "ret 3"),
          more="fn make(n: ℤ): (fn(x: ℤ): ℤ failed ⇔ false)\n    failed ⇔ false\n≔ x ↦ x + n\n"),
        # 渡した関数を、呼び出し先が結果の中に残す。
        f("n: ℤ, m: ℤ", "ℤ", "{\n    let g: (fn(x: ℤ): ℤ failed ⇔ false) ≔ twice(x ↦ x × n + m)\n    let h: (fn(x: ℤ): ℤ failed ⇔ false) ≔ twice(x ↦ x − n)\n    g(h(m))\n}", ("3, 5", "ret 11"),
          more="fn twice(g: fn(x: ℤ): ℤ failed ⇔ false): (fn(x: ℤ): ℤ failed ⇔ false)\n    failed ⇔ false\n≔ x ↦ g(g(x))\n")]),
    ("03§4", "部分型 { x ∈ T | P }", [
        f("n: Few", "Few", "if n > 0 then n − 1 else 0", ("3", "ret 2"), types="type Few ≔ { n ∈ ℕ | n < 9 }\n"),
        f("xs: { s ∈ Seq[ℤ] | 0 ∈ indices(s) }", "ℤ", "xs[0]", ("[4]", "ret 4")),
        f("n: ℤ", "Seq[{ x ∈ ℤ | x > 0 }]", "[1, 2]", ("0", "ret [1, 2]")),
        f("n: ℤ", "Seq[{ x ∈ ℤ | x > 0 }]", "[1, 0]",want="reject"),
        f("xs: Seq[{ x ∈ ℤ | x > 0 }]", "{ x ∈ ℤ | x ≥ 0 }", "if 0 ∈ indices(xs) then xs[0] else 0", ("[4]", "ret 4")),
        f("a: ℕ, b: { x ∈ ℕ | x < a }", "ℕ", "a − b", ("5, 2", "ret 3")),
        f("a: ℕ, b: { x ∈ ℕ | x < a }", "ℕ", "a − b", ("5, 5", "")),
        f("xs: Seq[ℤ], i: { k ∈ indices(xs) | xs[k] > 0 }", "{ x ∈ ℤ | x > 0 }", "xs[i]", ("[5, 6], 1", "ret 6")),
        f("n: ℤ", "ℤ", "g([5, −1], 1)",want="reject",more="fn g(xs: Seq[ℤ], i: { k ∈ indices(xs) | xs[k] > 0 }): ℤ\n    failed ⇔ false\n≔ xs[i]\n"),
        f("a: ℕ", "{ x ∈ ℕ | x > a }", "a + 1", ("5", "ret 6")),
        f("a: ℕ", "ℕ", "{\n    let b: { x ∈ ℤ | x > a } ≔ g(a)\n    b − a\n}", ("5", "ret 1"),more="fn g(a: ℕ): { x ∈ ℕ | x > a }\n    failed ⇔ false\n≔ a + 1\n"),
        f("n: ℤ", "ℤ", "{\n    let b: { x ∈ ℤ | x > n } ≔ g(n + 1)\n    b\n}", ("5", "ret 6"),more=SAME),
        f("n: ℤ", "ℤ", "n",want="reject",types="type A ≔ { n ∈ ℤ | g(n) }\n",public="fn g(n: A): Bool\n    failed ⇔ false\n",more="impl fn g(n: A): Bool ≔ n > 0\n")]),
    ("03§5", "型引数を持つ部分型", [f("xs: Full[ℤ]", "ℤ", "xs[0]", ("[4]", "ret 4"), types="type Full[T] ≔ { s ∈ Seq[T] | 0 ∈ indices(s) }\n"),
        f("n: ℤ", "ℤ", "head([n, 1])", ("4", "ret 4"),more="fn head[T](xs: { s ∈ Seq[T] | 0 ∈ indices(s) }): T\n    failed ⇔ false\n≔ xs[0]\n")]),
    ("03§5", "直和型、再帰する直和型", [f("n: ℤ", "Tree", "Fork(Leaf, n, Leaf)", ("4", "ret Fork(Leaf, 4, Leaf)"), types=TREE)]),
    ("03§5", "型引数を持つデータ", [
        f("n: ℤ", "Maybe[ℤ]", "Some(n)", ("4", "ret Some(4)"), types="type Maybe[T] ≔ Some(T) | Nothing\n"),
        f("n: ℤ", "ℤ", "{\n    let p: Pair[ℤ] ≔ Pair { a ≔ n, b ≔ 1 }\n    p.a + p.b\n}", ("4", "ret 5"), types="record Pair[T] {\n    a: T\n    b: T\n}\n"),
        f("n: ℤ", "Maybe[Bool]", "{\n    let Some(x) ≔ g(n)?\n    Some(x > 1)\n}", ("0", "ret Nothing"), ("2", "ret Some(true)"), types="type Maybe[T] ≔ Some(T) | Nothing\n",
          more="fn g(n: ℤ): Maybe[ℤ]\n    failed ⇔ false\n≔ if n > 0 then Some(n) else Nothing\n"),
        f("n: ℤ", "Res[Bool]", "{\n    let Good(x) ≔ g(n)?\n    Good(x > 1)\n}", ("0", "ret Bad(7)"), ("2", "ret Good(true)"),types="type Res[T] ≔ Good(T) | Bad(ℕ) | Odd\n",more="fn g(n: ℤ): Res[ℤ]\n    failed ⇔ false\n≔ if n > 0 then Good(n) else Bad(7)\n"),
        f("n: ℤ", "Res[Bool]", "{\n    let Good(Some(x)) ≔ g(n)?\n    Good(x > 1)\n}",want="reject",types="type Res[T] ≔ Good(T) | Bad(ℕ)\ntype Opt ≔ Some(ℤ) | Nothing\n",more="fn g(n: ℤ): Res[Opt]\n    failed ⇔ false\n≔ if n > 0 then Good(Some(n)) else Bad(7)\n")]),
    # 呼び出しの後でも、必ず終わると分かれば、破る入力を示して拒否する。契約から分からない値を、都合よく決めない。
    ("08§5", "必ず終わる呼び出しの後の反例", [
        f("n: ℤ", "ℤ", "g(−1)", want="reject", more="fn g(n: ℤ): ℤ\n    failed ⇔ n < 0\n≔ if n < 0 then fail 0 else n\n"),
        f("n: ℤ", "ℤ", "g(n)", want="reject", more="fn g(n: ℤ): ℤ\n    failed ⇔ n < 0\n≔ if n < 0 then fail 0 else n\n"),
        f("n: ℤ", "ℤ", "if n > 3 then g(n) else n", ("5", "ret 5"), more="fn g(n: ℤ): ℤ\n    failed ⇔ n < 0\n≔ if n < 0 then fail 0 else n\n"),
        f("n: ℤ", "ℤ", "g(n)", want="reject", contract="failed ⇔ false; post result > n", more="fn g(n: ℤ): ℤ\n    failed ⇔ false\n    post result = n\n≔ n\n"),
        f("n: ℤ", "ℤ", "g(n)", ("1", "ret 2"), contract="failed ⇔ false; post result > n", more="fn g(n: ℤ): ℤ\n    failed ⇔ false\n≔ n + 1\n"),
        f("n: ℤ", "ℤ", "if g(n) > 100 then −1 else 1", ("1", "ret 1"), ("101", "violation post"), contract="failed ⇔ false; post result ≥ 0", more="fn g(n: ℤ): ℤ\n    failed ⇔ false\n≔ n\n"),
        f("n: ℤ", "ℤ", "o(n) or 0", want="reject", contract="failed ⇔ false; post result > 0", more="fn o(n: ℤ): ℤ or none\n    failed ⇔ false\n    defined ⇔ n > 0\n    post result = n\n≔ if n > 0 then n else none\n"),
        f("n: ℤ", "ℤ", "o(n) or 0", ("1", "ret 1"), contract="failed ⇔ false; post result = n", more="fn o(n: ℤ): ℤ or none\n    failed ⇔ false\n≔ n\n"),
        f("n: ℤ", "ℤ", "g(n)", contract="failed ⇔ false; post result > n", more="fn g(n: ℤ): ℤ\n    failed ⇔ false\n    post result = n\n≔ g(n + 1)\n")]),
    ("05§3", "名前の関数を、組み立てた値や選んだ値から取り出して呼ぶ", [
        f("n: ℤ", "ℤ", "match (inc, n) {\n    (h, k) ↦ h(k)\n}", ("3", "ret 4"), more="fn inc(n: ℤ): ℤ\n    failed ⇔ false\n≔ n + 1\n"),
        f("n: ℤ", "ℤ", "match (if n > 0 then Some(inc) else Nil) {\n    Some(h) ↦ h(n)\n    Nil ↦ 0\n}", ("3", "ret 4"), ("-3", "ret 0"), types="type O[T] ≔ Some(T) | Nil\n", more="fn inc(n: ℤ): ℤ\n    failed ⇔ false\n≔ n + 1\n"),
        f("n: ℤ", "ℤ", "{\n    let Just(h) ≔ Just(inc)\n    h(n)\n}", ("3", "ret 4"), types="type J[T] ≔ Just(T)\n", more="fn inc(n: ℤ): ℤ\n    failed ⇔ false\n≔ n + 1\n"),
        f("n: ℤ", "ℤ", "(R { v ≔ inc, n ≔ 1 }).v(n)", ("3", "ret 4"), types="record R[T] {\n    v: T\n    n: ℤ\n}\n", more="fn inc(n: ℤ): ℤ\n    failed ⇔ false\n≔ n + 1\n"),
        f("n: ℤ", "ℤ", "match (x ↦ x + 1, n) {\n    (h, k) ↦ h(k)\n}", want="reject")]),
    ("09§3", "選んだ関数から作用の上限を決める", [
        f("b: Bool", "P", "ap!(if b then mk else mk2)", limit=" !{fresh P}", types="entity P\nentity Q\n", more="fn mk(): P !{fresh P} { fresh P }\nfn mk2(): P !{fresh P} { fresh P }\nfn mk3(): P !{fresh P, fresh Q} { fresh P }\nfn ap[E](g: fn(): P !E): P !E { g!() }\n"),
        f("b: Bool", "P", "ap!([mk, mk2][0])", limit=" !{fresh P}", types="entity P\nentity Q\n", more="fn mk(): P !{fresh P} { fresh P }\nfn mk2(): P !{fresh P} { fresh P }\nfn mk3(): P !{fresh P, fresh Q} { fresh P }\nfn ap[E](g: fn(): P !E): P !E { g!() }\n"),
        f("b: Bool", "P", "ap!(if b then mk else mk3)", limit=" !{fresh P, fresh Q}", types="entity P\nentity Q\n", more="fn mk(): P !{fresh P} { fresh P }\nfn mk2(): P !{fresh P} { fresh P }\nfn mk3(): P !{fresh P, fresh Q} { fresh P }\nfn ap[E](g: fn(): P !E): P !E { g!() }\n"),
        f("b: Bool", "P", "ap!(if b then mk else mk3)", limit=" !{fresh P}", want="reject", types="entity P\nentity Q\n", more="fn mk(): P !{fresh P} { fresh P }\nfn mk2(): P !{fresh P} { fresh P }\nfn mk3(): P !{fresh P, fresh Q} { fresh P }\nfn ap[E](g: fn(): P !E): P !E { g!() }\n")]),
    ("05§3", "型の位置に書いた、集合に決まらない式の拒否", [
        f("n: ℤ", "(ℕ, ℤ)", "g(n)", want="reject", more="fn g(n: ℤ): (g(n), ℤ)\n    failed ⇔ false\n≔ (n, 0)\n"),
        f("xs: Seq[ℤ]", "Bool", "xs ∈ Seq[{[]}]", want="reject"),
        f("xs: Seq[ℤ], k: ℤ", "Bool", "xs ∈ Seq[if k > 1 then {1} else (x ↦ {2})]", want="reject"),
        f("n: dom((x ↦ x))", "ℤ", "0", want="reject"),
        f("xs: Seq[ℤ]", "Bool", "xs ∈ Seq[(x ↦ x)]", want="reject"),
        f("xs: Seq[ℤ]", "Bool", "xs ∈ Seq[∑(j ∈ indices(xs)) {j}]", want="reject"),
        f("xs: Seq[ℤ]", "Bool", "xs ∈ Seq[−{1}]", want="reject"),
        f("n: ℤ", "ℤ", "{\n    fn go(i: ℕ): Seq[go(i)] ≔ []\n    n\n}", want="reject")]),
    ("08§3", "計算している途中の節を持つ型での関数の受け取りの拒否", [
        f("n: ℤ", "ℤ", "p([x ↦ x − 1])", want="reject", more="fn li(gs: Seq[fn(x: ℤ): ℤ\n        failed ⇔ false\n        post p([x ↦ x − 1]) > x]): ℤ\n    failed ⇔ false\n≔ if 0 ∈ indices(gs) then gs[0](1) else 0\nfn p(gs: Seq[fn(x: ℤ): ℤ\n        failed ⇔ false]): ℤ\n    failed ⇔ false\n≔ li(gs)\n"),
        f("n: ℤ", "ℤ", "hj(nam)", want="reject", more="fn hj(g: fn(x: ℤ): ℤ\n        failed ⇔ false\n        post result > hj(nam)): ℤ\n    failed ⇔ false\n≔ g(1)\nfn nam[T](x: T): T\n    failed ⇔ false\n≔ x\n")]),
    ("08§3", "契約の検査が自分に戻って終わらない関数の拒否", [
        f("n: ℤ", "ℤ", "4", contract="pre f(n) > 3; failed ⇔ false", want="reject"),
        f("n: ℤ", "ℤ", "4", contract="pre n > 0 ⇒ f(n − 1) > 3; failed ⇔ false", want="reject"),
        f("n: ℤ", "ℤ", "4", contract="failed ⇔ false; post f(n + 1) > 3", want="reject"),
        f("n: ℤ", "ℤ", "4", contract="failed ⇔ false; post g(n) > 3", want="reject", public="fn g(n: ℤ): ℤ\n    failed ⇔ false\n    post f(n) > 3\n", more="impl fn g(n: ℤ): ℤ ≔ 4\n"),
        f("n: ℤ", "ℤ", "4", contract="failed ⇔ false; post g(n) > 3", want="reject", public="fn g(n: ℤ): ℤ\n    failed ⇔ false\n", more="impl fn g(n: ℤ): ℤ ≔ f(n)\n"),
        f("n: ℤ", "ℤ", "4", contract="failed ⇔ false; post f(n) > 3", want="reject", public="proof ends(n: ℤ)\n    post f(n)↓\n", more="impl proof ends(n: ℤ) { auto }\n"),
        f("n: ℕ", "ℤ", "n", ("3", "ret 3"), contract="failed ⇔ false; post n > 0 ⇒ result = f(n − 1) + 1"),
        f("n: ℕ", "ℤ", "n", ("3", "ret 3"), contract="failed ⇔ false; post n > 0 ⇒ g(n − 1) = result − 1", public="fn g(n: ℕ): ℤ\n    failed ⇔ false\n    post f(n) = result\n", more="impl fn g(n: ℕ): ℤ ≔ n\n")]),
    ("06§3", "型から選んだ値についての量化", [
        f("k: ℤ", "Bool", "∀x ∈ { m ∈ ℤ | m > k }. x > k", ("3", "ret true")),
        f("k: ℤ", "Bool", "∀x ∈ { m ∈ ℕ | m < 10 }. x < k", ("10", "ret true"), ("9", "ret false")),
        f("k: ℤ", "Bool", "∀x ∈ { m ∈ ℕ | m < 10 ∧ m > k }. x > 3", ("3", "ret true"), ("2", "ret false")),
        f("k: ℤ", "Bool", "∃x ∈ { m ∈ ℕ | m < 10 ∧ m > k }. x > 3", ("8", "ret true"), ("9", "ret false")),
        f("k: ℤ", "Bool", "∀x, y ∈ { m ∈ ℕ | m < 3 ∧ m > k }. x = y", ("1", "ret true"), ("0", "ret false")),
        f("k: ℤ", "Bool", "∀s ⊆ { m ∈ ℕ | m < 3 }. s ⊆ {0, 1, k}", ("2", "ret true"), ("3", "ret false")),
        f("k: ℤ", "Bool", "∃x ∈ ({ m ∈ ℕ | m < 3 }, Bool). x = (k, true)", ("2", "ret true"), ("3", "ret false")),
        f("k: ℤ", "ℤ", "k", more="proof p(n: ℤ, k: ℤ)\n    pre n > k\n    post ∃x ∈ { m ∈ ℤ | m > k }. x = n\n{ auto }\n"),
        f("k: ℤ", "Bool", "{ m ∈ ℤ | m > k } = {k}", want="reject")]),
    ("08§3", "属さない、等しくない、含まれるという結論の証明", [
        proof("proof p(r: Set[ℤ])\n    pre r ⊆ {1, 2}\n    post 3 ∉ r\n    post r ≠ {3}\n    post r ⊆ {1, 2, 3}\n    post ∑(k ∈ r) 1 ≤ 2\n"),
        proof("proof p(xs: Seq[ℤ])\n    pre 0 ∈ indices(xs)\n    pre xs[0] = 3\n    post xs ≠ [0]\n"),
        proof("proof p(r: Set[ℤ])\n    pre r ⊆ {1, 2}\n    post 2 ∉ r\n", want="reject"),
        proof("proof p(xs: Seq[ℤ])\n    pre 0 ∈ indices(xs) ⇒ xs[0] = 3\n    post xs ≠ []\n", want="reject")]),
    ("03§2", "量化の中で、外側の値を使う匿名関数を渡す", [
        f("n: ℤ", "ℤ", "if ∃k ∈ {1, 4}. g(x ↦ x + k, n) = n + 4 then 1 else 0", ("2", "ret 1"), more="fn g(f: fn(ℤ): ℤ, x: ℤ): ℤ ≔ f(x)\n", contract=""),
        f("n: ℤ", "ℤ", "if ∀j ∈ {1, 2}. ∃k ∈ {j, 3}. g(x ↦ x × k, j) > n then 1 else 0", ("2", "ret 1"), ("3", "ret 0"), more="fn g(f: fn(ℤ): ℤ, x: ℤ): ℤ ≔ f(x)\n", contract="")]),
    ("05§5", "型から選んだ値と、組の型への所属", [
        f("k: ℤ", "Bool", "k ∈ { m ∈ ℤ | m > 3 }", ("4", "ret true"), ("3", "ret false")),
        f("k: ℤ", "Bool", "k ∉ { m ∈ { j ∈ ℕ | j > 2 } | m < 5 }", ("4", "ret false"), ("2", "ret true"), ("5", "ret true")),
        f("k: ℤ", "Bool", "(k, true) ∈ (ℕ, Bool)", ("0", "ret true"), ("-1", "ret false")),
        f("k: ℤ", "Bool", "[(k, 1)] ∈ Seq[(ℕ, {1, 2})]", ("0", "ret true"), ("-1", "ret false")),
        f("k: ℤ", "Bool", "B { x ≔ k } ∈ B[ℕ]", ("0", "ret true"), ("-1", "ret false"), more="record B[T] {\n    x: T\n}\n"),
        f("k: ℤ", "Bool", "(k, 1) ∈ (1, 2)", want="reject")]),
    ("09§2", "呼び出しの結果から取り出した関数の呼び出し", [
        f("n: ℤ", "ℤ", "mk(n)[0](5)", ("3", "ret 8"), more="fn mk(n: ℤ): Seq[(fn(x: ℤ): ℤ\n    post result ≥ x + n)] ≔ [x ↦ x + n]\n"),
        f("n: ℤ", "ℤ", "mk(n)[1](5)", ("3", "ret 8"), more="fn mk(n: ℤ): (ℤ ⇀ (fn(x: ℤ): ℤ\n    post result ≥ x + n)) ≔ {1 ↦ (x ↦ x + n)}\n"),
        f("n: ℤ", "ℤ", "mk(n, true)[0](5)", ("3", "ret 8"), more="fn mk[T](n: ℤ, y: T): Seq[(fn(x: ℤ): ℤ\n    post result ≥ x + n)] ≔ [x ↦ x + n]\n"),
        f("n: ℤ", "ℤ", "mk(n).v[0](5)", ("3", "ret 8"), more="record R[T] {\n    v: Seq[T]\n}\nfn mk(n: ℤ): R[(fn(x: ℤ): ℤ\n    post result ≥ x + n)] ≔ R { v ≔ [x ↦ x + n] }\n"),
        f("n: ℤ", "ℤ", "mk(n)[0](5)", want="reject", more="fn mk(n: ℤ): Seq[(fn(x: ℤ): ℤ or none)] ≔ [x ↦ x + n]\n")]),
    ("09§2", "値から取り出した関数の、値を渡さないことがあるという約束を見落とさない", [
        f("n: ℤ", "ℤ", "mk(n).v[0](5)", want="reject", more=MAYBE),
        f("n: ℤ", "ℤ", "mk(n).v[0](5) or 1", ("3", "ret 8"), more=MAYBE),
        f("n: ℤ", "ℤ", "{\n    let r: R[(fn(x: ℤ): ℤ or none)] ≔ mk(n)\n    r.v[0](5)\n}", want="reject", more=MAYBE),
        f("n: ℤ", "ℤ", "match pick(n) {\n    N ↦ 0\n    S(g) ↦ g(5)\n}", want="reject", more=MAYBE),
        f("n: ℤ", "ℤ", "match pick(n) {\n    N ↦ 0\n    S(g) ↦ g(5) or 1\n}", ("3", "ret 8"), more=MAYBE)]),
    ("09§2", "外側の値を使う契約の付いた関数を、型引数のある関数へ渡す", [
        f("n: ℤ", "ℤ", "id(mk(n))(3)", ("1", "ret 4"), contract="failed ⇔ false; post result ≥ 3 + n", want="proved", more=PASSED),
        f("n: ℤ", "ℤ", "two(mk(n), x ↦ x > n)(3)", ("1", "ret 4"), contract="failed ⇔ false; post result ≥ 3 + n", want="proved", more=PASSED),
        f("n: ℤ", "ℤ", "match pack(n) {\n    N ↦ 3 + n\n    S(g) ↦ id(g)(3)\n}", ("1", "ret 4"), contract="failed ⇔ false; post result ≥ 3 + n", want="proved", more=PASSED),
        f("n: ℤ", "ℤ", "id(box(n).v)(3)", ("1", "ret 4"), contract="failed ⇔ false; post result ≥ 3 + n", want="proved", more=PASSED)]),
    ("08§5", "受理した後で、補助関数の本体から成り立つと分かった検査を省くこと。受理するかどうかは変えない", [
        f("n: ℤ", "ℤ", "h(n)", ("2", "ret 9"), ("-2", "ret 9"), more="fn h(n: ℤ): ℤ ≔ n × n + 5\n", contract="post result ≥ 5", want="spared"),
        f("n: ℤ", "ℤ", "h(n)", ("2", "ret 7"), more="fn k(n: ℤ): ℤ ≔ 6\nfn h(n: ℤ): ℤ ≔ k(n) + 1\n", contract="post result = 7", want="spared"),
        f("xs: Seq[ℤ]", "ℤ", "h(xs, 0)", ("[3]", "ret 7"), more="fn h(xs: Seq[ℤ], i: ℕ): ℤ ≔ if i ∉ indices(xs) then 8 else 7\n", contract="pre xs = [3]; post result = 7", want="spared"),
        f("n: ℤ", "ℤ", "g(h(n))", ("2", "ret 5"), more="fn h(n: ℤ): ℤ ≔ 5\nfn g(n: ℤ): ℤ\n    pre n > 2\n≔ n\n", want="spared"),
        f("n: ℤ", "ℤ", "h(n)", ("2", "ret 7"), more="fn h(n: ℤ): ℤ ≔ if n > 5 then 8 else 7\n", contract="post result = 7"),
        proof("fn h(n: ℤ): ℤ ≔ n × n\nproof p(n: ℤ)\n    post h(n) ≥ 0\n", "reject")]),
    ("05§5", "型引数へ渡す関数の型が一致しなければ、契約を外した共通の型を作らずに拒否すること", [
        f("n: ℤ", "ℤ", "pick(mk(n), mk(n), x ↦ x > n)(3)", ("1", "ret 4"), ("5", "ret 8"), more=PASSED),
        f("n: ℤ", "ℤ", "pick(y ↦ y + n + 1, mk(n), x ↦ x > n)(3)", ("1", "ret 5"), ("5", "ret 8"), more=PASSED),
        f("n: ℤ", "ℤ", "pick(risky(n), y ↦ y + n + 1, x ↦ x > n)(3)", ("1", "ret 4"), ("5", "ret 9"), more=PASSED),
        f("n: ℤ", "ℤ", "pick(mk(n), y ↦ y + n − 1, x ↦ x > n)(3)", want="reject", more=PASSED),
        f("n: ℤ", "ℤ", "pick(mk(n), mk(n + 1), x ↦ x > n)(3)", want="reject", more=PASSED),
        f("n: ℤ", "ℤ", "pick(rare(n), mk(n), x ↦ x > n)(3) or 0", want="reject", more=PASSED),
        f("n: ℤ", "ℤ", "pick(mk(n), rare(n), x ↦ x > n)(3)", want="reject", more=PASSED)]),
    ("08§5", "反復の post の ∀ が、読み終えた要素から示せること", [
        f("xs: Seq[ℤ]", "ℤ", "{\n    fn go(i: ℕ, out: ℤ): ℤ\n    {\n        if i ∉ indices(xs) then out else go(i + 1, if xs[i] > out then xs[i] else out)\n    }\n    go(0, xs[0])\n}", ("[2, 5, 3]", "ret 5"), contract="failed ⇔ false; pre 0 ∈ indices(xs); post ∀k ∈ indices(xs). xs[k] ≤ result", want="proved")]),
    ("08§5", "反復で求めた総和、総乗、個数", [
        rounds("xs: Seq[ℤ]", "ℤ", "post result = (∑(k ∈ indices(xs)) xs[k])", "out: ℤ", "go(i + 1, out + xs[i])", "0", ("[2, 5, 3]", "ret 10")),
        rounds("xs: Seq[ℤ]", "ℤ", "post result = (∏(k ∈ indices(xs)) xs[k])", "out: ℤ", "go(i + 1, out × xs[i])", "1", ("[2, 5, 3]", "ret 30")),
        rounds("xs: Seq[ℤ], a: ℤ", "ℤ", "post result = (∑(k ∈ indices(xs) | xs[k] > a) xs[k])", "out: ℤ", "go(i + 1, if xs[i] > a then out + xs[i] else out)", "0", ("[2, 5, 3], 2", "ret 8")),
        rounds("xs: Seq[ℤ], a: ℤ", "ℤ", "post result = (∑(k ∈ indices(xs) | xs[k] = a) 1)", "out: ℤ", "go(i + 1, if xs[i] = a then out + 1 else out)", "0", ("[2, 5, 2], 2", "ret 2")),
        rounds("xs: Seq[ℤ]", "ℤ", "post result = (∑(k ∈ indices(xs)) xs[k])", "out: ℤ", "go(i + 1, out + xs[i] + 1)", "0", want="reject")]),
    ("08§5", "総和の範囲を一つ広げること", [
        proof("proof p(xs: Seq[ℤ], i: ℕ)\n    pre i ∈ indices(xs)\n    post (∑(k ∈ indices(xs) | k < i + 1) xs[k]) = (∑(k ∈ indices(xs) | k < i) xs[k]) + xs[i]\n"),
        proof("proof p(xs: Seq[ℤ], i: ℕ, o: ℤ)\n    pre i ∈ indices(xs) ∧ o = (∏(k ∈ indices(xs) | k < i) xs[k])\n    post o × xs[i] = (∏(k ∈ indices(xs) | k < i + 1) xs[k])\n"),
        proof("proof p(xs: Seq[ℤ], i: ℕ)\n    pre i ∉ indices(xs)\n    post (∑(k ∈ indices(xs) | k < i) xs[k]) = (∑(k ∈ indices(xs)) xs[k])\n"),
        proof("proof p(xs: Seq[ℤ])\n    post (∏(k ∈ indices(xs) | k < 0) xs[k]) = 1\n"),
        proof("proof p(xs: Seq[ℤ], i: ℕ)\n    pre i ∈ indices(xs)\n    post (∑(k ∈ indices(xs) | k < i + 1) xs[k]) = (∑(k ∈ indices(xs) | k < i) xs[k])\n", "reject"),
        proof("proof p(xs: Seq[ℤ], i: ℕ)\n    pre i ∈ indices(xs)\n    post (∑(k ∈ indices(xs) | k < i + 2) xs[k]) = (∑(k ∈ indices(xs) | k < i) xs[k]) + xs[i]\n", "reject")]),
    ("02§4", "前の post を、後の post で使うこと", [
        rounds("xs: Seq[ℤ], a: ℤ", "Seq[ℤ]", "post indices(result) = indices(xs); post ∀k ∈ indices(xs). result[k] = xs[k] + a", "out: Seq[ℤ]", "go(i + 1, out ++ [xs[i] + a])", "[]", ("[2, 5], 1", "ret [3, 6]")),
        rounds("xs: Seq[ℤ], a: ℤ", "Seq[ℤ]", "post ∀k ∈ indices(xs). result[k] = xs[k] + a", "out: Seq[ℤ]", "go(i + 1, out ++ xs)", "[]", want="reject")]),
    ("08§5", "つないだ列を、どちらの列の位置か決まらない番号で読むこと", [
        proof("proof p(xs: Seq[ℤ], ys: Seq[ℤ], i: ℕ, a: ℤ)\n    pre ∀k ∈ indices(ys). ys[k] ≥ a\n    pre ∀k ∈ indices(xs). xs[k] ≥ a\n    pre i ∈ indices(ys ++ xs)\n    post (ys ++ xs)[i] ≥ a\n"),
        proof("proof p(i: ℕ)\n    pre i ∈ {0, 1, 2}\n    post [2, 4, 6][i] = 2 × i + 2\n"),
        proof("proof p(i: ℕ)\n    pre i ∈ {0, 1, 2}\n    post [2, 4, 7][i] = 2 × i + 2\n", "reject"),
        proof("proof p(xs: Seq[ℤ], ys: Seq[ℤ], i: ℕ, a: ℤ)\n    pre ∀k ∈ indices(ys). ys[k] ≥ a\n    pre i ∈ indices(ys ++ xs)\n    post (ys ++ xs)[i] ≥ a\n", "reject")]),
    ("08§5", "途中で抜ける反復が、∀ と ∃ の真偽を返すこと", [
        rounds("xs: Seq[ℤ], a: ℤ", "Bool", "post result ⇔ (∀k ∈ indices(xs). xs[k] ≥ a)", "", "if xs[i] < a then false else go(i + 1)", "", ("[2, 5], 2", "ret true"), ("[2, 5], 3", "ret false"), out="true"),
        rounds("xs: Seq[ℤ], a: ℤ", "Bool", "post result ⇔ (∃k ∈ indices(xs). xs[k] = a)", "", "if xs[i] = a then true else go(i + 1)", "", ("[2, 5], 5", "ret true"), ("[2, 5], 3", "ret false"), out="false"),
        rounds("xs: Seq[ℤ], a: ℤ", "Bool", "post result ⇔ (∃k ∈ indices(xs). xs[k] = a)", "", "if xs[i] = a then true else go(i + 1)", "", out="true", want="reject")]),
    ("08§5", "最初に見つけた位置を返す反復で、それより前には無いこと", [
        rounds("xs: Seq[ℤ], a: ℤ", "ℕ or none", "defined ⇔ (∃k ∈ indices(xs). xs[k] = a); post ∀k ∈ indices(xs). k < result ⇒ xs[k] ≠ a", "", "if xs[i] = a then i else go(i + 1)", "", ("[2, 5, 5], 5", "ret 1"), ("[2, 5], 3", "ret none"), out="none"),
        rounds("xs: Seq[ℤ], a: ℤ", "ℕ or none", "post ∀k ∈ indices(xs). k < result ⇒ xs[k] ≤ a", "", "if xs[i] < a then i else go(i + 1)", "", ("[7, 1], 5", "violation post"), out="none", want="accept"),
        rounds("xs: Seq[ℤ], a: ℤ", "ℕ or none", "defined ⇔ (∀k ∈ indices(xs). xs[k] = a)", "", "if xs[i] = a then i else go(i + 1)", "", out="none", want="reject")]),
    ("05§3", "型の位置に書いた、総称レコードの値の項目", [
        f("xs: Seq[ℤ], n: ℤ", "Bool", "xs ∈ Seq[R { v ≔ {n} }.v]", more="record R[T] {\n    v: T\n}\n"),
        f("xs: Seq[ℤ]", "Bool", "xs ∈ Seq[∑(x ∈ {1, 2}) x]", want="reject"),
        f("xs: Seq[ℤ]", "Bool", "xs ∈ Seq[indices(xs) with { a ≔ 1 }]", want="reject"),
        f("xs: Seq[ℤ]", "Bool", "xs ∈ Seq[∀x ∈ ℕ. x ≥ 0]", want="reject")]),
    ("09§2", "値の中の関数型の契約が、型を書いた場所の値を使うこと", [
        f("n: ℤ", "ℤ", "us(n, [x ↦ n + 1])", ("-2", "ret -1"), ("3", "ret 4"), more=HELD),
        f("n: ℤ", "ℤ", "us(n, [x ↦ n − 1])", want="reject", more=HELD),
        f("n: ℤ", "ℤ", "us(n − 1, mk(n))", ("3", "ret 3"), more=HELD),
        f("n: ℤ", "ℤ", "us(n + 1, mk(n))", ("3", "violation post"), more=HELD),
        f("n: ℤ", "ℤ", "ou(n, S(x ↦ n))", ("3", "ret 3"), more=HELD),
        f("n: ℤ", "ℤ", "ou(n, S(x ↦ n − 2))", want="reject", more=HELD),
        f("n: ℤ", "ℤ", "ru(n, R { v ≔ x ↦ n })", ("3", "ret 3"), more=HELD),
        f("n: ℤ", "ℤ", "ru(n, R { v ≔ x ↦ x − n − 1 })", ("-2", "ret 1"), ("3", "violation post"), more=HELD)]),
    ("08§3", "契約が自分の関数を呼ぶ匿名関数の受け取りの拒否", [
        f("n: ℤ", "ℤ", "above(x ↦ x − 1)", want="reject", more="fn above(g: fn(x: ℤ): ℤ\n        failed ⇔ false\n        post result > f(x)): ℤ\n    failed ⇔ false\n≔ g(1)\n")]),
    ("03§5", "集合でない型引数を集合として使う宣言の拒否", [
        f("n: ℤ", "ℤ", "n", want="reject", types="type Res[T] ≔ Good(T) | Bad(Bad(ℕ))\n")]),
    ("03§5", "レコードの計算で決まる項目", [
        f("n: ℕ", "Bool", "{\n    let w: W ≔ W { hp ≔ n }\n    w.over\n}", ("0", "ret true"), types="record W {\n    hp: ℕ\n    over ≔ hp = 0\n}\n"),
        f("n: ℕ", "ℕ", "{\n    let w: W ≔ W { hp ≔ n }\n    w.a\n}", ("1", "ret 3"), types="record W {\n    hp: ℕ\n    a ≔ b + 1\n    b ≔ hp + 1\n}\n"),
        f("n: ℤ", "ℤ", "{\n    let w: W[ℤ] ≔ W { a ≔ n }\n    w.b\n}", ("1", "ret 1"), types="record W[T] {\n    a: T\n    b ≔ a\n}\n"),
        f("n: ℤ", "ℤ", "n",want="reject",types="record W {\n    k: ℤ\n    a ≔ b + k\n    b ≔ a + 1\n}\n"),
        f("n: ℤ", "ℤ", "n",want="reject",types="record W {\n    k: ℤ\n    a ≔ ¬b\n    b ≔ ¬a\n}\n"),
        f("n: ℤ", "W[ℤ]", "W { a ≔ n }", ("1", "ret W { a ≔ 1, b ≔ [1], c ≔ true }"),types="record W[T] {\n    a: T\n    b ≔ [a]\n    c ≔ 0 ∈ indices(b)\n}\n"),
        f("n: ℤ", "ℤ", "{\n    let w: W ≔ W { a ≔ n }\n    w.b\n}", ("1", "ret 2"),types="record W {\n    a: ℤ\n    b ≔ g(a)\n}\n",public="fn g(n: ℤ): ℤ\n    failed ⇔ false\nproof q(n: ℤ)\n    post g(n)↓\n",more="impl fn g(n: ℤ): ℤ ≔ n + 1\nimpl proof q(n: ℤ) {\n    assert n = n\n}\n")]),
    ("03§4", "関数型の部分型", [
        f("n: ℕ", "ℕ", "h(x ↦ x + 1, n) + h(id, n)", ("4", "ret 9"), types="type G ≔ {g ∈ (fn(x: ℕ): ℕ) | true}\ntype H[T] ≔ {g ∈ (fn(x: T): T) | true}\n", more="fn h(g: G, n: ℕ): ℕ ≔ g(n)\nfn id[T](x: T): T ≔ x\n"),
        f("n: ℕ", "ℕ", "h((x ↦ x + 1), n)", ("4", "ret 5"), types="type G ≔ {g ∈ (fn(x: ℕ): ℕ) | true}\ntype H[T] ≔ {g ∈ (fn(x: T): T) | true}\n", more="fn h[T](g: H[T], n: T): T ≔ g(n)\n"),
        f("n: ℕ", "ℕ", "{\n    let gs: Seq[G] ≔ [add(n), x ↦ x]\n    ∑(i ∈ indices(gs)) gs[i](n)\n}", ("4", "ret 12"), types="type G ≔ {g ∈ (fn(x: ℕ): ℕ) | true}\ntype H[T] ≔ {g ∈ (fn(x: T): T) | true}\n", more="fn add(k: ℕ): G ≔ x ↦ x + k\n"),
        f("n: ℕ", "ℕ", "h(x ↦ x, n)", types="type G ≔ {g ∈ (fn(x: ℕ): ℕ\n        post result > x) | true}\n", more="fn h(g: G, n: ℕ): ℕ ≔ g(n)\n", want="reject")]),
    ("03§4", "型引数のある関数を、宣言した関数型の値にする", [
        f("n: ℕ", "ℕ", "{\n    let g: fn(x: ℕ): ℕ ≔ if n > 2 then id else add\n    g(n)\n}", ("4", "ret 4"), ("1", "ret 2"), more="fn id[T](x: T): T ≔ x\nfn add(x: ℕ): ℕ ≔ x + 1\n"),
        f("n: ℕ", "ℕ", "ap(id, n)", ("4", "ret 4"), more="fn id[T](x: T): T ≔ x\nfn ap[T](g: fn(x: T): T, n: T): T ≔ g(n)\n"),
        f("n: ℕ", "ℕ", "{\n    let s: Set[ℕ] ≔ {n, 1}\n    let g: fn(x: s): s ≔ id\n    g(n)\n}", ("4", "ret 4"), more="fn id[T](x: T): T ≔ x\n")]),
    ("03§5", "枝で選ぶ計算項目の型", [
        f("n: ℕ", "ℕ", "{\n    let w: W ≔ W { t ≔ A(n) }\n    w.d\n}", ("4", "ret 4"), types="type T ≔ A(ℕ) | B\nrecord W {\n    t: T\n    d ≔ match t {\n        A(n) ↦ n\n        B ↦ 0\n    }\n}\n"),
        f("n: ℕ", "ℕ", "{\n    let w: W ≔ W { n ≔ n }\n    w.d\n}", ("4", "ret 25"), types="record W {\n    n: ℕ\n    d ≔ if n > 3 then\n            let k: ℕ ≔ n + 1\n            k × k\n        else 0\n}\n"),
        f("n: ℕ", "Seq[ℕ]", "{\n    let w: W ≔ W { n ≔ n }\n    w.d\n}", ("4", "ret [4]"), types="record W {\n    n: ℕ\n    d ≔ if n > 1 then [n] else []\n}\n"),
        f("n: ℕ", "ℕ", "n", want="reject", types="record W {\n    n: ℕ\n    d ≔ if n > 1 then [] else []\n}\n")]),
    ("03§5", "依存する項目を持つレコードの型引数を狭める", [
        f("n: ℤ", "ℤ", "{\n    let r: R[ℤ] ≔ R { a ≔ n, k ≔ 5, b ≔ 2 }\n    if n > 0 then\n        let q: R[P] ≔ r\n        q.a + q.b\n    else 0\n}", ("4", "ret 6"), ("0", "ret 0"), types="type P ≔ {n ∈ ℕ | n > 0}\nrecord R[T] {\n    a: T\n    k: ℕ\n    b: {x ∈ ℕ | x < k}\n}\n"),
        f("n: ℤ", "ℤ", "{\n    let r: R[ℤ] ≔ R { a ≔ n, k ≔ 5, b ≔ 2 }\n    let q: R[P] ≔ R { a ≔ 3, k ≔ r.k, b ≔ r.b }\n    q.a + q.b\n}", ("4", "ret 5"), types="type P ≔ {n ∈ ℕ | n > 0}\nrecord R[T] {\n    a: T\n    k: ℕ\n    b: {x ∈ ℕ | x < k}\n}\n")]),
    ("03§5", "計算で決まる項目を型に使う", [
        f("n: ℕ", "ℕ", "{\n    let w: W ≔ W { hp ≔ {1 ↦ n + 1}, low ≔ {1} }\n    ∑(p ∈ w.low) 1\n}", ("4", "ret 1"),
          types="record W {\n    hp: ℤ ⇀ ℕ\n    alive ≔ { p ∈ dom(hp) | hp[p] > 0 }\n    low: Set[alive]\n}\n"),
        f("n: ℕ", "ℕ", "{\n    let w: W ≔ W { s ≔ {n}, m ≔ {n ↦ 1} }\n    ∑(p ∈ dom(w.m)) w.m[p]\n}", ("4", "ret 1"),
          types="record W {\n    s: Set[ℕ]\n    all ≔ ⋃(x ∈ s) {x, x + 1}\n    m: all ⇀ ℕ\n}\n")]),
    ("03§5", "項目の型が前の項目に依存するレコード", [
        f("n: ℕ", "ℕ", "{\n    let w: W ≔ W { s ≔ {n}, m ≔ {n ↦ 7} }\n    w.m[n]\n}", ("4", "ret 7"), types="record W {\n    s: Set[ℕ]\n    m: s → ℕ\n}\n")]),
    ("03§5", "項目の条件が前の項目を使うレコード", [
        f("n: ℕ", "ℕ", "{\n    let w: W ≔ W { a ≔ n + 1, b ≔ n }\n    w.b\n}", ("4", "ret 4"), types="record W {\n    a: ℕ\n    b: { x ∈ ℕ | x < a }\n}\n"),
        f("n: ℕ", "ℕ", "{\n    let w: W ≔ W { a ≔ n, b ≔ n }\n    w.b\n}",want="reject",types=BOUNDED),
        f("w: W", "ℕ", "w.a − w.b", ("W { a ≔ 5, b ≔ 2 }", "ret 3"),types=BOUNDED),
        f("w: W", "ℕ", "w.a − w.b", ("W { a ≔ 5, b ≔ 5 }", ""),types=BOUNDED),
        f("w: W", "W", "w with { a ≔ w.a + 1 }", ("W { a ≔ 5, b ≔ 4 }", "ret W { a ≔ 6, b ≔ 4 }"),types=BOUNDED),
        f("w: W, n: ℤ", "W", "w with { b ≔ g(n) }",want="reject",types=BOUNDED),
        f("n: ℤ", "Bool", "{\n    let w: Fun ≔ Fun { act ≔ x ↦ x > n, k ≔ n }\n    let h: (fn(x: ℤ): Bool failed ⇔ false) ≔ w.act\n    h(w.k + 1)\n}", ("2", "ret true"),types="record Fun {\n    act: fn(x: ℤ): Bool failed ⇔ false\n    k: ℤ\n}\n"),
        f("n: ℤ", "Bool", "{\n    let w: Fun ≔ Fun { act ≔ x ↦ x > n, k ≔ n }\n    w.act(w.k + 1)\n}", ("2", "ret true"),types="record Fun {\n    act: fn(x: ℤ): Bool failed ⇔ false\n    k: ℤ\n}\n"),
        f("n: ℤ", "ℤ", "{\n    let w: Fun ≔ Fun { k ≔ n, act ≔ x ↦ x + n }\n    w.act(1)\n}", ("2", "ret 3"),types="record Fun {\n    k: ℤ\n    act: fn(x: ℤ): ℤ\n        failed ⇔ false\n        post result = x + k\n}\n"),
        f("n: ℤ", "ℤ", "{\n    let w: P[ℤ] ≔ P { xs ≔ [n], i ≔ 0 }\n    w.xs[w.i]\n}", ("4", "ret 4"),types="record P[T] {\n    xs: Seq[T]\n    i: { k ∈ ℕ | k ∈ indices(xs) }\n}\n")]),
    ("03§2", "entry[…] と impl[…]", [
        files(sys_platform="entry[S, E]\n\nentry fn init(): S !E\n    failed ⇔ false\n", main_entry="on sys\nuse m\n\nimpl[ℤ, !{}]\n\nimpl fn init(): ℤ ≔ m.f(1)\n",
              m_spec=f"fn f(n: ℤ): ℤ\n    {FAILS}\n", m="impl fn f(n: ℤ): ℤ ≔ n\n")]),

    # 04 名前解決と照合
    ("04§4", "引数の型で選ぶ同名の関数", [
        f("n: ℤ", "ℤ", "g(n) + g([n, n])", ("5", "ret 7"), more="fn g(n: ℤ): ℤ\n    failed ⇔ false\n≔ n\nfn g(xs: Seq[ℤ]): ℤ\n    failed ⇔ false\n≔ ∑(i ∈ indices(xs)) 1\n")]),
    ("04§3", "型引数と同じ名前のケースと関数", [
        f("n: ℕ", "ℕ", "h(A(n), n)", ("4", "ret 4"), types="type T ≔ A(ℕ) | N\n", more="fn h[A](x: T, y: A): ℕ ≔ match x {\n    A(k) ↦ k\n    N ↦ 0\n}\n"),
        f("n: ℕ", "ℕ", "h(n)", ("4", "ret 5"), more="fn A(n: ℕ): ℕ ≔ n + 1\nfn h[A](y: A): ℕ ≔ A(4)\n")]),
    ("04§4", "同名の証明", [
        f("n: ℤ", "ℤ", "n", public="proof p(n: ℕ)\n    post n + 1 > 0\nproof p(b: Bool)\n    post b ∨ ¬b\n",
          more="impl proof p(n: ℕ) {\n    assert n ≥ 0\n}\nimpl proof p(b: Bool) {\n    assert b ∨ ¬b\n}\n")]),
    ("04§4", "同名の関数を値として選ぶ", [
        f("n: ℤ", "ℤ", "{\n    let h: fn(x: ℤ): ℤ failed ⇔ false ≔ g\n    h(n)\n}", ("5", "ret 5"), more="fn g(n: ℤ): ℤ\n    failed ⇔ false\n≔ n\nfn g(b: Bool): ℤ\n    failed ⇔ false\n≔ 0\n")]),
    ("03§2", "選んだ関数と、枝の値を使う匿名関数", [
        f("n: ℤ", "ℤ", "(if let y: ℤ ≔ g(n) then ap(x ↦ x + y, n) else 7) + 1", ("4", "ret 9"), ("-4", "ret 8"), more="fn g(n: ℤ): ℤ or none\n    failed ⇔ false\n{\n    if n > 0 then n else none\n}\nfn ap(k: fn(x: ℤ): ℤ failed ⇔ false, n: ℤ): ℤ\n    failed ⇔ false\n≔ k(n)\n"),
        f("n: ℤ", "ℤ", "ap(if n > 0 then h else j, n)", ("4", "ret 4"), ("-4", "ret -3"), more="fn h(x: ℤ): ℤ\n    failed ⇔ false\n≔ x\nfn j(x: ℤ): ℤ\n    failed ⇔ false\n≔ x + 1\nfn ap(k: fn(x: ℤ): ℤ failed ⇔ false, n: ℤ): ℤ\n    failed ⇔ false\n≔ k(n)\n"),
        f("n: ℤ", "ℤ", "ap(if n ≠ 0 then (x ↦ w(n) + x) else h, n)", ("4", "ret 100"), ("0", "ret 0"), more="fn h(x: ℤ): ℤ\n    failed ⇔ false\n≔ x\nfn j(x: ℤ): ℤ\n    failed ⇔ false\n≔ x + 1\nfn w(n: ℤ): ℤ\n    pre n ≠ 0\n    failed ⇔ false\n≔ 100 − n\nfn ap(k: fn(x: ℤ): ℤ failed ⇔ false, n: ℤ): ℤ\n    failed ⇔ false\n≔ k(n)\n"),
        f("n: ℤ", "ℤ", "{\n    let k: fn(x: ℤ): ℤ failed ⇔ false ≔ if n > 0 then h else (x ↦ x × n)\n    k(n) + ap(k, 1)\n}", ("4", "ret 5"), ("-4", "ret 12"), more="fn h(x: ℤ): ℤ\n    failed ⇔ false\n≔ x\nfn j(x: ℤ): ℤ\n    failed ⇔ false\n≔ x + 1\nfn ap(k: fn(x: ℤ): ℤ failed ⇔ false, n: ℤ): ℤ\n    failed ⇔ false\n≔ k(n)\n"),
        f("n: ℤ", "ℤ", "ap(if n > 0 then h else b, n)", want="reject", more="fn h(x: ℤ): ℤ\n    failed ⇔ false\n≔ x\nfn j(x: ℤ): ℤ\n    failed ⇔ false\n≔ x + 1\nfn b(x: ℤ): ℤ ≔ fail x\nfn ap(k: fn(x: ℤ): ℤ failed ⇔ false, n: ℤ): ℤ\n    failed ⇔ false\n≔ k(n)\n")]),
    ("08§3", "契約の中の匿名関数と、その停止", [
        f("n: ℤ", "ℤ", "n + 1", ("4", "ret 5"), contract=FAILS + "; post result = ap(x ↦ x + 1, n)", public="fn ap(k: fn(x: ℤ): ℤ failed ⇔ false, n: ℤ): ℤ\n    failed ⇔ false\n    pre k(n)↓\n    post result = k(n)\n", more="impl fn ap(k: fn(x: ℤ): ℤ failed ⇔ false, n: ℤ): ℤ ≔ k(n)\n"),
        f("n: ℤ", "ℤ", "n + 2", ("4", "violation post"), contract=FAILS + "; post result = ap(x ↦ x + 1, n)", public="fn ap(k: fn(x: ℤ): ℤ failed ⇔ false, n: ℤ): ℤ\n    failed ⇔ false\n    pre k(n)↓\n    post result = k(n)\n", more="impl fn ap(k: fn(x: ℤ): ℤ failed ⇔ false, n: ℤ): ℤ ≔ k(n)\n"),
        f("n: ℤ", "ℤ", "n + 1", ("4", "ret 5"), contract=FAILS + "; post n = ap(x ↦ result − x, 1)", public="fn ap(k: fn(x: ℤ): ℤ failed ⇔ false, n: ℤ): ℤ\n    failed ⇔ false\n    pre k(n)↓\n    post result = k(n)\n", more="impl fn ap(k: fn(x: ℤ): ℤ failed ⇔ false, n: ℤ): ℤ ≔ k(n)\n"),
        f("n: ℤ", "ℤ", "ap(x ↦ x + 1, n)", ("4", "ret 5"), public="fn ap(k: fn(x: ℤ): ℤ failed ⇔ false, n: ℤ): ℤ\n    failed ⇔ false\n    pre k(n)↓\n    post result = k(n)\n", more="impl fn ap(k: fn(x: ℤ): ℤ failed ⇔ false, n: ℤ): ℤ ≔ k(n)\n")]),
    ("04§4", "同名の入口の拒否", [
        files(sys_platform="entry fn go(n: ℤ): ℤ\nentry fn go(b: Bool): ℤ\n", main_entry="on sys\n\nimpl fn go(n: ℤ): ℤ ≔ n\nimpl fn go(b: Bool): ℤ ≔ 0\n", want="reject")]),

    # 05 型と所属
    ("05§2", "期待型から決まる型引数", [
        f("n: ℤ", "ℤ", "first([]) or n", ("5", "ret 5"), more="fn first[T](xs: Seq[T]): T or none\n    failed ⇔ false\n{\n    if 0 ∈ indices(xs) then xs[0] else none\n}\n"),
        f("n: ℤ", "ℤ or none", "{\n    let x: ℤ ≔ first([])?\n    x\n}", ("5", "ret none"), more="fn first[T](xs: Seq[T]): T or none\n    failed ⇔ false\n{\n    if 0 ∈ indices(xs) then xs[0] else none\n}\n")]),
    ("05§2", "型引数に残す条件", [
        f("xs: Seq[ℕ]", "ℕ", "g(xs) or 0", ("[4, 5]", "ret 4"), more="fn g[T](xs: Seq[T]): T or none\n    failed ⇔ false\n{\n    if 0 ∈ indices(xs) then xs[0] else none\n}\n"),
        f("xs: Seq[ℕ], n: ℕ", "Bool", "any(xs, x ↦ g(x) > n)", ("[4, 5], 5", "ret true"),
          more="fn g(n: ℕ): ℕ\n    failed ⇔ false\n≔ n + 1\nfn any[T](xs: Seq[T], h: fn(x: T): Bool failed ⇔ false): Bool\n    failed ⇔ false\n≔ from(xs, h, 0)\n"
               "fn from[T](xs: Seq[T], h: fn(x: T): Bool failed ⇔ false, i: ℕ): Bool\n    failed ⇔ false\n{\n    if i ∉ indices(xs) then false else if h(xs[i]) then true else from(xs, h, i + 1)\n}\n")]),
    ("05§2", "決まらない型引数を拒否する", [
        f("n: ℤ", "ℤ", "g([])", more="fn g[T](xs: Seq[T]): ℤ\n    failed ⇔ false\n≔ ∑(i ∈ indices(xs)) 1\n", want="reject")]),
    ("05§3", "引数や演算の中で直接使う呼び出し", [
        f("n: ℤ", "ℤ", "g(n) + 1", ("1", "ret 2"), more="fn g(n: ℤ): ℤ\n    post ¬failed\n≔ n\n"),
        f("n: ℤ", "ℤ", "g(n) + 1", more=FALL, want="reject"),
        f("n: ℤ", "ℤ", "{\n    let x: ℤ ≔ (if n > 0 then ret 1 else 2) + 1\n    x\n}", want="reject"),
        f("n: ℤ", "ℤ", "(g(n) or 0) + 1", ("1", "ret 2"), ("0", "ret 1"), more=HALF.replace("failed ⇔ false", "post ¬failed")),
        f("n: ℤ", "ℤ", "(g(n) or 0) + 1", more=HALF.replace("failed ⇔ false", "may fail"), want="reject")]),
    ("05§2", "Eq を要求する型引数", [
        f("n: ℤ", "Bool", "same(n, 3)", ("3", "ret true"), more="fn same[T: Eq](a: T, b: T): Bool\n    failed ⇔ false\n≔ a = b\n")]),
    ("05§4", "ℕ の所属", [f("n: ℤ", "ℕ", "g(n)", ("3", "ret 3"), more="fn g(n: ℤ): ℤ\n    failed ⇔ false\n≔ n\n")]),
    # 型の位置には、集合を返すどの式も書ける。「集合 S を型に使った位置」の条件は v ∈ S。
    ("05§4", "型の位置に書いた集合の式", [
        f("n: ℕ, k: ℕ", "ℕ", "{\n    let i: e(n) ≔ hidden(k)\n    i\n}", ("5, 7", "ret 7"), ("5, 6", "violation m.e($1)"), more=REGIONS),
        f("n: ℕ, k: ℕ", "ℕ", "{\n    let i: indices(h([n])) ≔ hidden(k)\n    i\n}", ("5, 2", "ret 2"), ("5, 3", "violation indices(m.h(?))"), more=REGIONS),
        f("n: ℕ, k: ℕ", "ℕ", "{\n    let i: { x ∈ indices([n] ++ [1]) | x > 0 } ≔ hidden(k)\n    i\n}", ("5, 1", "ret 1"), ("5, 0", "violation ?"), more=REGIONS),
        f("n: ℕ, k: ℕ", "ℕ", "{\n    let i: dom({n + 1 ↦ true}) ≔ hidden(k)\n    i\n}", ("5, 6", "ret 6"), ("5, 5", "violation dom(?)"), more=REGIONS),
        f("n: ℕ, k: ℕ", "ℕ", "{\n    let a: e(n) → ℕ ≔ {x ↦ x + 1 | x ∈ {n, k}}\n    a[n]\n}", ("5, 7", "ret 6"), ("5, 6", "violation m.e($1)→ℕ"), more=REGIONS),
        f("n: ℕ, k: ℕ", "ℕ", "g(n, [hidden(k)])", ("5, 7", "ret 7"), ("5, 6", "violation Seq[m.e($1)]"), more=REGIONS + "fn g(n: ℕ, xs: Seq[e(n)]): ℕ\n    failed ⇔ false\n≔ if 0 ∈ indices(xs) then xs[0] else 0\n"),
        f("n: ℕ, k: ℕ", "ℕ", "g({n ↦ 1}, hidden(k))", ("5, 5", "ret 5"), ("5, 6", "violation m.keys($1)"), more=REGIONS + "fn keys[T: Eq](m: T ⇀ ℕ): Set[T]\n    failed ⇔ false\n≔ dom(m)\nfn g[T: Eq](m: T ⇀ ℕ, x: keys(m)): T\n    failed ⇔ false\n≔ x\n"),
        f("n: ℕ, k: ℕ", "ℕ", "{\n    fn go(a: ℕ): Set[ℕ]\n        failed ⇔ false\n    {\n        {a, n}\n    }\n    let i: go(3) ≔ hidden(k)\n    i\n}", ("5, 3", "ret 3"), ("5, 6", "violation ?(3)"), more=REGIONS),
        f("n: ℕ, k: ℕ", "ℕ", "{\n    let i: Q ≔ hidden(k)\n    i\n}", ("5, 3", "ret 3"), ("5, 6", "violation m.Q"), ("5, 1", "violation m.Q"), more=REGIONS + "type Q ≔ { x ∈ e(1) | x > 1 }\n"),
        f("n: ℕ, k: ℕ", "ℕ", "if k = 2 then g(x ↦ x, k) else k", ("0, 2", "ret 2"), ("0, 3", "ret 3"), more=REGIONS + "fn g(q: fn(x: e(2)): ℕ failed ⇔ false, k: ℕ): ℕ\n    failed ⇔ false\n    pre k = 2\n≔ q(k)\n")]
        + [f("n: ℕ", "ℕ", "n", more=REGIONS + f"fn g(xs: Seq[ℕ], n: ℕ, i: {x}): ℕ\n    failed ⇔ false\n≔ 0\n", want="reject") for x in ("indices(n)", "indices(e(n))", "indices(xs + 1)", "h(xs)", "e(xs)", "dom(xs)")]),
    # ∈ の右と量化の範囲に書いた型の中にも、集合を返す式と、名前のない部分型を書ける。
    ("05§4", "式の中の型に書いた集合", [
        f("xs: Seq[ℤ], k: ℤ", "Bool", x, (yes, "ret true"), (no, "ret false"), more=RANGES) for x, yes, no in (
            ("xs ∈ Seq[{ n ∈ ℤ | n > 0 }]", "[1, 2], 0", "[0], 0"),
            ("xs ∈ Seq[{ n ∈ ℤ | n > k }]", "[1, 2], 0", "[1], 1"),
            ("xs ∈ Seq[e(k)]", "[1, 3], 1", "[2], 1"),
            ("[xs] ∈ Seq[Seq[e(1)]]", "[1, 3], 1", "[2], 1"),
            ("xs ∈ Seq[{1, k}]", "[1, 3], 3", "[2], 3"),
            ("xs ∈ Seq[e(k) ∖ {1}]", "[3], 1", "[1], 1"),
            ("xs ∈ Seq[indices(h(xs))]", "[0, 2], 1", "[2], 1"),
            ("xs ∈ Seq[if k > 1 then {1} else {2}]", "[1], 2", "[1], 1"),
            ("∀j ∈ indices(xs). [xs[j] + j] ∈ Seq[e(j + k)]", "[1, 3], 1", "[2], 1"),
            ("xs ∈ Seq[{ n ∈ { m ∈ e(k) | m > 1 } | n < 9 }]", "[3], 1", "[1], 1"),
        )] + [f("xs: Seq[ℤ], k: ℤ", "Bool", x, want="reject", more=RANGES) for x in ("xs ∈ Seq[xs]", "xs ∈ Seq[k]", "xs ∈ Seq[e(xs)]", "xs ∈ Seq[{\"a\"}]")]
        + [f("xs: Seq[ℤ], k: ℤ", "Bool", "g(xs)", ("[1, 3], 1", "ret true"), ("[2], 1", "ret false"), more=RANGES + "fn g(xs: Seq[ℤ]): Bool\n    failed ⇔ false\n    post result ⇔ (xs ∈ Seq[e(1)])\n≔ xs ∈ Seq[e(1)]\n"),
           f("xs: Seq[ℤ], k: ℤ", "Bool", "xs ∈ Q", ("[1, 3], 1", "ret true"), ("[2], 1", "ret false"), more=RANGES + "type Q ≔ { ys ∈ Seq[ℤ] | ys ∈ Seq[e(1)] }\n"),
           f("k: ℤ", "ℤ", "k", ("1", "ret 1"), more=RANGES + "proof p(xs: Seq[ℤ], k: ℤ)\n    pre xs ∈ Seq[e(k)]\n    post ∀i ∈ indices(xs). xs[i] ∈ e(k)\n{ auto }\n"),
           f("k: ℤ", "ℤ", "k", want="reject", more=RANGES + "proof p(k: ℤ)\n    post [k + 1] ∈ Seq[e(k)]\n{ auto }\n")]),
    # 前に作った関数を、示せない契約を持つ型で受け取る。契約を検査する関数を作って渡す。
    ("03§2", "契約を検査して受け取る関数の値", [
        f("n: ℤ", "ℤ", "{\n    let g: Free ≔ Free { act ≔ x ↦ x + hidden(n) }\n    above(g.act) + g.act(0)\n}", ("7", "ret 15"), ("-3", "violation post"), more=OPEN),
        f("n: ℤ", "ℤ", "above(shift(n))", ("7", "ret 8"), ("-3", "violation post"), more=OPEN),
        f("n: ℤ", "ℤ", "above(if n > 0 then shift(n) else shift(n + 9))", ("7", "ret 8"), ("-3", "ret 7"), more=OPEN),
        f("n: ℤ", "ℤ", "higher(n)(1)", ("7", "ret 8"), ("-3", "violation post"), more=OPEN),
        f("n: ℤ", "ℤ", "{\n    let v: Fun ≔ Fun { k ≔ n, act ≔ x ↦ x + n }\n    held(v)\n}", ("5", "ret 6"), ("7", "violation post"), more=TIED + "fn held(v: Fun): ℤ\n    failed ⇔ false\n{\n    let w: Fun ≔ v with { k ≔ 5 }\n    w.act(1)\n}\n")]),
    # 関数を中に持つ値を、契約の強い関数型を中に持つ型で受け取る。中の関数を一つずつ受け取り直す。
    ("03§2", "関数を中に持つ値を、契約を検査して受け取る", [
        f("n: ℤ", "ℤ", 'p([x ↦ x − 1])', ("7", 'violation post'), more='fn li(gs: Seq[fn(x: ℤ): ℤ\n        failed ⇔ false\n        post result > x]): ℤ\n    failed ⇔ false\n≔ if 0 ∈ indices(gs) then gs[0](1) else 0\nfn p(gs: Seq[fn(x: ℤ): ℤ\n        failed ⇔ false]): ℤ\n    failed ⇔ false\n≔ li(gs)\n'),
        f("n: ℤ", "ℤ", 'p((0, x ↦ x − 1))', ("7", 'violation post'), more='fn tu(g: (ℤ, fn(x: ℤ): ℤ\n        failed ⇔ false\n        post result > x)): ℤ\n    failed ⇔ false\n≔ match g {\n    (a, h) ↦ h(1) + a\n}\nfn p(gs: (ℤ, fn(x: ℤ): ℤ\n        failed ⇔ false)): ℤ\n    failed ⇔ false\n≔ tu(gs)\n'),
        f("n: ℤ", "ℤ", 'p(Some(x ↦ x − 1))', ("7", 'violation post'), more='type Opt[T] ≔ Some(T) | Nil\nfn oq(g: Opt[fn(x: ℤ): ℤ\n        failed ⇔ false\n        post result > x]): ℤ\n    failed ⇔ false\n≔ match g {\n    Some(h) ↦ h(1)\n    Nil ↦ 0\n}\nfn p(gs: Opt[fn(x: ℤ): ℤ\n        failed ⇔ false]): ℤ\n    failed ⇔ false\n≔ oq(gs)\n'),
        f("n: ℤ", "ℤ", 'p({1 ↦ (x ↦ x − 1)})', ("7", 'violation post'), more='fn ma(gs: ℤ ⇀ (fn(x: ℤ): ℤ\n        failed ⇔ false\n        post result > x)): ℤ\n    failed ⇔ false\n≔ if 1 ∈ dom(gs) then gs[1](1) else 0\nfn p(gs: ℤ ⇀ (fn(x: ℤ): ℤ\n        failed ⇔ false)): ℤ\n    failed ⇔ false\n≔ ma(gs)\n'),
        f("n: ℤ", "ℤ", '{\n    let b: Box[fn(x: ℤ): ℤ\n        failed ⇔ false] ≔ Box { v ≔ x ↦ x − 1, n ≔ 0 }\n    p(b)\n}', ("7", 'violation post'), more='record Box[T] {\n    v: T\n    n: ℤ\n}\nfn bo(g: Box[fn(x: ℤ): ℤ\n        failed ⇔ false\n        post result > x]): ℤ\n    failed ⇔ false\n≔ g.v(1) + g.n\nfn p(gs: Box[fn(x: ℤ): ℤ\n        failed ⇔ false]): ℤ\n    failed ⇔ false\n≔ bo(gs)\n'),
        f("n: ℤ", "ℤ", 'p(Con(x ↦ x − 1, End))', want='reject', more='type Lst[T] ≔ End | Con(T, Lst[T])\nfn ls(g: Lst[fn(x: ℤ): ℤ\n        failed ⇔ false\n        post result > x]): ℤ\n    failed ⇔ false\n≔ match g {\n    Con(h, _) ↦ h(1)\n    End ↦ 0\n}\nfn p(gs: Lst[fn(x: ℤ): ℤ\n        failed ⇔ false]): ℤ\n    failed ⇔ false\n≔ ls(gs)\n'),
        f("n: ℤ", "ℤ", 'ls(q(n))', want='reject', more='type Lst[T] ≔ End | Con(T, Lst[T])\nfn ls(g: Lst[fn(x: ℤ): ℤ\n        failed ⇔ false\n        post result > x]): ℤ\n    failed ⇔ false\n≔ match g {\n    Con(h, _) ↦ h(1)\n    End ↦ 0\n}\nfn q(n: ℤ): Lst[fn(x: ℤ): ℤ\n        failed ⇔ false]\n    failed ⇔ false\n≔ Con(x ↦ x − 1, End)\n'),
        f("n: ℤ", "ℤ", 'oq(q(n))', ("7", 'violation post'), more='type Opt[T] ≔ Some(T) | Nil\nfn oq(g: Opt[fn(x: ℤ): ℤ\n        failed ⇔ false\n        post result > x]): ℤ\n    failed ⇔ false\n≔ match g {\n    Some(h) ↦ h(1)\n    Nil ↦ 0\n}\nfn q(n: ℤ): Opt[fn(x: ℤ): ℤ\n        failed ⇔ false]\n    failed ⇔ false\n≔ Some(x ↦ x − 1)\n'),
        f("n: ℤ", "ℤ", 'li(q(n))', ("7", 'violation post'), more='fn li(gs: Seq[fn(x: ℤ): ℤ\n        failed ⇔ false\n        post result > x]): ℤ\n    failed ⇔ false\n≔ if 0 ∈ indices(gs) then gs[0](1) else 0\nfn q(n: ℤ): Seq[fn(x: ℤ): ℤ\n        failed ⇔ false]\n    failed ⇔ false\n≔ [x ↦ x − 1]\n'),
        f("n: ℤ", "ℤ", 'p([[x ↦ x − 1]])', ("7", 'violation post'), more='fn li(gs: Seq[fn(x: ℤ): ℤ\n        failed ⇔ false\n        post result > x]): ℤ\n    failed ⇔ false\n≔ if 0 ∈ indices(gs) then gs[0](1) else 0\nfn p(gs: Seq[Seq[fn(x: ℤ): ℤ\n        failed ⇔ false]]): ℤ\n    failed ⇔ false\n≔ if 0 ∈ indices(gs) then li(gs[0]) else 0\n'),
        f("n: ℤ", "ℤ", 'p(x ↦ x − 1)', ("7", 'violation post'), more='fn hj(g: fn(x: ℤ): ℤ\n        failed ⇔ false\n        post result > x): ℤ\n    failed ⇔ false\n≔ g(1)\nfn p(gs: (fn(x: ℤ): ℤ\n        failed ⇔ false)): ℤ\n    failed ⇔ false\n≔ hj(gs)\n'),
        f("n: ℤ", "ℤ", 'hj(nam)', ("7", 'violation post'), more='fn hj(g: fn(x: ℤ): ℤ\n        failed ⇔ false\n        post result > x): ℤ\n    failed ⇔ false\n≔ g(1)\nfn nam(x: ℤ): ℤ\n    failed ⇔ false\n≔ x − (∑(i ∈ {x}) i)\n'),
        f("n: ℤ", "ℤ", 'hj(nam)', ("7", 'ret 2'), more='fn hj(g: fn(x: ℤ): ℤ\n        failed ⇔ false\n        post result > x): ℤ\n    failed ⇔ false\n≔ g(1)\nfn nam(x: ℤ): ℤ\n    failed ⇔ false\n    post result = x + 1\n≔ x + 1\n'),
        f("n: ℤ", "ℤ", 'hj(nam)', ("7", 'ret 2'), more='fn hj(g: fn(x: ℤ): ℤ\n        failed ⇔ false\n        post result > x): ℤ\n    failed ⇔ false\n≔ g(1)\nfn nam(x: ℤ): ℤ\n    failed ⇔ false\n≔ x + (∑(i ∈ {x}) i)\n'),
        f("n: ℤ", "ℤ", 'hj(nam)', ("7", 'ret 2'), more='fn hj(g: fn(x: ℤ): ℤ\n        failed ⇔ false\n        post result > x): ℤ\n    failed ⇔ false\n≔ g(1)\nfn nam(x: ℤ): ℤ\n    pre x > 0\n    failed ⇔ false\n≔ x + 1\n'),
        f("n: ℤ", "ℤ", 'hj(nam)', ("7", 'violation post'), more='fn hj(g: fn(x: ℤ): ℤ\n        failed ⇔ false\n        post result > x): ℤ\n    failed ⇔ false\n≔ g(1)\nfn nam[T](x: T): T\n    failed ⇔ false\n≔ x\n')]),
    # 関数の契約がほかの項目を使うレコード。関数を作る前に、使う項目の値を決める。
    ("05§4", "ほかの項目を使う契約を持つ関数の項目", [
        f("n: ℤ", "ℤ", "{\n    let w: Fun ≔ Fun { k ≔ n, act ≔ if n > 0 then x ↦ x + n else x ↦ n + x }\n    w.act(1)\n}", ("7", "ret 8"), ("-3", "ret -2"), more=TIED),
        f("n: ℤ", "ℤ", "{\n    let w: Fun ≔ Fun { act ≔ if n > 0 then x ↦ x + n else x ↦ n + x, k ≔ n }\n    w.act(1)\n}", ("7", "ret 8"), ("-3", "ret -2"), more=TIED),
        f("n: ℤ", "ℤ", "{\n    let w: Fun ≔ Fun { k ≔ n, act ≔ if n > 0 then x ↦ x + hidden(n) else x ↦ x + hidden(1) }\n    w.act(1)\n}", ("7", "ret 8"), ("-3", "violation post"), more=TIED),
        f("n: ℤ", "ℤ", "{\n    let w: Funs ≔ Funs { k ≔ n, acts ≔ [x ↦ x + n] ++ [x ↦ n + x] }\n    w.acts[1](1)\n}", ("7", "ret 8"), more=TIED),
        f("n: ℤ", "ℤ", "{\n    let v: Fun ≔ Fun { k ≔ n, act ≔ x ↦ x + n }\n    let w: Fun ≔ v with { act ≔ if n > 0 then x ↦ x + 5 else x ↦ 5 + x, k ≔ 5 }\n    w.act(1)\n}", ("7", "ret 6"), more=TIED),
        f("n: ℤ", "ℤ", "{\n    let v: Fun ≔ Fun { k ≔ n, act ≔ x ↦ x + n }\n    let w: Fun ≔ Fun { k ≔ n, act ≔ v.act }\n    w.act(1)\n}", ("7", "ret 8"), more=TIED),
        f("n: ℤ", "ℤ", "{\n    let v: Fun ≔ Fun { k ≔ n, act ≔ x ↦ x + n }\n    let w: Fun ≔ v with { k ≔ 5 }\n    w.act(1)\n}", want="reject", more=TIED),
        f("n: ℤ", "ℤ", "{\n    let v: Fun ≔ Fun { k ≔ n, act ≔ x ↦ x + n }\n    let w: Fun ≔ Fun { k ≔ 5, act ≔ v.act }\n    w.act(1)\n}", want="reject", more=TIED),
        f("n: ℤ", "ℤ", "{\n    let w: Fun ≔ Fun { k ≔ n, act ≔ if n > 0 then x ↦ x + n else x ↦ x + 2 }\n    w.act(1)\n}", want="reject", more=TIED)]),
    ("05§4", "元の型を名前なしで書いた部分型", [
        f("k: ℕ", "ℕ", "{\n    let i: Q ≔ hidden(k)\n    i\n}", ("3", "ret 3"), ("6", "violation m.Q"), ("1", "violation m.Q"), more=REGIONS + "type Q ≔ { x ∈ { y ∈ ℕ | y < 5 } | x > 1 }\n"),
        f("k: ℤ", "ℕ", "{\n    let xs: Q ≔ [hidden(k)]\n    if 0 ∈ indices(xs) then xs[0] else 0\n}", ("3", "ret 3"), ("-3", "violation m.Q"), more=REGIONS.replace("hidden(k: ℕ): ℕ", "hidden(k: ℤ): ℤ").replace("total(s: Set[ℕ]): ℕ", "total(s: Set[ℤ]): ℤ") + "type Q ≔ { xs ∈ Seq[ℕ] | 0 ∈ indices(xs) }\n")]),
    ("05§4", "刻み d × ℤ の所属", [
        f("n: ℤ", "2 × ℤ", "n × 2", ("3", "ret 6")),
        f("n: ℤ", "2 × ℤ", "g(n)", ("4", "ret 4"), more="fn g(n: ℤ): ℤ\n    failed ⇔ false\n≔ n\n"),
        f("x: 0.25 × ℤ", "0.25 × ℤ", "x + 0.5", ("0.75", "ret 1.25")),
        f("x: 2⁻² × ℤ", "(1 ÷ 4) × ℤ", "x", ("-0.25", "ret -0.25")),
        f("n: ℤ", "2 × ℤ", "n", want="reject"),
        f("n: ℤ", "2 × ℤ", "n × 2 + 1", want="reject"),
        f("x: ℚ", "0.5 × ℤ", "x", want="reject"),
        f("n: 3 × ℤ", "ℕ", "n", want="reject"),
        f("n: 4 × ℤ", "2 × ℤ", "n + 6", ("-8", "ret -2")),
        f("n: 4 × ℤ, m: 6 × ℤ", "2 × ℤ", "n − m × 3", ("4, 6", "ret -14")),
        f("n: 2 × ℤ", "4 × ℤ", "n", want="reject"),
        f("n: 2 × ℤ", "ℚ", "{\n    let half: 1 × ℤ ≔ half(n)\n    half ÷ 1\n}", ("6", "ret 3.0"), more="fn half(n: 2 × ℤ): ℤ\n    failed ⇔ false\n≔ n − 3\n"),
        f("xs: Seq[ℤ]", "Seq[2 × ℤ]", "[xs[i] × 2 | i ∈ indices(xs)]", ("[1, 2]", "ret [2, 4]")),
        f("n: ℤ", "ℤ", "if n ∈ Three then h(n) else 0", ("9", "ret 9"), ("10", "ret 0"), types="type Three ≔ 3 × ℤ\n", more="fn h(n: Three): ℤ\n    failed ⇔ false\n≔ n\n")]),
    ("06§2", "分解能の型", [
        f("n: ℤ", "ℚ", "{\n    let x: Position ≔ 0.33\n    let scaled: Position ≔ x × 100\n    let half: ℚ ≔ x ÷ 2\n    let back: Position ≔ half × 2\n    scaled + half + back\n}", ("0", "ret 33.495"), types=GRIDS),
        f("n: ℤ", "ℚ", "{\n    let x: Position ≔ 0.33\n    let half: Position ≔ x ÷ 2\n    half\n}", types=GRIDS, want="reject"),
        f("x: Position", "ℚ", "{\n    let half: Position ≔ x ÷ 2\n    half\n}", types=GRIDS, want="reject"),
        f("x: Position", "Position", "(x ÷ 2) × 2", ("0.33", "ret 0.33"), types=GRIDS),
        f("x: Position", "Velocity", "x", ("0.33", "ret 0.33"), types=GRIDS),
        f("x: Velocity", "Position", "x", types=GRIDS, want="reject"),
        f("x: Velocity", "Position", "if x ∈ Position then x else 0.0", ("0.33", "ret 0.33"), ("0.331", "ret 0.0"), types=GRIDS),
        f("x: Velocity", "Position", "g(x)", ("0.25", "ret 0.25"), types=GRIDS, more="fn g(x: Velocity): Velocity\n    failed ⇔ false\n≔ x\n"),
        f("x: Near", "Near", "−x", ("-300.0", "ret 300.0"), types=GRIDS + "type Near ≔ { x ∈ Position | −300.0 ≤ x ∧ x ≤ 300.0 }\n"),
        f("n: ℤ", "ℚ", "x", types="type A ≔ 0.0 × ℤ\n", want="reject"),
        f("n: ℤ", "ℤ", "n", types="type A ≔ (1 ÷ 0) × ℤ\n", want="reject")]),
    ("05§4", "集合を型に使う位置", [
        f("s: Set[ℤ], n: s", "ℤ", "n", ("{1, 2}, 2", "ret 2")),
        f("xs: Seq[ℤ], i: indices(xs)", "ℤ", "xs[i]", ("[5, 6], 1", "ret 6"))]),
    ("05§4", "写像の所属 S → B、S ⇀ B", [
        f("s: Set[ℤ]", "s → ℤ", "{ x ↦ x + 1 | x ∈ s }", ("{1}", "ret {1 ↦ 2}")),
        f("m: ℤ ⇀ ℤ", "ℤ ⇀ ℕ", "g(m)", ("{1 ↦ 2}", "ret {1 ↦ 2}"), more="fn g(m: ℤ ⇀ ℤ): ℤ ⇀ ℤ\n    failed ⇔ false\n≔ m\n"),
        f("n: ℤ", "Bool → ℤ", "g(n)", more="fn g(n: ℤ): Bool ⇀ ℤ\n    failed ⇔ false\n≔ {true ↦ n}\n"),
        f("n: ℤ", "Bool → ℤ", "{true ↦ 1, false ↦ n}", ("2", "ret {true ↦ 1, false ↦ 2}"))]),
    ("05§4", "組、列、集合の要素の所属", [
        f("n: ℤ", "(ℕ, ℤ)", "g(n)", ("2", "ret (2, 0)"), more="fn g(n: ℤ): (ℤ, ℤ)\n    failed ⇔ false\n≔ (n, 0)\n"),
        f("n: ℤ", "Seq[ℕ]", "g(n)", ("2", "ret [2]"), more="fn g(n: ℤ): Seq[ℤ]\n    failed ⇔ false\n≔ [n]\n"),
        f("n: ℤ", "Set[ℕ]", "g(n)", ("2", "ret {2}"), more="fn g(n: ℤ): Set[ℤ]\n    failed ⇔ false\n≔ {n}\n")]),
    ("05§4", "自分自身を含む型の所属", [
        f("n: ℤ", "List[ℕ]", "g(n)", ("2", "ret More(2, End)"), types="type List[T] ≔ End | More(T, List[T])\n", more="fn g(n: ℤ): List[ℤ]\n    failed ⇔ false\n≔ More(n, End)\n"),
        f("n: ℤ", "List[ℕ]", "g(n)", ("3", "ret More(3, End)"),types="type List[T] ≔ End | More(T, List[T])\n",more="fn g(n: ℤ): List[ℤ]\n    failed ⇔ false\n≔ More(n, End)\n")]),
    ("05§4", "関数の代入", [
        f("n: ℤ", "ℤ", "{\n    let h: fn(x: ℕ): ℤ failed ⇔ false ≔ g\n    h(3) + n\n}", ("1", "ret 5"), more=UP)]),
    ("05§4", "型への所属を問う式", [
        f("n: ℤ", "Bool", "n ∈ ℕ", ("-1", "ret false")),
        f("n: ℤ", "Bool", "n ∈ Even", ("3", "ret false"), types="type Even ≔ 2 × ℤ\n"),
        f("n: ℤ", "Bool", "n ∈ Few", ("3", "ret true"), types="type Few ≔ { n ∈ ℕ | n < 9 }\n"),
        f("s: Text, xs: Seq[ℤ]", "Bool", "xs ∈ Seq[indices(s)]", ('"ab", [0, 1]', "ret true")),
        f("n: ℤ", "ℤ", "{\n    let p: P ≔ P { run ≔ [up, up][0], k ≔ n }\n    p.k + p.run(1)\n}", ("4", "ret 105"), ("200", "violation post"), more="record P {\n    run: fn(x: ℤ): ℤ\n        post result ≥ k\n    k: ℤ\n}\nfn up(x: ℤ): ℤ ≔ x × x + 100\n"),
        f("n: ℤ", "ℤ", "{\n    let p: P ≔ P { run ≔ up, k ≔ 0 } with { k ≔ n − 1 }\n    p.k + p.run(1)\n}", ("4", "ret 104"), more="record P {\n    run: fn(x: ℤ): ℤ\n        post result ≥ k\n    k: ℤ\n}\nfn up(x: ℤ): ℤ ≔ x × x + 100\n"),
        f("n: ℤ", "ℤ", "app([x ↦ x × x, x ↦ x × x + 1][1], n)", ("4", "ret 17"), more="fn app(g: fn(ℤ): ℤ, x: ℤ): ℤ ≔ g(x)\n"),
        f("p: Pair", "Bool", "p ∈ Good", types="record Pair {\n    a: ℤ\n}\ntype Good ≔ { p ∈ Pair | p.a > 0 }\n")]),
    ("05§5", "示せない所属に検査を残す", [
        # 途中で終わる二つの枝の後で、届かない道の状態を違反に数えない。
        f("x: ℕ, n: ℕ", "ℕ", "{\n    fn go(i: ℕ, s: ℕ, t: ℕ): ℕ\n    {\n        if i ∉ indices([1, 0, 2]) then s + t\n        else if [1, 0, 2][i] > x then s\n        else if [1, 0, 2][i] = n then i\n        else go(i + 1, s + [1, 0, 2][i], t + 1)\n    }\n    go(0, 0, 0)\n}",
          ("1, 0", "ret 1"), ("5, 9", "ret 6"), ("0, 9", "ret 0")),
        f("xs: Seq[ℤ], n: ℤ", "ℤ", "{\n    let i: ℤ ≔ g(n)\n    xs[i]\n}", ("[5], 0", "ret 5"), contract="failed ⇔ false; pre 0 ∈ indices(xs)", more="fn g(n: ℤ): ℤ\n    failed ⇔ false\n≔ n\n"),
        f("m: ℤ ⇀ ℤ, n: ℤ", "ℤ", "{\n    let i: ℤ ≔ g(n)\n    m[i]\n}", ("{0 ↦ 5}, 0", "ret 5"), ("{0 ↦ 5}, 1", "violation pre"), contract="failed ⇔ false; pre 0 ∈ dom(m)", more="fn g(n: ℤ): ℤ\n    failed ⇔ false\n≔ n\n"),
        f("n: ℤ", "Char", "{\n    let i: ℤ ≔ g(n)\n    Code(i)\n}", ("65", "ret Code(65)"), more="fn g(n: ℤ): ℤ\n    failed ⇔ false\n≔ n\n"),
        f("n: ℤ", "ℕ", "{\n    let i: ℤ ≔ g(n)\n    i × i\n}", ("3", "ret 9"), more="fn g(n: ℤ): ℤ\n    failed ⇔ false\n≔ n\n")]),
    ("05§5", "到達する反例で拒否する", [
        f("n: ℤ", "ℕ", "n", want="reject"), f("n: ℕ", "ℕ", "n − 1", want="reject"), f("xs: Seq[ℤ]", "ℤ", "xs[0]", want="reject"),
        f("n: ℕ", "ℕ", "if n < 100000 then n else 100000 − n", want="reject"),
        f("m: ℤ ⇀ ℤ", "ℤ", "m[1]", want="reject"),
        f("s: Set[ℤ]", "Set[ℕ]", "s", want="reject"),
        f("s: Shape", "ℕ", "match s {\n    Dot ↦ 0\n    Line(n) ↦ n\n}", types="type Shape ≔ Dot | Line(ℤ)\n", want="reject")]),

    # 06 組み込みの型と演算
    ("06§2", "ℤ の四則と比較", [f("a: ℤ, b: ℤ", "Bool", "a × b + 1 ≥ a − b", ("2, 3", "ret true"))]),
    ("06§2", "ℚ の計算", [
        f("a: ℤ, b: { n ∈ ℤ | n ≠ 0 }", "ℚ", "a ÷ b", ("6, 3", "ret 2.0"), ("1, -3", "ret -1 ÷ 3"), ("3, 8", "ret 0.375")),
        f("n: ℤ", "Bool", "1 ÷ 3 × 3 = 1.0", ("0", "ret true")),
        f("n: ℤ", "Bool", "0.10 + 0.20 = 0.30", ("0", "ret true")),
        f("x: ℚ", "ℚ", "x × 2 − 0.5", ("1 ÷ 3", "ret 1 ÷ 6"), ("-0.25", "ret -1.0")),
        f("x: ℚ", "Bool", "x < 0.5", ("0.49", "ret true"), ("1 ÷ 2", "ret false")),
        f("x: ℚ, n: ℤ", "ℚ", "−x + n", ("0.5, 2", "ret 1.5")),
        f("x: ℚ, y: ℚ", "ℚ", "x × y ÷ 100000000000000000000000000000", ("123456789012345678901234567890123.5, 2.0", "ret 2469.13578024691357802469135780247")),
        f("x: ℚ", "ℚ", "if x = 0.0 then 0.0 else 1 ÷ x", ("0.8", "ret 1.25"), ("0.0", "ret 0.0")),
        f("n: ℤ", "ℚ", "1 ÷ n", want="reject"),
        f("n: ℤ", "ℚ", "1 ÷ 0", want="reject"),
        f("n: ℤ", "Bool", "6 ÷ 3 = 2", want="reject"),
        f("x: ℚ", "ℚ", "g(x)", ("0.5", "ret 0.5"), more="fn g(x: ℚ): ℚ\n    failed ⇔ false\n    post result ≥ x ∧ result < x + 1\n≔ x\n"),
        f("x: { q ∈ ℚ | 0.0 < q ∧ q < 1.0 }", "ℤ", "g(x)", ("0.5", "ret 1"), more="fn g(x: ℚ): ℤ\n    pre x > 0.0 ∧ x × 2 < 3.0\n    failed ⇔ false\n≔ 1\n"),
        f("s: Set[ℚ]", "Set[ℚ]", "{ x × 2 | x ∈ s }", ("{1 ÷ 2, 1.0}", "ret {1.0, 2.0}")),
        f("n: ℤ", "ℚ", "{\n    let d: ℤ ≔ g(n)\n    6 ÷ d\n}", ("4", "ret 1.5"), more="fn g(n: ℤ): ℤ\n    failed ⇔ false\n≔ n\n")]),
    ("06§2", "値の等値", [
        f("t: Tree", "Bool", "t = Leaf", ("Leaf", "ret true"), types=TREE),
        f("s: Set[ℤ]", "Bool", "s = {1, 2}", ("{2, 1}", "ret true")),
        f("m: ℤ ⇀ ℤ", "Bool", "m = {1 ↦ 2}", ("{1 ↦ 2}", "ret true")),
        f("n: ℤ", "Bool", "(n, 1) = (2, 1)", ("2", "ret true")),
        f("n: ℤ", "Bool", "g((A, n), (A, 2))", ("2", "ret true"), types="type C ≔ A | B\n", more="fn g(x: (C, ℤ), y: (C, ℤ)): Bool\n    failed ⇔ false\n≔ x = y\n"),
        # 関数を中に持つ値は比べられない。組の先頭が宣言した型でも、列の中でも同じ。
        f("n: ℤ", "Bool", "true", want="reject", types="type C ≔ A | B\n", more="fn g(x: (C, fn(k: ℤ): ℤ), y: (C, fn(k: ℤ): ℤ)): Bool\n≔ x = y\n"),
        f("n: ℤ", "Bool", "true", want="reject", types="type C ≔ A | B\n", more="fn g(x: (ℤ, fn(k: ℤ): ℤ), y: (ℤ, fn(k: ℤ): ℤ)): Bool\n≔ x = y\n"),
        f("n: ℤ", "Bool", "true", want="reject", types="type C ≔ A | B\n", more="fn g(x: Seq[fn(k: ℤ): ℤ], y: Seq[fn(k: ℤ): ℤ]): Bool\n≔ x = y\n"),
        f("n: ℤ", "Bool", "true", want="reject", types="type C ≔ A | B\n", more="fn g(x: Seq[(C, fn(k: ℤ): ℤ)], y: Seq[(C, fn(k: ℤ): ℤ)]): Bool\n≔ x = y\n"),
        f("n: ℤ", "Bool", "true", want="reject", types="type C ≔ A | B\n", more="fn g(x: Seq[Seq[fn(k: ℤ): ℤ]], y: Seq[Seq[fn(k: ℤ): ℤ]]): Bool\n≔ x = y\n"),
        f("n: ℤ", "Bool", "true", want="reject", types="type C ≔ A | B\n", more="fn g(x: Set[(C, fn(k: ℤ): ℤ)], y: Set[(C, fn(k: ℤ): ℤ)]): Bool\n≔ x = ∅\n")]),
    ("06§3", "値を挙げられる型の全部についての量化", [
        f("n: ℕ", "Bool", "{\n    let m: D → ℕ ≔ { N ↦ 1, E ↦ n, S ↦ 3 }\n    ∀d ∈ D. m[d] > 0\n}", ("0", "ret false"), types="type D ≔ N | E | S\n"),
        f("n: ℕ", "Bool", "{\n    let m: D → ℕ ≔ { N ↦ 0, E ↦ n, S ↦ 0 }\n    ∃d ∈ D. m[d] > 0\n}", ("2", "ret true"), types="type D ≔ N | E | S\n"),
        f("m: Bool → ℕ", "Bool", "∀b ∈ Bool. m[b] > 0", ("{true ↦ 1, false ↦ 0}", "ret false")),
        f("n: ℕ", "Bool", "∃k ∈ ℕ. k = n + 1 ∧ k × k = 9", want="reject")]),
    ("06§3", "真偽の演算", [f("a: Bool, b: Bool", "Bool", "(a ⇒ b) ⇔ (¬a ∨ b)", ("true, false", "ret true"))]),
    ("06§3", "量化 ∀ ∃", [
        f("s: Set[ℤ]", "Bool", "∀x ∈ s. x > 0", ("{1, 2}", "ret true")),
        f("s: Set[ℤ]", "Bool", "∃x ∈ s. x > 1", ("{1, 2}", "ret true")),
        f("s: Set[ℤ]", "Bool", "∀x, y ∈ s. x + y > 0", ("{1, 2}", "ret true")),
        f("s: Set[ℤ]", "Bool", "∀x ⊆ s. (∑(p ∈ x) p) < 9", ("{1, 2}", "ret true")),
        f("s: Set[ℤ]", "Bool", "∃x, y ∈ s. x + y = 5", ("{1, 4}", "ret true"), ("{1, 2}", "ret false"), ("{}", "ret false")),
        f("s: Set[ℤ]", "Bool", "∃x ⊆ s. (∑(p ∈ x) p) = 7", ("{1, 2, 4}", "ret true"), ("{}", "ret false")),
        f("m: ℤ ⇀ ℤ", "Bool", "∀t ⊆ dom(m). ∀k ∈ t. m[k] > 0", ("{1 ↦ 2}", "ret true"), ("{1 ↦ 0}", "ret false"))]),
    ("06§3", "契約に書く無限の範囲の量化", [
        f("n: ℤ", "ℕ", "n × n", ("3", "ret 9"), contract=FAILS + "; post ∀k ∈ ℕ. k + result ≥ result"),
        f("n: ℕ", "ℕ", "n", ("3", "ret 3"), contract=FAILS + "; post ∀a, b ∈ ℕ. a + b + result ≥ a"),
        f("n: ℤ", "ℤ", "n", ("3", "ret 3"), contract=FAILS + "; post ¬(∃k ∈ ℕ. k < 0)")]),
    ("06§4", "列と文字", [
        f("xs: Seq[ℤ]", "Seq[ℤ]", "xs ++ [1]", ("[0]", "ret [0, 1]")),
        f("c: Char", "ℤ", "{\n    let Code(n) ≔ c\n    n\n}", ("Code(65)", "ret 65")),
        f("s: Text", "Bool", 's = "ab"', ('"ab"', "ret true"))]),
    ("06§4", "集合の演算", [
        f("a: Set[ℤ], b: Set[ℤ]", "Set[ℤ]", "(a ∪ b) ∖ (a ∩ b)", ("{1, 2}, {2, 3}", "ret {1, 3}")),
        f("a: Set[ℤ], b: Set[ℤ]", "Set[ℤ]", "a △ b", ("{1, 2}, {2, 3}", "ret {1, 3}")),
        f("a: Set[ℤ], b: Set[ℤ]", "Bool", "a ⊆ b", ("{1}, {1, 2}", "ret true"))]),
    ("06§4", "写像の演算", [
        f("m: ℤ ⇀ ℤ", "Set[ℤ]", "dom(m)", ("{1 ↦ 2}", "ret {1}")),
        f("m: ℤ ⇀ ℤ, n: ℤ ⇀ ℤ", "ℤ ⇀ ℤ", "if dom(m) ∩ dom(n) = ∅ then m ∪ n else m", ("{1 ↦ 2}, {3 ↦ 4}", "ret {1 ↦ 2, 3 ↦ 4}")),
        f("m: ℤ ⇀ ℤ, k: ℤ", "ℤ ⇀ ℤ", "if k ∈ dom(m) then m else m ∪ {k ↦ 0}", ("{1 ↦ 2}, 3", "ret {1 ↦ 2, 3 ↦ 0}"), ("{1 ↦ 2}, 1", "ret {1 ↦ 2}")),
        f("m: ℤ ⇀ ℤ, n: ℤ ⇀ ℤ", "ℤ ⇀ ℤ", "g(m) ∪ n", ("{1 ↦ 2}, {3 ↦ 4}", "ret {1 ↦ 2, 3 ↦ 4}"), more="fn g(m: ℤ ⇀ ℤ): ℤ ⇀ ℤ\n    failed ⇔ false\n≔ m\n"),
        f("n: ℤ", "ℤ ⇀ ℤ", "{n ↦ 1} ∪ {n ↦ 2}", want="reject"),
        f("n: ℤ", "ℤ", "{\n    let m: ℤ ⇀ ℤ ≔ {1 ↦ n} ∪ {2 ↦ n + 1}\n    m[2] − m[1]\n}", ("5", "ret 1"), contract=FAILS + "; post result = 1")]),
    ("06§4", "集合と写像の内包", [
        f("s: Set[ℤ]", "Set[ℤ]", "{ x ∈ s | x > 1 }", ("{1, 2}", "ret {2}")),
        f("s: Set[ℤ]", "Set[ℤ]", "{ x × x | x ∈ s ∧ x > 1 }", ("{1, 2}", "ret {4}")),
        f("s: Set[ℤ]", "ℤ ⇀ ℤ", "{ x ↦ x + 1 | x ∈ s ∧ x > 1 }", ("{1, 2}", "ret {2 ↦ 3}")),
        f("s: Set[ℤ]", "ℤ ⇀ ℤ", "{ x + 1 ↦ x | x ∈ s }", ("{1, 2}", "ret {2 ↦ 1, 3 ↦ 2}")),
        f("s: Set[ℤ]", "ℤ ⇀ ℤ", "{ x × x ↦ 1 | x ∈ s }", ("{1, 2}", "ret {1 ↦ 1, 4 ↦ 1}")),
        f("s: Set[ℤ]", "ℤ", "{\n    let m: ℤ ⇀ ℤ ≔ { x + 1 ↦ x | x ∈ s }\n    ∑(x ∈ s) m[x + 1]\n}", ("{1, 2}", "ret 3"))]),
    ("06§4", "キーを計算する写像のリテラル", [f("n: ℤ", "ℤ ⇀ ℤ", "{n ↦ 1, n + 1 ↦ 2}", ("1", "ret {1 ↦ 1, 2 ↦ 2}")),
                                f("n: ℤ, k: ℤ", "ℤ ⇀ ℤ", "{\n    let a: ℤ ≔ g(n)\n    {a ↦ 1, k ↦ 2}\n}", ("1, 3", "ret {1 ↦ 1, 3 ↦ 2}"), more="fn g(n: ℤ): ℤ\n    failed ⇔ false\n≔ n\n")]),
    ("06§4", "重なるキーの拒否", [
        f("n: ℤ", "ℤ ⇀ ℤ", "{1 ↦ 7, 1 ↦ 7}", want="reject"),
        f("a: ℤ, b: ℤ", "ℤ ⇀ ℤ", "{a ↦ 7, b ↦ 7}", want="reject"),
        f("a: ℤ, b: ℤ", "ℤ ⇀ ℤ", "if a = b then {a ↦ 0} else {a ↦ 7, b ↦ 8}", ("1, 2", "ret {1 ↦ 7, 2 ↦ 8}"))]),
    ("06§4", "列の内包", [
        f("xs: Seq[ℤ]", "Seq[ℤ]", "[ xs[i] × 2 | i ∈ indices(xs) ]", ("[1, 2]", "ret [2, 4]")),
        f("xs: Seq[ℤ]", "Seq[ℤ]", "[ xs[i] | i ∈ indices(xs) ∧ xs[i] > 1 ]", ("[1, 2]", "ret [2]"))]),
    ("06§5", "∑ と ∏", [
        f("s: Set[ℤ]", "ℤ", "∑(x ∈ s | x > 1) x", ("{1, 2, 3}", "ret 5")),
        f("s: Set[ℤ]", "ℤ", "∏(x ∈ s) x", ("{2, 3}", "ret 6")),
        f("s: Set[ℤ]", "ℚ", "∑(x ∈ s) (x ÷ 2)", ("{1, 2}", "ret 1.5"), ("{}", "ret 0.0")),
        f("s: Set[ℚ]", "ℚ", "∏(x ∈ s) x", ("{0.5, 0.25}", "ret 0.125"))]),
    ("06§5", "⋃ と ⋂", [
        f("s: Set[ℤ]", "Set[ℤ]", "⋃(x ∈ s) {x, x + 1}", ("{1, 2}", "ret {1, 2, 3}")),
        f("s: { t ∈ Set[ℤ] | t ≠ ∅ }", "Set[ℤ]", "⋂(x ∈ s) {x, x + 1}", ("{1, 2}", "ret {2}")),
        f("s: Set[ℤ]", "Set[ℤ]", "if s = ∅ then ∅ else ⋂(x ∈ s) {x, x + 1}", ("{}", "ret {}"), ("{1, 2}", "ret {2}")),
        f("m: ℤ ⇀ Set[ℕ]", "Set[ℕ]", "⋃(k ∈ dom(m)) m[k]", ("{1 ↦ {2, 3}, 2 ↦ {3}}", "ret {2, 3}")),
        f("s: Set[ℤ]", "Set[ℤ]", "⋃(x ∈ s) ⋃(y ∈ s) {x × y}", ("{2, 3}", "ret {4, 6, 9}"))]),
    ("06§6", "利用者の + と −", [
        f("h: Health, d: Damage", "Health", "h − d", ("Hp(2), Power(3)", "ret Hp(0)"), types=HEALTH, public=f"fn (−)(h: Health, d: Damage): Health\n    {FAILS}\n",
          more="impl fn (−)(h: Health, d: Damage): Health {\n    let Hp(n) ≔ h\n    let Power(x) ≔ d\n    Hp(if n < x then 0 else n − x)\n}\n")]),

    # 07 評価と出口
    ("07§2", "ret、fail、none の四つの出口", [
        f("n: ℤ", "ℤ or none", "{\n    if n = 0 then none\n    else if n = 1 then ret 1\n    else if n = 2 then fail 2\n    else fail none\n}", ("0", "ret none"), ("1", "ret 1"), ("2", "fail 2"), ("3", "fail none"), contract="may fail")]),
    ("07§2", "束縛の枝から関数を出る", [
        f("n: ℤ", "ℤ", "{\n    let x: ℤ ≔ if n > 0 then ret 9 else 0\n    x + 1\n}", ("1", "ret 9"), ("0", "ret 1")),
        f("n: ℤ", "ℤ or none", "{\n    let x: ℤ ≔ (if n > 0 then fail 9 else g(n))?\n    x + 1\n}", ("1", "fail 9"), ("0", "ret none"), more=HALF, contract="may fail")]),
    ("07§4", "? による返却", [
        f("n: ℤ", "ℤ or none", "{\n    let x: ℤ ≔ g(n)?\n    x + 1\n}", ("1", "ret 2"), ("0", "ret none"), more=HALF),
        f("t: Tree", "Tree", "{\n    let Fork(a, _, _) ≔ t?\n    a\n}", ("Leaf", "ret Leaf"), types=TREE)]),
    ("07§4", "失敗した値を let で受ける", [f("n: ℤ", "ℤ", "{\n    let x: ℤ ≔ g(n)\n    x + 1\n}", ("-3", "ret -2"), more=FALL)]),
    ("07§5", "with による同時更新", [
        f("w: W", "W", "w with { a ≔ w.b, b ≔ w.a }", ("W { a ≔ 1, b ≔ 2 }", "ret W { a ≔ 2, b ≔ 1 }"), types="record W {\n    a: ℤ\n    b: ℤ\n}\n"),
        f("w: W, k: dom(w.m)", "W", "w with { m[k] ≔ 0 }", ("W { m ≔ {1 ↦ 2} }, 1", "ret W { m ≔ {1 ↦ 0} }"), types="record W {\n    m: ℤ ⇀ ℤ\n}\n"),
        f("w: W", "W", "w with { m[p ∈ dom(w.m)] ≔ w.m[p] + 1 }", ("W { m ≔ {1 ↦ 2} }", "ret W { m ≔ {1 ↦ 3} }"), types="record W {\n    m: ℤ ⇀ ℤ\n}\n")]),

    ("07§5", "with で一つの項目に二つの定義を書けば拒否する", [
        f("w: W, a: dom(w.m), b: dom(w.m)", "W", "w with { m[a] ≔ 0, m[b] ≔ 1 }", types="record W {\n    m: ℤ ⇀ ℤ\n}\n", want="reject")]),
    ("07§4", "呼び出し以外を受ける if let", [
        f("n: ℤ, p: Bool", "ℤ", "if let x: ℤ ≔ (if p then g(n) else none) then x else 0", ("1, true", "ret 1"), ("1, false", "ret 0"), more=HALF)]),

    # 08 契約と証明
    ("08§2", "pre", [f("n: ℤ", "ℕ", "n", ("3", "ret 3"), contract="pre n ≥ 0; " + FAILS),
                      f("n: ℤ", "ℤ", "g(n)", ("3", "ret 3"), more="fn h(n: ℤ): ℤ\n    failed ⇔ false\n≔ n\nfn g(n: ℤ): ℤ\n    failed ⇔ false\n{\n    let a: ℤ ≔ h(n)\n    k(a)\n}\nfn k(n: ℤ): ℤ\n    pre n > 0\n    failed ⇔ false\n≔ n\n")]),
    ("08§2", "defined ⇔ と failed ⇔", [f("n: ℤ", "ℤ or none", "{\n    if n > 0 then n else fail none\n}", ("1", "ret 1"), ("0", "fail none"), contract="defined ⇔ n > 0; failed ⇔ n ≤ 0")]),
    ("08§2", "∧ の右で呼んだ関数の契約から分かることを、後の条件で使う", [
        f("xs: Seq[ℤ], k: ℤ", "Bool", "k = 1 ∧ count(xs) > 1 ∧ xs[1] = 2", ("[5, 2], 1", "ret true"), ("[5], 1", "ret false"), more="fn count(xs: Seq[ℤ]): ℕ\n    post result = ∑(i ∈ indices(xs)) 1\n≔ ∑(i ∈ indices(xs)) 1\n"),
        f("xs: Seq[ℤ], k: ℤ", "ℤ", "if k = 1 ∧ count(xs) > 1 then xs[1] else 0", ("[5, 2], 1", "ret 2"), ("[5, 2], 0", "ret 0"), more="fn count(xs: Seq[ℤ]): ℕ\n    post result = ∑(i ∈ indices(xs)) 1\n≔ ∑(i ∈ indices(xs)) 1\n"),
        f("n: ℤ, k: ℤ", "ℤ", "if k = 1 ∧ same(n) > 1 then g(n) else 0", ("3, 1", "ret 3"), ("1, 1", "ret 0"),
          more="fn same(n: ℤ): ℤ\n    post result = n\n≔ n\nfn g(n: ℤ): ℤ\n    pre n > 1\n≔ n\n"),
        f("xs: Seq[ℤ], k: ℤ", "Bool", "k = 1 ∧ count(xs) > 0 ∧ xs[1] = 2", want="reject", more="fn count(xs: Seq[ℤ]): ℕ\n    post result = ∑(i ∈ indices(xs)) 1\n≔ ∑(i ∈ indices(xs)) 1\n")]),
    ("08§2", "契約の中の呼び出し", [
        f("n: ℤ", "ℤ", "n + 1", ("1", "ret 2"), contract=FAILS + "; post result = g(n)", public=f"fn g(n: ℤ): ℤ\n    {FAILS}\n    post result = n + 1\n", more="impl fn g(n: ℤ): ℤ ≔ n + 1\n"),
        f("n: ℕ", "ℕ", "g(n)", ("2", "ret 2"), contract=FAILS + "; post result = g(n)", public=f"fn g(n: ℕ): ℕ\n    {FAILS}\n", more="impl fn g(n: ℕ): ℕ ≔ if n = 0 then 0 else g(n − 1) + 1\n")]),
    ("08§2", "型の条件の中の呼び出し", [
        f("n: ℤ", "ℤ", "if n ∈ Good then 1 else 0", ("3", "ret 1"), types="type Good ≔ { n ∈ ℤ | g(n) }\n", public=f"fn g(n: ℤ): Bool\n    {FAILS}\n    post result ⇔ n > 0\nproof q(n: ℤ)\n    post g(n)↓\n    post g(n) = (n > 0)\n",
          more="impl fn g(n: ℤ): Bool ≔ n > 0\nimpl proof q(n: ℤ) {\n    assert n = n\n}\n"),
        ({"m.spec.wh":"use k\n\nfn f(n: ℤ): ℤ\n    failed ⇔ false\n","m.wh":"use k\n\nimpl fn f(n: ℤ): ℤ ≔ if n ∈ k.Good then 1 else 0\n","k.spec.wh":"type Good ≔ { n ∈ ℤ | g(n) }\nfn g(n: ℤ): Bool\n    failed ⇔ false\n    post result ⇔ n > 0\nproof q(n: ℤ)\n    post g(n)↓\n","k.wh":"impl fn g(n: ℤ): Bool ≔ n > 0\nimpl proof q(n: ℤ) {\n    assert n = n\n}\n"},(("3","ret 1"),("0","ret 0")),"accept")]),
    ("08§5", "pre に書く停止の命題", [
        f("n: ℤ", "ℤ", "g(n)", contract="pre g(n)↓; " + FAILS, public=f"fn g(n: ℤ): ℤ\n    {FAILS}\n", more="impl fn g(n: ℤ): ℤ ≔ n\n")]),
    ("08§3", "証明 proof と assert", [
        f("n: ℤ", "ℤ", "n", public="proof p(n: ℕ)\n    pre n > 2\n    post n × 2 > 4\n", more="impl proof p(n: ℕ) {\n    assert n ≥ 3\n}\n")]),
    ("03§6", "手順のない証明 { auto }", [
        f("n: ℤ", "ℤ", "n", public="proof p(n: ℕ)\n    pre n > 2\n    post n × 2 > 4\n", more="impl proof p(n: ℕ) {\n    auto\n}\n"),
        f("n: ℤ", "ℤ", "n", public="proof p(n: ℕ)\n    post n > 2\n", more="impl proof p(n: ℕ) {\n    auto\n}\n", want="reject"),
        f("n: ℤ", "ℤ", "n", public="proof p(n: ℕ)\n    post n ≥ 0\n", more="impl proof p(n: ℕ) {\n    auto\n    assert n ≥ 0\n}\n", want="reject")]),
    ("08§5", "存在、和集合、部分集合の全称から分かること", [
        ({"m.spec.wh": "", "m.wh": "proof p(a: Set[ℕ], b: Set[ℕ], f: a → ℕ, q: ℕ)\n    pre ∀x ∈ a. f[x] ∈ b\n    pre ∃x ∈ a. f[x] = q\n    post q ∈ b\n{ auto }\n"}, (), "accept"),
        ({"m.spec.wh": "", "m.wh": "proof p(a: Set[ℕ], b: Set[ℕ], f: a → ℕ, q: ℕ, r: ℕ)\n    pre ∀x ∈ a. f[x] ∈ b\n    pre ∃x ∈ a. f[x] = q\n    post r ∈ b\n{ auto }\n"}, (), "reject"),
        ({"m.spec.wh": "", "m.wh": "proof p(a: Set[ℕ], e: a → Set[ℕ], s: Set[ℕ])\n    pre ⋃(x ∈ a) e[x] ⊆ s\n    post ∀x ∈ a. e[x] ⊆ s\n{ auto }\n"}, (), "accept"),
        ({"m.spec.wh": "", "m.wh": "proof p(u: Set[ℕ], k: Set[u], t: Set[u], r: Set[ℕ])\n    pre ∀s ⊆ u. k ⊆ s ⇒ r ⊆ s\n    post ∀s ⊆ u. k ⊆ s ∧ t ⊆ s ⇒ r ⊆ s\n{ auto }\n"}, (), "accept"),
        ({"m.spec.wh": "", "m.wh": LINKS % ("r.uses = dom(r.bound)", "start ⊆ s ∧ ")}, (), "accept"),
        ({"m.spec.wh": "", "m.wh": LINKS % ("true", "start ⊆ s ∧ ")}, (), "reject"),
        ({"m.spec.wh": "", "m.wh": LINKS % ("r.uses = dom(r.bound)", "")}, (), "reject")]),
    ("08§5", "一要素の所属で決まる集合の包含と等式", [
        f("a: Set[ℤ], b: Set[ℤ]", "Set[ℤ]", "a ∩ b", ("{1, 2}, {2}", "ret {2}"), contract=FAILS + "; pre b ⊆ a; post result = b; post b ∖ result = ∅"),
        f("a: Set[ℤ], b: Set[ℤ]", "Set[ℤ]", "a ∩ b", contract=FAILS + "; post result = b", want="reject")]),
    ("08§3", "証明の let、if、match", [
        f("n: ℤ", "ℤ", "n", types=HEALTH, public="proof p(n: ℤ)\n    post (if n > 0 then n else −n) ≥ 0\nproof q(h: Health)\n    post (match h { Hp(n) ↦ n + 1 }) > 0\n",
          more="impl proof p(n: ℤ) {\n    let m: ℤ ≔ −n\n    if n > 0 then assert m < 0 else assert m ≥ 0\n}\nimpl proof q(h: Health) {\n    match h {\n        Hp(n) ↦ assert n ≥ 0\n    }\n}\n")]),
    ("08§3", "存在を示した値を取る take と、証拠を渡す show", [
        induction("proof p(n: ℕ)\n    pre ∃k ∈ ℕ. n = k + k\n    post ∃j ∈ ℕ. n + 2 = j + j\n", "    take k ∈ ℕ. n = k + k\n    show j ≔ k + 1\n"),
        induction("proof p(n: ℕ)\n    pre ∃k ∈ ℕ. n = k + k\n    post ∃j ∈ ℕ. n + 2 = j + j\n", "    take k ∈ ℕ. n = k + k\n    show j ≔ k\n", "reject"),
        induction("proof p(n: ℕ)\n    post ∃j ∈ ℕ. n + 2 = j + j\n", "    take k ∈ ℕ. n = k + k\n    show j ≔ k + 1\n", "reject"),
        induction("proof p(u: Set[ℕ])\n    pre u ≠ ∅\n    post ∃j ∈ u. true\n", "    take k ∈ u. true\n    show j ≔ k\n"),
        induction("proof p(u: Set[ℕ])\n    pre ∃k ∈ u. k > 3\n    post true\n", "    take k ∈ u. k > 3\n    take m ∈ u. m > 3\n    assert k = m\n", "reject"),
        induction("proof p(u: Set[ℕ])\n    pre 0 ∈ u\n    post ∃s ⊆ u. s ≠ ∅\n", "    show s ≔ {0}\n"),
        induction("proof p(u: Set[ℕ])\n    post ∃s ⊆ u. s = u\n", "    show s ≔ ∅\n", "reject"),
        induction("proof p(n: ℕ)\n    post ∃j ∈ ℕ. j ≥ n ∧ j ≥ 5\n", "    if n > 5 then show j ≔ n else show j ≔ 5\n"),
        induction("proof p(n: ℕ)\n    post ∃j ∈ ℕ. j = n\n    post ∃j ∈ ℕ. j = n + 1\n", "    show j ≔ n\n", "reject"),
        f("n: ℕ", "ℕ", "n", ("4", "ret 4"), public="proof p(n: ℕ)\n    pre ∃k ∈ ℕ. n = k + k\n    post ∃j ∈ ℕ. n + 2 = j + j\n",
          more="impl proof p(n: ℕ) {\n    take k ∈ ℕ. n = k + k\n    show j ≔ k + 1\n}\n")]),
    ("08§3", "多項式の恒等式", [
        proof("proof p(n: ℕ)\n    post n × (n + 1) = n × n + n\n"),
        proof("proof p(a: ℚ, b: ℚ)\n    post (a + b) × (a − b) ÷ 4 = a × a × 0.25 − b × b ÷ 4\n"),
        proof("proof p(a: ℤ, b: ℤ, c: ℤ, d: ℤ)\n    pre a × b × c = 7\n    pre c = d\n    post d × b × a = 7\n"),
        proof("proof p(x: ℤ)\n    post (x + 1) × (x + 1) = x × x + 2 × x + 1\n"),
        proof("proof p(n: ℤ)\n    post (n + 1) × (n + 1) = n × n + 1\n", "reject"),
        proof("proof p(n: ℤ)\n    post n × n = n\n", "reject")]),
    ("08§3", "∑ と ∏ の範囲の分割", [
        proof("proof p(s: Set[ℤ])\n    post (∑(i ∈ s) i) = (∑(i ∈ s | i > 1) i) + (∑(i ∈ s | ¬(i > 1)) i)\n"),
        proof("proof p(s: Set[ℤ])\n    post (∑(i ∈ s) i) = (∑(i ∈ s | i ≥ 1) i) + (∑(i ∈ s | i ≤ 1) i)\n", "reject"),
        proof("proof p(s: Set[ℤ], k: ℤ)\n    pre k ∈ s\n    post (∏(i ∈ s) i) = (∏(i ∈ s ∖ {k}) i) × k\n"),
        proof("proof p(s: Set[ℤ], k: ℤ)\n    pre k ∈ s\n    pre (∏(i ∈ s) i) = 0\n    post (∏(i ∈ s ∖ {k}) i) = 0\n", "reject")]),
    ("08§3", "列を順に読む再帰の、書いた列と末尾に足した列", [
        proof("fn reverse(xs: Seq[ℕ]): Seq[ℕ] {\n    fn go(i: ℕ, ys: Seq[ℕ]): Seq[ℕ] {\n        if i ∉ indices(xs) then ys else go(i + 1, [xs[i]] ++ ys)\n    }\n    go(0, [])\n}\nproof p(a: ℕ)\n    post reverse([0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11] ++ [a]) = [a] ++ [11, 10, 9, 8, 7, 6, 5, 4, 3, 2, 1, 0]\n"),
        proof("fn reverse(xs: Seq[ℕ]): Seq[ℕ] {\n    fn go(i: ℕ, ys: Seq[ℕ]): Seq[ℕ] {\n        if i ∉ indices(xs) then ys else go(i + 1, [xs[i]] ++ ys)\n    }\n    go(0, [])\n}\nproof p(a: ℕ)\n    post reverse([0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11]) = [0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11]\n", "reject"),
        proof("fn reverse(xs: Seq[ℕ]): Seq[ℕ] {\n    fn go(i: ℕ, ys: Seq[ℕ]): Seq[ℕ] {\n        if i ∉ indices(xs) then ys else go(i + 1, [xs[i]] ++ ys)\n    }\n    go(0, [])\n}\nproof p(xs: Seq[ℕ], a: ℕ, b: ℕ, c: ℕ)\n    post reverse(xs ++ [a, b, c]) = [c, b, a] ++ reverse(xs)\n")]),
    ("08§3", "型のすべての値についての前提", [
        fold("max(0, s − effective(power[b]))", "accept", ("10", "ret 15"), ("3", "ret 3")),
        fold("s + power[b]", "accept", ("1", "ret 9")),
        fold("power[b]", "reject"),
        fold("s × 2 + power[b]", "reject")]),
    # 設計の提案（design/proposals/fold-choice.md）。列を順にたどる再帰を、中間言語の反復に直す。
    ("02§3", "列を順にたどる再帰（提案）", [
        f("xs: Seq[ℤ]", "ℤ", walk("ℤ", "s: ℤ", "go(i + 1, s + xs[i])", "0", "s"), ("[1, 2, 3]", "ret 6"), ("[]", "ret 0")),
        f("xs: Seq[ℤ]", "(ℤ, ℤ)", walk("(ℤ, ℤ)", "a: ℤ, b: ℤ", "go(i + 1, b, a + b)", "0, 1", "(a, b)"), ("[7, 7, 7]", "ret (2, 3)")),
        f("xs: Seq[Seq[ℤ]]", "ℤ", walk("ℤ", "s: ℤ", "\n            let n: ℤ ≔ sum(xs[i], s)\n            if n < 0 then n else go(i + 1, n)", "0", "s"),
          ("[[1, 2], [], [3]]", "ret 6"), ("[[1], [2, −1]]", "ret -1"),
          more="fn sum(xs: Seq[ℤ], s: ℤ): ℤ\n" + walk("ℤ", "t: ℤ", "if xs[i] < 0 then −1 else go(i + 1, t + xs[i])", "s", "t") + "\n"),
        f("xs: Seq[ℤ]", "Set[ℤ]", walk("Set[ℤ]", "s: Set[ℤ]", "go(i + 1, s ∪ {xs[i]})", "∅", "s"), ("[2, 2, 5]", "ret {2, 5}")),
        # 途中の出口は、完走した後の計算を通らない。
        f("xs: Seq[ℤ]", "ℕ", walk("ℕ", "n: ℕ", "if xs[i] > 0 then n\n        else if xs[i] < 0 then fail n\n        else go(i + 1, n + 1)", "0", "n + 10").replace("ℕ): ℕ\n", "ℕ): ℕ\n        may fail\n"),
          ("[0, 3]", "ret 1"), ("[0, 0, −1]", "fail 2"), ("[0]", "ret 11"), contract="may fail"),
        f("xs: Seq[ℤ]", "ℤ or none", walk("ℤ or none", "s: ℤ", "\n            let x: ℤ ≔ g(xs[i])?\n            go(i + 1, s + x)", "0", "s"), ("[1, 2]", "ret 3"), ("[1, 0, 2]", "ret none"), more=HALF),
        f("xs: Seq[ℤ]", "ℤ", walk("ℤ", "s: ℕ", "go(i + 1, 3)", "−1", "s"), want="reject"),
        f("xs: Seq[ℤ]", "ℤ", walk("ℤ", "s: ℤ", "if xs[i] < 0 then fail s else go(i + 1, s)", "0", "s"), want="reject"),
        # 反復の構文はない。
        f("xs: Seq[ℤ]", "ℤ", "fold (s: ℤ ≔ 0) (i ∈ indices(xs)) { s + xs[i] }", want="reject"),
        f("fold: ℤ", "ℤ", "fold + 1", ("2", "ret 3"))]),
    ("03§3", "契約と証明の中の局所 fn の拒否", [
        f("n: ℤ", "ℤ", "n", want="reject", contract=FAILS + "; post if n > 0 then\n        fn here(): Bool ≔ true\n        here()\n      else true"),
        ({"m.spec.wh": "", "m.wh": "proof p()\n    post true\n{\n    assert if true then\n        fn here(): Bool ≔ true\n        here()\n      else false\n}\n"}, (), "reject")]),
    ("03§3", "局所 fn", [
        f("xs: Seq[ℤ], k: ℤ", "ℤ", "{\n    fn from(i: ℕ, s: ℤ): ℤ ≔ if i ∈ indices(xs) then from(i + 1, s + xs[i] × k) else s\n    from(0, 0)\n}", ("[1, 2, 3], 2", "ret 12"), ("[], 5", "ret 0")),
        f("n: ℕ", "Bool", "{\n    fn even(i: ℕ): Bool ≔ if i = 0 then true else odd(i − 1)\n    fn odd(i: ℕ): Bool ≔ if i = 0 then false else even(i − 1)\n    even(n)\n}", ("5", "ret false"), ("6", "ret true")),
        f("n: ℤ", "ℤ", "{\n    let k: ℤ ≔ n + 1\n    fn add(x: ℤ): ℤ {\n        fn twice(y: ℤ): ℤ ≔ y × 2 + k\n        twice(x) + n\n    }\n    add(10)\n}", ("3", "ret 27")),
        f("n: ℤ", "ℤ", "{\n    fn one(): ℤ\n        post result = 2\n    { 1 }\n    one()\n}", want="reject"),
        f("n: ℤ", "ℤ", "{\n    fn one(): ℤ ≔ 1\n    let g: fn(): ℤ ≔ one\n    g()\n}", want="reject"),
        f("n: ℤ","ℤ","count([1, 2, 3]) × 10 + count([true, false])",("0","ret 32"),more="fn count[T](xs: Seq[T]): ℤ {\n    fn from(i: ℕ, out: Seq[T]): ℤ ≔ if i ∈ indices(xs) then from(i + 1, out ++ [xs[i]]) else ∑(k ∈ indices(out)) 1\n    from(0, [])\n}\n"),
        f("xs: Seq[ℤ]","ℤ","{\n    fn firstOver(m: ℤ): ℤ {\n        fn from(i: ℕ, s: ℤ): ℤ ≔ if i ∉ indices(xs) then −s else if xs[i] > m then xs[i] else from(i + 1, s + 1)\n        from(0, 0)\n    }\n    firstOver(5) × 100 + firstOver(1)\n}",("[1, 2, 3]","ret -298"),("[9]","ret 909")),
        f("xs: Seq[ℤ]","ℤ or none","{\n    fn at(i: ℕ): ℤ or none ≔ if i ∈ indices(xs) then xs[i] else none\n    let a: ℤ ≔ at(0)?\n    let b: ℤ ≔ at(1)?\n    a + b\n}",("[1, 2]","ret 3"),("[1]","ret none")),
        f("n: ℤ","ℤ","{\n    fn half(k: ℤ): ℤ\n        may fail\n    ≔ if k < n then fail k else k\n    half(3)\n}",("3","ret 3"),("4","fail 3"),contract="may fail"),
        f("n: ℕ", "ℕ", "{\n    fn far(i: ℕ): ℕ ≔ far(i + 1)\n    1\n}", contract=FAILS, want="accept")]),
    ("08§2", "列を順にたどる再帰の途中で保つ条件（提案）", [
        f("xs: Seq[ℤ]", "ℕ", walk("ℕ", "n: ℕ", "go(i + 1, n + 2)", "8", "n"), ("[0, 0]", "ret 12"), contract=FAILS + "; post result = 8 + 2 × (∑(j ∈ indices(xs)) 1)"),
        f("xs: Seq[ℤ]", "ℕ", walk("ℕ", "n: ℕ", "go(i + 1, n + 3)", "8", "n"), contract=FAILS + "; post result = 8 + 2 × (∑(j ∈ indices(xs)) 1)", want="reject"),
        f("xs: Seq[ℤ]", "ℕ", walk("ℕ", "n: ℕ", "go(i + 1, if n = i ∧ xs[i] = 0 then n + 1 else n)", "0", "n"), ("[0, 7, 0]", "ret 1"),
          contract=FAILS + "; post ∀j ∈ indices(xs). j < result ⇒ xs[j] = 0; post result ∈ indices(xs) ⇒ xs[result] ≠ 0"),
        f("xs: Seq[ℤ]", "ℕ", walk("ℕ", "l: ℕ, r: ℕ", "go(i + 1, r + 1, l)", "0, 0", "l"), ("[5, 5, 5]", "ret 2"),
          contract=FAILS + "; post (∑(j ∈ indices(xs)) 1) ≤ 2 × result; post 2 × result ≤ (∑(j ∈ indices(xs)) 1) + 1")]),
    ("08§3", "列を順にたどる再帰の値についての証明（提案）", [
        f("n: ℤ", "ℤ", "n", more=JOINED + "proof p(rows: Seq[Text], c: Text)\n    post all([]) = \"\"\n    post all(rows ++ [c]) = all(rows) ++ c ++ \";\"\n{\n    assert true\n}\n"),
        f("n: ℤ", "ℤ", "n", more=JOINED + "proof p(rows: Seq[Text], c: Text)\n    post all(rows ++ [c]) = c ++ all(rows)\n{\n    assert true\n}\n", want="reject")]),
    # 見つけた不足。通るまで未完成と表示される。
    ("05§4", "別の値の同じ計算項目を使う計算項目", [
        ({"m.spec.wh": "record A {\n    n: ℤ\n    next: Seq[A]\n    ok ≔ n > 0 ∧ (A { n ≔ n + 1, next ≔ next }).ok\n}\n"}, (), "reject"),
        ({"m.spec.wh": "record A[T] {\n    x: T\n    next: Seq[A[T]]\n    ok ≔ ∀i ∈ indices(next). next[i].ok\n}\n"}, (), "accept"),
        f("n: ℤ", "Bool", "{\n    let b: A ≔ A { n ≔ n, next ≔ [] }\n    let a: A ≔ A { n ≔ 5, next ≔ [b, b] }\n    a.ok\n}", ("3", "ret true"), types="record A {\n    n: ℤ\n    next: Seq[A]\n    ok ≔ ∀i ∈ indices(next). next[i].n ≥ 0 ∧ next[i].ok\n}\n"),
        f("n: ℤ", "Bool", "{\n    let b: A ≔ A { n ≔ n, next ≔ [] }\n    let a: A ≔ A { n ≔ 5, next ≔ [b, b] }\n    a.ok\n}", ("-3", "ret false"), types="record A {\n    n: ℤ\n    next: Seq[A]\n    ok ≔ n ≥ 0 ∧ (∀i ∈ indices(next). next[i].ok)\n}\n"),
        f("n: ℤ", "Bool", "{\n    let b: A ≔ A { n ≔ n, next ≔ [] }\n    let a: A ≔ A { n ≔ 5, next ≔ [b, b] }\n    a.even\n}", ("3", "ret false"), types="record A {\n    n: ℤ\n    next: Seq[A]\n    even ≔ ∀i ∈ indices(next). next[i].odd\n    odd ≔ ∃i ∈ indices(next). next[i].even\n}\n"),
        f("n: ℤ", "ℤ", "{\n    let b: A ≔ A { n ≔ n, next ≔ [] }\n    let a: A ≔ A { n ≔ 5, next ≔ [b, b] }\n    need(a)\n}", ("3", "ret 5"), types="record A {\n    n: ℤ\n    next: Seq[A]\n    ok ≔ n ≥ 0 ∧ (∀i ∈ indices(next). next[i].ok)\n}\n", more="fn need(a: A): ℤ\n    pre a.ok\n    failed ⇔ false\n    post result ≥ 0\n≔ a.n\n"),
        f("n: ℤ", "ℤ", "n", want="reject", types="record A {\n    n: ℤ\n    next: Seq[A]\n    ok ≔ n > 0 ∧ again\n    again ≔ ¬ok\n}\n"),
        f("n: ℤ", "ℤ", "n", want="reject", types="record A {\n    n: ℤ\n    next: Seq[A]\n    ok ≔ n > 0 ∧ (A { n ≔ n + 1, next ≔ next }).ok\n}\n"),
        f("n: ℤ", "ℤ", "R { t ≔ N(R { t ≔ N(R { t ≔ L }) }) }.size", ("1", "ret 2"), types="type T ≔ L | N(R)\nrecord R {\n    t: T\n    size ≔ count(t)\n}\n",
          public="fn count(t: T): ℕ\n    failed ⇔ false\nproof p(t: T)\n    post count(t)↓\n",
          more="impl fn count(t: T): ℕ ≔ match t {\n    L ↦ 0\n    N(r) ↦ r.size + 1\n}\nimpl proof p(t: T) {\n    assert true\n}\n"),
        f("n: ℤ", "ℤ", "n", types="type T ≔ L | N(R)\nrecord R {\n    t: T\n    size ≔ match t {\n        L ↦ 0\n        N(r) ↦ r.size + 1\n    }\n}\n", want="reject"),
        f("n: ℤ", "ℤ", "n", types="record R {\n    t: ℤ\n    a ≔ b\n    b ≔ a\n}\n", want="reject"),
        f("n: ℤ", "ℤ", "n", types="record R {\n    n: ℤ\n    size ≔ g(n)\n}\n", public="fn g(n: ℤ): ℤ\n    failed ⇔ false\nproof p(n: ℤ)\n    post g(n)↓\n",
          more="impl fn g(n: ℤ): ℤ ≔ R { n ≔ n }.size + 1\nimpl proof p(n: ℤ) {\n    assert true\n}\n", want="reject")]),
    ("08§4", "項目、要素、組をたどる再帰の停止", [
        f("n: ℤ", "ℤ", "count(N(R { t ≔ N(R { t ≔ L }) }))", ("1", "ret 2"), types="type T ≔ L | N(R)\nrecord R {\n    t: T\n}\n", public="fn count(t: T): ℕ\n    failed ⇔ false\nproof p(t: T)\n    post count(t)↓\n",
          more="impl fn count(t: T): ℕ ≔ match t {\n    L ↦ 0\n    N(r) ↦ count(r.t) + 1\n}\nimpl proof p(t: T) {\n    assert true\n}\n"),
        f("n: ℤ", "ℤ", "count(R { t ≔ [R { t ≔ [] }, R { t ≔ [] }] })", ("1", "ret 3"), types="record R {\n    t: Seq[R]\n}\n", public="fn count(t: R): ℕ\n    failed ⇔ false\nproof p(t: R)\n    post count(t)↓\n",
          more="impl fn count(t: R): ℕ ≔ 1 + ∑(i ∈ indices(t.t)) count(t.t[i])\nimpl proof p(t: R) {\n    assert true\n}\n"),
        f("n: ℤ", "ℤ", "count(N((L, N((L, L)))))", ("1", "ret 3"), types="type T ≔ L | N((T, T))\n", public="fn count(t: T): ℕ\n    failed ⇔ false\nproof p(t: T)\n    post count(t)↓\n",
          more="impl fn count(t: T): ℕ ≔ match t {\n    L ↦ 1\n    N((a, b)) ↦ count(a) + count(b)\n}\nimpl proof p(t: T) {\n    assert true\n}\n"),
        f("n: ℤ", "ℤ", "n", types="record R {\n    t: ℤ\n}\n", public="fn count(t: R): ℕ\n    failed ⇔ false\nproof p(t: R)\n    post count(t)↓\n",
          more="impl fn count(t: R): ℕ ≔ count(R { t ≔ t.t })\nimpl proof p(t: R) {\n    assert true\n}\n", want="reject")]),
    ("08§5", "再帰関数の値についての等式の証明", [
        f("n: ℤ", "ℤ", "n", types="type T ≔ L | N(T, T)\n", public="fn s(t: T): ℕ\n    failed ⇔ false\nproof p(t: T)\n    post s(t)↓\n    post s(t) = (match t {\n        L ↦ 1\n        N(a, b) ↦ s(a) + s(b)\n    })\n",
          more="impl fn s(t: T): ℕ ≔ match t {\n    L ↦ 1\n    N(a, b) ↦ s(a) + s(b)\n}\nimpl proof p(t: T) {\n    assert true\n}\n"),
        f("n: ℤ", "ℤ", "n", types="type T ≔ L | N(T, T)\n", public="fn s(t: T): ℕ\n    failed ⇔ false\nproof p(t: T)\n    post s(t) = (match t {\n        L ↦ 1\n        N(a, b) ↦ s(a) + s(b) + 1\n    })\n",
          more="impl fn s(t: T): ℕ ≔ match t {\n    L ↦ 1\n    N(a, b) ↦ s(a) + s(b)\n}\nimpl proof p(t: T) {\n    assert true\n}\n", want="reject")]),
    ("08§5", "別の関数を通して呼び出す関数の trace", [
        traced("use k\n\n" + EACH_HEAD + " ≔ k.each!(xs, f)\n", more=EACH_K),
        traced("use k\n\n" + EACH_HEAD + " ≔ k.each!([ xs[i] | i ∈ indices(xs) ∧ i > 0 ], f)\n", want="reject", more=EACH_K),
        traced("use k\n\n" + EACH_HEAD + " {\n    let a: Seq[B] ≔ k.each!(xs, f)\n    k.each!(xs, f)\n}\n", want="reject", more=EACH_K),
        # 先頭の一件は自分で、残りは別の関数に任せる
        traced("use k\n\n" + EACH_HEAD + " {\n    if 0 ∉ indices(xs) then []\n    else\n        let b: B ≔ f!(xs[0])\n        let rest: Seq[B] ≔ k.each!([ xs[i] | i ∈ indices(xs) ∧ i > 0 ], f)\n        [b] ++ rest\n}\n", more=EACH_K),
        # 互いに任せ合うだけで、進まない
        ({"m.spec.wh": EACH_SPEC, "m.wh": "use k\n\n" + EACH_HEAD + " ≔ k.each!(xs, f)\n", "k.spec.wh": EACH_SPEC, "k.wh": "use m\n\n" + EACH_HEAD + " ≔ m.each!(xs, f)\n"}, (), "reject"),
        # 受け取った関数を使わない補助関数
        traced(EACH_HEAD + " {\n    if empty(xs) then []\n    else\n        let b: B ≔ f!(xs[0])\n        let rest: Seq[B] ≔ each!(tail(xs), f)\n        [b] ++ rest\n}\n"
               "fn empty[T](xs: Seq[T]): Bool\n    failed ⇔ false\n    post result ⇔ 0 ∉ indices(xs)\n≔ 0 ∉ indices(xs)\n"
               "fn tail[T](xs: Seq[T]): Seq[T]\n    failed ⇔ false\n≔ [ xs[i] | i ∈ indices(xs) ∧ i > 0 ]\n"),
        # 先頭でなく、二つ目から後ろを除いた列に進む
        traced(EACH_HEAD + " {\n    if 0 ∉ indices(xs) then []\n    else\n        let b: B ≔ f!(xs[0])\n        let rest: Seq[B] ≔ each!(tail(xs), f)\n        [b] ++ rest\n}\n"
               "fn tail[T](xs: Seq[T]): Seq[T]\n    failed ⇔ false\n≔ [ xs[i] | i ∈ indices(xs) ∧ i > 1 ]\n", want="reject")]),
    ("08§5", "同じ作り方の値が等しければ、部分も等しい", [
        f("n: ℤ", "ℤ", "n", types="type T ≔ A(ℕ) | N\n", public="proof p(a: ℕ, b: ℕ)\n    pre A(a) = A(b)\n    post a = b\n", more="impl proof p(a: ℕ, b: ℕ) { auto }\n"),
        f("n: ℤ", "ℤ", "n", types="record R {\n    a: ℕ\n    b: ℕ\n}\n", public="proof p(a: ℕ, b: ℕ)\n    pre R { a ≔ a, b ≔ 1 } = R { a ≔ b, b ≔ 1 }\n    post a = b\n", more="impl proof p(a: ℕ, b: ℕ) { auto }\n"),
        f("n: ℤ", "ℤ", "n", public="proof p(a: ℕ, b: ℕ)\n    pre [a, 1] = [b, 1]\n    post a = b\n", more="impl proof p(a: ℕ, b: ℕ) { auto }\n"),
        f("n: ℤ", "ℤ", "n", public="proof p(a: ℕ, b: ℕ)\n    pre {a, 1} = {b, 1}\n    post a = b + 1\n", more="impl proof p(a: ℕ, b: ℕ) { auto }\n", want="reject")]),
    ("08§5", "反復で書いた trace の、引数の式", [
        turning("A", "A", "f!(xs[i])"),
        turning("ℕ", "ℕ, ℕ", "f!(i, xs[i] × 2 + i)"),
        turning("ℕ", "ℕ", "f!(if xs[i] > 3 then 3 else xs[i])"),
        turning("ℕ", "ℕ", "f!(if xs[i] > 3 then 3 else xs[i])", "f!(if xs[i] > 4 then 3 else xs[i])", want="reject"),
        turning("ℕ", "Bool", "f!(xs[i] > 3)"),
        turning("ℕ", "Bool", "f!(xs[i] > 3)", "f!(xs[i] > 2)", want="reject"),
        turning("ℕ", "(ℕ, Bool)", "f!((i, xs[i] ∈ {1, 2}))"),
        turning("T", "ℕ", "f!(match xs[i] {\n                A(n) ↦ n\n                N ↦ 0\n            })", types="type T ≔ A(ℕ) | N\n"),
        turning("T", "ℕ", "f!(match xs[i] {\n                A(n) ↦ n\n                N ↦ 0\n            })", "f!(match xs[i] {\n                A(n) ↦ n + 1\n                N ↦ 0\n            })", want="reject", types="type T ≔ A(ℕ) | N\n"),
        # 先頭の一件を呼んでから、残りをたどる。
        turning("A", "A", "f!(xs[i])", ends="if 0 ∉ indices(xs) then []\n    else\n        let y: B ≔ f!(xs[0])\n        go!(1, [y])"),
        turning("A", "A", "f!(xs[i])", ends="if 0 ∉ indices(xs) then []\n    else\n        let y: B ≔ f!(xs[0])\n        go!(0, [y])", want="reject"),
        # 内包表記の項を計算する順序は決まっていない。
        ({"m.spec.wh": PURE + "\n    failed ⇔ false\n    trace result = [ f(xs[i]) | i ∈ indices(xs) ]\n", "m.wh": "impl " + PURE + " ≔ [ f(xs[i]) | i ∈ indices(xs) ]\n"}, (), "reject")]),
    ("08§5", "trace を持つ関数型への代入", [
        ({"m.spec.wh": EACH_SPEC + WALK_SPEC, "m.wh": EACH_BODY + "impl " + WALK_HEAD + " ≔ g(xs, x ↦ x + 1)\nfn run(xs: Seq[ℤ]): Seq[ℤ]\n    failed ⇔ false\n≔ walk(xs, each)\n"}, (), "accept"),
        ({"m.spec.wh": WALK_SPEC, "m.wh": "impl " + WALK_HEAD + " ≔ g(xs, x ↦ x + 1)\nfn run(xs: Seq[ℤ]): Seq[ℤ]\n    failed ⇔ false\n≔ walk(xs, none)\nfn none(xs: Seq[ℤ], f: fn(ℤ): ℤ\n        failed ⇔ false): Seq[ℤ]\n    failed ⇔ false\n≔ []\n".replace("none", "skip")}, (), "reject")]),
    ("05§2", "型引数が伸び続ける関数と型の C 出力", [
        f("n: ℕ", "ℕ", "deep(n, n)", ("3", "ret 0"), more="fn deep[T](n: ℕ, x: T): ℕ\n    failed ⇔ false\n≔ if n = 0 then 0 else deep(n − 1, [x])\n"),
        f("n: ℕ", "Bool", "Branch(Leaf([n])) = t(n)", ("3", "ret true"), types="type Tree[T] ≔ Branch(Tree[Seq[T]]) | Leaf(T)\n", more="fn t(n: ℕ): Tree[ℕ]\n    failed ⇔ false\n≔ Branch(Leaf([n]))\n"),
        f("n: ℕ", "Tree[ℕ]", "nest(n, n)", ("0", "ret Leaf(0)"), ("2", "ret Branch(Branch(Leaf([[2, 2], [2, 2]])))"), types=GROWING, more=NEST),
        f("n: ℕ", "Set[Tree[ℤ]]", "{nest(n, 1), nest(n, 1), Branch(Leaf([1, 1]))}", ("1", "ret {Branch(Leaf([1, 1]))}"), types=GROWING, more=NEST),
        f("n: ℕ", "Tree[ℤ ⇀ Bool]", "nest(n, {1 ↦ true})", ("1", "ret Branch(Leaf([{1 ↦ true}, {1 ↦ true}]))"), types=GROWING, more=NEST),
        f("n: ℕ, k: ℤ", "ℤ", "twice(n, k, x ↦ x + k)", ("0, 5", "ret 10"), ("3, 5", "ret 80"),
          more="fn twice[T](n: ℕ, x: T, g: fn(T): ℤ\n    failed ⇔ false): ℤ\n    failed ⇔ false\n≔ if n = 0 then g(x) else twice(n − 1, [x, x], xs ↦ ∑(i ∈ indices(xs)) g(xs[i]))\n"),
        f("n: ℕ, k: ℤ", "ℤ", "deep(n, k, own)", ("0, 7", "ret 7"), ("3, 7", "ret 607"),
          more="fn deep[T](n: ℕ, x: T, g: fn(ℕ, T): ℤ\n    failed ⇔ false): ℤ\n    failed ⇔ false\n≔ if n = 0 then g(0, x) else deep(n − 1, (x, n), (i, p) ↦ last(i, p, g))\n"
               "fn last[T](i: ℕ, p: (T, ℕ), g: fn(ℕ, T): ℤ\n    failed ⇔ false): ℤ\n    failed ⇔ false\n{\n    let (a: T, b: ℕ) ≔ p\n    g(i + b, a)\n}\nfn own(i: ℕ, x: ℤ): ℤ\n    failed ⇔ false\n≔ 100 × i + x\n"),
        f("n: ℕ, k: ℤ", "ℤ or none", "some(n, k, k > 0)", ("3, 7", "ret 7"), ("3, -7", "ret none"),
          more="fn some[T](n: ℕ, x: T, good: Bool): T or none\n    failed ⇔ false\n≔ if n = 0 then (if good then x else none) else\n    let xs: Seq[T] ≔ some(n − 1, [x], good)?\n    if 0 ∈ indices(xs) then xs[0] else none\n"),
        f("n: ℕ, k: ℤ", "Nest[ℤ]", "rec(n, k)", ("1, 5", "ret Nest { v ≔ 5, more ≔ [Nest { v ≔ (5, 5), more ≔ [], size ≔ 0 }], size ≔ 1 }"),
          types="record Nest[T] {\n    v: T\n    more: Seq[Nest[(T, T)]]\n    size ≔ ∑(i ∈ indices(more)) 1\n}\n",
          more="fn rec[T](n: ℕ, x: T): Nest[T]\n    failed ⇔ false\n≔ Nest { v ≔ x, more ≔ if n = 0 then [] else [rec(n − 1, (x, x))] }\n")]),
    ("08§3", "停止の命題 f(x)↓", [
        f("n: ℤ", "ℤ", "n + 1", public="proof p(n: ℤ)\n    post f(n)↓\n    post f(n) = n + 1\n", contract=FAILS + "; post result = n + 1", more="impl proof p(n: ℤ) {\n    assert n = n\n}\n"),
        f("n: ℕ", "ℕ", "if n = 0 then 0 else f(n − 1)", public="proof p(n: ℕ)\n    post f(n)↓\n", more="impl proof p(n: ℕ) {\n    if n = 0 then assert true else p(n − 1)\n}\n"),
        f("n: ℤ", "ℤ", "g(E(L, n))", types="type T ≔ L | E(T, ℤ)\n", public="fn g(t: T): ℤ\n    failed ⇔ false\nproof p(t: T)\n    post g(t)↓\n",
          more="impl fn g(t: T): ℤ {\n    match t {\n        L ↦ 0\n        E(a, n) ↦ g(a) + n\n    }\n}\nimpl proof p(t: T) {\n    assert true\n}\n"),
        f("n: ℤ", "ℤ", "g(h, n)", more="fn h(n: ℤ): ℤ\n    failed ⇔ false\n≔ n\nfn g(k: fn(n: ℤ): ℤ failed ⇔ false, n: ℤ): ℤ\n    failed ⇔ false\n    pre k(n)↓\n≔ k(n)\n"),
        f("n: ℤ", "ℤ", "g(h, n)", ("3", "ret 3"), more="fn h(n: ℤ): ℤ\n    failed ⇔ false\n≔ n\nfn g(k: fn(n: ℤ): ℤ failed ⇔ false, n: ℤ): ℤ\n    failed ⇔ false\n    pre k(n)↓\n≔ j(k, n)\n"
          "fn j(k: fn(n: ℤ): ℤ failed ⇔ false, n: ℤ): ℤ\n    failed ⇔ false\n    pre k(n)↓\n≔ k(n)\n")]),
    ("07§5", "列の項目を添字で更新する", [
        f("n: ℤ", "ℤ", "{\n    let v: V ≔ V { data ≔ [2, 7, n], n ≔ 1 }\n    s((v with { data[0] ≔ v.data[2] + 1, n ≔ 5 }).data)\n}", ("4", "ret 31"), types="record V {\n    data: Seq[ℤ]\n    n: ℤ\n}\nrecord W {\n    t: Text\n}\n", more="fn s(xs: Seq[ℤ]): ℤ\n    failed ⇔ false\n≔ ∑(i ∈ indices(xs)) (xs[i] × (i + 1))\n"),
        f("n: ℤ", "ℤ", "{\n    let v: V ≔ V { data ≔ [2, 7], n ≔ 1 }\n    s((v with { data[i ∈ indices(v.data)] ≔ v.data[1 − i] }).data) + n\n}", ("0", "ret 11"), types="record V {\n    data: Seq[ℤ]\n    n: ℤ\n}\nrecord W {\n    t: Text\n}\n", more="fn s(xs: Seq[ℤ]): ℤ\n    failed ⇔ false\n≔ ∑(i ∈ indices(xs)) (xs[i] × (i + 1))\n"),
        f("n: ℤ", "ℤ", "{\n    let v: V ≔ V { data ≔ [2, 7], n ≔ 1 }\n    if n ∈ indices(v.data) then s((v with { data[n] ≔ 9 }).data) else 0\n}", ("0", "ret 23"), ("1", "ret 20"), ("2", "ret 0"), types="record V {\n    data: Seq[ℤ]\n    n: ℤ\n}\nrecord W {\n    t: Text\n}\n", more="fn s(xs: Seq[ℤ]): ℤ\n    failed ⇔ false\n≔ ∑(i ∈ indices(xs)) (xs[i] × (i + 1))\n"),
        f("n: ℤ", "ℤ", "{\n    let v: V ≔ V { data ≔ [2, 7], n ≔ 1 }\n    if n ∈ indices(v.data) then s((v with { data[i ∈ {0, n}] ≔ i + 5 }).data) else 0\n}", ("1", "ret 17"), ("0", "ret 19"), ("2", "ret 0"), types="record V {\n    data: Seq[ℤ]\n    n: ℤ\n}\nrecord W {\n    t: Text\n}\n", more="fn s(xs: Seq[ℤ]): ℤ\n    failed ⇔ false\n≔ ∑(i ∈ indices(xs)) (xs[i] × (i + 1))\n"),
        f("n: ℤ", "ℤ", "{\n    let v: V ≔ V { data ≔ [2, 7], n ≔ 1 }\n    let k: Set[ℕ] ≔ ∅\n    s((v with { data[i ∈ k] ≔ g(i) }).data) + n\n}", ("1", "ret 17"), types="record V {\n    data: Seq[ℤ]\n    n: ℤ\n}\nrecord W {\n    t: Text\n}\n", more="fn s(xs: Seq[ℤ]): ℤ\n    failed ⇔ false\n≔ ∑(i ∈ indices(xs)) (xs[i] × (i + 1))\nfn g(n: ℤ): ℤ\n    pre n > 100\n    failed ⇔ false\n≔ n\n"),
        f("n: ℤ", "Text", "(W { t ≔ \"añb\" } with { t[1] ≔ \"🌐\"[0] }).t", types="record V {\n    data: Seq[ℤ]\n    n: ℤ\n}\nrecord W {\n    t: Text\n}\n"),
        f("n: ℤ", "ℤ", "(V { data ≔ [n, 7], n ≔ 1 } with { data[1] ≔ n + 1 }).data[1]", ("4", "ret 5"), types="record V {\n    data: Seq[ℤ]\n    n: ℤ\n}\nrecord W {\n    t: Text\n}\n", contract=FAILS + "; post result = n + 1"),
        f("n: ℤ", "ℤ", "(V { data ≔ [2, 7], n ≔ 1 } with { data[2] ≔ n }).data[0]", types="record V {\n    data: Seq[ℤ]\n    n: ℤ\n}\nrecord W {\n    t: Text\n}\n", want="reject"),
        f("n: ℤ", "ℤ", "(V { data ≔ [2, 7], n ≔ 1 } with { data[0] ≔ true }).data[0]", types="record V {\n    data: Seq[ℤ]\n    n: ℤ\n}\nrecord W {\n    t: Text\n}\n", want="reject")]),
    ("08§3", "呼び出し以外の式の停止 (n + 1)↓", [
        f("n: ℤ", "ℤ", "n", public="fn g(n: ℕ): ℕ\n    failed ⇔ false\nproof p(n: ℕ)\n    post (n + 1)↓\n    post (if n > 3 then g(n) else g(n + 1) + 2)↓\n    post (g(n) + 1)↓\n",
          more="impl fn g(n: ℕ): ℕ ≔ if n = 0 then 0 else g(n − 1)\nimpl proof p(n: ℕ) {\n    assert true\n}\n"),
        f("n: ℤ", "ℤ", "n", public="fn g(n: ℕ): ℕ\n    failed ⇔ false\nproof p(n: ℕ)\n    post (g(n) + 1)↓\n", want="reject",
          more="impl fn g(n: ℕ): ℕ ≔ if n = 0 then 0 else g(n)\nimpl proof p(n: ℕ) {\n    assert true\n}\n"),
        f("n: ℤ", "ℤ", "h(n)", ("2", "ret 3"), more="fn h(n: ℤ): ℤ\n    pre (n + 1)↓\n    failed ⇔ false\n≔ n + 1\n")]),
    ("08§3", "減る自然数と進む添字による停止", [
        f("n: ℤ", "ℤ", "n", public="fn even(n: ℕ): Bool\n    failed ⇔ false\nproof p(n: ℕ)\n    post even(n)↓\n",
          more="impl fn even(n: ℕ): Bool ≔ if n = 0 then true else odd(n − 1)\nfn odd(n: ℕ): Bool\n    failed ⇔ false\n≔ ¬even(n)\nimpl proof p(n: ℕ) {\n    assert true\n}\n"),
        f("n: ℤ", "ℤ", "n", public="fn scan(t: Text, i: ℕ, m: ℕ): ℕ\n    failed ⇔ false\nproof p(t: Text, i: ℕ, m: ℕ)\n    post scan(t, i, m)↓\n",
          more="impl fn scan(t: Text, i: ℕ, m: ℕ): ℕ ≔ if i ∉ indices(t) then m else scan(t, i + 2, m + 7)\nimpl proof p(t: Text, i: ℕ, m: ℕ) {\n    assert true\n}\n"),
        f("n: ℤ", "ℤ", "n", public="fn down(n: ℤ): ℤ\n    failed ⇔ false\nproof p(n: ℤ)\n    post down(n)↓\n", want="reject",
          more="impl fn down(n: ℤ): ℤ ≔ if n = 0 then 0 else down(n − 1)\nimpl proof p(n: ℤ) {\n    assert true\n}\n"),
        f("n: ℤ", "ℤ", "n", public="fn scan(xs: Seq[ℕ], i: ℕ): ℕ\n    failed ⇔ false\nproof p(xs: Seq[ℕ], i: ℕ)\n    post scan(xs, i)↓\n", want="reject",
          more="impl fn scan(xs: Seq[ℕ], i: ℕ): ℕ ≔ if 0 ∉ indices(xs) then i else scan(xs, i + 1)\nimpl proof p(xs: Seq[ℕ], i: ℕ) {\n    assert true\n}\n")]),
    ("05§3", "型全体を定義域に取る写像", [
        f("n: ℤ", "ℤ", "{\n    let m: (Bool → ℤ) ≔ { true ↦ n, false ↦ 2 }\n    m[n > 3] + m[false]\n}", ("4", "ret 6"), ("1", "ret 4")),
        f("n: ℤ", "ℤ", "{\n    let m: (C → ℤ) ≔ { Red ↦ n, Blue ↦ 2 }\n    ∑(k ∈ dom(m)) m[k]\n}", ("4", "ret 6"), types="type C ≔ Red | Blue\n"),
        f("n: ℤ", "ℤ", "{\n    let m: (C → ℤ) ≔ { Red ↦ n }\n    n\n}", types="type C ≔ Red | Blue\n", want="reject"),
        f("n: ℤ", "ℤ", "{\n    let m: (ℕ → ℤ) ≔ { 0 ↦ n }\n    n\n}", want="reject"),
        f("n: ℤ", "ℤ", "{\n    let m: (C ⇀ ℤ) ≔ if n > 0 then { Red ↦ n, Blue ↦ 1 } else ∅\n    g(m)\n}", types="type C ≔ Red | Blue\n", more="fn g(m: (C → ℤ)): ℤ\n    failed ⇔ false\n≔ m[Blue]\n", want="reject")]),
    ("08§3", "帰納法による証明", [
        f("n: ℕ", "ℕ", "if n = 0 then 0 else f(n − 1) + 2", public="proof p(n: ℕ)\n    post f(n) = n × 2\n",
          more="impl proof p(n: ℕ) {\n    if n = 0 then assert f(n) = 0 else p(n − 1)\n}\n"),
        induction(SUM + "proof p(n: ℕ, k: ℕ)\n    pre k ≤ n\n    post sum(k) ≤ sum(n)\n", "    if k < n then p(n − 1, k) else assert k = n\n"),
        induction(SUM + "proof p(n: ℕ)\n    post sum(n) × 2 = n × (n + 2)\n", "    if n > 0 then p(n − 1) else assert sum(0) = 0\n", "reject"),
        induction(FLIPS + "proof p(t: T)\n    post flip(flip(t)) = t\n", BOTH),
        induction(FLIPS + "proof p(t: T)\n    post flip(t) = t\n", BOTH, "reject")]),
    ("08§5", "型のすべての値についての全称と、存在の証人", [
        proof("proof p(n: ℕ)\n    pre ∀k ∈ ℕ. k ≤ n ⇒ k × 2 < 9\n    post ∀k ∈ ℕ. k + 1 ≤ n ⇒ k × 2 < 9\n"),
        proof("proof p(n: ℕ)\n    pre ∀k ∈ ℕ. k ≤ n ⇒ k × 2 < 9\n    post ∀k ∈ ℕ. k ≤ n + 1 ⇒ k × 2 < 9\n", "reject"),
        proof("proof p(n: ℕ)\n    post ∃k ∈ ℕ. k = n + 1\n"),
        proof("proof p(n: ℕ)\n    post ∃k ∈ ℕ. k + 1 = n\n", "reject"),
        proof("proof p(n: ℕ)\n    pre ∃k ∈ ℕ. n = k + k\n    post ∃j ∈ ℕ. j + j = n\n"),
        proof("proof p(n: ℕ)\n    pre ∃k ∈ ℕ. n = k + k\n    post ∃k ∈ ℕ. n + 1 = k + k\n", "reject"),
        proof("proof p(xs: Seq[ℕ], n: ℕ)\n    pre ∃k ∈ indices(xs). xs[k] = n\n    post ∃k ∈ indices(xs ++ [0]). (xs ++ [0])[k] = n\n"),
        proof("proof p(h: fn(x: ℕ): ℕ failed ⇔ false, n: ℕ)\n    pre ∀x ∈ ℕ. h(x)↓\n    post h(n)↓\n"),
        proof("proof p(h: fn(x: ℕ): ℕ failed ⇔ false, n: ℕ)\n    pre ∀x ∈ ℕ. h(x)↓\n    post h(n) ≥ 0\n", "reject")]),
    # 証明で値として使う呼び出しは、正常に値を渡さなければならない。渡さない枝の条件を、消してはならない。
    ("08§3", "証明の中の、失敗や不在のあり得る呼び出し", [
        induction(FALLS + "proof p(n: ℕ)\n    post n > 0\n", "    assert h(n) ≥ 0\n", "reject"),
        induction(FALLS + "proof p(n: ℕ)\n    pre n > 0\n    post h(n) = n\n", "    auto\n"),
        proof(LACKS + "proof p(n: ℕ)\n    post (h(n) or 5) = (if n > 0 then n else 5)\n"),
        proof(LACKS + "proof p(n: ℕ)\n    post (h(n) or 5) = n\n", "reject"),
        induction(LACKS + "proof p(n: ℕ)\n    post n > 0\n", "    assert (h(n) or 5) ≥ 0\n", "reject"),
        induction(LACKS.replace("then n else", "then none else") + "proof p(n: ℕ)\n    post n = 0\n", "    assert (h(n) or 5) = 5\n", "reject")]),
    ("08§5", "書いた列、集合、写像の要素についての量化", [
        f("n: ℕ", "Seq[ℕ]", "[n, n + 1, n + 2]", contract=FAILS + "; post ∀i ∈ indices(result). result[i] = n + i; post ∀i, j ∈ indices(result). i < j ⇒ result[i] < result[j]"),
        f("n: ℕ", "Seq[ℕ]", "[n + 1, n]", contract=FAILS + "; post ∀i ∈ indices(result). result[i] > 0", want="reject"),
        f("n: ℕ", "Seq[ℕ]", "[n, n + 1]", contract=FAILS + "; post ∃i ∈ indices(result). result[i] > n"),
        f("n: ℕ", "Seq[ℕ]", "[n, n + 1]", contract=FAILS + "; post ∃i ∈ indices(result). result[i] > n + 1", want="reject"),
        f("n: ℕ", "Set[ℕ]", "{n + 1, n}", contract=FAILS + "; post ∀x ∈ result. x > 0", want="reject"),
        f("n: ℕ", "ℕ ⇀ ℕ", "{1 ↦ n + 1, 2 ↦ n}", contract=FAILS + "; post ∀k ∈ dom(result). result[k] > 0", want="reject")]),
    ("08§2", "created で、返す個体がどれも新しいと約束する", [
        f("", "Seq[P]", "{\n    let a: P ≔ fresh P\n    let b: P ≔ fresh P\n    [a, b]\n}", types="entity P\n", limit=" !{fresh P}", contract=FAILS + "; post ∀i ∈ indices(result). created(result[i]); post result[0] ≠ result[1]"),
        f("p: P", "Seq[P]", "{\n    let a: P ≔ fresh P\n    [a, p]\n}", types="entity P\n", limit=" !{fresh P}", contract=FAILS + "; post ∀i ∈ indices(result). created(result[i])", want="reject")]),
    # 13 章は、積の展開を必須の判定に含めない。証明では手順が要り、通常の契約では検査を省くのに使ってよい。
    ("08§5", "自動証明の規則の外にある根拠", [
        proof("proof p(x: ℤ)\n    post x × x ≥ 0\n", "reject"),
        induction("proof p(x: ℤ)\n    post x × x ≥ 0\n", "    if x ≥ 0 then assert x × x ≥ 0 else assert x × x ≥ 0\n"),
        f("n: ℤ", "ℤ", "(n + 1) × (n + 1)", ("3", "ret 16"), contract=FAILS + "; post result = n × n + 2 × n + 1; post n × n ≥ 0"),
        proof("proof p(n: ℕ)\n    pre ∃k ∈ ℕ. n = k + k\n    post ∃k ∈ ℕ. n + 2 = k + k\n", "reject")]),
    ("08§5", "つないだ列の等しさ", [
        proof(SEQS + "    post ([1] ++ [x]) ++ [n] = [1, x, n]\n"),
        proof(SEQS + "    post (xs ++ ys) ++ zs = xs ++ (ys ++ zs)\n"),
        proof(SEQS + "    pre xs ++ [x] = ys ++ [n]\n    post xs = ys\n    post x = n\n"),
        proof(SEQS + "    pre xs ++ ys = ys ++ xs\n    post xs = ys\n", "reject"),
        proof(SEQS + "    pre indices(xs) = indices(ys)\n    pre ∀i ∈ indices(xs). xs[i] = ys[i]\n    post xs = ys\n"),
        proof(SEQS + "    pre ∀i ∈ indices(xs). i ∈ indices(ys) ∧ xs[i] = ys[i]\n    post xs = ys\n", "reject"),
        proof(SEQS + "    post [1] ++ [x] = [x, 1]\n", "reject")]),
    ("08§5", "末尾に一つ加えた列の反復", [
        rows("Seq[ℕ]", "[xs[i]] ++ out", "[]", "g(xs ++ [x]) = [x] ++ g(xs)"),
        rows("Seq[ℕ]", "[xs[i]] ++ out", "[]", "g([1, x]) = [x, 1]"),
        rows("Seq[ℕ]", "[xs[i]] ++ out", "[]", "g([1, x]) = [1, x]", "reject"),
        rows("Seq[ℕ]", "out ++ xs[i]", "[]", "g(xs ++ [x]) = g(xs) ++ x", item="Seq[ℕ]"),
        rows("ℕ", "out + xs[i]", "0", "g(xs ++ [x]) = g(xs) + x"),
        rows("ℕ", "out + xs[i]", "0", "g(xs ++ [x]) = g(xs) + x + 1", "reject"),
        rows("Bool", "out ∧ xs[i] > 0", "true", "g(xs ++ [x]) ⇔ g(xs) ∧ x > 0"),
        rows("Bool", "out ∧ xs[i] > 0", "true", "g(xs ++ [x]) ⇔ g(xs) ∧ x > 1", "reject")]),
    ("08§4", "ほかのモジュールの証明を使う", [
        ({"m.spec.wh": "use k\n\nproof p(n: ℤ)\n    pre n > 1\n    post k.g(n) > 2\n", "m.wh": "use k\n\nimpl proof p(n: ℤ) {\n    k.q(n)\n}\n", "k.spec.wh": f"fn g(n: ℤ): ℤ\n    {FAILS}\n\nproof q(n: ℤ)\n    post g(n)↓\n    post g(n) = n + 1\n",
          "k.wh": "impl fn g(n: ℤ): ℤ ≔ n + 1\n\nimpl proof q(n: ℤ) {\n    assert n = n\n}\n"}, (), "accept")]),
    ("08§4", "関数を受け取る証明を使う", [
        ({**ENDING, "m.wh": ENDED + "impl proof ends(n: ℕ) {\n    auto\n}\n"}, (), "accept"),
        ({**ENDING, "m.wh": ENDED + "impl proof ends(n: ℕ) {\n    k.apEnds(n, x ↦ x + 1)\n}\n"}, (), "accept"),
        ({**ENDING, "m.wh": "use k\n\nfn next(x: ℕ): ℕ\n≔ x + 1\n\nimpl fn g(n: ℕ): ℕ\n≔ k.ap(n, next)\n\nimpl proof ends(n: ℕ) {\n    k.apEnds(n, next)\n}\n"}, (), "accept"),
        ({**ENDING, "m.wh": "use k\n\nfn next(x: ℕ): ℕ\n≔ next(x + 1)\n\nimpl fn g(n: ℕ): ℕ\n≔ k.ap(n, next)\n\nimpl proof ends(n: ℕ) {\n    auto\n}\n"}, (), "reject")]),
    ("08§4", "by で証明を渡す", [
        f("n: ℤ", "ℤ", "need(n) by p(n)", ("2", "ret 2"), more="fn need(n: ℤ): ℤ\n    pre n × n ≥ 0\n    failed ⇔ false\n≔ n\nproof p(n: ℤ)\n    post n × n ≥ 0\n{\n    if n ≥ 0 then assert n × n ≥ 0 else assert n × n ≥ 0\n}\n"),
        f("n: ℤ", "ℤ", "need(n) by (a, b) ↦ p(a + b)", ("2", "ret 2"), more="fn need(n: ℤ): ℤ\n    pre ∀a, b ∈ ℤ. (a + b) × (a + b) ≥ 0\n    failed ⇔ false\n≔ n\nproof p(n: ℤ)\n    post n × n ≥ 0\n{\n    if n ≥ 0 then assert n × n ≥ 0 else assert n × n ≥ 0\n}\n")]),
    ("08§5", "関数の trace", [
        ({"m.spec.wh": "fn each[A, B, E](\n    xs: Seq[A],\n    f: fn(A): B !E\n        failed ⇔ false\n): Seq[B] !E\n    failed ⇔ false\n    trace result = [ f!(xs[i]) | i ∈ indices(xs) ]\n",
          "m.wh": "impl fn each[A, B, E](\n    xs: Seq[A],\n    f: fn(A): B !E\n        failed ⇔ false\n): Seq[B] !E {\n    if 0 ∉ indices(xs) then []\n    else\n        let b: B ≔ f!(xs[0])\n        let rest: Seq[B] ≔ each!([ xs[i] | i ∈ indices(xs) ∧ i > 0 ], f)\n        [b] ++ rest\n}\n"}, (), "accept")]),

    # 09 作用、エフェクト、取引
    ("09§2", "実体の受け渡しと操作", [
        files(**OUTSIDE, main_entry="on sys\n\nimpl fn main(io: port.Io; n: ℤ): ℤ !{io!get, io!put} {\n    let a: ℤ ≔ io!get(n)\n    io!put(a)\n}\n")]),
    ("09§3", "許可の上限の検査", [
        files("reject", **OUTSIDE, main_entry="on sys\nuse m\n\nimpl fn main(io: port.Io; n: ℤ): ℤ !{io!get, io!put} {\n    m.f!(io; n)\n}\n",
              m_spec="on sys\n\nfn f(io: port.Io; n: ℤ): ℤ !{io!get}\n", m="on sys\n\nimpl fn f(io: port.Io; n: ℤ): ℤ !{io!get} {\n    io!put(n)\n}\n")]),
    ("09§2", "作用を伴う or、if let、fail { … }", [
        files(port_effect="effect Io\n\nfn Io!get(n: ℤ): ℤ or none\n", sys_platform="use port\n\nentry fn main(io: port.Io; n: ℤ): ℤ !{io!get}\n",
              main_entry="on sys\n\nimpl fn main(io: port.Io; n: ℤ): ℤ !{io!get} {\n    io!get(n) or 0\n}\n"),
        files(port_effect="effect Io\n\nfn Io!get(n: ℤ): ℤ or none\n", sys_platform="use port\n\nentry fn main(io: port.Io; n: ℤ): ℤ !{io!get}\n",
              main_entry="on sys\n\nimpl fn main(io: port.Io; n: ℤ): ℤ !{io!get} {\n    if let x: ℤ ≔ io!get(n) then x else 0\n}\n"),
        files(port_effect="effect Io\n\nfn Io!get(n: ℤ): ℤ\n", sys_platform="use port\n\nentry fn main(io: port.Io; n: ℤ): ℤ !{io!get}\n",
              main_entry="on sys\n\nimpl fn main(io: port.Io; n: ℤ): ℤ !{io!get} {\n    io!get(n) fail { x ↦ 0 }\n}\n".replace("x ↦", "_ ↦"))]),
    ("09§3", "個体の生成 fresh", [
        ({"m.spec.wh": f"entity P\n\nfn f(): Seq[P] !{{fresh P}}\n    {FAILS}\n", "m.wh": "impl fn f(): Seq[P] !{fresh P} {\n    let a: P ≔ fresh P\n    let b: P ≔ fresh P\n    [a, b]\n}\n"}, (), "accept"),
        ({"m.spec.wh": "entity P\n\nfn f(): P !{fresh P}\n    post created(result)\n", "m.wh": "impl fn f(): P !{fresh P} { fresh P }\n"}, (), "accept")]),
    ("09§3", "作用変数 !E", [
        ({"m.spec.wh": f"fn f[E](n: ℤ, h: fn(ℤ): ℤ !E\n    {FAILS}\n): ℤ !E\n    {FAILS}\n", "m.wh": f"impl fn f[E](n: ℤ, h: fn(ℤ): ℤ !E\n    {FAILS}\n): ℤ !E {{\n    h!(n)\n}}\n"}, (), "accept")]),
    ("09§3", "実体を受け取る関数値", [
        files(**OUTSIDE, main_entry="on sys\nuse m\n\nimpl fn main(io: port.Io; n: ℤ): ℤ !{io!get, io!put} {\n    m.twice!(io; n, m.f)\n}\n",
              m_spec="on sys\n\nfn f(io: port.Io; n: ℤ): ℤ !{io!get}\nfn twice(io: port.Io; n: ℤ, h: fn(j: port.Io; k: ℤ): ℤ !{j!get}): ℤ !{io!get}\n",
              m="on sys\n\nimpl fn f(io: port.Io; n: ℤ): ℤ !{io!get} {\n    io!get(n)\n}\nimpl fn twice(io: port.Io; n: ℤ, h: fn(j: port.Io; k: ℤ): ℤ !{j!get}): ℤ !{io!get} {\n    let a: ℤ ≔ h!(io; n)\n    h!(io; a)\n}\n")]),
    ("09§3", "列、写像、項目、選ぶ式から取り出した、作用のある関数を呼ぶ", [
        performing(f"hs: Seq[{TURN}]", "if 0 ∈ indices(hs) then hs[0]!(io; n) else n", "[m.one, m.two]"),
        performing(f"hs: ℤ ⇀ ({TURN})", "if n ∈ dom(hs) then hs[n]!(io; n) else n", "{0 ↦ m.one}"),
        performing("r: R", "r.h!(io; n)", "m.R { h ≔ m.one }", types=f"record R {{\n    h: {TURN}\n}}\n"),
        performing("b: Bool", "(if b then one else two)!(io; n)", "n > 0"),
        performing("b: P", "(match b {\n    A(k) ↦ if k > n then one else two\n    B ↦ two\n})!(io; n)", "m.A(n)", types="type P ≔ A(ℤ) | B\n"),
        performing(f"hs: Seq[{TURN}]", "if 0 ∈ indices(hs) then hs[0]!(io; n) else n", "[m.one]", limit="", want="reject"),
        performing(f"hs: ℤ ⇀ ({TURN})", "if n ∈ dom(hs) then hs[n]!(io; n) else n", "{0 ↦ m.one}", limit="", want="reject"),
        performing("r: R", "r.h!(io; n)", "m.R { h ≔ m.one }", limit=" !{io!put}", want="reject", types=f"record R {{\n    h: {TURN}\n}}\n"),
        performing("b: Bool", "(if b then one else two)!(io; n)", "n > 0", limit="", want="reject"),
        # 関数型の上限に書けるのは、その関数型が受け取る実体の操作だけ。
        performing("h: fn(k: ℤ): ℤ !{io!get}", "h!(n)", "k ↦ k", want="reject")]),
    ("09§4", "外部状態の契約 before、after", [
        files(port_effect="effect Io {\n    total: ℕ\n}\n\nfn Io!add(n: ℕ): ℕ\n    failed ⇔ false\n    post after.total = before.total + n\n",
              sys_platform="use port\n\nentry fn main(io: port.Io; n: ℕ): ℕ !{io!add}\n", main_entry="on sys\n\nimpl fn main(io: port.Io; n: ℕ): ℕ !{io!add} {\n    io!add(n)\n}\n")]),
    ("09§3", "取引を始める関数を値として渡す", [
        files(ledger_tx=LEDGER, bank_platform="use ledger\n\nentry fn main(db: ledger.Ledger; n: ℕ): ℕ !{tx(db!add)}\n",
              main_entry="on bank\nuse m\n\nimpl fn main(db: ledger.Ledger; n: ℕ): ℕ !{tx(db!add)} {\n    m.ap!(db; m.one, n)\n}\n",
              m_spec="on bank\n\nfn one(d: ledger.Ledger; n: ℕ): ℕ !{tx(d!add)}\nfn ap(d: ledger.Ledger; g: fn(e: ledger.Ledger; x: ℕ): ℕ !{tx(e!add)}, n: ℕ): ℕ !{tx(d!add)}\n",
              m="on bank\n\nimpl fn ap(d: ledger.Ledger; g: fn(e: ledger.Ledger; x: ℕ): ℕ !{tx(e!add)}, n: ℕ): ℕ !{tx(d!add)} ≔ g!(d; n)\nimpl fn one(d: ledger.Ledger; n: ℕ): ℕ !{tx(d!add)}\n{\n    tx d as s { s!add(n) }\n}\n")]),
    ("09§5", "取引 tx", [
        files(ledger_tx=LEDGER, bank_platform="use ledger\n\nentry fn main(db: ledger.Ledger; n: ℕ): ℕ !{tx(db!add)}\n",
              main_entry="on bank\n\nimpl fn main(db: ledger.Ledger; n: ℕ): ℕ !{tx(db!add)} {\n    tx db as s { s!add(n) }\n}\n"),
        # 状態に、条件のある型を書く。
        files(ledger_tx=LEDGER.replace("    total: ℕ\n", "    total: { n ∈ ℤ | n ≥ 0 }\n"),
              bank_platform="use ledger\n\nentry fn main(db: ledger.Ledger; n: ℕ): ℕ !{tx(db!add)}\n",
              main_entry="on bank\n\nimpl fn main(db: ledger.Ledger; n: ℕ): ℕ !{tx(db!add)} {\n    tx db as s { s!add(n) }\n}\n"),
        files(ledger_tx=LEDGER, bank_platform="use ledger\n\nentry fn main(db: ledger.Ledger; n: ℕ): ℕ !{tx(db!add)}\n",
              main_entry="on bank\nuse moves\n\nimpl fn main(db: ledger.Ledger; n: ℕ): ℕ !{tx(db!add)} {\n    tx db as s { moves.twice!(s; n) }\n}\n",
              moves_spec="on bank\n\nfn twice(s: tx ledger.Ledger; n: ℕ): ℕ !{s!add}\n    post ¬failed\n    post after.s.total = before.s.total + n + n\n",
              moves="on bank\n\nimpl fn twice(s: tx ledger.Ledger; n: ℕ): ℕ !{s!add} {\n    let _: ℕ ≔ s!add(n)\n    s!add(n)\n}\n"),
        # 枝の中の取引から、失敗し得る関数を呼ぶ。
        files(ledger_tx=LEDGER, bank_platform="use ledger\n\nentry fn main(db: ledger.Ledger; n: ℕ): ℕ !{tx(db!add)}\n    may fail\n",
              main_entry="on bank\n\nimpl fn main(db: ledger.Ledger; n: ℕ): ℕ !{tx(db!add)} {\n    fn small(k: ℕ): ℕ\n        may fail\n    ≔ if k > 100 then fail k else k\n    fn more(k: ℕ): ℕ\n        may fail\n    {\n        let x: ℕ ≔ small(k)\n        x + 1\n    }\n    if n > 3 then\n        tx db as s { \n            let k: ℕ ≔ more(n)\n            s!add(k)\n        }\n    else 0\n}\n"),
        files("reject", ledger_tx=LEDGER, bank_platform="use ledger\n\nentry fn main(db: ledger.Ledger; n: ℕ): ℕ !{tx(db!add)}\n",
              main_entry="on bank\n\nimpl fn main(db: ledger.Ledger; n: ℕ): ℕ !{tx(db!add)} {\n    db!add(n)\n}\n")]),
    ("08§1", "契約の中の、値がないことのある呼び出し", [
        ({'m.spec.wh': 'fn g(n: ℤ): ℤ or none\n    failed ⇔ false\nfn f(n: ℤ): ℤ\n    post result = (g(n) or 0)\n    failed ⇔ false\n', 'm.wh': 'impl fn g(n: ℤ): ℤ or none {\n    if n > 2 then n else none\n}\nimpl fn f(n: ℤ): ℤ ≔ g(n) or 0\n'}, (('3', 'ret 3'), ('-3', 'ret 0')), 'accept'),
        ({'m.spec.wh': 'fn g(n: ℤ): ℤ or none\n    failed ⇔ false\nfn f(n: ℤ): ℤ\n    post result = (g(n) or 1)\n    failed ⇔ false\n', 'm.wh': 'impl fn g(n: ℤ): ℤ or none {\n    if n > 2 then n else none\n}\nimpl fn f(n: ℤ): ℤ ≔ n\n'}, (('3', 'ret 3'), ('-3', 'violation post')), 'accept'),
        ({'m.spec.wh': 'fn g(n: ℤ): ℤ or none\n    failed ⇔ false\nfn f(n: ℤ): ℤ\n    post if let y: ℤ ≔ g(n) then result = y + 1 else result = 0\n    failed ⇔ false\n', 'm.wh': 'impl fn g(n: ℤ): ℤ or none {\n    if n > 2 then n else none\n}\nimpl fn f(n: ℤ): ℤ ≔ if let y: ℤ ≔ g(n) then y + 1 else 0\n'}, (('3', 'ret 4'), ('-3', 'ret 0')), 'accept'),
        ({'m.spec.wh': 'fn g(n: ℤ): ℤ or none\n    failed ⇔ false\nfn f(n: ℤ): ℤ\n    pre (g(n) or 0) > 3\n    post result > 3\n    failed ⇔ false\n', 'm.wh': 'impl fn g(n: ℤ): ℤ or none {\n    if n > 2 then n else none\n}\nimpl fn f(n: ℤ): ℤ ≔ g(n) or 0\n'}, (('5', 'ret 5'),), 'accept'),
        ({'m.spec.wh': 'fn g(n: ℤ): ℤ or none\n    failed ⇔ false\nfn f(n: ℤ): ℤ or none\n    post result = (g(n) or 0)\n    defined ⇔ (g(n) or 0) > 0\n    failed ⇔ false\n', 'm.wh': 'impl fn g(n: ℤ): ℤ or none {\n    if n > 2 then n else none\n}\nimpl fn f(n: ℤ): ℤ or none {\n    let y: ℤ ≔ g(n)?\n    y\n}\n'}, (('5', 'ret 5'), ('1', 'ret none')), 'accept'),
        ({'m.spec.wh': 'fn g(n: ℤ): ℤ or none\n    failed ⇔ false\nproof p(n: ℕ)\n    pre n > 3\n    post (g(n) or 0) = n\n', 'm.wh': 'impl fn g(n: ℤ): ℤ or none {\n    if n > 2 then n else none\n}\nimpl proof p(n: ℕ) {\n    assert true\n}\n'}, (), 'accept'),
        ({'m.spec.wh': 'fn g(n: ℤ): ℤ or none\n    failed ⇔ false\nproof p(n: ℤ)\n    pre n < 2\n    post (g(n) or 7) = 7\n', 'm.wh': 'impl fn g(n: ℤ): ℤ or none {\n    if n > 2 then n else none\n}\nimpl proof p(n: ℤ) {\n    assert true\n}\n'}, (), 'accept'),
        ({'m.spec.wh': 'fn g(n: ℤ): ℤ or none\n    failed ⇔ false\nproof p(n: ℤ)\n    pre n < 2\n    post (g(n) or 7) = 8\n', 'm.wh': 'impl fn g(n: ℤ): ℤ or none {\n    if n > 2 then n else none\n}\nimpl proof p(n: ℤ) {\n    assert true\n}\n'}, (), 'reject'),
        ({'m.spec.wh': 'fn f(n: ℤ): ℤ\n    failed ⇔ false\n', 'm.wh': 'impl fn f(n: ℤ): ℤ ≔ ap(x ↦ if x > 0 then x else none, n)\nfn ap(k: fn(x: ℤ): ℤ or none\n    failed ⇔ false, n: ℤ): ℤ\n    pre k(n)↓\n    post result = (k(n) or 9)\n    failed ⇔ false\n≔ k(n) or 9\n'}, (('5', 'ret 5'), ('-1', 'ret 9')), 'accept'),
        ({'m.spec.wh': 'fn f(n: ℕ): ℤ\n    failed ⇔ false\n', 'm.wh': 'impl fn f(n: ℕ): ℤ ≔ nd(n)\nfn g(n: ℕ): ℕ or none\n    failed ⇔ false\n≔ if n > 1 then n else none\nfn nd(n: ℕ): ℤ\n    pre (g(n) or 2) > 1\n    failed ⇔ false\n≔ n\n'}, (('3', 'ret 3'), ('0', 'ret 0')), 'accept')]),
    ("08§3", "契約の中の、異常終了しないと示せる呼び出し", [
        ({'m.spec.wh': 'fn h(n: ℤ): ℤ\n    failed ⇔ n < 0\nfn f(n: ℕ): ℤ\n    post result = h(n)\n    failed ⇔ false\n', 'm.wh': 'impl fn h(n: ℤ): ℤ {\n    if n < 0 then fail n else n\n}\nimpl fn f(n: ℕ): ℤ ≔ n\n'}, (('3', 'ret 3'),), 'accept'),
        ({'m.spec.wh': 'fn h(n: ℤ): ℤ\n    failed ⇔ n < 0\nfn f(n: ℤ): ℤ\n    post result = h(n)\n    failed ⇔ false\n', 'm.wh': 'impl fn h(n: ℤ): ℤ {\n    if n < 0 then fail n else n\n}\nimpl fn f(n: ℤ): ℤ ≔ n\n'}, (), 'reject')]),
    ("03§2", "契約に書いた匿名関数の中の failed と defined", [
        ({'m.spec.wh': 'fn f(n: ℤ): ℤ\n    may fail\n    post ap(x ↦ failed ∧ x = n, n) ⇔ n < 0\nfn ap(k: fn(x: ℤ): Bool\n    failed ⇔ false, n: ℤ): Bool\n    pre k(n)↓\n    failed ⇔ false\n    post result = k(n)\n', 'm.wh': 'impl fn f(n: ℤ): ℤ {\n    if n < 0 then fail n else n\n}\nimpl fn ap(k: fn(x: ℤ): Bool\n    failed ⇔ false, n: ℤ): Bool ≔ k(n)\n'}, (('-3', 'fail -3'), ('3', 'ret 3')), 'accept'),
        ({'m.spec.wh': 'fn f(n: ℤ): ℤ or none\n    failed ⇔ false\n    post ap(x ↦ defined ∧ x = n, n) ⇔ n > 0\nfn ap(k: fn(x: ℤ): Bool\n    failed ⇔ false, n: ℤ): Bool\n    pre k(n)↓\n    failed ⇔ false\n    post result = k(n)\n', 'm.wh': 'impl fn f(n: ℤ): ℤ or none {\n    if n > 0 then n else none\n}\nimpl fn ap(k: fn(x: ℤ): Bool\n    failed ⇔ false, n: ℤ): Bool ≔ k(n)\n'}, (('-3', 'ret none'), ('3', 'ret 3')), 'accept'),
        ({'m.spec.wh': 'fn f(n: ℤ): ℤ\n    may fail\n    post ∀x ∈ {n}. failed ⇔ x < 0\n', 'm.wh': 'impl fn f(n: ℤ): ℤ {\n    if n < 0 then fail n else n\n}\n'}, (('-3', 'fail -3'), ('3', 'ret 3')), 'accept')]),
    ("02§3", "選んだ関数の呼び出し", [
        ({'m.spec.wh': 'fn f(n: ℤ): ℤ\n    failed ⇔ false\n', 'm.wh': 'impl fn f(n: ℤ): ℤ ≔ (if n > 0 then up else down)(n)\nfn up(n: ℤ): ℤ\n    failed ⇔ false\n≔ n + 1\nfn down(n: ℤ): ℤ\n    failed ⇔ false\n≔ n − 1\n'}, (('3', 'ret 4'), ('-3', 'ret -4')), 'accept'),
        ({'m.spec.wh': 'fn f(n: ℤ): ℤ\n    failed ⇔ false\n', 'm.wh': 'type K ≔ A | B(ℤ)\nimpl fn f(n: ℤ): ℤ {\n    let k: K ≔ if n > 2 then B(n + 1) else A\n    (match k {\n        A ↦ up\n        B(n) ↦ if n > 5 then up else down\n    })(n)\n}\nfn up(n: ℤ): ℤ\n    failed ⇔ false\n≔ n + 1\nfn down(n: ℤ): ℤ\n    failed ⇔ false\n≔ n − 1\n'}, (('3', 'ret 2'), ('1', 'ret 2'), ('7', 'ret 8')), 'accept')]),
    ("05§3", "値の中に入れた関数", [
        ({'m.spec.wh': 'fn f(n: ℤ): ℤ\n    failed ⇔ false\n', 'm.wh': 'impl fn f(n: ℤ): ℤ {\n    let ks: Seq[fn(x: ℤ): ℤ\n        failed ⇔ false] ≔ [x ↦ x + n, x ↦ x − n]\n    ks[0](1) + ks[1](5)\n}\n'}, (('3', 'ret 6'),), 'accept'),
        ({'m.spec.wh': 'fn f(n: ℤ): ℤ\n    failed ⇔ false\n', 'm.wh': 'impl fn f(n: ℤ): ℤ {\n    let (a: ℤ, k: fn(x: ℤ): ℤ\n        failed ⇔ false) ≔ (n, x ↦ x − 1)\n    k(a)\n}\n'}, (('3', 'ret 2'),), 'accept'),
        ({'m.spec.wh': 'fn f(n: ℤ): ℤ\n    failed ⇔ false\n', 'm.wh': 'impl fn f(n: ℤ): ℤ {\n    let ks: ℤ ⇀ (fn(x: ℤ): ℤ\n        failed ⇔ false) ≔ {1 ↦ (x ↦ x + n), 2 ↦ (x ↦ x − n)}\n    ks[1](1) + ks[2](5)\n}\n'}, (('3', 'ret 6'),), 'accept'),
        ({'m.spec.wh': 'fn f(n: ℤ): ℤ\n    failed ⇔ false\n', 'm.wh': 'type K ≔ A | B(fn(x: ℤ): ℤ\n    failed ⇔ false)\nimpl fn f(n: ℤ): ℤ {\n    let k: K ≔ if n > 2 then B(x ↦ x + n) else A\n    match k {\n        A ↦ 0\n        B(g) ↦ g(n)\n    }\n}\n'}, (('3', 'ret 6'), ('1', 'ret 0')), 'accept'),
        ({'m.spec.wh': 'fn f(n: ℤ): ℤ\n    failed ⇔ false\n', 'm.wh': 'type K[T] ≔ A | B(T)\nimpl fn f(n: ℤ): ℤ {\n    let k: K[fn(x: ℤ): ℤ\n    failed ⇔ false] ≔ if n > 2 then B(x ↦ x + n) else A\n    match k {\n        A ↦ 0\n        B(g) ↦ g(n)\n    }\n}\n'}, (('3', 'ret 6'), ('1', 'ret 0')), 'accept'),
        ({'m.spec.wh': 'fn f(n: ℤ): ℤ\n    failed ⇔ false\n', 'm.wh': 'record R[T] {\n    v: T\n    n: ℤ\n}\nimpl fn f(n: ℤ): ℤ {\n    let r: R[fn(x: ℤ): ℤ\n        failed ⇔ false] ≔ R { v ≔ x ↦ x + n, n ≔ 2 }\n    r.v(r.n)\n}\n'}, (('3', 'ret 5'),), 'accept'),
        ({'m.spec.wh': 'fn f(n: ℤ): ℤ\n    failed ⇔ false\n', 'm.wh': 'impl fn f(n: ℤ): ℤ ≔ all([x ↦ x + 1, up, x ↦ x × n], n)\nfn up(n: ℤ): ℤ\n    failed ⇔ false\n≔ n + 1\nfn all(gs: Seq[fn(x: ℤ): ℤ\n    failed ⇔ false], n: ℤ): ℤ\n    failed ⇔ false\n≔ foldl(gs, n, (a, g) ↦ g(a))\nfn foldl[A, B](xs: Seq[A], z: B, k: fn(x: B, y: A): B\n    failed ⇔ false): B\n    failed ⇔ false\n≔ fold2(xs, 0, z, k)\nfn fold2[A, B](xs: Seq[A], i: ℕ, z: B, k: fn(x: B, y: A): B\n    failed ⇔ false): B\n    failed ⇔ false\n≔ if i ∈ indices(xs) then fold2(xs, i + 1, k(z, xs[i]), k) else z\n'}, (('3', 'ret 15'),), 'accept'),
        ({'m.spec.wh': 'fn f(n: ℤ): ℤ\n    failed ⇔ false\n', 'm.wh': 'impl fn f(n: ℤ): ℤ {\n    let (a: ℤ, g: fn(x: ℤ): ℤ\n    failed ⇔ false) ≔ if n > 0 then (1, x ↦ x + n) else (2, x ↦ x − n)\n    g(a)\n}\n'}, (('3', 'ret 4'), ('-3', 'ret 5')), 'accept'),
        ({'m.spec.wh': 'fn f(n: ℤ): ℤ\n    failed ⇔ false\n', 'm.wh': 'impl fn f(n: ℤ): ℤ {\n    let (a: ℤ, g: fn(x: ℤ): ℤ\n    failed ⇔ false) ≔ mk(n)\n    g(a)\n}\nfn mk(n: ℤ): (ℤ, fn(x: ℤ): ℤ\n    failed ⇔ false)\n    failed ⇔ false\n≔ (n, x ↦ x + n)\n'}, (('3', 'ret 6'), ('-3', 'ret -6')), 'accept'),
        ({'m.spec.wh': 'fn f(n: ℤ): ℤ\n    failed ⇔ false\n', 'm.wh': 'record P {\n    k: fn(x: ℤ): ℤ\n        failed ⇔ false\n    ks: Seq[fn(x: ℤ): ℤ\n        failed ⇔ false]\n    ms: ℤ ⇀ (fn(x: ℤ): ℤ\n        failed ⇔ false)\n}\nimpl fn f(n: ℤ): ℤ {\n    let p: P ≔ P { k ≔ x ↦ x + 1, ks ≔ [x ↦ x + 2, x ↦ x + 3], ms ≔ {1 ↦ (x ↦ x)} }\n    let q: P ≔ p with { k ≔ x ↦ x × n, ks[1] ≔ x ↦ x − n, ms[1] ≔ x ↦ x + 100 }\n    q.k(2) + q.ks[0](0) + q.ks[1](0) + q.ms[1](5)\n}\n'}, (('3', 'ret 110'),), 'accept'),
        ({'m.spec.wh': 'fn f(n: ℤ): ℤ\n    failed ⇔ false\n', 'm.wh': 'impl fn f(n: ℤ): ℤ {\n    let ks: Seq[fn(x: ℤ): ℤ\n        failed ⇔ false] ≔ [x ↦ x + 1] ++ [x ↦ x + 2]\n    ks[0](1) + ks[1](n)\n}\n'}, (('3', 'ret 7'),), 'accept'),
        ({'m.spec.wh': 'fn f(n: ℤ): ℤ\n    failed ⇔ false\n', 'm.wh': 'impl fn f(n: ℤ): ℤ {\n    let ks: Seq[fn(x: ℤ): ℤ\n        failed ⇔ false] ≔ [x ↦ x + i | i ∈ indices([1, 2, 3])]\n    ks[0](1) + ks[2](n)\n}\n'}, (('3', 'ret 6'),), 'accept'),
        ({'m.spec.wh': 'fn f(n: ℕ): ℤ\n    failed ⇔ false\n', 'm.wh': 'impl fn f(n: ℕ): ℤ {\n    let ks: Seq[fn(x: ℤ): ℤ or none\n        failed ⇔ false] ≔ [x ↦ none, x ↦ x]\n    (ks[0](1) or 4) + (ks[1](1) or 5)\n}\n'}, (('3', 'ret 5'),), 'accept')]),
    ("05§3", "その場で作った関数の集まりを、返す、渡す、項目に入れる", [
        ({'m.spec.wh': 'fn f(n: ℕ): ℕ\n    failed ⇔ false\n', 'm.wh': 'impl fn f(n: ℕ): ℕ ≔ if n ∈ indices(mk(n)) then mk(n)[n](10) else at(1, [x ↦ x × i | i ∈ indices([1, 2, 3])]) + at(0, mk(n) ++ [x ↦ x])\nfn mk(n: ℕ): Seq[fn(x: ℕ): ℕ] ≔ [if i = 1 then x ↦ 7 else x ↦ x + i + n | i ∈ indices([1, 2, 3])]\nfn at(i: ℕ, gs: Seq[fn(x: ℕ): ℕ]): ℕ ≔ if i ∈ indices(gs) then gs[i](5) else 0\n'}, (('0', 'ret 10'), ('1', 'ret 7'), ('2', 'ret 14'), ('3', 'ret 13')), 'accept'),
        ({'m.spec.wh': 'fn f(n: ℕ): ℕ\n    failed ⇔ false\n', 'm.wh': 'record R {\n    keys: Set[ℕ]\n    at: keys → (fn(x: ℕ): ℕ)\n    gs: Seq[fn(x: ℕ): ℕ]\n}\nimpl fn f(n: ℕ): ℕ\n{\n    let r: R ≔ mk({1, 2, n})\n    if 0 ∈ indices(r.gs) then r.at[n](10) + r.gs[0](1) else 0\n}\nfn mk(s: Set[ℕ]): R ≔ R { keys ≔ s, at ≔ { k ↦ (x ↦ x + k) | k ∈ s }, gs ≔ [x ↦ x + i + 100 | i ∈ indices([1])] }\n'}, (('3', 'ret 114'), ('1', 'ret 112')), 'accept'),
        ({'m.spec.wh': 'fn f(n: ℕ): ℕ\n    failed ⇔ false\n', 'm.wh': 'type O[T] ≔ N | S(T)\nfn mk(n: ℕ): Seq[O[(fn(x: ℕ): ℕ\n    post result ≥ x)]] ≔ [S(if n = 0 then x ↦ x else x ↦ x + n), N]\nimpl fn f(n: ℕ): ℕ ≔ if 0 ∈ indices(mk(n)) then (match mk(n)[0] {\n    N ↦ 0\n    S(g) ↦ g(5)\n}) else 1\n'}, (('0', 'ret 5'), ('3', 'ret 8')), 'accept'),
        ({'m.spec.wh': 'fn f(n: ℕ): ℕ\n    failed ⇔ false\n', 'm.wh': 'type O[T] ≔ N | S(T)\nfn mk(n: ℕ): Seq[O[(fn(x: ℕ): ℕ\n    post result > x)]] ≔ [S(if n = 0 then x ↦ x else x ↦ x + n), N]\nimpl fn f(n: ℕ): ℕ ≔ if 0 ∈ indices(mk(n)) then 0 else 1\n'}, (), 'reject')]),
    ("03§2", "別の契約の型で受け取る関数の値", [
        ({'m.spec.wh': 'fn f(n: ℤ): ℤ\n    failed ⇔ false\n', 'm.wh': 'impl fn f(n: ℤ): ℤ {\n    let k: fn(x: ℤ): ℤ ≔ x ↦ x + n\n    ap(k, 1) + ap(k, 2)\n}\nfn ap(k: fn(x: ℤ): ℤ\n    failed ⇔ false, n: ℤ): ℤ\n    failed ⇔ false\n≔ k(n)\n'}, (('3', 'ret 9'),), 'accept'),
        ({'m.spec.wh': 'fn f(n: ℤ): ℤ\n    failed ⇔ false\n', 'm.wh': 'impl fn f(n: ℤ): ℤ {\n    let k: fn(x: ℤ): ℤ\n        failed ⇔ false ≔ x ↦ x × x\n    ap(k, 1) + ap(k, 2)\n}\nfn ap(k: fn(x: ℤ): ℤ\n    failed ⇔ false\n    post result × result ≥ x, n: ℤ): ℤ\n    failed ⇔ false\n≔ k(n)\n'}, (('3', 'ret 5'),), 'accept'),
        ({'m.spec.wh': 'fn f(n: ℤ): ℤ\n', 'm.wh': 'impl fn f(n: ℤ): ℤ {\n    let gs: Seq[fn(x: ℤ): ℤ\n    failed ⇔ false] ≔ [x ↦ x + n]\n    let hs: Seq[fn(x: ℤ): ℤ] ≔ gs\n    let y: ℤ ≔ hs[0](2)\n    y\n}\n'}, (('3', 'ret 5'),), 'accept'),
        ({'m.spec.wh': 'fn f(n: ℤ): ℤ\n    failed ⇔ false\n', 'm.wh': 'impl fn f(n: ℤ): ℤ ≔ us(g ↦ g(n) + g(1))\nfn us(k: fn(g: fn(x: ℤ): ℤ\n    failed ⇔ false): ℤ\n    failed ⇔ false): ℤ\n    failed ⇔ false\n≔ k(x ↦ x × 2)\n'}, (('3', 'ret 8'),), 'accept'),
        ({'m.spec.wh': 'fn f(n: ℤ): ℤ\n    failed ⇔ false\n', 'm.wh': 'impl fn f(n: ℤ): ℤ ≔ us(g ↦ g(n) or 7)\nfn us(k: fn(g: fn(x: ℤ): ℤ or none\n    failed ⇔ false): ℤ\n    failed ⇔ false): ℤ\n    failed ⇔ false\n≔ k(x ↦ if x > 0 then x else none)\n'}, (('3', 'ret 3'), ('-3', 'ret 7')), 'accept')]),
    ("08§4", "関数の値の呼び出しに付ける by", [
        ({'m.spec.wh': 'fn f(n: ℕ): ℤ\n    failed ⇔ false\n', 'm.wh': 'impl fn f(n: ℕ): ℤ ≔ ap(n, x ↦ x)\nproof sq(n: ℕ)\n    post n × 2 ≥ n\n{\n    assert true\n}\nfn ap(n: ℕ, k: fn(x: ℤ): ℤ\n    pre x × 2 ≥ x\n    failed ⇔ false): ℤ\n    failed ⇔ false\n≔ k(n) by sq(n)\n'}, (('3', 'ret 3'),), 'accept'),
        ({'m.spec.wh': 'fn f(n: ℕ): ℤ\n    failed ⇔ false\n', 'm.wh': 'impl fn f(n: ℕ): ℤ ≔ ap(n, x ↦ x)\nproof sq(n: ℕ)\n    post n × 2 ≥ n\n{\n    assert true\n}\nfn ap(n: ℕ, k: fn(x: ℤ): ℤ\n    pre ∀a ∈ {1, 2}. a × 2 ≥ a\n    failed ⇔ false): ℤ\n    failed ⇔ false\n≔ k(n) by a ↦ sq(a)\n'}, (('3', 'ret 3'),), 'accept'),
        ({'m.spec.wh': 'type T ≔ A | B(ℕ)\nfn f(n: ℕ): ℤ\n    failed ⇔ false\n', 'm.wh': 'impl fn f(n: ℕ): ℤ ≔ nd(B(n)) by sq(B(n))\nproof sq(t: T)\n    post match t {\n        A ↦ true\n        B(k) ↦ k ≥ 0\n    }\n{\n    match t {\n        A ↦ assert true\n        B(k) ↦ assert k ≥ 0\n    }\n}\nfn nd(u: T): ℤ\n    pre match u {\n        A ↦ true\n        B(j) ↦ j ≥ 0\n    }\n    failed ⇔ false\n≔ 1\n'}, (('3', 'ret 1'),), 'accept'),
        ({'m.spec.wh': 'type T ≔ A | B(ℕ)\nfn f(n: ℕ): ℤ\n    failed ⇔ false\n', 'm.wh': 'impl fn f(n: ℕ): ℤ ≔ nd(B(n)) by sq(B(n))\nproof sq(t: T)\n    post match t {\n        A ↦ true\n        B(k) ↦ k ≥ 0\n    }\n{\n    match t {\n        A ↦ assert true\n        B(k) ↦ assert k ≥ 0\n    }\n}\nfn nd(u: T): ℤ\n    pre match u {\n        A ↦ true\n        B(j) ↦ j ≥ 1\n    }\n    failed ⇔ false\n≔ 1\n'}, (), 'reject'),
        ({'m.spec.wh': 'fn f(n: ℕ): ℤ\n    failed ⇔ false\n', 'm.wh': 'impl fn f(n: ℕ): ℤ ≔ nd(n) by sq(n)\nproof sq(n: ℕ)\n    post n + 1 ≥ n\n{\n    assert true\n}\nfn nd(n: ℤ): ℤ\n    pre n × n ≥ n\n    failed ⇔ false\n≔ n\n'}, (), 'reject')]),
    ("08§2", "契約で値が決まる関数を、条件や別の契約で使っても、示せることが変わらない", [
        sized("fn h(a: Seq[ℤ]): Bool\n    post result ⇒ seqs.len(a) ≥ 2\n≔ seqs.len(a) = 2\nfn f(a: Seq[ℤ], ks: Seq[ℤ]): Bool\n≔ (∃k ∈ indices(ks). h(a)) ∧ a[1] = 3"),
        sized("fn f(g: Seq[ℤ], m: Bool, k: Bool): Bool\n    post result = (m ∧ (seqs.isEmpty(g) ∨ k))\n≔ m ∧ (0 ∉ indices(g) ∨ k)"),
        sized("fn f(ps: Seq[ℤ], xs: Seq[ℤ], m: Bool): Bool\n    post result = (m ⇒ seqs.len(ps) + 1 ∈ indices(xs))\n≔ m ⇒ seqs.len(ps) + 1 ∈ indices(xs)"),
        sized("fn g(xs: Seq[ℤ], m: Bool): ℤ\n    pre seqs.len(xs) ≥ 2 ∧ (m ⇒ seqs.len(xs) ≥ 3)\n≔ 0\nfn f(r: ℤ, cs: Seq[ℤ], z: ℤ): ℤ\n≔ g([r] ++ cs ++ [z], ¬seqs.isEmpty(cs))"),
        sized("proof f(g: Seq[ℤ], m: Bool, k: Bool)\n    pre m ∧ (seqs.isEmpty(g) ∨ k)\n    post m ∧ (0 ∉ indices(g) ∨ k)\n{ auto }"),
        sized("proof f(g: Seq[ℤ], m: Bool, k: Bool)\n    pre m ∧ (seqs.isEmpty(g) ∨ k)\n    post k\n{ auto }", want="reject"),
        sized("type K ≔ A | B | Q(Text)\nrecord E {\n    kind: K\n    parts: { ps ∈ Seq[E] | formed(kind, ps) }\n}\nfn formed(k: K, xs: Seq[E]): Bool\n    post result = (match k {\n        A ↦ ¬seqs.isEmpty(xs)\n        Q(w) ↦ ¬seqs.isEmpty(xs) ∧ (w ∉ {\"a\", \"b\"} ⇒ seqs.len(xs) ≥ 2)\n        _ ↦ true\n    })\n≔ match k {\n    A ↦ ¬seqs.isEmpty(xs)\n    Q(w) ↦ ¬seqs.isEmpty(xs) ∧ (w ∉ {\"a\", \"b\"} ⇒ seqs.len(xs) ≥ 2)\n    _ ↦ true\n}\nfn go(x: E): E\n≔ x with { parts ≔ [go(x.parts[i]) | i ∈ indices(x.parts)] }")]),
    ("08§1", "値がなかった枝では、値について約束したことを使わない", [
        f("n: ℕ, h: H, q: Q", "ℕ", "if let _: Seq[ℕ] ≔ found(n, h) then 0 else q.nums[5]", ("4, J, Q { a ≔ 1, nums ≔ [7] }", "violation pre"), ("4, J, Q { a ≔ 1, nums ≔ [0, 1, 2, 3, 4, 9] }", "ret 9"), ("3, J, Q { a ≔ 1, nums ≔ [] }", "ret 0"),
          types="type H ≔ L | R | J\nrecord Q {\n    a: ℕ\n    nums: Seq[ℕ]\n}\n",
          more="fn formed(h: H, xs: Seq[ℕ]): Bool\n    post result = (match h {\n        L ↦ 0 ∈ indices(xs)\n        J ↦ 5 ∈ indices(xs)\n        _ ↦ true\n    })\n≔ match h {\n    L ↦ 0 ∈ indices(xs)\n    J ↦ 5 ∈ indices(xs)\n    _ ↦ true\n}\n"
               "fn found(n: ℕ, h: H): Seq[ℕ] or none\n    post formed(h, result)\n≔ if n = 3 then [1, 2, 3, 4, 5, 6, 7] else none\n")]),
    ("05§3", "読んだ項目の条件は、枝の中で一度使った後も、枝の外と後の枝で使える", [
        fields("if n > 3 then (if 0 ∈ indices(e.parts) then 1 else 0) + (match e.kind {\n    B ↦ e.parts[0]\n    _ ↦ 0\n}) else match e.kind {\n    B ↦ e.parts[0]\n    C ↦ e.parts[1]\n    A ↦ 0\n}"),
        fields("{\n    let k: ℕ ≔ if n > 3 then ∑(i ∈ indices(e.parts)) 1 else 0\n    match e.kind {\n        C ↦ e.parts[1] + k\n        _ ↦ k\n    }\n}"),
        fields("if n > 3 then (match e.kind {\n    B ↦ e.parts[0]\n    _ ↦ 0\n}) else e.parts[0]", want="reject")]),
    ("05§3", "if let と or の左辺の型引数も、受け取る場所に書いた関数型から決める", [
        taking("≔ if let g: (fn(x: ℤ): ℤ) ≔ first([up]) then g(n) else 0", ("3", "ret 4")),
        taking("≔ if let g: (fn(x: ℤ): ℤ) ≔ first([]) then g(n) else 0", ("3", "ret 0")),
        taking("≔ if let g: (fn(x: ℤ): ℤ) ≔ first([x ↦ x + n]) then g(n) else 0", ("3", "ret 6")),
        taking("{\n    let k: ℤ ≔ if let g: (fn(x: ℤ): ℤ) ≔ first([up]) then g(n) else 0\n    k + 1\n}", ("3", "ret 5")),
        taking("{\n    let g: (fn(x: ℤ): ℤ) ≔ first([up]) or up\n    g(n)\n}", ("3", "ret 4")),
        taking("{\n    let g: (fn(x: ℤ): ℤ) ≔ first([]) or up\n    g(n)\n}", ("3", "ret 4")),
        taking("{\n    let g: (fn(x: ℤ): ℤ) ≔ first([x ↦ x + 2, up]) or up\n    g(n)\n}", ("3", "ret 5")),
        taking("≔ if let gs: Seq[fn(x: ℤ): ℤ] ≔ first([[up]]) then (if 0 ∈ indices(gs) then gs[0](n) else 1) else 0", ("3", "ret 4"))]),
    ("05§2", "契約の等式は、同じ値だと示せれば比較を求めない。示せなければ、Eq のない型では拒否する", [
        ({"m.spec.wh": FIRST, "m.wh": "impl fn first[T](xs: Seq[T]): T or none ≔ if 0 ∈ indices(xs) then xs[0] else none\n"}, (), "proved"),
        ({"m.spec.wh": FIRST, "m.wh": "impl fn first[T](xs: Seq[T]): T or none {\n    if 0 ∉ indices(xs) then none\n    else\n        let a: T ≔ xs[0]\n        a\n}\n"}, (), "proved"),
        ({"m.spec.wh": FIRST, "m.wh": "impl fn first[T](xs: Seq[T]): T or none ≔ if 1 ∈ indices(xs) then xs[1] else if 0 ∈ indices(xs) then xs[0] else none\n"}, (), "reject"),
        ({"m.spec.wh": "", "m.wh": "fn same[T](x: T, y: T): T\n    pre x = y\n    post result = x\n≔ y\nfn g[T](x: T): T\n≔ same(x, x)\n"}, (), "proved"),
        ({"m.spec.wh": "", "m.wh": "fn same[T](x: T, y: T): T\n    pre x = y\n≔ y\nfn g[T](x: T, z: T): T\n≔ same(x, z)\n"}, (), "reject"),
        ({"m.spec.wh": "", "m.wh": "fn g[T](x: T, y: T): Bool\n≔ x = y\n"}, (), "reject"),
        ({"m.spec.wh": "", "m.wh": "fn g[T](u: Set[T], x: T, y: T): T\n    post result = y\n≔ x\n"}, (), "reject"),
        ({"m.spec.wh": "", "m.wh": "fn h[T](u: Set[T]): Set[T]\n≔ u\nfn g[T](u: Set[T]): Set[T]\n    post result = u\n≔ h(u)\n"}, (), "accept"),
        ({"m.spec.wh": "", "m.wh": "proof p[T](x: T, y: T)\n    pre x = y\n    post y = x\n{\n    assert y = x\n}\n"}, (), "proved"),
        ({"m.spec.wh": "", "m.wh": "proof p[T](x: T, y: T)\n    post y = x\n{ auto }\n"}, (), "reject"),
        ({"m.spec.wh": "fn a(f: fn(x: ℤ): ℤ): (fn(x: ℤ): ℤ)\n    post result = f\n", "m.wh": "impl fn a(f: fn(x: ℤ): ℤ): (fn(x: ℤ): ℤ) ≔ f\n"}, (), "proved")]),
    ("05§5", "反復の後の計算は、どの種類の式の中でも、完走した後の添字を読む", [
        f("n: ℤ", "ℤ", "{\n    let xs: Seq[ℤ] ≔ [n, n, n]\n    fn go(xs: Seq[ℤ], i: ℕ): ℤ\n    ≔ if i ∉ indices(xs) then (if i > 2 then 100 else 200) else go(xs, i + 1)\n    go(xs, 0)\n}\n", ("1", "ret 100")),
        f("n: ℤ", "ℤ", "{\n    let xs: Seq[ℤ] ≔ [n, n, n]\n    fn go(xs: Seq[ℤ], i: ℕ): ℤ\n    ≔ if i ∉ indices(xs) then (if n > 0 then i else 9) else go(xs, i + 1)\n    go(xs, 0)\n}\n", ("1", "ret 3")),
        f("n: ℤ", "ℤ", "{\n    let xs: Seq[ℤ] ≔ [n, n, n]\n    fn go(xs: Seq[ℤ], i: ℕ): ℤ\n    ≔ if i ∉ indices(xs) then [7, 7, 7, 8][i] else go(xs, i + 1)\n    go(xs, 0)\n}\n", ("1", "ret 8")),
        f("n: ℤ", "ℤ", "{\n    let xs: Seq[ℤ] ≔ [n, n, n]\n    fn go(xs: Seq[ℤ], i: ℕ): ℤ\n    ≔ if i ∉ indices(xs) then (∑(k ∈ {i}) k) else go(xs, i + 1)\n    go(xs, 0)\n}\n", ("1", "ret 3")),
        f("n: ℤ", "ℤ", "{\n    let xs: Seq[ℤ] ≔ [n, n, n]\n    fn go(xs: Seq[ℤ], i: ℕ): ℤ\n    ≔ if i ∉ indices(xs) then (if ∀k ∈ {5}. k > i then 1 else 2) else go(xs, i + 1)\n    go(xs, 0)\n}\n", ("1", "ret 1")),
        f("n: ℤ", "ℤ", "{\n    let xs: Seq[ℤ] ≔ [n, n, n]\n    fn go(xs: Seq[ℤ], i: ℕ): ℤ\n    ≔ if i ∉ indices(xs) then [k + i | k ∈ indices([n])][0] else go(xs, i + 1)\n    go(xs, 0)\n}\n", ("1", "ret 3")),
        f("n: ℤ", "ℤ", "{\n    let xs: Seq[ℤ] ≔ [n, n, n]\n    fn go(xs: Seq[ℤ], i: ℕ): ℤ\n    ≔ if i ∉ indices(xs) then { k ↦ i | k ∈ {0} }[0] else go(xs, i + 1)\n    go(xs, 0)\n}\n", ("1", "ret 3")),
        f("n: ℤ", "ℤ", "{\n    let xs: Seq[ℤ] ≔ [n, n, n]\n    fn go(xs: Seq[ℤ], i: ℕ): ℤ\n    ≔ if i ∉ indices(xs) then (match (n, i) { (_, b) ↦ b }) else go(xs, i + 1)\n    go(xs, 0)\n}\n", ("1", "ret 3"))]),
    ("05§5", "途中で終わる反復の先の違反は、そこまで続く入力でだけ反例にする", [
        loop("if i ∉ indices(xs) then 8 else if i > 5 then go(xs, i + 1) else 7", ("[0]", "ret 7"), ("[]", "ret 7")),
        loop("if i ∉ indices(xs) then 8 else if xs[i] > 5 then go(xs, i + 2) else 7", ("[0]", "ret 7"), ("[9, 9]", "violation post")),
        loop("if i ∉ indices(xs) then a else if i > 5 then go(xs, i + 1, a + 1) else 7", ("[0]", "ret 7"), state=", 8"),
        loop("if i ∉ indices(xs) then 8 else if i < 1 then go(xs, i + 1) else 7", want="reject"),
        loop("if i ∉ indices(xs) then 7 else if i > 5 then go(xs, i + 1) else 8", want="reject"),
        ({"m.spec.wh": "fn f(xs: Seq[ℤ]): ℤ or none\n    defined ⇔ 0 ∈ indices(xs)\n",
          "m.wh": "fn go(xs: Seq[ℤ], i: ℕ): ℤ or none\n≔ if i ∉ indices(xs) then none else if i > 5 then go(xs, i + 1) else 7\nimpl fn f(xs: Seq[ℤ]): ℤ or none ≔ go(xs, 0)\n"},
         (("[0]", "ret 7"), ("[]", "ret none")), "accept")]),
    ("08§1", "異常終了の既定と may fail", [
        ({"m.spec.wh": "fn f(n: ℤ): ℤ\n    post result = n + 1\n", "m.wh": "impl fn f(n: ℤ): ℤ ≔ n + 1\n"}, (("3", "ret 4"),), "accept"),
        ({"m.spec.wh": "fn f(n: ℤ): ℤ\n", "m.wh": "impl fn f(n: ℤ): ℤ ≔ if n < 0 then fail n else n\n"}, (), "reject"),
        ({"m.spec.wh": "fn f(n: ℤ): ℤ or none\n", "m.wh": "impl fn f(n: ℤ): ℤ or none ≔ if n < 0 then fail none else n\n"}, (), "reject"),
        ({"m.spec.wh": "fn f(n: ℤ): ℤ or none\n    may fail\n", "m.wh": "impl fn f(n: ℤ): ℤ or none ≔ if n < 0 then fail n else if n = 0 then fail none else n\n"}, (("-3", "fail -3"), ("0", "fail none"), ("3", "ret 3")), "accept"),
        ({"m.spec.wh": "fn f(n: ℤ): ℤ\n    post failed ⇔ n < 0\n    may fail\n", "m.wh": "impl fn f(n: ℤ): ℤ ≔ if n < 0 then fail n else n\n"}, (("-3", "fail -3"), ("3", "ret 3")), "accept"),
        ({"m.spec.wh": "fn f(n: ℤ): ℤ\n    may fail\n    failed ⇔ n < 0\n"}, (), "reject"),
        ({"m.spec.wh": "fn f(n: ℤ): ℤ\n    may fail\n    may fail\n"}, (), "reject"),
        ({"m.spec.wh": "fn f(n: ℤ): ℤ\n", "m.wh": "impl fn f(n: ℤ): ℤ ≔ g(n)\nfn g(n: ℤ): ℤ\n    may fail\n≔ if n < 0 then fail n else n\n"}, (("-3", "violation failed"), ("3", "ret 3")), "accept"),
        ({"m.spec.wh": "fn ap(k: fn(ℤ): ℤ, n: ℤ): ℤ\nfn f(n: ℤ): ℤ\n", "m.wh": "impl fn ap(k: fn(ℤ): ℤ failed ⇔ false, n: ℤ): ℤ ≔ k(n)\nimpl fn f(n: ℤ): ℤ ≔ ap(x ↦ x + 1, n)\n"}, (("3", "ret 4"),), "accept"),
        ({"m.spec.wh": "fn ap(k: fn(ℤ): ℤ, n: ℤ): ℤ\n", "m.wh": "impl fn ap(k: fn(ℤ): ℤ may fail, n: ℤ): ℤ ≔ k(n)\n"}, (), "reject"),
        ({"m.spec.wh": "fn f(n: Bool): ℤ\n    failed ⇔ ¬n\n    post n\n", "m.wh": "impl fn f(n: Bool): ℤ ≔ 1\n"}, (), "reject")]),
]

# 10 全数検査と反例の探索。search に渡す関数は、書かなければ m.f で、探索のプログラムが作れるかを見る。
SEARCHES = [
    ("10§1", "純粋な関数の探索", [f("a: Bool, n: ℕ", "ℕ", "if a then n else 0")]),
    ("10§1", "有理数と刻みの探索", [
        f("x: ℚ", "ℚ", "x × 2"),
        f("x: 0.5 × ℤ, n: 2 × ℤ", "0.5 × ℤ", "x + n")]),
    ("10§1", "依存する引数の探索", [f("xs: Seq[ℤ], i: indices(xs)", "ℤ", "xs[i]")]),
    ("10§1", "型引数を持つ関数の探索", [(f("xs: Seq[T]", "Seq[T]", "xs", generics="[T]"), "m.f[ℤ]")]),
    ("10§1", "同名の関数の探索", [(f("n: ℤ", "ℤ", "n", public=f"fn f(b: Bool): ℤ\n    {FAILS}\n", more="impl fn f(b: Bool): ℤ ≔ 0\n"), "m.f(ℤ)")]),
    ("10§3", "作用を持つ関数の探索", [
        files(**OUTSIDE, main_entry="on sys\nuse m\n\nimpl fn main(io: port.Io; n: ℤ): ℤ !{io!get, io!put} {\n    m.f!(io; n)\n}\n",
              m_spec="on sys\n\nfn f(io: port.Io; n: ℤ): ℤ !{io!get}\n", m="on sys\n\nimpl fn f(io: port.Io; n: ℤ): ℤ !{io!get} {\n    io!get(n)\n}\n")]),
    ("10§3", "個体を受け取る関数の探索", [f("p: P, s: Set[P]", "Bool", "p ∈ s", types="entity P\n"), f("m: Bool ⇀ Seq[P]", "Bool", "true ∈ dom(m)", types="entity P\n")]),
]
