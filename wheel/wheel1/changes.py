"""check_renewal.py が調べる、決まった変更の例。

無作為に一か所を変えるだけではまず当たらない変更を、調べ直す範囲の規則ごとに置く。規則を renewal.wh から外すと、
その規則の例が失敗する。どの例も、元の版は通り、変えた版ではすべてを調べた答えか C が変わる。
変わるのは、字句を変えていない宣言についての答えである。
"""
FAILS = "    failed ⇔ false\n"
CHANGES = []


def change(name, texts, *edits):
    """texts は元の版。edits は変えるファイルだけを書いた版で、それぞれを元の版から始める。"""
    CHANGES.append((name, texts, [texts | x for x in edits]))


def swapped(texts, path, old, new):
    """path の中の old を、最初の一つだけ new にした版"""
    assert old in texts[path], (path, old)
    return {path: texts[path].replace(old, new, 1)}


# 契約の検査。型引数のある関数の契約は、同じファイルの反復の本体を見て示す。反例は小さい入力にないので、拒否にはならず検査が残る。
SUM = "fn sum(xs: Seq[ℤ], i: ℕ, out: ℤ): ℤ\n≔ if i ∈ indices(xs) then sum(xs, i + 1, out + 1) else out\n"
UNSHOWN = ("out + 1)", "(if xs[i] = 1000 then −5 else out + 1))")
for used in ("g", "h"):
    LOOPED = {
        "k.spec.wh": "fn g[A](x: A, xs: Seq[ℤ]): ℤ\n    post result ≥ 0\nfn h[A](x: A, xs: Seq[ℤ]): ℤ\n",
        "k.wh": SUM + "impl fn g[A](x: A, xs: Seq[ℤ]): ℤ ≔ sum(xs, 0, 0)\nimpl fn h[A](x: A, xs: Seq[ℤ]): ℤ ≔ g(x, xs)\n",
        "m.spec.wh": "fn f(xs: Seq[ℤ]): ℤ\n", "m.wh": f"use k\nimpl fn f(xs: Seq[ℤ]): ℤ ≔ k.{used}(true, xs)\n"}
    change(f"写した契約の検査が増える {used}", LOOPED, swapped(LOOPED, "k.wh", *UNSHOWN))
    LOOPED = LOOPED | swapped(LOOPED, "k.wh", *UNSHOWN)
    change(f"写した契約の検査が減る {used}", LOOPED, swapped(LOOPED, "k.wh", *reversed(UNSHOWN)))

HELD = {"m.spec.wh": "fn f(xs: Seq[ℤ]): ℤ\n", "m.wh": SUM + "fn h(xs: Seq[ℤ]): ℤ\n    post result ≥ 0\n≔ sum(xs, 0, 0)\nimpl fn f(xs: Seq[ℤ]): ℤ ≔ h(xs)\n"}
change("非公開の契約が見る本体", HELD, swapped(HELD, "m.wh", *UNSHOWN))

# 使うモジュール
ALIASED = {
    "a.spec.wh": "type T ≔ { x ∈ ℤ | x > −5 }\n", "b.spec.wh": "type T ≔ { x ∈ ℤ | x > 5 }\n",
    "k.spec.wh": "use a as x\nrecord R {\n    v: x.T\n}\n",
    "m.spec.wh": "fn f(n: ℤ): ℤ\n", "m.wh": "use k\nimpl fn f(n: ℤ): ℤ {\n    let r: k.R ≔ k.R { v ≔ −1 }\n    r.v + n\n}\n"}
change("見出しの別名の先", ALIASED, swapped(ALIASED, "k.spec.wh", "use a", "use b"))

