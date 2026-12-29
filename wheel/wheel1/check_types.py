"""wheel1 の型検査をビルドし、仕様 05 の照合モデル、渡したコンパイラ、手で決めた答えと比べる。

    python3 -B wheel/wheel1/check_types.py <コンパイラの実行ファイル> [<clang の引数>...]

- モデルの適合例と、その字句を無作為に入れ替えたもの: 受理と拒否、選んだ公開宣言をモデルと比べる。
- wheel1 のソースと下の WRITTEN、その字句を入れ替えたもの: 渡したコンパイラが受理したものは受理し、
  型、名前、引数、不在で拒否したものは拒否する。
- 下の WRITTEN: 拒否の理由も含めて、書いた答えと比べる。

所属と契約が成り立つかは、ここでは比べない。
"""
import amount
from amount import CORES, QUICK, many, module
from collections import Counter
from concurrent.futures import ProcessPoolExecutor
import contextlib
import io
import os
from pathlib import Path
import random
import re
import shutil
import subprocess
import sys
import tempfile

HERE = Path(__file__).resolve().parent
sys.path[:0] = [str(HERE.parent / "design"), str(HERE)]
import check_operations  # noqa: E402
import check_typing  # noqa: E402
import names  # noqa: E402
from check_lexical import Invalid, scan  # noqa: E402
from check_modules import InvalidModule  # noqa: E402
from check_pairing import text_of  # noqa: E402
from check_parser import Shown  # noqa: E402
from type_rules import Check  # noqa: E402

MODEL_CHANGES, OWN_CHANGES, WRITTEN_CHANGES = map(many, (2500, 700, 2500))
# 渡したコンパイラの拒否のうち、所属と契約の判定によらないもの
SHAPE_RULES = {"syntax", "type", "name", "arguments", "absence", "visibility", "duplicate", "implementation", "signature"}

HEADER = """entity P
type S ≔ Box(ℕ, ℤ) | Row(Seq[S]) | Dot
type Only ≔ Only(ℤ)
type Tree[T] ≔ Leaf | Fork(T, Tree[T], Tree[T])
type Small ≔ { n ∈ ℕ | n < 10 }
type Hp ≔ Hp(ℕ)
type Damage ≔ Damage(ℕ)
record R { x: ℤ, name: Text }
record Fun { act: fn(ℤ): Bool }
record Pair[A, B] { left: A, right: B }
record Bag { ps: Set[P], hp: ps → ℕ }
"""
HELPERS = """
fn len[T](xs: Seq[T]): ℕ
    failed ⇔ false
{ len(xs) }

fn first[T](xs: Seq[T]): T or none
    failed ⇔ false
{ if 0 ∈ indices(xs) then xs[0] else ret none }

fn same[T: Eq](a: T, b: T): Bool
    failed ⇔ false
{ a = b }

fn pick(n: ℤ): ℤ
    failed ⇔ false
{ n }

fn pick(s: Text): Text
    failed ⇔ false
{ s }

fn over(xs: Seq[ℤ]): ℤ
    failed ⇔ false
{ 0 }

fn over(xs: Seq[Bool]): ℤ
    failed ⇔ false
{ 1 }

fn (−)(h: Hp, d: Damage): Hp
    failed ⇔ false
{ h }

fn gone(n: ℤ): S or none
    failed ⇔ false
{ ret none }
"""
# 集まりを使わない小さなもの
PLAIN_HEADER = """type S ≔ Box(ℕ, ℤ) | Row(Seq[S]) | Dot
type Only ≔ Only(ℤ)
type Small ≔ { n ∈ ℕ | n < 10 }
record R { x: ℤ, name: Text }
"""
PLAIN_HELPERS = """
fn len(s: Text): ℕ
    failed ⇔ false
{ lenFrom(s, 0) }

fn lenFrom(s: Text, i: ℕ): ℕ
    failed ⇔ false
{ if i ∈ indices(s) then lenFrom(s, i + 1) else i }

fn first(xs: Seq[ℤ]): ℤ or none
    failed ⇔ false
{ if 0 ∈ indices(xs) then xs[0] else ret none }

fn pick(n: ℤ): ℤ
    failed ⇔ false
{ n }

fn pick(s: Text): Text
    failed ⇔ false
{ s }

fn gone(n: ℤ): S or none
    failed ⇔ false
{ if n > 0 then Dot else ret none }
"""
# 無作為に変える元。どれも型を調べ終える。
PLAIN = """
(n: ℤ, s: Text): ℤ | let a: ℤ ≔ n + 1; let b: ℕ ≔ len(s); a × b − n
(n: ℤ, s: Text): Bool | n < 1 ∧ ¬(s = "a") ∨ len(s) ≥ 2
(n: ℤ, s: Text): Text | if n > 0 ∧ 0 ∈ indices(s) then [s[0]] ++ s else pick("x" ++ s)
(n: ℤ, s: Text): ℤ or none | let x: ℤ ≔ first([n, 1])?; pick(x) + n
(n: ℤ, s: Text): ℤ or none | if n > 0 then first([n]) else ret none
(n: ℤ, s: Text): ℤ | if let x: ℤ ≔ first([n]) then x + 1 else n
(t: S, n: ℤ): ℤ | match t { Box(a, b) ↦ a + b; Row(_) ↦ n; Dot ↦ 2 }
(t: S, n: ℤ): S | match t { Box(a, _) ↦ Box(a, n); _ ↦ Row([t, Dot]) }
(t: S, n: ℤ): S | let Box(a, b) ≔ t?; Box(a, b + n)
(t: S, n: ℤ): S or none | let u: S ≔ gone(n)?; if u = t then none else Row([u])
(o: Only, r: R): ℤ | let Only(n) ≔ o; n + r.x
(o: Only, r: R): R | R { x ≔ r.x + 1, name ≔ r.name ++ "a" }
(o: Only, r: R): Only | if r.x ∈ {1, 2} then Only(r.x) else o
(r: R, c: Char): Bool | let Code(n) ≔ c; n > r.x ∧ r.name ≠ "" ∧ n ∈ ℕ
(n: Small, r: R): ℤ | (if n = 1 then r.x else n) + 1
"""


