"""式の木のように、種類で部分の数が決まる値の契約が、実行時検査を残さずに示せることを確かめる。

    python3 -B wheel/wheel1/check_cases.py <wheel1 の実行ファイル>

例はどれも受理され、contract の行が残らないこと。示せない書き方を誤って通さないことは、WRONG の例で確かめる。
wheel1 自身の typed.Expr と同じ形を小さくしたもので、型の条件に match と全称を使う。
"""
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import subprocess
import sys
import tempfile

COMPILER = Path(sys.argv[1]).resolve()

# 種類ごとに部分の数が決まる木
SPEC = """type Kind ≔ Leaf | Ret | Op(Text) | Loc(ℕ) | Rep(ℕ) | In(Text) | Two | Mat(Seq[ℕ]) | Way(ℕ, Text)
record Expr {
    kind: Kind
    parts: {xs ∈ Seq[Expr] | isFormed(kind, xs)}
}
fn isFormed(kind: Kind, xs: Seq[Expr]): Bool
    post result = (match kind {
        Ret ↦ 0 ∈ indices(xs)
        Op(w) ↦ 0 ∈ indices(xs) ∧ (w ∉ {"¬"} ⇒ 1 ∈ indices(xs))
        In(_) ↦ 0 ∈ indices(xs)
        Mat(ps) ↦ 0 ∈ indices(xs) ∧ (∀i ∈ indices(ps). i + 1 ∈ indices(xs))
        Two ↦ 0 ∈ indices(xs) ∧ 1 ∈ indices(xs)
        Rep(_) ↦ 0 ∈ indices(xs) ∧ 1 ∈ indices(xs) ∧ xs[0].kind = In("indices")
        Way(_, _) ↦ 0 ∈ indices(xs)
        _ ↦ true
    })
proof formed(kind: Kind, xs: Seq[Expr])
    post isFormed(kind, xs)↓
"""

BODY = """impl fn isFormed(kind: Kind, xs: Seq[Expr]): Bool
≔ match kind {
    Ret ↦ 0 ∈ indices(xs)
    Op(w) ↦ 0 ∈ indices(xs) ∧ (w ∉ {"¬"} ⇒ 1 ∈ indices(xs))
    In(_) ↦ 0 ∈ indices(xs)
    Mat(ps) ↦ 0 ∈ indices(xs) ∧ (∀i ∈ indices(ps). i + 1 ∈ indices(xs))
    Two ↦ 0 ∈ indices(xs) ∧ 1 ∈ indices(xs)
    Rep(_) ↦ 0 ∈ indices(xs) ∧ 1 ∈ indices(xs) ∧ xs[0].kind = In("indices")
    Way(_, _) ↦ 0 ∈ indices(xs)
    _ ↦ true
}
impl proof formed(kind: Kind, xs: Seq[Expr]) {
    auto
}
fn part(x: Expr, i: ℕ): Expr
    pre i ∈ indices(x.parts)
    post result = x.parts[i]
≔ x.parts[i]
fn isLocal(x: Expr): Bool
≔ match x.kind {
    Loc(_) ↦ true
    _ ↦ false
}
fn isWay(x: Expr, w: Text): Bool
    post result ⇒ 0 ∈ indices(x.parts)
≔ match x.kind {
    Way(_, o) ↦ o = w
    _ ↦ false
}
"""