# h の契約は、low を通して、別のファイルの mid の本体を見る。
SEEN = {
    "a.spec.wh": "fn s(n: ℤ): ℤ\n" + FAILS + "proof q(n: ℤ)\n    post s(n)↓\n    post s(n) = n\n",
    "a.wh": "impl fn s(n: ℤ): ℤ ≔ n\nimpl proof q(n: ℤ) {\n    assert n = n\n}\n",
    "b.spec.wh": "fn s(n: ℤ): ℤ\n" + FAILS, "b.wh": "impl fn s(n: ℤ): ℤ ≔ n\n",
    "m.spec.wh": "fn h(n: ℤ): ℤ\n" + FAILS + "    post result = low(n)\nfn low(n: ℤ): ℤ\n" + FAILS,
    "m.wh/h.wh": "impl fn h(n: ℤ): ℤ ≔ n\n", "m.wh/low.wh": "impl fn low(n: ℤ): ℤ ≔ mid(n)\n",
    "m.wh/mid.wh": "use a as k\nfn mid(n: ℤ): ℤ\n" + FAILS + "{\n    let _: ℤ ≔ k.s(n)\n    n\n}\n"}
change("契約が見る本体の別名の先", SEEN, swapped(SEEN, "m.wh/mid.wh", "use a", "use b"))

# 宣言の増減
OVERLOADED = {
    "k.spec.wh": "fn g(xs: Seq[ℤ]): ℤ\nfn g(b: Bool): ℤ\n", "k.wh": "impl fn g(xs: Seq[ℤ]): ℤ ≔ 1\nimpl fn g(b: Bool): ℤ ≔ 2\n",
    "m.spec.wh": "fn f(n: ℤ): ℤ\nfn h(n: ℤ): ℤ\n", "m.wh": "use k\nimpl fn f(n: ℤ): ℤ ≔ k.g([]) + n\nimpl fn h(n: ℤ): ℤ ≔ k.g(true) + n\n"}
change("重ねた関数を足して選べなくなる", OVERLOADED,
       {"k.spec.wh": OVERLOADED["k.spec.wh"] + "fn g(xs: Seq[Bool]): ℤ\n", "k.wh": OVERLOADED["k.wh"] + "impl fn g(xs: Seq[Bool]): ℤ ≔ 3\n"})
change("重ねた関数を消す", OVERLOADED, {"k.spec.wh": "fn g(xs: Seq[ℤ]): ℤ\n", "k.wh": "impl fn g(xs: Seq[ℤ]): ℤ ≔ 1\n"})

ENDED = {
    "k.spec.wh": "fn g(n: ℤ): ℤ\n" + FAILS + "proof q(n: ℤ)\n    post g(n)↓\n    post g(n) = n + 1\n",
    "k.wh": "impl fn g(n: ℤ): ℤ ≔ n + 1\nimpl proof q(n: ℤ) {\n    assert n = n\n}\n",
    "m.spec.wh": "use k\nfn f(n: ℤ): ℤ\n" + FAILS + "    post result = k.g(n)\n", "m.wh": "use k\nimpl fn f(n: ℤ): ℤ ≔ n + 1\n"}
change("名前を書かずに使う公開の証明を消す", ENDED, {"k.spec.wh": "fn g(n: ℤ): ℤ\n" + FAILS, "k.wh": "impl fn g(n: ℤ): ℤ ≔ n + 1\n"})

# p は q を使う。q の手順が p を使うようになると、字句の変わらない p も輪に入る。
CIRCLED = {
    "j.spec.wh": "proof q(n: ℤ)\n    post n × n ≥ 0\n", "k.spec.wh": "proof p(n: ℤ)\n    post n × n ≥ 0\n",
    "j.wh": "use k\nimpl proof q(n: ℤ) {\n    if n ≥ 0 then assert n × n ≥ 0 else assert n × n ≥ 0\n}\n",
    "k.wh": "use j\nimpl proof p(n: ℤ) {\n    j.q(n)\n}\n"}
change("ほかのモジュールの証明との輪", CIRCLED, {"j.wh": "use k\nimpl proof q(n: ℤ) {\n    k.p(n)\n}\n"})

CASES = {"m.spec.wh": "type T ≔ A | B\nfn f(n: ℤ): ℤ\n", "m.wh": "impl fn f(n: ℤ): ℤ {\n    let x: T ≔ if n > 0 then A else B\n    if x = B then n else 0\n}\n"}
change("ケースの名前だけを使う", CASES, swapped(CASES, "m.spec.wh", "A | B", "B | A"), swapped(CASES, "m.spec.wh", "A | B", "A | B(ℤ)"))