# シグネチャ、本体、答え。答えは ok、理由、未対応。
WRITTEN = """
(n: ℤ): ℤ | n | ok
(n: ℤ): ℕ | n | ok
(n: ℤ): ℚ | n | TypeMismatch
(n: ℤ): ℚ | n × 1.5 | ok
(n: ℤ): ℚ | n ÷ 2 | ok
(n: ℤ): ℤ | n ÷ 2 | TypeMismatch
(n: ℤ): Bool | n = 1.0 | TypeMismatch
(n: ℤ): Bool | n < 1.0 | TypeMismatch
(n: ℤ): Bool | n < 1 ∧ ¬(n = 3) | ok
(n: ℤ): Bool | n < 1 ∧ n | TypeMismatch
(n: ℤ): Bool | ¬n | TypeMismatch
(n: ℤ): ℤ | −n | ok
(n: Bool): Bool | −n | TypeMismatch
(s: Text): Text | s ++ "x" ++ [Code(65)] | ok
(s: Text): Text | s ++ [1] | TypeMismatch
(s: Text): Text | s + s | TypeMismatch
(s: Text): Char | s[0] | ok
(s: Text): Char | s["a"] | TypeMismatch
(n: ℤ): ℤ | n[0] | TypeMismatch
(n: ℤ): ℤ | [][0] | ok
(n: ℤ): ℤ | len([][0]) | NeedType
(n: ℤ): Bool | [] = [] | NeedType
(n: ℤ): Bool | [] = [1] | ok
(n: ℤ): Seq[Seq[ℤ]] | [[], [n], []] | ok
(n: ℤ): Seq[Seq[ℤ]] | [[], [n], [true]] | TypeMismatch
(n: ℤ): Seq[ℤ] | [n, 1.5] | TypeMismatch
(n: ℤ): ℕ | len([]) | NeedType
(n: ℤ): ℕ | len([[]]) | NeedType
(n: ℤ): ℕ | len([[], [n]]) | ok
(n: ℤ): ℕ | len(n) | NoMatch
(n: ℤ): ℕ | len([n], [n]) | NoMatch
(n: ℤ): ℤ | first([n]) | NeedValue
(n: ℤ): ℤ | first([n]) or 0 | ok
(n: ℤ): ℤ | first([n]) or true | TypeMismatch
(n: ℤ): ℤ or none | first([n]) | ok
(n: ℤ): ℤ or none | first([true]) | TypeMismatch
(n: ℤ): ℤ or none | first([]) | ok
(n: ℤ): ℤ or none | first([n]) + 1 | NeedValue
(n: ℤ): ℤ or none | ret first([n]) | NeedValue
(n: ℤ): ℤ or none | if n > 0 then first([n]) else ret none | ok
(n: ℤ): ℤ or none | if n > 0 then none else n | ok
(n: ℤ): ℤ | if n > 0 then none else n | NoAbsence
(n: ℤ): ℤ | ret none | NoAbsence
(n: ℤ): ℤ or none | let x: ℤ ≔ first([n])?; x | ok
(n: ℤ): ℤ | let x: ℤ ≔ first([n])?; x | NoAbsence
(n: ℤ): ℤ or none | let x: ℤ ≔ n?; x | NoAbsence
(n: ℤ): ℤ or none | let x: ℤ ≔ first([n]); x | NeedValue
(n: ℤ): ℤ | let x: Text ≔ n; n | TypeMismatch
(n: ℤ): ℤ | let x: Small ≔ n; x + 1 | ok
(n: ℤ): ℤ | let x: Missing ≔ n; x | Unknown
(n: ℤ): ℤ | let (a: ℤ, _: Text) ≔ (n, "x"); a | ok
(n: ℤ): ℤ | let (a: ℤ, b: Text) ≔ (n, n); a | TypeMismatch
(n: ℤ): ℤ | let (a: ℤ, b: Text) ≔ (n, "x", n); a | TypeMismatch
(n: ℤ): Bool | same([n], []) | ok
(n: ℤ): Bool | same(n, true) | NoMatch
(a: Fun, b: Fun): Bool | a = b | NeedEq
(a: Fun, b: Fun): Bool | same(a, b) | NeedEq
(a: Fun, b: Fun): Bool | [a] = [b] | NeedEq
(a: Fun): Set[Fun] | {a} | NeedEq
(a: Tree[ℤ], b: Tree[ℤ]): Bool | a = b | ok
(a: Tree[Fun], b: Tree[Fun]): Bool | a = b | NeedEq
(a: Pair[ℤ, Fun], b: Pair[ℤ, Fun]): Bool | a = b | NeedEq
(a: Pair[ℤ, Text], b: Pair[ℤ, Text]): Bool | a = b | ok
[T](a: T, b: T): Bool | a = b | NeedEq
[T](s: Set[T], a: T, b: T): Bool | a = b ∨ a ∈ s | ok
[K, V](m: K ⇀ V, a: K, b: K): Bool | a = b | ok
[K, V](m: K ⇀ V, a: V, b: V): Bool | a = b | NeedEq
[T: Eq](a: T, b: T): Bool | a = b | ok
[T: Eq](a: T, b: T): Bool | same([a], [b]) | ok
[T](a: T, b: T): Bool | same(a, b) | NeedEq
[T](a: T, b: ℤ): T | b | TypeMismatch
[T, U](a: T, b: U): Seq[T] | [a, b] | TypeMismatch
[T](a: T): T or none | first([a]) | ok
(n: ℤ): ℤ | pick(n) | ok
(n: ℤ): Text | pick(n) | TypeMismatch
(n: ℤ): Text | pick("a") | ok
(n: ℤ): ℤ | pick(true) | NoMatch
(n: ℤ): Text | pick([]) | ok
(n: ℤ): ℤ | over([]) | Ambiguous
(n: ℤ): ℤ | over([n]) | ok
(n: ℤ): ℤ | missing(n) | Unknown
(n: ℤ): ℤ | n(1) | TypeMismatch
(h: Hp, d: Damage): Hp | h − d | ok
(h: Hp, d: Damage): Hp | d − h | NoMatch
(h: Hp, d: Damage): Hp | h − 1 | NoMatch
(h: Hp, d: Damage): Hp | h + d | NoMatch
(h: Hp, d: Damage): Damage | h − d | TypeMismatch
(r: R): ℤ | r.x | ok
(r: R): ℤ | r.name | TypeMismatch
(r: R): ℤ | r.missing | TypeMismatch
(n: ℤ): ℤ | n.x | TypeMismatch
(n: ℤ): R | R { x ≔ n, name ≔ "a" } | ok
(n: ℤ): R | R { name ≔ "a", x ≔ n } | ok
(n: ℤ): R | R { x ≔ n } | Arguments
(n: ℤ): R | R { x ≔ n, name ≔ "a", x ≔ n } | Arguments
(n: ℤ): R | R { x ≔ n, name ≔ n } | TypeMismatch
(n: ℤ): R | R { x ≔ n, other ≔ n } | TypeMismatch
(n: ℤ): S | S { x ≔ n } | TypeMismatch
(n: ℤ): ℤ | (R { x ≔ n, name ≔ [] }).x | ok
(n: ℤ): Pair[ℤ, Text] | Pair { left ≔ n, right ≔ [] } | ok
(n: ℤ): Pair[ℤ, Text] | Pair { left ≔ n, right ≔ n } | TypeMismatch
(p: Pair[ℤ, Text]): Text | p.right | ok
(p: Pair[ℤ, Text]): Text | p.left | TypeMismatch
(p: Pair[ℤ]): ℤ | p.left | Arity
(p: Pair): ℤ | 0 | Arity
(p: R[ℤ]): ℤ | 0 | Arity
(p: Seq): ℤ | 0 | Arity
(n: ℤ): S | Box(n, n) | ok
(n: ℤ): S | Box(n) | Arguments
(n: ℤ): S | Box(n, true) | TypeMismatch
(n: ℤ): S | Row([]) | ok
(n: ℤ): S | Row([Dot, Box(1, 2)]) | ok
(n: ℤ): S | Dot(n) | Arguments
(n: ℤ): S | Row | Arguments
(n: ℤ): Tree[ℤ] | Fork(n, Leaf, Leaf) | ok
(n: ℤ): Tree[Bool] | Fork(n, Leaf, Leaf) | TypeMismatch
(n: ℤ): Bool | Leaf = Leaf | NeedType
(n: ℤ): Tree[ℤ] | Fork(n, Fork(true, Leaf, Leaf), Leaf) | TypeMismatch
(t: Tree[ℤ]): ℤ | match t { Leaf ↦ 0; Fork(n, _, _) ↦ n } | ok
(t: Tree[Text]): ℤ | match t { Leaf ↦ 0; Fork(n, _, _) ↦ n } | TypeMismatch
(t: Tree[ℤ]): Tree[ℤ] | match t { Leaf ↦ Leaf; Fork(_, a, _) ↦ a } | ok
(s: S): ℤ | match s { Box(n, m) ↦ n + m; Row(_) ↦ 1; Dot ↦ 2 } | ok
(s: S): ℤ | match s { Box(n, _) ↦ n; _ ↦ 2 } | ok
(s: S): ℤ | match s { Box(n, _) ↦ n; Dot ↦ 2 } | LeavesOut
(s: S): ℤ | match s { Dot ↦ 2; Dot ↦ 3; _ ↦ 1 } | BadPattern
(s: S): ℤ | match s { _ ↦ 2; Dot ↦ 3 } | BadPattern
(s: S): ℤ | match s { Box(n) ↦ n; _ ↦ 2 } | Arguments
(s: S): ℤ | match s { Box(_, _) ↦ true; _ ↦ 2 } | TypeMismatch
(s: S): ℤ | match s { Leaf ↦ 1; _ ↦ 2 } | TypeMismatch
(s: S): ℤ | match s { Other ↦ 1; _ ↦ 2 } | Unknown
(s: S): ℤ | match s { pick(_) ↦ 1; _ ↦ 2 } | Syntax
(s: S): ℤ | match s { Row(xs) ↦ len(xs); _ ↦ 2 } | ok
(s: S): ℤ | match s { Row(_, _) ↦ 1; _ ↦ 2 } | Arguments
(s: Tree[Only]): ℤ | match s { Fork(Only(n), _, _) ↦ n; _ ↦ 2 } | ok
(Dot: ℤ, s: S): ℤ | match s { Dot ↦ 1; _ ↦ 2 } | BadPattern
(n: ℤ): ℤ | match n { _ ↦ 2 } | ok
(s: S): ℤ or none | match s { Dot ↦ none; _ ↦ 2 } | ok
(s: S): ℤ | (match s { Dot ↦ 1; _ ↦ 2 }) + 1 | ok
(s: S): ℤ | len(match s { Dot ↦ [1]; _ ↦ [] }) | ok
(s: S): ℤ | len(match s { Dot ↦ []; _ ↦ [] }) | NeedType
(s: S): ℤ | len(if s = Dot then [] else [true]) | ok
(s: S): ℤ | (if s then 1 else 2) + 1 | TypeMismatch
(s: S): ℤ | (if s = Dot then 1 else 2.0) + 1 | TypeMismatch
(s: S): S | let Box(_, _) ≔ s?; Dot | ok
(s: S): S | let Box(n, _) ≔ s?; Dot | Unused
(s: S): S | let Box(_, _) ≔ s; Dot | LeavesOut
(s: S): ℤ | let Box(n, _) ≔ s?; n | TypeMismatch
(s: S): ℤ | let Only(n) ≔ s?; n | TypeMismatch
(s: Only): ℤ | let Only(n) ≔ s; n | ok
(s: Only): ℤ | let Only(n) ≔ s?; n | NoAbsence
(s: Only): ℤ | let Only(n, _) ≔ s; n | Arguments
(t: Tree[ℤ]): Tree[ℤ] | let Fork(_, a, _) ≔ t?; a | ok
(t: Tree[ℤ]): Tree[Bool] | let Fork(_, _, _) ≔ t?; Leaf | ok
(t: Tree[ℤ]): Tree[Bool] | let Leaf ≔ t?; Leaf | TypeMismatch
(n: ℤ): S or none | let Box(_, _) ≔ gone(n)?; Dot | ok
(n: ℤ): S | let Box(_, _) ≔ gone(n)?; Dot | NoAbsence
(c: Char): ℤ | let Code(n) ≔ c; n | ok
(c: Text): ℤ | let Code(n) ≔ c; n | TypeMismatch
(n: ℤ): ℤ | if let x: ℤ ≔ first([n]) then x else 0 | ok
(n: ℤ): ℤ | if let x: ℤ ≔ first([n]) then 1 else x | Unknown
(n: ℤ): ℤ | if let x: Text ≔ first([n]) then 1 else 0 | TypeMismatch
(n: ℤ): ℤ | let a: ℤ ≔ n; let a: Text ≔ "x"; len(a) | ok
(n: ℤ): Bool | n ∈ ℕ ∧ n ∉ Small | ok
(n: ℤ): Bool | n ∈ Text | TypeMismatch
(n: ℤ): Bool | [n] ∈ Seq[ℕ] | ok
(n: ℤ): Bool | n ∈ {1, 2} | ok
(n: ℤ): Bool | n ∈ {true} | TypeMismatch
(n: ℤ): Bool | n ∈ [1] | TypeMismatch
(n: ℤ): Bool | n ∈ ∅ | ok
(n: ℤ): Bool | ∅ = ∅ | NeedType
(n: ℤ): Bool | n ∈ indices([true]) | ok
(n: ℤ): Bool | n ∈ indices(n) | TypeMismatch
(b: Bag, p: P): ℤ | b.hp[p] | ok
(b: Bag, p: P): ℤ | b.hp[1] | TypeMismatch
(b: Bag, p: P): Bool | p ∈ b.ps ∧ p ∈ dom(b.hp) | ok
(b: Bag, p: P): Set[P] | (b.ps ∪ {p}) ∖ ∅ | ok
(b: Bag, p: P): Bool | b.ps ⊆ {p} | ok
(b: Bag, p: P): Set[P] | b.ps ∪ {1} | TypeMismatch
(n: ℤ): ℤ → Text | {n ↦ "a", 2 ↦ ""} | ok
(n: ℤ): ℤ → Text | {n ↦ "a", true ↦ ""} | TypeMismatch
(n: ℤ): ℤ → Text | {n ↦ "a"} ∪ {2 ↦ "b"} | ok
(n: ℤ): ℤ → Text | {n ↦ "a"} ∩ {2 ↦ "b"} | TypeMismatch
(xs: Seq[ℤ]): ℤ | ∑(i ∈ indices(xs)) xs[i] | ok
(xs: Seq[ℤ]): ℤ | ∑(i ∈ indices(xs) \u2223 xs[i] > 0) xs[i] | ok
(xs: Seq[ℤ]): ℤ | ∑(i ∈ indices(xs) \u2223 xs[i]) xs[i] | TypeMismatch
(xs: Seq[Bool]): ℤ | ∑(i ∈ indices(xs)) xs[i] | TypeMismatch
(xs: Seq[ℤ]): Set[ℤ] | ⋃(i ∈ indices(xs)) {xs[i]} | ok
(xs: Seq[ℤ]): Set[ℤ] | ⋃(i ∈ indices(xs)) xs[i] | TypeMismatch
(xs: Seq[ℤ]): Bool | ∀i ∈ indices(xs). xs[i] > 0 | ok
(xs: Seq[ℤ]): Bool | ∀i ∈ indices(xs). xs[i] | TypeMismatch
(xs: Seq[ℤ]): Bool | ∃i, j ∈ indices(xs). xs[i] = xs[j] | ok
(xs: Seq[ℤ]): Bool | ∀i ∈ xs. true | TypeMismatch
(xs: Seq[ℤ]): Bool | ∀s ⊆ indices(xs). 0 ∈ s | ok
(xs: Seq[ℤ]): Bool | ∀n ∈ ℕ. n ≥ 0 | ok
(xs: Seq[ℤ]): Seq[Bool] | [ xs[i] > 0 \u2223 i ∈ indices(xs) ] | ok
(xs: Seq[ℤ]): Seq[ℤ] | [ x \u2223 x ∈ {1, 2} ] | WrongKind
(xs: Seq[ℤ]): Set[ℤ] | { x ∈ indices(xs) \u2223 x > 1 } | ok
(xs: Seq[ℤ]): Set[Text] | { x ∈ indices(xs) \u2223 x > 1 } | TypeMismatch
(xs: Seq[ℤ]): Set[Bool] | { xs[x] = 1 \u2223 x ∈ indices(xs) ∧ x > 1 } | ok
(xs: Seq[ℤ]): Set[Bool] | { xs[x] = 1 \u2223 x ∈ indices(xs) ∧ x } | TypeMismatch
(xs: Seq[ℤ]): ℤ → Bool | { x ↦ true \u2223 x ∈ indices(xs) } | ok
(xs: Seq[ℤ]): ℤ → Bool | { x ↦ x \u2223 x ∈ indices(xs) } | TypeMismatch
(f: Fun, n: ℤ): Bool | f.act(n) | ok
(n: ℤ): ℤ | len | TypeMismatch
(n: ℤ): Fun | Fun { act ≔ (x ↦ true) } | ok
(n: ℤ): Small | n | ok
(x: { n ∈ ℤ \u2223 n > 0 }): ℤ | x | ok
(x: { n ∈ ℤ \u2223 n }): ℤ | x | TypeMismatch
(n: ℤ): (Text, ℤ) | ("a", n) | ok
(n: ℤ): (Text, ℤ) | (n, "a") | TypeMismatch
"""
# 契約の条件
CLAUSES = """
pre n > 0 | ok
pre n | TypeMismatch
post result = n | ok
post result = "x" | TypeMismatch
pre result = n | WrongKind
failed ⇔ n = 0 | ok
failed ⇔ ¬defined | ok
defined ⇔ failed | WrongKind
pre defined | WrongKind
post failed ⇒ result = 0 | ok
failed ⇔ n | TypeMismatch
defined ⇔ n > 0 ∧ half(n)↓ | ok
post half(n) = 1 | NeedValue
post ∀m ∈ ℕ. m < n ⇒ m ≠ result | ok
post ∀m ∈ ℕ. m | TypeMismatch
""".strip().split("\n")