TREES = {
    '別の関数で選んだ種類': """fn br(k: Kind): Bool
    post result = (match k {
        Mat(_) ↦ true
        Two ↦ true
        _ ↦ false
    })
≔ match k {
    Mat(_) ↦ true
    Two ↦ true
    _ ↦ false
}
fn t(x: Expr, ys: Seq[Expr]): ℕ
    pre isFormed(x.kind, ys)
≔ 0
fn f(x: Expr, ys: Seq[Expr]): ℕ
    pre 0 ∈ indices(ys)
    pre indices(ys) = indices(x.parts)
≔ if br(x.kind) then t(x, ys) else 0
""",
    '左が大小の ∨ の右の契約': """fn m(x: Expr): Bool
    post result ⇒ x.kind = Two ∧ part(x, 1).kind = Two ∧ part(part(x, 1), 1).kind = Two
≔ false
record Pl {
    of: Expr
    n: ℕ
}
fn g(k: Pl, b: Seq[ℕ]): Expr
≔ if 1 ∉ indices(b) ∨ ¬m(k.of) then k.of else part(part(k.of, 1), 1)
""",
    '一段': """fn f(x: Expr): Expr
    pre x.kind = Op("=")
≔ part(x, 1)
""",
    'if の否定': """fn f(x: Expr): Expr ≔ if x.kind ≠ Op("=") then x else part(x, 1)
""",
    'or の否定': """fn f(x: Expr): Expr ≔ if x.kind ≠ Op("=") ∨ part(x, 1).kind ≠ Loc(0) then x else part(x, 0)
""",
    '入れ子 if': """fn f(x: Expr): Expr ≔ if x.kind ≠ Op("=") ∨ part(x, 1).kind ≠ Op("⊆") then x else part(part(x, 1), 0)
""",
    '入れ子 let': """fn f(x: Expr): Expr
    pre x.kind = Op("=")
≔
    let u: Expr ≔ part(x, 1)
    if u.kind = Op("−") then part(u, 1) else u
""",
    '入れ子 let 論理積': """fn f(x: Expr): Expr
    pre x.kind = Op("=")
≔
    let u: Expr ≔ part(x, 1)
    let m: Bool ≔ u.kind = Op("−") ∧ part(u, 1).kind = Loc(1)
    if m then part(u, 0) else u
""",
    '反復': """fn f(x: Expr, w: ℕ): Expr
    pre x.kind = Rep(w)
≔ part(part(x, 0), 0)
""",
    'match で反復': """fn f(x: Expr): Expr ≔ match x.kind {
    Rep(_) ↦ part(part(x, 0), 0)
    _ ↦ x
}
""",
    'ケースの post': """fn f(x: Expr): Bool
    post result ⇒ x.kind = Op("=") ∧ 0 ∈ indices(part(x, 0).parts)
≔ x.kind = Op("=") ∧ isLocal(part(x, 1)) ∧ (match part(x, 0).kind {
    Two ↦ true
    _ ↦ false
})
""",
    '直接の論理積': """fn f(x: Expr): Bool
    post result ⇒ x.kind = Op("=") ∧ part(x, 1).kind = Op("⊆") ∧ 0 ∈ indices(part(part(x, 1), 0).parts)
≔ x.kind = Op("=") ∧ part(x, 1).kind = Op("⊆") ∧ part(part(x, 1), 0).kind = Ret
""",
    '論理積の後の部分': """fn f(x: Expr): Expr
    pre x.kind = Op("=") ∧ part(x, 1).kind = Op("⊆")
≔ part(part(x, 1), 0)
""",
    'isWay': """fn f(xs: Seq[Expr], i: ℕ): Expr
    pre i ∈ indices(xs)
≔ if isWay(xs[i], "a") then part(xs[i], 0) else xs[i]
""",
    '二つ違えば残り': """fn f(x: Expr): Expr ≔ match x.kind {
    Op(w) ↦ if w = "¬" then part(x, 0) else part(x, 1)
    _ ↦ x
}
""",
    '項目の列': """record D {
    es: Seq[Expr]
}
fn f(d: D): Expr
    pre 0 ∈ indices(d.es)
≔ if d.es[0].kind = Op("⇒") ∧ part(d.es[0], 1).kind = Op("⊆") then part(part(d.es[0], 1), 0) else d.es[0]
""",
    '直接': """fn f(x: Expr): Expr
    pre x.kind = In("indices")
≔ part(x, 0)
""",
    '添字 前提': """fn f(x: Expr): Expr
    pre 0 ∈ indices(x.parts) ∧ x.parts[0].kind = In("indices")
≔ x.parts[0].parts[0]
""",
    '反復 添字': """fn f(x: Expr, w: ℕ): Expr
    pre x.kind = Rep(w)
≔ x.parts[0].parts[0]
""",
    '反復 種類の契約': """fn f(x: Expr, w: ℕ): Kind
    pre x.kind = Rep(w)
    post result = In("indices")
≔ x.parts[0].kind
""",
    '反復 let': """fn f(x: Expr, w: ℕ): Expr
    pre x.kind = Rep(w)
≔
    let y: Expr ≔ x.parts[0]
    if y.kind = In("indices") then y.parts[0] else y
""",
    '反復 let 種類': """fn f(x: Expr, w: ℕ): Expr
    pre x.kind = Rep(w)
≔
    let y: Expr ≔ x.parts[0]
    let k: Kind ≔ y.kind
    y.parts[0]
""",
    '反復 部分の部分 let': """fn f(x: Expr, w: ℕ): Expr
    pre x.kind = Rep(w)
≔
    let y: Expr ≔ part(x, 0)
    part(y, 0)
""",
    '裸': """fn f(x: Expr): Bool
    post result ⇒ 0 ∈ indices(x.parts)
≔ match x.kind {
    Two ↦ true
    _ ↦ false
}
""",
    '種類': """fn f(x: Expr): Bool
    post result ⇒ x.kind = Two
≔ match x.kind {
    Two ↦ true
    _ ↦ false
}
""",
    '∧ の右': """fn f(x: Expr, b: Bool): Bool
    post result ⇒ x.kind = Two
≔ b ∧ (match x.kind {
    Two ↦ true
    _ ↦ false
})
""",
    '∧ の左': """fn f(x: Expr, b: Bool): Bool
    post result ⇒ x.kind = Two
≔ (match x.kind {
    Two ↦ true
    _ ↦ false
}) ∧ b
""",
    '部分の種類': """fn f(x: Expr): Bool
    pre x.kind = Two
    post result ⇒ x.parts[0].kind = Two
≔ match x.parts[0].kind {
    Two ↦ true
    _ ↦ false
}
""",
    '部分の部分': """fn f(x: Expr): Bool
    pre x.kind = Two
    post result ⇒ 0 ∈ indices(x.parts[0].parts)
≔ match x.parts[0].kind {
    Two ↦ true
    _ ↦ false
}
""",
    '値つき': """fn f(x: Expr): Bool
    post result ⇒ 0 ∈ indices(x.parts)
≔ match x.kind {
    Way(n, w) ↦ n = 3 ∧ w = "a"
    _ ↦ false
}
""",
    '∧ の右 部分': """fn f(x: Expr, b: Bool): Bool
    post result ⇒ 0 ∈ indices(x.parts)
≔ b ∧ (match x.kind {
    Two ↦ true
    _ ↦ false
})
""",
    'if で': """fn f(x: Expr): Bool
    post result ⇒ x.kind = Two
≔ if x.kind = Two then true else false
""",
    'e だけ': """fn e(x: Expr): Bool
    post result ⇒ x.kind = Ret ∧ 0 ∈ indices(part(x, 0).parts)
≔ x.kind = Ret ∧ (match part(x, 0).kind {
    Two ↦ true
    _ ↦ false
})
""",
    '二段の post だけ': """fn f(x: Expr): Bool
    post result ⇒ x.kind = Two ∧ part(x, 1).kind = Ret ∧ 0 ∈ indices(part(part(x, 1), 0).parts)
≔ false
""",
    '二段 e なし': """fn f(x: Expr): Bool
    post result ⇒ x.kind = Two ∧ part(x, 1).kind = Ret ∧ 0 ∈ indices(part(part(x, 1), 0).parts)
≔ x.kind = Two ∧ part(x, 1).kind = Ret ∧ part(part(x, 1), 0).kind = Two
""",
    '二段 e': """fn e(x: Expr): Bool
    post result ⇒ x.kind = Ret ∧ 0 ∈ indices(part(x, 0).parts)
≔ x.kind = Ret ∧ (match part(x, 0).kind {
    Two ↦ true
    _ ↦ false
})
fn f(x: Expr): Bool
    post result ⇒ x.kind = Two ∧ part(x, 1).kind = Ret ∧ 0 ∈ indices(part(part(x, 1), 0).parts)
≔ x.kind = Two ∧ e(part(x, 1))
""",
    '三つの論理積': """fn e(x: Expr): Bool
    post result ⇒ x.kind = Ret ∧ 0 ∈ indices(part(x, 0).parts)
≔ x.kind = Ret ∧ (match part(x, 0).kind {
    Two ↦ true
    _ ↦ false
})
fn f(x: Expr): Bool
    post result ⇒ x.kind = Two ∧ part(x, 1).kind = Ret ∧ 0 ∈ indices(part(part(x, 1), 0).parts)
≔ x.kind = Two ∧ isLocal(part(x, 0)) ∧ e(part(x, 1))
""",
    'Op': """fn f(x: Expr): Bool
    post result ⇒ x.kind = Op("=") ∧ 0 ∈ indices(part(x, 0).parts)
≔ x.kind = Op("=") ∧ (match part(x, 0).kind {
    Two ↦ true
    _ ↦ false
})
""",
    'Op 局所': """fn f(x: Expr): Bool
    post result ⇒ x.kind = Op("=") ∧ 0 ∈ indices(part(x, 0).parts)
≔ x.kind = Op("=") ∧ isLocal(x) ∧ (match part(x, 0).kind {
    Two ↦ true
    _ ↦ false
})
""",
    'Op 局所の契約なし': """fn l(x: Expr): Bool ≔ true
fn f(x: Expr): Bool
    post result ⇒ x.kind = Op("=") ∧ 0 ∈ indices(part(x, 0).parts)
≔ x.kind = Op("=") ∧ l(part(x, 1)) ∧ (match part(x, 0).kind {
    Two ↦ true
    _ ↦ false
})
""",
    'u だけ': """fn u(x: Expr, ps: Seq[ℕ], i: ℕ): Expr
    pre ∀i ∈ indices(ps). i + 1 ∈ indices(x.parts)
≔ if i ∈ indices(ps) then part(x, i + 1) else x
""",
    '型の条件から一つ': """fn f(x: Expr, i: ℕ): Expr ≔ match x.kind {
    Mat(ps) ↦ if i ∈ indices(ps) then part(x, i + 1) else x
    _ ↦ x
}
""",
    'if の後': """fn f(x: Expr, i: ℕ): Expr ≔ match x.kind {
    Mat(ps) ↦ if i ∉ indices(ps) then x else if i + 1 ∉ indices(ps) ∨ isLocal(x) then part(x, i + 1) else x
    _ ↦ x
}
""",
    '全称へ渡す': """fn u(x: Expr, ps: Seq[ℕ], i: ℕ): Expr
    pre ∀i ∈ indices(ps). i + 1 ∈ indices(x.parts)
≔ if i ∈ indices(ps) then part(x, i + 1) else x
fn f(x: Expr): Expr ≔ match x.kind {
    Mat(ps) ↦ u(x, ps, 0)
    _ ↦ x
}
""",
    'pre から pre へ': """fn u(x: Expr, ps: Seq[ℕ], i: ℕ): Expr
    pre ∀i ∈ indices(ps). i + 1 ∈ indices(x.parts)
≔ if i ∈ indices(ps) then part(x, i + 1) else x
fn f(x: Expr, qs: Seq[ℕ]): Expr
    pre ∀k ∈ indices(qs). k + 1 ∈ indices(x.parts)
≔ u(x, qs, 0)
""",
    '直和に入れて渡す': """type Oth ≔ One(Expr) | Cas(ℕ, Seq[ℕ], ℕ)
fn r(x: Expr, o: Oth): Expr
    pre match o {
        Cas(_, ps, _) ↦ ∀i ∈ indices(ps). i + 1 ∈ indices(x.parts)
        _ ↦ true
    }
≔ match o {
    Cas(_, ps, i) ↦ if i ∈ indices(ps) then part(x, i + 1) else x
    One(y) ↦ y
}
fn a(x: Expr): Expr ≔ r(x, One(x))
fn b(x: Expr, qs: Seq[ℕ]): Expr
    pre ∀k ∈ indices(qs). k + 1 ∈ indices(x.parts)
≔ r(x, Cas(3, qs, 0))
fn d(x: Expr, o: Oth): Expr
    pre match o {
        Cas(_, ps, _) ↦ ∀i ∈ indices(ps). i + 1 ∈ indices(x.parts)
        _ ↦ true
    }
≔ r(x, o)
""",
    '再帰': """fn f(x: Expr, i: ℕ): Expr ≔ match x.kind {
    Mat(ps) ↦ if i ∉ indices(ps) then x else if i = 9 then f(x, i + 1) else part(x, i + 1)
    _ ↦ x
}
""",
}

