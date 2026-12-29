"""個体の生成、created、pre、契約の中の呼び出しを、手で決めた答えと比べる。

    python3 -B wheel/wheel1/check_births.py <wheel1 の実行ファイル>

検査の答え（0 受理、1 拒否、3 未対応）と、受理した例を動かした出力を比べる。動かす例は、最適化の有無と
Clang の設定を変えて試す。個体の番号は比べず、同じか違うかを真偽値で返す関数だけを使う。
"""
from amount import ways
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import sys
import tempfile

from check_effects import CC, SAFE, asked, need, write

WAYS = ways([([], ["-O2"]), (["--direct"], ["-O0"]), ([], SAFE)])
HEAD = """entity P
entity Q
record Pair {
    a: P
    b: P
}
"""
NEW = "fn make(): P !{fresh P}\n    failed ⇔ false\n    post created(result)\n"
NEWS = "impl fn make(): P !{fresh P} { fresh P }\n"
N = "    failed ⇔ false\n"

# 名前、公開宣言、実装、検査の答え、(引数の列, 答え) の列。答えの None は違反
CASES = [
    ("two births differ", "fn f(): Bool !{fresh P}\n" + N + "    post result\n",
     "impl fn f(): Bool !{fresh P} {\n    let a: P ≔ fresh P\n    let b: P ≔ fresh P\n    a ≠ b\n}\n", 0, [("", "ret true")]),
    ("one birth is itself", "fn f(): Bool !{fresh P}\n" + N + "    post result\n",
     "impl fn f(): Bool !{fresh P} {\n    let a: P ≔ fresh P\n    let b: P ≔ a\n    a = b\n}\n", 0, [("", "ret true")]),
    ("two births are not equal", "fn f(): Bool !{fresh P}\n" + N + "    post result\n",
     "impl fn f(): Bool !{fresh P} {\n    let a: P ≔ fresh P\n    let b: P ≔ fresh P\n    a = b\n}\n", 1, []),
    ("a birth differs from an argument", "fn f(x: P): Bool !{fresh P}\n" + N + "    post result\n",
     "impl fn f(x: P): Bool !{fresh P} {\n    let a: P ≔ fresh P\n    a ≠ x\n}\n", 0, [("#1", "ret true"), ("#900", "ret true")]),
    ("a birth is in no argument", "fn f(xs: Set[P]): Bool !{fresh P}\n" + N,
     "impl fn f(xs: Set[P]): Bool !{fresh P} {\n    let a: P ≔ fresh P\n    a ∉ xs\n}\n", 0, [("{#1, #2, #3, #7}", "ret true")]),
    ("a made pair", NEW + "fn f(): Bool !{fresh P}\n" + N + "    post result\n",
     NEWS + "impl fn f(): Bool !{fresh P} {\n    let a: P ≔ make!()\n    let b: P ≔ make!()\n    a ≠ b\n}\n", 0, [("", "ret true")]),
    ("an argument is not created", "fn f(x: P): P\n" + N + "    post created(result)\n", "impl fn f(x: P): P { x }\n", 1, []),
    ("a created part", "fn f(x: P): Pair !{fresh P}\n" + N + "    post created(result.b) ∧ ¬created(result.a) ∧ result.a = x\n",
     "impl fn f(x: P): Pair !{fresh P} {\n    let b: P ≔ fresh P\n    Pair { a ≔ x, b ≔ b }\n}\n", 0, []),
    ("the limit is needed", "fn f(): P\n" + N, "impl fn f(): P { fresh P }\n", 1, []),
    ("the limit is of the kind", "fn f(): P !{fresh Q}\n" + N, "impl fn f(): P !{fresh Q} { fresh P }\n", 1, []),
    ("a call needs the limit too", NEW + "fn f(): P\n" + N, NEWS + "impl fn f(): P { make!() }\n", 1, []),
    ("an unused limit", "fn f(x: P): P !{fresh P}\n" + N, "impl fn f(x: P): P !{fresh P} { x }\n", 0, []),
    ("a limit of a number", "fn f(): ℕ !{fresh ℕ}\n" + N, "impl fn f(): ℕ !{fresh ℕ} { 0 }\n", 1, []),
    ("a birth in a contract", "fn f(x: P): P\n" + N + "    post result ≠ fresh P\n", "impl fn f(x: P): P { x }\n", 1, []),
    ("created in a pre", "fn f(x: P): P\n    pre created(x)\n" + N, "impl fn f(x: P): P { x }\n", 1, []),
    ("created of a number", "fn f(x: ℕ): ℕ\n" + N + "    post created(result)\n", "impl fn f(x: ℕ): ℕ { x }\n", 1, []),
    # 使わない生成も、同じ形の生成も、まとめたり消したりしない。
    ("births in a recursion", "fn f(n: ℕ): Seq[P] !{fresh P}\nfn g(n: ℕ): Bool !{fresh P}\n",
     "impl fn f(n: ℕ): Seq[P] !{fresh P} {\n    if n = 0 then []\n    else\n        let a: P ≔ fresh P\n        let more: Seq[P] ≔ f!(n − 1)\n        [a] ++ more\n}\n"
     "impl fn g(n: ℕ): Bool !{fresh P} {\n    let xs: Seq[P] ≔ f!(n)\n    ∀i ∈ indices(xs). ∀j ∈ indices(xs). i = j ∨ xs[i] ≠ xs[j]\n}\n", None, [("20", "ret true")]),
    ("a loop takes its start anew", "fn f(n: ℕ, x: P): P !{fresh P}\n" + N + "    post n = 0 ⇒ result = x\n",
     "impl fn f(n: ℕ, x: P): P !{fresh P} {\n    if n = 0 then x\n    else\n        let a: P ≔ fresh P\n        f!(n − 1, a)\n}\n", 0, []),
    # 推論で決まらず、実行時に調べる created
    ("created at run time", "fn g(): P !{fresh P}\nfn f(): Bool !{fresh P}\nfn k(): P !{fresh P}\n    post defined ⇒ created(result)\n",
     "impl fn g(): P !{fresh P} { fresh P }\nimpl fn k(): P !{fresh P} { g!() }\nimpl fn f(): Bool !{fresh P} {\n    let a: P ≔ k!()\n    let b: P ≔ k!()\n    a ≠ b\n}\n", 0, [("", "ret true")]),
    ("not created at run time", "fn g(x: P): P\nfn f(x: P): P\n    post created(result)\n",
     "impl fn g(x: P): P { x }\nimpl fn f(x: P): P { g(x) }\n", 0, [("#4", None)]),
    # g は生成してもよいので、結果が前からある個体かは動かすまで分からない。繰り返しの各回が、別の呼び出しである。
    ("the start of each round", "fn g(x: P): P !{fresh P}\nfn k(n: ℕ, x: P): P !{fresh P}\n    post n = 0 ⇒ ¬created(result)\nfn f(n: ℕ, x: P): Bool !{fresh P}\n",
     "impl fn g(x: P): P !{fresh P} { x }\nimpl fn k(n: ℕ, x: P): P !{fresh P} {\n    if n = 0 then g!(x)\n    else\n        let a: P ≔ fresh P\n        k!(n − 1, a)\n}\n"
     "impl fn f(n: ℕ, x: P): Bool !{fresh P} {\n    let a: P ≔ k!(n, x)\n    a = x\n}\n", 0, [("0 #4", "ret true"), ("3 #4", "ret false")]),
    # pre
    ("a pre is known inside", "fn f(n: ℕ): ℕ\n    pre n > 3\n" + N + "    post result > 0\n", "impl fn f(n: ℕ): ℕ { n − 3 }\n", 0, [("4", "ret 1"), ("3", None)]),
    ("a call that shows the pre", "fn f(n: ℕ): ℕ\n    pre n > 3\n" + N + "fn g(n: ℕ): ℕ\n" + N,
     "impl fn f(n: ℕ): ℕ { n − 3 }\nimpl fn g(n: ℕ): ℕ { f(n + 4) }\n", 0, [("0", "ret 1")]),
    ("a call that breaks the pre", "fn f(n: ℕ): ℕ\n    pre n > 3\n" + N + "fn g(n: ℕ): ℕ\n" + N,
     "impl fn f(n: ℕ): ℕ { n − 3 }\nimpl fn g(n: ℕ): ℕ { f(2) }\n", 1, []),
    ("a call that can break the pre", "fn f(n: ℕ): ℕ\n    pre n > 3\n" + N + "fn h(n: ℕ): ℕ\nfn g(n: ℕ): ℕ\n",
     "impl fn f(n: ℕ): ℕ { n − 3 }\nimpl fn h(n: ℕ): ℕ { n × 2 }\nimpl fn g(n: ℕ): ℕ {\n    let m: ℕ ≔ h(n)\n    f(m)\n}\n", 0, [("2", "ret 1"), ("1", None)]),
    # 契約の中の呼び出し
    ("a promise about another function", "fn two(n: ℕ): ℕ\n" + N + "fn f(n: ℕ): ℕ\n" + N + "    post result = two(n)\n",
     "impl fn two(n: ℕ): ℕ { n + n }\nimpl fn f(n: ℕ): ℕ { two(n) }\n", 0, [("3", "ret 6")]),
    ("a broken promise about it", "fn two(n: ℕ): ℕ\n" + N + "fn h(n: ℕ): ℕ\n" + N + "fn f(n: ℕ): ℕ\n" + N + "    post result = two(n)\n",
     "impl fn two(n: ℕ): ℕ { n + n }\nimpl fn h(n: ℕ): ℕ { n × n }\nimpl fn f(n: ℕ): ℕ { h(n) }\n", 0, [("2", "ret 4"), ("3", None)]),
    ("a promise that asks itself", "fn f(n: ℕ): ℕ\n" + N + "    post result = f(n)\n", "impl fn f(n: ℕ): ℕ { n }\n", None, []),
    # 型引数の付いた型
    ("a type with arguments", "record Box[T] {\n    x: T\n    xs: Seq[T]\n}\ntype Opt[T] ≔ No | Yes(T)\nfn f(n: ℕ): Box[ℕ]\n" + N + "    post result.x = n\nfn g(n: ℕ): ℕ\n" + N,
     "impl fn f(n: ℕ): Box[ℕ] { Box { x ≔ n, xs ≔ [n, n] } }\nfn h(n: ℕ): Opt[ℕ]\n" + N + "{\n    if n = 0 then No else Yes(n)\n}\n"
     "impl fn g(n: ℕ): ℕ {\n    match h(n) {\n        No ↦ 7\n        Yes(m) ↦ m\n    }\n}\n", 0, []),
    ("an argument that a value does not have", "record Box[T] {\n    x: T\n}\nfn f(n: ℤ): Box[ℕ]\n" + N, "impl fn f(n: ℤ): Box[ℕ] { Box { x ≔ n } }\n", 1, []),
    # 積
    ("a product of naturals", "fn f(n: ℕ, m: ℕ): ℕ\n" + N, "impl fn f(n: ℕ, m: ℕ): ℕ { n × m + 1 }\n", 0, [("3 4", "ret 13")]),
    ("a square", "fn f(n: ℤ): ℕ\n" + N, "impl fn f(n: ℤ): ℕ { n × n }\n", 0, [("-3", "ret 9")]),
    ("a product that can be negative", "fn f(n: ℕ, m: ℤ): ℕ\n" + N, "impl fn f(n: ℕ, m: ℤ): ℕ { n × m }\n", 1, []),
    ("other products", "fn f(a: ℤ, b: ℤ): ℤ\n" + N + "    post result = a × a\n", "impl fn f(a: ℤ, b: ℤ): ℤ { a × b }\n", 1, []),
    ("equal products", "fn f(a: ℤ, b: ℤ): ℤ\n" + N + "    post result = b × a\n", "impl fn f(a: ℤ, b: ℤ): ℤ { a × b }\n", 0, [("3 -4", "ret -12")]),
]