def with_probe(signature, body):
    lines = body.replace("; ", "\n")
    return {"m.spec.wh": HEADER, "m.wh": f"fn probe{signature} {{\n{lines}\n}}\n{HELPERS}"}


def plain():
    bodies = [x.split(" | ")[:2] for x in WRITTEN.strip().split("\n")]
    absent = re.compile(r"\b(Tree|Leaf|Fork|Fun|Pair|Bag|P|Set|same|over|Hp|Damage)\b|^\[|\\|→|∣")
    kept = [x for x in bodies if not absent.search(x[0]) and not absent.search(x[1])]
    for signature, body in [x.split(" | ") for x in PLAIN.strip().split("\n")] * 4 + kept:
        lines = body.replace("; ", "\n")
        yield {"m.spec.wh": PLAIN_HEADER, "m.wh": f"fn probe{signature} {{\n{lines}\n}}\n{PLAIN_HELPERS}"}, ("m.wh",)


def written():
    out = []
    for line in WRITTEN.strip().split("\n"):
        signature, body, answer = line.split(" | ")
        signature, body = signature.replace("\\u2223", "|").replace("∣", "|"), body.replace("\\u2223", "|").replace("∣", "|")
        out.append((with_probe(signature, body), ("m.wh",), answer))
    for line in CLAUSES:
        clause, answer = line.rsplit(" | ", 1)
        out.append(({"m.spec.wh": f"fn half(n: ℤ): ℤ or none\nfn f(n: ℤ): ℤ or none\n    {clause}"}, ("m.spec.wh",), answer))
    for source, answer in (("type A ≔ { n ∈ ℤ | n }", "TypeMismatch"), ("type A ≔ { n ∈ ℤ | n > 0 }", "ok"),
                           ("type A ≔ B(Missing)", "Unknown"), ("type A[T] ≔ B(T) | C\ntype D ≔ E(A)", "Arity"),
                           ("type A[T] ≔ B(T) | C\ntype D ≔ E(A[ℤ])", "ok"), ("type A ≔ B({ n ∈ ℤ | n })", "TypeMismatch"),
                           ("record A { x: ℤ, y ≔ x + 1 }", "ok"), ("record A { x: ℤ, y ≔ z + 1, z ≔ x }", "ok"),
                           ("record A { x: ℤ, y ≔ z + 1, z ≔ y }", "NeedsItself"), ("record A { x: ℤ, y: { n ∈ ℤ | n < x } }", "ok"),
                           ("record A { x: ℤ, y: { n ∈ ℤ | n + x } }", "TypeMismatch")):
        out.append(({"m.spec.wh": source}, ("m.spec.wh",), answer))
    return out