KINDS = """type K ≔ A | M(Seq[ℕ])
"""

SMALL = {
    '真偽の引数 let': """fn t(b: Bool, xs: Seq[ℕ]): ℕ
    pre b ⇒ 2 ∈ indices(xs)
≔ 0
fn f(cs: Seq[ℕ]): ℕ
≔
    let b: Bool ≔ 0 ∈ indices(cs)
    t(b, [1] ++ cs ++ [2])
""",
    'ケースの中の真偽': """type B ≔ N | F(Bool)
fn h(k: B, xs: Seq[ℕ]): Bool
    post result = (match k {
        F(more) ↦ 1 ∈ indices(xs) ∧ (more ⇒ 2 ∈ indices(xs))
        _ ↦ true
    })
≔ match k {
    F(more) ↦ 1 ∈ indices(xs) ∧ (more ⇒ 2 ∈ indices(xs))
    _ ↦ true
}
fn t(k: B, xs: Seq[ℕ]): ℕ
    pre h(k, xs)
≔ 0
fn f(cs: Seq[ℕ]): ℕ ≔ t(F(0 ∈ indices(cs)), [1] ++ cs ++ [2])
""",
    'ケースの中の変数 前提': """type B ≔ N | F(Bool)
fn h(k: B, xs: Seq[ℕ]): Bool
    post result = (match k {
        F(more) ↦ 1 ∈ indices(xs) ∧ (more ⇒ 2 ∈ indices(xs))
        _ ↦ true
    })
≔ match k {
    F(more) ↦ 1 ∈ indices(xs) ∧ (more ⇒ 2 ∈ indices(xs))
    _ ↦ true
}
fn t(k: B, xs: Seq[ℕ]): ℕ
    pre h(k, xs)
≔ 0
fn f(b: Bool, xs: Seq[ℕ]): ℕ
    pre 1 ∈ indices(xs)
    pre b ⇒ 2 ∈ indices(xs)
≔ t(F(b), xs)
""",
    '同じ式を post に書く b ∧ ∀': """fn h(b: Bool, ps: Seq[ℕ], xs: Seq[ℕ]): Bool
    post result = (b ∧ (∀i ∈ indices(ps). i + 1 ∈ indices(xs)))
≔ b ∧ (∀i ∈ indices(ps). i + 1 ∈ indices(xs))
""",
    '同じ式を post に書く b ∨ ∀': """fn h(b: Bool, ps: Seq[ℕ], xs: Seq[ℕ]): Bool
    post result = (b ∨ (∀i ∈ indices(ps). i + 1 ∈ indices(xs)))
≔ b ∨ (∀i ∈ indices(ps). i + 1 ∈ indices(xs))
""",
    '同じ式を post に書く b ∧ ∃': """fn h(b: Bool, ps: Seq[ℕ], xs: Seq[ℕ]): Bool
    post result = (b ∧ (∃i ∈ indices(ps). i + 1 ∈ indices(xs)))
≔ b ∧ (∃i ∈ indices(ps). i + 1 ∈ indices(xs))
""",
    '同じ式を post に書く match 0 ∧ ∀': """fn h(k: K, xs: Seq[ℕ]): Bool
    post result = (match k {
        M(ps) ↦ 0 ∈ indices(xs) ∧ (∀i ∈ indices(ps). i + 1 ∈ indices(xs))
        _ ↦ true
    })
≔ match k {
    M(ps) ↦ 0 ∈ indices(xs) ∧ (∀i ∈ indices(ps). i + 1 ∈ indices(xs))
    _ ↦ true
}
""",
    '同じ式を post に書く match ∀ ∀': """fn h(k: K, xs: Seq[ℕ]): Bool
    post result = (match k {
        M(ps) ↦ (∀i ∈ indices(ps). i + 1 ∈ indices(xs)) ∧ (∀i ∈ indices(ps). ps[i] ∈ indices(xs))
        _ ↦ true
    })
≔ match k {
    M(ps) ↦ (∀i ∈ indices(ps). i + 1 ∈ indices(xs)) ∧ (∀i ∈ indices(ps). ps[i] ∈ indices(xs))
    _ ↦ true
}
""",
    'g を呼んで': """fn g(xs: Seq[ℕ], ps: Seq[ℕ]): Bool
    post result = (∀i ∈ indices(ps). i + 1 ∈ indices(xs))
≔ ∀i ∈ indices(ps). i + 1 ∈ indices(xs)
fn f(xs: Seq[ℕ], ps: Seq[ℕ], j: ℕ): ℕ
    pre g(xs, ps)
≔ if j ∈ indices(ps) then xs[j + 1] else 0
""",
    'match の pre 直接': """fn f(k: K, xs: Seq[ℕ], j: ℕ): ℕ
    pre match k {
        M(ps) ↦ ∀i ∈ indices(ps). i + 1 ∈ indices(xs)
        _ ↦ true
    }
≔ match k {
    M(ps) ↦ if j ∈ indices(ps) then xs[j + 1] else 0
    _ ↦ 0
}
""",
    'ケースが先': """fn f(k: K, xs: Seq[ℕ], qs: Seq[ℕ], j: ℕ): ℕ
    pre k = M(qs)
    pre match k {
        M(ps) ↦ ∀i ∈ indices(ps). i + 1 ∈ indices(xs)
        _ ↦ true
    }
≔ if j ∈ indices(qs) then xs[j + 1] else 0
""",
    'h ケースが先': """fn h(k: K, xs: Seq[ℕ]): Bool
    post result = (match k {
        M(ps) ↦ ∀i ∈ indices(ps). i + 1 ∈ indices(xs)
        _ ↦ true
    })
≔ match k {
    M(ps) ↦ ∀i ∈ indices(ps). i + 1 ∈ indices(xs)
    _ ↦ true
}
fn f(k: K, xs: Seq[ℕ], qs: Seq[ℕ], j: ℕ): ℕ
    pre k = M(qs)
    pre h(k, xs)
≔ if j ∈ indices(qs) then xs[j + 1] else 0
""",
    '型の条件 match': """record R {
    k: K
    xs: {ys ∈ Seq[ℕ] | match k {
        M(ps) ↦ ∀i ∈ indices(ps). i + 1 ∈ indices(ys)
        _ ↦ true
    }}
}
fn f(r: R, j: ℕ): ℕ
≔ match r.k {
    M(ps) ↦ if j ∈ indices(ps) then r.xs[j + 1] else 0
    _ ↦ 0
}
""",
    '添字の後に読む': """record R {
    ps: Seq[ℕ]
    xs: {ys ∈ Seq[ℕ] | ∀i ∈ indices(ps). i + 1 ∈ indices(ys)}
}
fn f(r: R, j: ℕ): ℕ
≔ if j ∈ indices(r.ps) then r.xs[j + 1] else 0
""",
    '添字の前に読む': """record R {
    ps: Seq[ℕ]
    xs: {ys ∈ Seq[ℕ] | ∀i ∈ indices(ps). i + 1 ∈ indices(ys)}
}
fn f(r: R, j: ℕ): ℕ
≔
    let zs: Seq[ℕ] ≔ r.xs
    if j ∈ indices(r.ps) then zs[j + 1] else 0
""",
}

