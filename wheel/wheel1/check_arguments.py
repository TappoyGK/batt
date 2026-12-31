#!/usr/bin/env python3
"""コマンドの引数の読み取りを確かめる。

    python3 -B wheel/wheel1/check_arguments.py 処理系

表示と同じ綴りの値を渡し、同じ綴りが返ること。綴りの誤り、型に属さない値は、呼び出さずに断ること。
"""
import subprocess
import sys
import tempfile
from pathlib import Path

TYPES = "type T ≔ L | N(T, ℤ)\ntype B ≔ P(ℕ, Seq[ℤ]) | Pp | Q(Text)\ntype E ≔ A | Ab\nrecord R {\n    e: E\n    xs: Seq[(ℕ, Bool)]\n    m: E ⇀ Seq[Set[ℕ]]\n}\nrecord Rose {\n    v: ℤ\n    kids: Seq[Rose]\n}\ntype Small ≔ { n ∈ ℕ | n < 5 }\n"

# 型、読めて同じ綴りで返る値、断る値
CASES = [
    ("T", ["L", "N(L, 1)", "N(N(L, -2), 1)"], ["N(L)", "N", "L 1", "N(L, 1", "M", "LL", "N(L, 1))"]),
    ("B", ["P(3, [1, 2])", "P(0, [])", "Pp", "Q(\"\")",'Q("aé日𝄞\\n\\"\\\\\\0")'], ["P(-1, [])", "P", "Q(\"a)", "Q(\"\\q\")", "Pp()", "Q(\"\udcff\")"]),
    ("E", ["A", "Ab"], ["Abc", "a", "", "A_"]),
    ("Seq[E]", ["[A, Ab, A]", "[]"], ["[A,]", "[A", "A", "[,]"]),
    ("R", ["R { e ≔ Ab, xs ≔ [(1, true), (0, false)], m ≔ {A ↦ [{1, 2}, {}], Ab ↦ []} }"], ["R { e ≔ Ab, xs ≔ [(-1, true)], m ≔ {} }", "R { e ≔ Ab, xs ≔ [], m ≔ {A ↦ [{-1}]} }", "Rx { }"]),
    ("Rose", ["Rose { v ≔ 1, kids ≔ [Rose { v ≔ 2, kids ≔ [] }, Rose { v ≔ 3, kids ≔ [Rose { v ≔ -4, kids ≔ [] }] }] }"], ["Rose { v ≔ 1 }"]),
    ("Text", ['"abc"', '""'], ['abc', '"abc" x']),
    ("Seq[Text]", ['["a", "b c"]'], ['[a]']),
    ("Seq[ℤ]", ["[1, -2, 123456789012345678901234567890]", "[]"], ["1", "[1 2]", "@/nonexistent"]),
    ("Seq[ℕ]", ["[1, 2]"], ["[1, -2]"]),
    ("Seq[Seq[ℤ]]", ["[[1], [], [2, 3]]"], ["[1]"]),
    ("Seq[Small]", ["[4, 0]"], ["[5]"]),
    ("Set[Seq[E]]", ["{[A], []}"], ["{[A], [A]}"]),
    ("Seq[ℚ]", ["[0.5, 3.0, 1 ÷ 3]"], ["[1÷0]"]),
    ("Seq[2 × ℤ]", ["[2, -4]"], ["[3]"]),
    ("(E, Text) ⇀ ℤ", ['{(A, "x") ↦ 1}'], ['{(A, "x") ↦ 1, (A, "x") ↦ 2}']),
]


def main():
    if len(sys.argv) != 2:
        sys.exit(__doc__)
    program = Path(sys.argv[1]).resolve()
    with tempfile.TemporaryDirectory(prefix="arguments-") as folder:
        source, made, run = Path(folder, "m"), Path(folder, "m.c"), Path(folder, "m.x")
        source.mkdir()
        heads = [f"fn f{i}(x: {t}): ({t})" for i, (t, _, _) in enumerate(CASES)]
        (source / "m.spec.wh").write_text(TYPES + "".join(f"{x}\n    failed ⇔ false\n" for x in heads))
        (source / "m.wh").write_text("".join(f"impl {x} ≔ x\n" for x in heads))
        made.write_bytes(subprocess.run([program, "emit", source], stdout=subprocess.PIPE, check=True).stdout)
        subprocess.run(["clang", "-std=c23", "-Wall", "-Wextra", "-Werror", "-fsanitize=address,undefined", "-o", run, made], check=True)

        def called(i, text):
            # surrogateescape で、UTF-8 でない引数も渡す。
            done = subprocess.run([run, f"m.f{i}", text.encode("utf-8", "surrogateescape")], capture_output=True)
            return done.stdout.decode(), done.stderr.decode()

        problems = []
        for i, (ty, good, bad) in enumerate(CASES):
            problems += [(ty, x, got) for x in good if (got := called(i, x)) != (f"ret {x}\n", "")]
            problems += [(ty, x, got) for x in bad if (got := called(i, x)) != ("", "no public function takes these arguments\n")]
    for x in problems:
        print(*x)
    print(f"arguments: {sum(len(x) for _, x, _ in CASES)} read, {sum(len(x) for _, _, x in CASES)} refused, {len(problems)} problems")
    sys.exit(len(problems) > 0)


if __name__ == "__main__":
    main()