# モデルの適合例

def rendered(t):
    if isinstance(t, str):
        return t
    if t[0] == "or":
        return f"{rendered(t[1])} or none"
    if t[0] == "type":
        return t[2] if t[1] == rendered.module else f"{rendered.aliases[t[1]]}.{t[2]}"
    raise KeyError(t)


def stub(line):
    """自分を呼ぶ実装。形だけなら常に正しい。"""
    name, rest = re.match(r"fn (\(.\)|\w+)(.*)", line).groups()
    depth, start = 0, rest.index("(")
    for end, ch in enumerate(rest[start:], start):
        depth += (ch in "([{") - (ch in ")]}")
        if not depth:
            break
    parts, depth = [""], 0
    for ch in rest[start + 1:end]:
        depth += (ch in "([{") - (ch in ")]}")
        if ch == "," and not depth:
            parts.append("")
        else:
            parts[-1] += ch
    args = [p.split(":")[0].strip() for p in parts if p.strip()]
    call = f" {name[1]} ".join(args) if name[0] == "(" else f"{name}({', '.join(args)})"
    return f"impl {line} ≔ {call}"


def modelled():
    found = []

    def add(scope, source, result):
        module = scope.module
        rendered.module, rendered.aliases = module, {v: k for k, v in scope.aliases.items()}
        files = {p: text_of(s) for p, s in scope.pkg.sources.items() if p.endswith(".wh")}
        if not module.endswith(".spec.wh") or module not in files:
            return
        own = module.replace(".spec.wh", ".wh")
        try:
            ty = "Bool" if result is None else rendered(result)
        except KeyError:
            return
        public = files[module]
        if "proof" in public or "!{" in public:
            return
        uses = "".join(f"{x}\n" for x in public.split("\n") if x.startswith("use "))
        if result is None:
            source = f"probing.any({source})"
        body = f"fn probe(): {ty} {{\n{source}\n}}\n"
        if own in files:
            text = files[own]
            uses = "".join(f"{x}\n" for x in text.split("\n") if x.startswith("use "))
            stubs = "".join(f"{x}\n" for x in text.split("\n") if not x.startswith("use "))
        else:
            lines = [x for x in public.split("\n") if x.startswith("fn ")]
            stubs = "".join(stub(x) + "\n" for x in lines)
        files[own] = f"{uses}use probing\n{body}{stubs}"
        files["probing.spec.wh"] = "fn any[T](x: T): Bool"
        found.append((files, (own,)))

    runs, evaluates = check_typing.run, check_operations.evaluate

    def run(scope, source, result="ℤ"):
        add(scope, source, result)
        return runs(scope, source, result)

    def evaluate(source, scope=check_operations.SCOPE):
        add(scope, source, None)
        return evaluates(source, scope)

    check_typing.run = check_operations.run = run
    check_operations.evaluate = evaluate
    try:
        with contextlib.redirect_stdout(io.StringIO()):
            check_typing.health()
            scope = check_typing.header()
            check_typing.text_alias(scope)
            check_typing.inference(scope)
            check_typing.membership(scope)
            check_typing.indices(scope)
            for f in ("names", "size_functions", "builtin_boundary", "numbers", "logic_and_text", "containers", "operators"):
                getattr(check_operations, f)()
    finally:
        check_typing.run = check_operations.run = runs
        check_operations.evaluate = evaluates
    return found