# 成り立たない入力があるので、検査が残るか、拒否される。
WRONG = {
    '単項かもしれない演算子の 2 番の部分': """fn f(x: Expr, w: Text): Expr
    pre x.kind = Op(w)
≔ part(x, 1)
""",
    '偽のときのケース': """fn f(x: Expr): Bool
    post ¬result ⇒ x.kind = Two
≔ match x.kind {
    Two ↦ true
    _ ↦ false
}
""",
    '∧ が偽のときの右のケース': """fn f(x: Expr, b: Bool): Bool
    post x.kind = Two
≔ b ∧ (match x.kind {
    Two ↦ true
    _ ↦ false
})
""",
    '枝の数を超える番号': """fn f(x: Expr, i: ℕ): Expr ≔ match x.kind {
    Mat(ps) ↦ if i ∈ indices(ps) then part(x, i + 2) else x
    _ ↦ x
}
""",
    '反復でない木の部分の部分': """fn f(x: Expr): Expr
    pre x.kind = Two
≔ part(part(x, 0), 0)
""",
}

# 型の所属を、一つずつ実行時に調べずに示せる例。
HELD = {
    "合わせた集合の要素": "fn g(x: ℕ): Bool ≔ x > 3\n\nfn f(a: Set[ℕ], b: Set[ℕ]): Bool\n≔ (∃k ∈ a ∪ b. g(k)) ∧ (∀k ∈ a △ b. g(k))",
    '枝で選んだ集合': "fn f(b: Bool, x: ℕ, y: ℕ): Set[ℕ] ≔ (if b then {x} else ∅) ∪ {y}\n",
    '枝で選んだ列': "fn f(b: Bool, x: ℕ, y: ℕ): Seq[ℕ] ≔ (if b then [x] else []) ++ [y]\n",
    '枝で選んだ列を受ける': """fn f(b: Bool, x: ℕ, y: ℕ): Seq[ℕ]
{
    let a: Seq[ℕ] ≔ if b then [x, y] else []
    a
}
""",
    '集めた集合': "fn f(xs: Seq[Seq[ℕ]]): Set[ℕ] ≔ ⋃(i ∈ indices(xs)) { xs[i][k] | k ∈ indices(xs[i]) }\n",
    '枝で選んで集めた集合': "fn f(xs: Seq[ℕ]): Set[ℕ] ≔ ⋃(i ∈ indices(xs)) (if xs[i] > 3 then {xs[i]} else ∅)\n",
}