COPIED = {"k.spec.wh": "fn g[A](x: A, n: ℤ): ℤ\n", "k.wh": "impl fn g[A](x: A, n: ℤ): ℤ ≔ n\n",
          "m.spec.wh": "fn f(n: ℤ): ℤ\n", "m.wh": "use k\nimpl fn f(n: ℤ): ℤ ≔ k.g(n, n)\n"}
change("型引数のある関数の本体", COPIED, swapped(COPIED, "k.wh", "≔ n", "≔ n + 1"))
change("型引数のある変わらない関数を使う側の本体", COPIED, swapped(COPIED, "m.wh", "k.g(n, n)", "k.g(n, n) + 1"))

# 演算子は、使う所に名前もモジュールも書かない。直前の宣言は、使う側に関わらないものにする。
ADDED = {
    "k.spec.wh": "record V {\n    a: ℤ\n}\nfn other(n: ℤ): ℤ\nfn (+)(x: V, y: V): V\n" + FAILS,
    "k.wh": "impl fn other(n: ℤ): ℤ ≔ n\nimpl fn (+)(x: V, y: V): V ≔ V { a ≔ x.a + y.a }\n",
    "m.spec.wh": "use k\nfn f(x: k.V): k.V\n", "m.wh": "use k\nimpl fn f(x: k.V): k.V ≔ x + x\n"}
change("演算子の契約", ADDED, {"k.spec.wh": ADDED["k.spec.wh"] + "    pre y.a × y.a × y.a ≠ 1000\n"})

ENDING = {
    "m.spec.wh": "record V {\n    a: ℤ\n}\nfn h(x: V): V\n" + FAILS + "    post result = x + x\nfn other(n: ℤ): ℤ\nfn (+)(x: V, y: V): V\n" + FAILS,
    "m.wh": "impl fn h(x: V): V ≔ x\nimpl fn other(n: ℤ): ℤ ≔ n\nimpl fn (+)(x: V, y: V): V ≔ x\n"}
change("契約が見る演算子の本体", ENDING, swapped(ENDING, "m.wh", "y: V): V ≔ x", "y: V): V ≔ x + y"))

# 非公開の型は、同じモジュールの別のファイルからも使う。
HIDDEN = {
    "m.spec.wh": "fn f(n: ℤ): ℤ\n", "m.wh/types.wh": "record R {\n    v: ℤ\n    w: ℤ\n}\nfn made(n: ℤ): R ≔ R { v ≔ n, w ≔ 1 }\n",
    "m.wh/uses.wh": "impl fn f(n: ℤ): ℤ ≔ made(n).v\n"}
change("非公開の型の項目", HIDDEN, swapped(HIDDEN, "m.wh/types.wh", "    v: ℤ\n    w: ℤ", "    w: ℤ\n    v: ℤ"),
       {"m.wh/types.wh": HIDDEN["m.wh/types.wh"].replace("v: ℤ", "v: Bool").replace("v ≔ n", "v ≔ n > 0")})

# 契約と条件が見る本体
GOOD = {
    "m.spec.wh": "type Good ≔ { n ∈ ℤ | g(n) }\nfn g(n: ℤ): Bool\n" + FAILS + "proof q(n: ℤ)\n    post g(n)↓\nfn f(n: ℤ): ℤ\n",
    "m.wh": "impl fn g(n: ℤ): Bool ≔ n > 0\nimpl proof q(n: ℤ) {\n    assert n = n\n}\nimpl fn f(n: ℤ): ℤ ≔ h(5)\nfn h(n: Good): ℤ ≔ n\n"}
change("条件のある型を見出しに書いた関数へ渡す", GOOD, swapped(GOOD, "m.wh", "n > 0", "n > 7"))

TWICE = {
    "m.spec.wh": "fn h(n: ℕ): ℤ\n" + FAILS + "    post result = low(n)\nfn low(n: ℕ): ℕ\n" + FAILS,
    "m.wh": "impl fn low(n: ℕ): ℕ ≔ mid(n)\nfn mid(n: ℕ): ℕ\n" + FAILS + "≔ if n = 0 then 0 else mid(n − 1)\nimpl fn h(n: ℕ): ℤ ≔ 0\n"}