class Shapes(Check):
    """モデルはケースのパターンを持つ let を扱わない。"""

    def block(self, body, env=None, result=None):
        for op, *parts in body[1:]:
            if op in ("let", "let?") and parts[0][0] not in ("tuple", ":"):
                raise NotImplementedError("a case in let")
        return super().block(body, env, result)


def model(files, roots):
    """形だけを調べる。値の所属と条件は見ない。"""
    try:
        package = names.Package(files, roots).check()
    except Invalid:
        return ("reject", "syntax")
    except InvalidModule as error:
        return ("reject", str(error))
    calls, skipped = {}, None
    for file, unit in package.units.items():
        if file not in roots:
            continue
        scope = names.Scope(package, file)
        for d in unit.declarations:
            if not d.body:
                continue
            check = Shapes(scope)
            check.active = False
            try:
                check.block(*check.function(d))
            except InvalidModule as error:
                return ("reject", str(error))
            except (NotImplementedError, AttributeError, IndexError, KeyError, TypeError, ValueError, AssertionError,
                    RecursionError) as error:
                skipped = repr(error)
                continue
            calls[f"{file}:{d.line}"] = check.calls
    return ("model", skipped) if skipped else ("accept", calls)


# 実行

def write(base, files, roots):
    for path, text in files.items():
        (base / path).parent.mkdir(parents=True, exist_ok=True)
        (base / path).write_text(text, encoding="utf-8")