# 示せないので、所属の検査が残る例。
LOOSE = {
    '負になり得る枝': "fn f(b: Bool, x: ℤ, y: ℕ): Set[ℕ] ≔ (if b then {x} else ∅) ∪ {y}\n",
    '負になり得る枝を集める': "fn f(xs: Seq[ℤ]): Set[ℕ] ≔ ⋃(i ∈ indices(xs)) (if xs[i] < 3 then {xs[i]} else ∅)\n",
}

# 型引数を決める関数と、レコード。
CALLS = """record R {
    n: ℕ
    m: ℤ
}
record W {
    r: R
    xs: Seq[ℕ]
}
fn fl[A, B](xs: Seq[A], f: fn(x: A): Seq[B]): Seq[B]
{
    fn go(i: ℕ, o: Seq[B]): Seq[B]
    ≔ if i ∉ indices(xs) then o else go(i + 1, o ++ f(xs[i]))
    go(0, [])
}
fn mp[A, B](xs: Seq[A], f: fn(x: A): B): Seq[B]
≔ [f(xs[i]) | i ∈ indices(xs)]
fn rd[A, B](xs: Seq[A], s: B, f: fn(o: B, x: A): B): B
{
    fn go(i: ℕ, o: B): B
    ≔ if i ∉ indices(xs) then o else go(i + 1, f(o, xs[i]))
    go(0, s)
}
fn at(n: ℕ): ℕ ≔ n + 1
"""

# 式の木を写す関数。部分の数は種類で決まる。
COPIES = """type Kind ≔ Leaf(ℕ) | One | Two | Mat(Seq[ℕ]) | Rec(Seq[Text])
fn formed(k: Kind, xs: Seq[Expr]): Bool
    post result = (match k {
        One ↦ 0 ∈ indices(xs)
        Two ↦ 0 ∈ indices(xs) ∧ 1 ∈ indices(xs)
        Mat(ps) ↦ 0 ∈ indices(xs) ∧ (∀i ∈ indices(ps). i + 1 ∈ indices(xs))
        Rec(ns) ↦ indices(ns) = indices(xs)
        _ ↦ true
    })
≔ match k {
    One ↦ 0 ∈ indices(xs)
    Two ↦ 0 ∈ indices(xs) ∧ 1 ∈ indices(xs)
    Mat(ps) ↦ 0 ∈ indices(xs) ∧ (∀i ∈ indices(ps). i + 1 ∈ indices(xs))
    Rec(ns) ↦ indices(ns) = indices(xs)
    _ ↦ true
}
proof ends(k: Kind, xs: Seq[Expr])
    post formed(k, xs)↓
{ auto }
record Expr {
    kind: Kind
    parts: {xs ∈ Seq[Expr] | formed(kind, xs)}
    more: Seq[Expr]
}
fn mp[A, B](xs: Seq[A], f: fn(x: A): B): Seq[B]
    post indices(result) = indices(xs)
≔ [f(xs[i]) | i ∈ indices(xs)]
"""