change("公開の契約が二段先の本体を見る", TWICE, swapped(TWICE, "m.wh", "mid(n − 1)", "mid(n)"))

# f には low の名前が、本体にも見出しにもない。
MUTUAL = {
    "k.spec.wh": "use m\nfn h(n: ℕ): ℤ\n    pre m.low(n)\n" + FAILS, "k.wh": "impl fn h(n: ℕ): ℤ ≔ n\n",
    "m.spec.wh": "fn low(n: ℕ): Bool\n" + FAILS + "proof q(n: ℕ)\n    post low(n)↓\n    post low(n) = low(n)\nfn f(n: ℕ): ℤ\n",
    "m.wh": "use k\nimpl fn low(n: ℕ): Bool ≔ n ≥ 0\nimpl proof q(n: ℕ) {\n    assert n = n\n}\nimpl fn f(n: ℕ): ℤ ≔ k.h(n)\n"}
change("ほかのモジュールの契約から自分の本体を見る", MUTUAL, swapped(MUTUAL, "m.wh", "n ≥ 0", "n ≥ 1"), swapped(MUTUAL, "m.wh", "n ≥ 0", "n ≠ 1000"))

# 作用の宣言は、範囲の規則で扱わず、いつもすべてを調べる。
ACTING = {
    "port.effect.wh": "effect Io\n\nfn Io!get(n: ℤ): ℤ\n" + FAILS, "sys.platform.wh": "use port\n",
    "m.spec.wh": "on sys\n\nfn f(io: port.Io; n: ℤ): ℤ !{io!get}\n", "m.wh": "on sys\n\nimpl fn f(io: port.Io; n: ℤ): ℤ !{io!get} ≔ io!get(n)\n"}
change("作用の宣言", ACTING, swapped(ACTING, "port.effect.wh", "): ℤ", "): Text"), swapped(ACTING, "port.effect.wh", "(n: ℤ)", "(n: ℕ)"))

# 出力の行と、C に書くソースの位置
MOVED = {
    "m.spec.wh": "fn f(n: ℤ): ℤ\nfn h(n: ℕ): ℤ\n" + FAILS + "    post result = low(n)\nfn low(n: ℕ): ℕ\n" + FAILS,
    "m.wh": "impl fn f(n: ℤ): ℤ ≔ n\nimpl fn low(n: ℕ): ℕ ≔ n\nimpl fn h(n: ℕ): ℤ ≔ 0\n"}
change("実装を並べ替える", MOVED, {"m.wh": "".join(reversed(MOVED["m.wh"].splitlines(True)))})
change("契約の位置をずらす", MOVED, {"m.spec.wh": "// ずらす\n" + MOVED["m.spec.wh"]})

# 行の示す位置は、呼び出し先の契約にある。持ち主を名前だけで決められなければ、すべてを調べる。
WEAK = "n × n × n ≠ 1000"    # 小さい入力に反例がなく、示せもしない
SHARED_LINES = {
    "k.spec.wh": f"fn h(n: ℤ): ℤ\n    pre {WEAK}\n", "k.wh": "impl fn h(n: ℤ): ℤ ≔ n\n", "m.spec.wh": "fn f(n: ℤ): ℤ\n",
    "m.wh": "use k\nfn a(n: ℤ): ℤ ≔ k.h(n)\nfn p(n: ℤ): ℤ ≔ k.h(n)\nfn c(n: ℤ): ℤ ≔ k.h(n)\nfn p(b: Bool, n: ℤ): ℤ ≔ k.h(n)\n"
            "fn z(n: ℤ): ℤ ≔ n\nimpl fn f(n: ℤ): ℤ ≔ a(n) + p(n) + c(n) + p(true, n) + z(n)\n"}
change("重ねた関数の行", SHARED_LINES, swapped(SHARED_LINES, "m.wh", "fn z(n: ℤ): ℤ ≔ n", "fn z(n: ℤ): ℤ ≔ n + 1"),
       swapped(SHARED_LINES, "m.wh", "p(b: Bool, n: ℤ): ℤ ≔ k.h(n)", "p(b: Bool, n: ℤ): ℤ ≔ n"))