def wheel1(program, base, files, roots):
    (base / "paths").write_text("\n".join(sorted(files)))
    (base / "roots").write_text("\n".join(roots))
    done = amount.run([program, "host.typing", "@paths", "@paths", "@roots"], cwd=base, stdout=subprocess.PIPE,
                          stderr=subprocess.PIPE)
    text = done.stdout.decode()
    if not text.startswith("ret ") or text == "ret none\n":
        return ("crash", f"{done.returncode} {text[:200]} {done.stderr.decode()[-400:]}")
    kind, value = Shown(text[4:]).value()
    if kind == "Accepted":
        return ("accept", [(s["at"]["file"], s["at"]["at"]["line"], f"{s['target']['file']}:{s['target']['at']['line']}")
                           for s in value])
    at = value["at"]
    return ("reject" if kind == "Rejected" else "unsupported", value["reason"][0],
            f"{value['what']} {at['file']}:{at['at']['line']}:{at['at']['column']}")


def given(compiler, base, roots):
    (base / "paths").unlink()
    (base / "roots").unlink()
    options = [x for r in roots if not r.endswith(".spec.wh") for x in ("--root", r)]
    done = amount.run([compiler, "check", *options, base], stdout=subprocess.PIPE, stderr=subprocess.PIPE)
    return done.stdout.decode().split("\n")[-2] if done.stdout else done.stderr.decode()