HELD["つないだ列の列"] = CALLS + """fn f(ws: Seq[W]): Seq[ℕ]
{
    let a: Seq[ℕ] ≔ fl(ws, w ↦ [w.r.n]) ++ fl(ws, w ↦ [w.r.n])
    a
}
"""
HELD["枝の中で読んだ項目"] = CALLS + """fn f(ws: Seq[W]): Seq[ℕ]
{
    let a: Seq[ℕ] ≔ if 0 ∈ indices(ws) then [ws[0].r.n] else []
    a
}
"""
HELD["枝で選んだ内包を集める"] = CALLS + """fn f(ws: Seq[W], n: ℕ): Set[ℕ] ≔ ⋃(k ∈ indices(ws)) (if ws[k].r.m = n then { ws[k].xs[j] | j ∈ indices(ws[k].xs) } else ∅)
"""
HELD["if let で選んだ列"] = CALLS + """fn g(n: ℕ): ℕ or none ≔ if n > 3 then n else none
fn f(xs: Seq[ℕ], z: ℕ): Seq[ℕ]
{
    let a: Seq[ℕ] ≔ if let i: ℕ ≔ g(z) then [xs[k] | k ∈ indices(xs) ∧ k = i] else []
    a
}
"""
HELD["添字の列を渡す"] = CALLS + """fn f(xs: Seq[ℕ]): ℕ ≔ rd([i | i ∈ indices(xs)], 0, (o, i) ↦ o + at(i))
"""
HELD["つないだ列を渡す"] = CALLS + """fn f(xs: Seq[ℕ], ys: Seq[ℕ]): ℕ ≔ rd(xs ++ ys, 0, (o, i) ↦ o + at(i))
"""
HELD["組にした列と数"] = CALLS + """fn f(xs: Seq[ℕ]): ℕ
{
    let (a: Seq[ℕ], b: ℕ) ≔ rd(xs, ([], 0), (r, t) ↦
        let (o: Seq[ℕ], d: ℕ) ≔ r
        (o ++ [d], d + 1))
    b
}
"""
HELD["集合の列"] = CALLS + """fn u(n: ℕ): Set[ℕ] ≔ {n}
fn f(xs: Seq[ℕ]): Seq[Set[ℕ]]
{
    let a: Seq[Set[ℕ]] ≔ mp(xs, x ↦ u(x))
    a
}
"""
HELD["枝で選んだ数の列"] = CALLS + """fn f(xs: Seq[ℕ], n: ℕ): Seq[ℕ] ≔ mp(xs, i ↦ if i ≥ n then i + 1 else i)
"""
HELD["項目の最大"] = CALLS + """fn f(ws: Seq[W]): ℕ ≔ rd(ws, 0, (o, w) ↦ if w.r.n > o then w.r.n else o)
"""
HELD["部分を写す"] = COPIES + """fn f(x: Expr): Expr ≔ x with { parts ≔ mp(x.parts, y ↦ f(y)) }
"""
HELD["種類を変えて写す"] = COPIES + """fn k(x: Expr): Kind
    post formed(result, x.parts)
≔ match x.kind {
    Leaf(n) ↦ Leaf(n + 1)
    Mat(ps) ↦ Mat(ps)
    _ ↦ x.kind
}
fn f(x: Expr): Expr ≔ x with { kind ≔ k(x), parts ≔ mp(x.parts, y ↦ y) }
"""
LOOSE["負になり得る写し"] = CALLS + "fn f(xs: Seq[ℕ]): Seq[ℕ] ≔ mp(xs, x ↦ x − 1)\n"
LOOSE["一部だけ負の写し"] = CALLS + "fn f(ws: Seq[W]): Seq[ℕ] ≔ fl(ws, w ↦ [w.r.n, w.r.m])\n"
LOOSE["部分を減らす写し"] = COPIES + "fn f(x: Expr): Expr ≔ x with { parts ≔ [x.parts[i] | i ∈ indices(x.parts) ∧ i > 0] }\n"

# 検査を残さず受理するもの。型引数を広げると、正しいプログラムを断ることになる。
HELD["引数のない関数の値"] = "fn f(g: fn(): ℕ): ℕ ≔ g() + 1\n"

# 枝で選んだ値を受け取った後の契約。枝の中で呼び出した関数の post と、match で選んだケースが、合流した後にも要る。
# 名前、f の戻り値についての正しい条件、誤った条件、本体
CHOICES = """type K ≔ A | B(ℕ) | D(ℕ)
fn kind(n: ℕ): K
    post result = (if n = 0 then A else if n < 5 then B(n) else D(n))
≔ if n = 0 then A else if n < 5 then B(n) else D(n)
fn up(n: ℕ): ℕ
    post result = n
≔ n
"""
RIGHT, OFF = "(if n = 0 then 7 else n + 1)", "(if n = 0 then 8 else n + 1)"
ARMS = "    let k: K ≔ kind(n)\n    let b: ℕ ≔ match k {\n        A ↦ %s\n        B(j) ↦ %s\n        D(j) ↦ %s\n    }\n    b"
JOINED = {
    "if の枝の値": "    let b: ℕ ≔ if n = 0 then 7 else n + 1\n    b",
    "if の枝の呼び出し": "    let b: ℕ ≔ if n = 0 then up(7) else up(n + 1)\n    b",
    "三つの枝の呼び出し": "    let b: ℕ ≔ if n = 0 then up(7) else if n < 5 then up(n + 1) else up(n + 1)\n    b",
    "match の枝の値": ARMS % ("7", "j + 1", "j + 1"),
    "match の枝の呼び出し": ARMS % ("up(7)", "up(j + 1)", "up(j + 1)"),
}