def one(wheel, base, k, case):
    name, spec, body, want, runs = case
    folder = write(base / str(k), {"m.spec.wh": HEAD + spec, "m.wh": body})
    code, out, error = asked(wheel, "check", folder)
    need(code == want or want is None and code in (0, 3), f"{name}: {code}, not {want}", out, error)
    if code != 0 or not runs:
        return code
    call = body.rsplit("impl fn ", 1)[1].split("(")[0]
    for n, (options, flags) in enumerate(WAYS):
        code, text, error = asked(wheel, "emit", *options, folder)
        need(code == 0, f"{name}: emit", text, error)
        (folder / f"{n}.c").write_text(text)
        done = asked(*CC, *flags, "-o", folder / f"{n}", folder / f"{n}.c")
        need(done[0] == 0, f"{name}: clang", done[2])
        for args, answer in runs:
            code, out, error = asked(folder / f"{n}", f"m.{call}", *([args] if args.startswith("{") else args.split()))
            # 許されない引数は「no public function」、実行中の違反は violation で止まる。
            fine = code == 0 and out == answer + "\n" if answer else code != 0 and "ret " not in out and ("violation" in out or "no public" in error)
            need(fine, f"{name} {options} {flags}: {args}", code, out, error)
    return 0


def main():
    if len(sys.argv) != 2:
        raise SystemExit(__doc__)
    wheel = Path(sys.argv[1]).resolve()
    with tempfile.TemporaryDirectory() as folder, ThreadPoolExecutor() as pool:
        codes = list(pool.map(lambda x: one(wheel, Path(folder), *x), enumerate(CASES)))
    print(f"births: {codes.count(0)} accepted, {codes.count(1)} rejected, {codes.count(3)} unsupported, {sum(len(c[4]) for c in CASES)} calls in {len(WAYS)} ways")


if __name__ == "__main__":
    main()