def compare(item):
    compiler, program, folder, index, files, roots, way = item
    base = Path(folder, str(index))
    write(base, files, roots)
    a = wheel1(program, base, files, roots)
    if way == "model":
        b = model(files, roots)
        # モデルは、レコードの項目にある関数の呼び出しを扱わない。
        same = a[0] != "crash" and (b[0] == "model" or a[0] == b[0] or a[0] == "unsupported" or b == ("reject", "no match act"))
        if a[0] == b[0] == "accept":
            chosen = [t for _, _, t in a[1]]
            same = chosen == [c for calls in b[1].values() for c in calls]
        kind = b[0]
    elif way == "given":
        b = given(compiler, base, roots)
        rule = b.split(" ")[1] if b.startswith("reject") else ""
        kind = "accept" if b == "accept" else "reject" if rule in SHAPE_RULES else "other"
        # wheel1 が未対応で止まるのは、拒否と食い違わない。
        same = kind == "other" and a[0] != "crash" or a[0] == kind or (a[0], kind) == ("unsupported", "reject")
    else:
        b = kind = way
        same = (a[0], "ok") == ("accept", way) if way == "ok" else a[0] != "accept" and a[1] == way
    shutil.rmtree(base)
    return same, kind, a[0], str(a)[:500], str(b)[:500]