# 取引の結果について本体で分かったことを、取引の外で使う。入口の契約と、その本体。
LEDGER = """tx Ledger {
    total: ℕ

    fn add(n: ℕ): ℕ
        post ¬failed
        post result = n
        post after = before with { total ≔ before.total + n }
    fn take(n: ℕ): ℕ
        may fail
        post failed ⇔ before.total < n
        post result = n
        post ¬failed ⇒ after = before with { total ≔ before.total − n }
    fn seek(n: ℕ): ℕ or none
        post ¬failed
        post after = before
        defined ⇔ n < 5
        post result = n + 1
}
"""
MODEL = """type K ≔ A | B(ℕ)
type Reply ≔ Ok(ℕ) | Bad
fn kind(n: ℕ): K
    post result = (if n = 0 then A else B(n))
"""
ENDED = {
    "値": ("post result = n", "post result = n + 1", "    tx db as s { s!add(n) }"),
    "束縛した値": ("post result = n + 1", "post result = n + 2", "    let a: ℕ ≔ tx db as s { s!add(n) }\n    a + 1"),
    "二つの取引": ("post result = n + n", "post result = n", "    let a: ℕ ≔ tx db as s { s!add(n) }\n    let b: ℕ ≔ tx db as r { r!add(a) }\n    a + b"),
    "if": ("post result = (if n > 3 then n else 1)", "post result = (if n > 4 then n else 1)", "    tx db as s { if n > 3 then s!add(n) else s!add(1) }"),
    "途中の ret": ("post result = (if n > 3 then n else 1)", "post result = n", "    let a: ℕ ≔ tx db as s {\n        let b: ℕ ≔ s!add(1)\n        if n > 3 then ret n\n        else b\n    }\n    a"),
    "失敗する条件": ("failed ⇔ n > 3", "failed ⇔ n > 4", "    tx db as s {\n        let a: ℕ ≔ s!add(n)\n        if a > 3 then fail a else a\n    }"),
    "失敗しないときの値": ("may fail\n    post ¬failed ⇒ result = n", "may fail\n    post ¬failed ⇒ result = n + 1", "    tx db as s { s!take(n) }"),
    "不在": ("post result = (if n < 5 then n + 1 else 0)", "post result = (if n < 5 then n else 0)", "    tx db as s { s!seek(n) } or 0"),
    "本体の ?": ("post result = (if n < 5 then n + 1 else 9)", "post result = (if n < 6 then n + 1 else 9)", "    tx db as s {\n        let a: ℕ ≔ s!seek(n)?\n        a\n    } or 9"),
    "別の取引でやり直す": ("post result = n", "post result = n + 1", "    if let a: ℕ ≔ tx db as s { s!take(n) } then a else tx db as s { s!add(1) }"),
    "組": ("post result = n + 1", "post result = n", "    let (a: ℕ, b: ℕ) ≔ tx db as s {\n        let a: ℕ ≔ s!add(n)\n        (a, 1)\n    }\n    a + b"),
    "真偽": ("post result = (if n > 3 then 1 else 0)", "post result = (if n > 4 then 1 else 0)", "    let a: Bool ≔ tx db as s {\n        let a: ℕ ≔ s!add(n)\n        a > 3\n    }\n    if a then 1 else 0"),
    "match": ("post result = (if n = 0 then 7 else n + 1)", "post result = (if n = 0 then 8 else n + 1)",
        "    let k: m.K ≔ m.kind(n)\n    tx db as s {\n        match k {\n            m.A ↦ s!add(7)\n            m.B(j) ↦ s!add(j + 1)\n        }\n    }"),
    "取り消したケース": ("post result = (if n > 3 then 7 else n + 1)", "post result = (if n > 3 then 8 else n + 1)",
        "    let r: m.Reply ≔ tx db as s {\n        let a: ℕ ≔ s!add(n)\n        if a > 3 then fail m.Bad\n        else m.Ok(a + 1)\n    }\n    match r {\n        m.Ok(a) ↦ a\n        m.Bad ↦ 7\n    }"),
}