INNER_LINES = {
    "m.spec.wh": "fn f(n: ℤ): ℤ\n",
    "m.wh": f"fn need(n: ℤ): ℤ\n    pre {WEAK}\n≔ n\nfn a(n: ℤ): ℤ ≔ need(n)\nfn p(n: ℤ): ℤ {{\n    fn q(x: ℤ): ℤ ≔ need(x)\n    q(n)\n}}\n"
            "fn c(n: ℤ): ℤ {\n    fn q(x: ℤ): ℤ ≔ need(x)\n    q(n) + need(n)\n}\nfn q(n: ℤ): ℤ ≔ need(n)\nfn z(n: ℤ): ℤ ≔ n\n"
            "impl fn f(n: ℤ): ℤ ≔ a(n) + p(n) + c(n) + q(n) + z(n)\n"}
change("本体の中の関数の行", INNER_LINES, swapped(INNER_LINES, "m.wh", "fn z(n: ℤ): ℤ ≔ n", "fn z(n: ℤ): ℤ ≔ n + 1"))

# 検査の残る f に反例を挙げられるかは、f が呼ぶ関数が必ず終わるかで決まる。
CALLED = {
    "m.spec.wh": "fn f(n: ℤ): ℤ\n",
    "m.wh": "fn low(n: ℤ): ℤ ≔ if n = 0 then 0 else low(n)\nfn h(x: ℤ): ℤ ≔ low(x)\nfn g(x: ℕ): ℤ ≔ x\n"
            "impl fn f(n: ℤ): ℤ {\n    let y: ℤ ≔ h(n)\n    g(n)\n}\n"}
change("検査の残る関数が呼ぶ関数", CALLED, swapped(CALLED, "m.wh", "else low(n)", "else 1"), swapped(CALLED, "m.wh", "≔ low(x)", "≔ x"))

ASIDE = {
    "m.spec.wh": "fn f(n: ℤ): ℤ\n",
    "m.wh": "fn h(x: ℤ): ℤ ≔ x + 1\nfn g(x: ℤ): ℤ ≔ x\nimpl fn f(n: ℤ): ℤ {\n    let y: ℤ ≔ h(n)\n    g(n)\n}\n"}
change("呼ぶ関数の仮引数の型を狭める", ASIDE, swapped(ASIDE, "m.wh", "g(x: ℤ)", "g(x: ℕ)"))

# 呼ぶ関数の本体を見て省いた検査は、その本体が変われば残る。
SPARED = {
    "m.spec.wh": "fn f(n: ℤ): ℤ\n    post result ≥ 5\n",
    "m.wh": "fn low(n: ℤ): ℤ ≔ n × n + 5\nfn h(n: ℤ): ℤ ≔ low(n)\nimpl fn f(n: ℤ): ℤ ≔ h(n)\n"}
UNSPARED = ("low(n: ℤ): ℤ ≔ n × n + 5", "low(n: ℤ): ℤ ≔ n × 2 + 5")
change("省いた検査が見る本体", SPARED, swapped(SPARED, "m.wh", *UNSPARED), swapped(SPARED, "m.wh", "≔ low(n)", "≔ n"))
SPARED = SPARED | swapped(SPARED, "m.wh", *UNSPARED)
change("本体が変わって検査を省ける", SPARED, swapped(SPARED, "m.wh", *reversed(UNSPARED)))

# f には契約がないので、省いた検査の行だけが、h の本体を見たことを伝える。
SPARED = {
    "m.spec.wh": "fn f(n: ℤ): ℤ\n",
    "m.wh": "fn h(n: ℤ): ℤ ≔ n × n\nfn g(n: ℤ): ℤ\n    pre n ≥ 0\n≔ n\nimpl fn f(n: ℤ): ℤ ≔ g(h(n))\n"}
UNSPARED = ("ℤ ≔ n × n", "ℤ ≔ n × 2")
change("契約のない関数で省いた検査が見る本体", SPARED, swapped(SPARED, "m.wh", *UNSPARED))
SPARED = SPARED | swapped(SPARED, "m.wh", *UNSPARED)
change("契約のない関数で本体が変わって検査を省ける", SPARED, swapped(SPARED, "m.wh", *reversed(UNSPARED)))