GROUPS = [{"+", "−", "×", "÷", "++", "=", "≠", "<", "≤", ">", "≥", "∈", "∉", "∧", "∨", "∪", "∩", "∖", "⊆"},
          {"ℕ", "ℤ", "ℚ"}, {"true", "false", "none", "∅"}, {"?", "ret"}]


def mutate(choose, files, path, count):
    raw = files[path].encode()
    tokens = scan(raw)
    words = [t.spelling for t in tokens if t.kind == "name"]
    values = words + [t.spelling for t in tokens if t.kind in ("integer", "decimal", "string")] + ["true", "0", "[]"]
    for _ in range(count):
        t = choose.choice(tokens)
        group = next((g for g in GROUPS if t.spelling in g), None)
        if group:
            new = choose.choice(sorted(group | {""} if "?" in group else group))
        elif t.kind == "name":
            new = choose.choice(words)
        elif t.kind in ("integer", "decimal", "string"):
            new = choose.choice(values)
        else:
            continue
        edited = raw[:t.start] + new.encode() + raw[t.end:]
        yield {**files, path: edited.decode()}


def closure(files, root):
    out, todo = {}, [root]
    while todo:
        p = todo.pop()
        if p in out:
            continue
        out[p] = files[p]
        todo += [f"{m}.spec.wh" for m in re.findall(r"^use (\w+)", files[p], re.M)]
        if not p.endswith(".spec.wh"):
            todo.append(p.replace(".wh", ".spec.wh"))
    return out


def inputs():
    choose = random.Random(int(os.environ.get("SEED", "1")))
    known = modelled()
    out = [(files, roots, "model") for files, roots in known]
    for _ in range(MODEL_CHANGES):
        files, roots = choose.choice(known)
        out += [(f, roots, "model") for f in mutate(choose, files, roots[0], 1)]
    own = {p.name: p.read_text() for p in HERE.glob("*.wh")}
    # 短い版では、wheel1 全体は自己ビルドで確かめる。
    if not QUICK:
        out += [(own, (), "ok"), (own, (), "given")]
    parts = [(closure(own, p), (p,)) for p in sorted(own) if not p.endswith(".spec.wh") and len(own[p]) < 25000]
    for _ in range(OWN_CHANGES):
        files, roots = choose.choice(parts)
        out += [(f, roots, "given") for f in mutate(choose, files, roots[0], 1)]
    answers = written()
    out += answers + [(files, roots, "given") for files, roots, _ in answers if roots == ("m.wh",)]
    bodies = [x for x in answers if x[1] == ("m.wh",)]
    simple = list(plain())
    out += [(files, roots, "given") for files, roots in simple]
    for i in range(WRITTEN_CHANGES * 2):
        way = "model" if i % 2 else "given"
        files, roots, *_ = choose.choice(simple if way == "given" else bodies)
        head, tail = files["m.wh"].split("\n}\n", 1)
        for f in mutate(choose, {"m.wh": head + "\n}"}, "m.wh", 1):
            out.append(({**files, "m.wh": f["m.wh"] + "\n" + tail}, roots, way))
    seen, unique = set(), []
    for files, roots, way in out:
        key = (tuple(sorted(files.items())), roots, way)
        if key not in seen:
            seen.add(key)
            unique.append((files, roots, way))
    return unique


def main():
    if len(sys.argv) < 2:
        sys.exit(__doc__)
    sys.setrecursionlimit(20000)
    every = inputs()
    compiler = Path(sys.argv[1]).resolve()
    with tempfile.TemporaryDirectory(prefix="wheel1-") as folder:
        program = module(sys.argv[1], sys.argv[2:])
        with ProcessPoolExecutor(CORES) as pool:
            results = list(pool.map(compare, [(compiler, program, folder, i, *x) for i, x in enumerate(every)], chunksize=4))
    different = [(x, r) for x, r in zip(every, results) if not r[0]]
    limit = int(os.environ.get("SHOW", "5"))
    for (files, roots, way), (_, _, _, a, b) in different[:limit]:
        text = files[roots[0]] if roots else ""
        print("---", way, roots, text.replace(HELPERS, "").replace(PLAIN_HELPERS, "")[:900], sep="\n")
        print("wheel1:", a, "\nother: ", b)
    if different:
        sys.exit(f"{len(different)} of {len(every)} inputs differ")
    for way in ("model", "given"):
        counts = Counter((r[1], r[2]) for x, r in zip(every, results) if x[2] == way)
        print(f"{way}:", ", ".join(f"{a}/{b} {n}" for (a, b), n in sorted(counts.items())))
    print("unsupported:", dict(Counter(eval(r[3])[2].rsplit(" ", 1)[0] for r in results if r[2] == "unsupported")))
    print(f"wheel1 types: {len(every)} inputs, {len(written())} written answers, all of wheel1 accepted")


if __name__ == "__main__":
    main()