# 正しい書き方と、そこから一か所だけ変えた誤った書き方。名前、変える前、変えた後、本体
WAITS = """type K ≔ M(Seq[ℕ]) | N
fn h(k: K, xs: Seq[ℕ]): Bool
    post result = (match k {
        M(ps) ↦ ∀i ∈ indices(ps). i + 1 ∈ indices(xs)
        _ ↦ true
    })
≔ match k {
    M(ps) ↦ ∀i ∈ indices(ps). i + 1 ∈ indices(xs)
    _ ↦ true
}
"""
KEYS = """record P {
    keys: Set[ℕ]
    at: keys → ℕ
}
"""
SPREAD = """fn fl[A, B](xs: Seq[A], f: fn(x: A): Seq[B]): Seq[B]
≔ if 0 ∉ indices(xs) then [] else f(xs[0]) ++ fl([xs[i] | i ∈ indices(xs) ∧ i > 0], f)
"""
COPIED = """type Kind ≔ Leaf(ℕ) | One | Two | Mat(Seq[ℕ]) | Rec(Seq[Text])
fn formed(k: Kind, xs: Seq[Expr]): Bool
    post result = (match k {
        One ↦ 0 ∈ indices(xs)
        Two ↦ 0 ∈ indices(xs) ∧ 1 ∈ indices(xs)
        Mat(ps) ↦ 0 ∈ indices(xs) ∧ (∀i ∈ indices(ps). i + 1 ∈ indices(xs))
        Rec(ns) ↦ indices(ns) = indices(xs)
        _ ↦ true
    })
≔ match k {
    One ↦ 0 ∈ indices(xs)
    Two ↦ 0 ∈ indices(xs) ∧ 1 ∈ indices(xs)
    Mat(ps) ↦ 0 ∈ indices(xs) ∧ (∀i ∈ indices(ps). i + 1 ∈ indices(xs))
    Rec(ns) ↦ indices(ns) = indices(xs)
    _ ↦ true
}
proof ends(k: Kind, xs: Seq[Expr])
    post formed(k, xs)↓
{ auto }
record Expr {
    kind: Kind
    parts: {xs ∈ Seq[Expr] | formed(kind, xs)}
    more: Seq[Expr]
}
fn mp[A, B](xs: Seq[A], f: fn(x: A): B): Seq[B]
    post indices(result) = indices(xs)
≔ [f(xs[i]) | i ∈ indices(xs)]
fn f(x: Expr): Expr
{
    let k: Kind ≔ match x.kind {
        Leaf(n) ↦ Leaf(n + 1)
        Mat(ps) ↦ Mat(ps)
        _ ↦ x.kind
    }
    x with { kind ≔ k, parts ≔ mp(x.parts, y ↦ y) }
}
"""
PAIRS = {
    "契約の中の ∀": ("xs[j + 1]", "xs[j + 2]", WAITS + """fn f(k: K, xs: Seq[ℕ], j: ℕ): ℕ
    pre h(k, xs)
≔ match k {
    M(ps) ↦ if j ∈ indices(ps) then xs[j + 1] else 0
    _ ↦ 0
}
"""),
    "枝の中で確かめた ∀": ("xs[j + 1]", "xs[j + 2]", WAITS + """fn f(k: K, xs: Seq[ℕ], j: ℕ): ℕ
≔ match k {
    M(ps) ↦ if h(k, xs) ∧ j ∈ indices(ps) then xs[j + 1] else 0
    _ ↦ 0
}
"""),
    "内包表記の鍵": ("at[xs[i]]", "at[xs[i] + 1]", KEYS + """fn f(p: P, xs: Seq[ℕ], i: ℕ): P
    pre p.keys = { xs[i] | i ∈ indices(xs) }
    pre i ∈ indices(xs)
≔ p with { at[xs[i]] ≔ 3 }
"""),
    "選んで作った要素": ("result[i] = 2", "result[i] = 3", """fn f(xs: Seq[ℕ], i: ℕ): Seq[ℕ]
    pre i ∈ indices(xs)
    post result[i] = 2
≔ [if k = i then 2 else xs[k] | k ∈ indices(xs)]
"""),
    "一次式の鍵": ("at[2 × i + 1]", "at[2 × i]", KEYS + """fn f(p: P, xs: Seq[ℕ], i: ℕ): P
    pre p.keys = { 2 × k + 1 | k ∈ indices(xs) }
    pre i ∈ indices(xs)
≔ p with { at[2 × i + 1] ≔ 3 }
"""),
    "呼び出しで作った鍵": ("at[g(xs[i])]", "at[xs[i]]", KEYS + """fn f(xs: Seq[ℕ], g: fn(x: ℕ): ℕ): P
{
    let keys: Set[ℕ] ≔ { g(xs[i]) | i ∈ indices(xs) }
    fn go(i: ℕ, out: P): P
        pre out.keys = keys
    ≔ if i ∉ indices(xs) then out else go(i + 1, out with { at[g(xs[i])] ≔ i })
    go(0, P { keys ≔ keys, at ≔ { k ↦ 0 | k ∈ keys } })
}
"""),
    "列の列を写す": ("k ↦ k", "k ↦ [k[i] − 1 | i ∈ indices(k)]", SPREAD + "fn f(a: Seq[ℕ]): Seq[ℕ] ≔ fl([a, a], k ↦ k)\n"),
    "選んだ種類で写す": ("        Leaf(n) ↦ Leaf(n + 1)", "        Leaf(n) ↦ if n = 0 then One else Leaf(n)", COPIED),
}


def joined(post, body):
    return {"m.spec.wh": f"fn f(n: ℕ): ℕ\n    post result = {post}\n", "m.wh": f"{CHOICES}impl fn f(n: ℕ): ℕ\n{{\n{body}\n}}\n"}


def ended(contract, body):
    head = "entry fn main(db: ledger.Ledger; n: ℕ): ℕ !{tx(db!add, db!take, db!seek)}"
    return {
        "ledger.tx.wh": LEDGER, "bank.platform.wh": f"use ledger\n\n{head}\n    {contract}\n", "m.spec.wh": MODEL,
        "m.wh": "impl fn kind(n: ℕ): K ≔ if n = 0 then A else B(n)\n",
        "main.entry.wh": f"on bank\n{'use m' if 'm.' in body else ''}\n\n{head.replace('entry', 'impl')}\n{{\n{body}\n}}\n",
    }


def left(spec, body, kind="contract "):
    """残った検査の数。拒否されたら、その理由。spec がファイルの名前と中身なら、そのまま使う。"""
    with tempfile.TemporaryDirectory() as folder:
        for name, text in (spec if isinstance(spec, dict) else {"m.spec.wh": spec, "m.wh": body}).items():
            (Path(folder) / name).write_text(text)
        ran = subprocess.run([COMPILER, "check", folder], capture_output=True, text=True, timeout=20)
    if ran.returncode:
        return ran.stderr.strip() or "拒否"
    # isFormed 自身の契約は、ここでは調べない。
    return sum(x.startswith(kind) and not x.startswith("contract m.isFormed ") for x in ran.stdout.splitlines())


def main():
    good = [(k, SPEC, BODY + v) for k, v in TREES.items()] + [(k, "", KINDS + v) for k, v in SMALL.items()]
    good += [(k, "", v, "check ") for k, v in HELD.items()]
    bad = [(k, SPEC, BODY + v) for k, v in WRONG.items()] + [(k, "", v, "check ") for k, v in LOOSE.items()]
    good += [(k, joined(RIGHT, v), "") for k, v in JOINED.items()] + [(k, ended(x[0], x[2]), "") for k, x in ENDED.items()]
    bad += [(k, joined(OFF, v), "") for k, v in JOINED.items()] + [(k, ended(x[1], x[2]), "") for k, x in ENDED.items()]
    good += [(k, "", v, ("contract m.f", "contract m.go", "check ")) for k, (_, _, v) in PAIRS.items()]
    bad += [(k, "", v.replace(x, y), ("contract m.f", "contract m.go", "check ")) for k, (x, y, v) in PAIRS.items()]
    with ThreadPoolExecutor(4) as pool:
        found = list(pool.map(lambda x: left(*x[1:]), good + bad))
    wrong = [f"{x[0]}: {n}" for x, n in zip(good, found) if n != 0]
    wrong += [f"{x[0]}: 示せたことになっている" for x, n in zip(bad, found[len(good):]) if n == 0]
    print("\n".join(wrong + [f"wheel1 cases: 例 {len(good)}、誤った例 {len(bad)}、違い {len(wrong)}"]))
    sys.exit(bool(wrong))


main()
