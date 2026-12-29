"""提案のうち既存の構文で書ける部分を手元の wheel check に渡す。"""
import argparse
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from check_reach import HERE, sources


def invoke(wheel, sources, root=None):
    with TemporaryDirectory() as directory:
        for name, source in sources.items():
            (Path(directory) / name).write_text(source, encoding="utf-8")
        options = ["--root", root] if root else []
        result = subprocess.run([wheel, "check", *options, directory],
                                capture_output=True, text=True, timeout=30)
        if result.returncode not in (0, 1, 3):
            result.check_returncode()
        return result


def probe(wheel, files, old):
    """現行処理系の診断を観察する。将来の未対応箇所の解消を失敗扱いしない。"""
    def check(label, sources, root=None):
        result = invoke(wheel, sources, root)
        print(label, result.returncode, result.stdout.strip(), result.stderr.strip())

    check("reach (original)", {**files, "sets.spec.wh": old}, "reach.wh")
    check("reach (left)", files, "reach.wh")
    check("client", files, "client.wh")

    # 高階関数を含まない同型の結論に絞り、左右の違いを単独で試す。
    for eq in ("id(f(x)) = f(x)", "f(x) = id(f(x))"):
        check(eq, {
            "m.spec.wh": ("fn id(x: ℕ): ℕ\n    post result = x\nproof same(x: ℕ)\n"
                          "    post id(x)↓\n    post id(x) = x\nfn f(x: ℕ): ℕ\n"
                          "proof works(x: ℕ)\n    post f(x)↓\n    post " + eq),
            "m.wh": ("impl fn id(x: ℕ): ℕ { x }\nimpl proof same(x: ℕ) { assert true }\n"
                     "impl fn f(x: ℕ): ℕ { 1 }\nimpl proof works(x: ℕ) { assert true }"),
            "user.spec.wh": "use m\nproof useIt(x: ℕ)\n    post m.f(x) = m.f(x)",
            "user.wh": "use m\nimpl proof useIt(x: ℕ) { assert true }",
        })

    # fold を構文としては渡さず、行数と文字列の証明に必要な命題を別々に検査する。
    def lemma(label, params, clauses):
        declaration = f"proof step({params})"
        check(label, {"test.spec.wh": declaration + "\n" + clauses,
                      "test.wh": "impl " + declaration + " { assert true }"})

    # 部分集合の量化と、引数として受け取った関数の停止の前提を切り分ける。
    named = "fn ident(u: Set[ℕ], s: Set[u]): Set[u]"
    same = "proof same(u: Set[ℕ], s: Set[u])"
    step = "proof step(u: Set[ℕ])"
    check("named function", {
        "test.spec.wh": (named + "\n    post result = s\n" + same +
                         "\n    post ident(u,s)↓\n    post ident(u,s) = s\n" + step +
                         "\n    post ∀s,t ⊆ u. s ⊆ t ⇒ ident(u,s) ⊆ ident(u,t)"),
        "test.wh": ("impl " + named + " { s }\nimpl " + same + " { assert true }\nimpl " +
                    step + " { assert true }"),
    })
    fn = "rule: fn(Set[u]): Set[u]"
    lemma("subset", "u: Set[ℕ], " + fn, "    pre ∀s ⊆ u. s ⊆ u\n    post true")
    lemma("function parameter", "u: Set[ℕ], s: Set[u], " + fn, "    pre rule(s)↓\n    post true")
    lemma("quantified parameter", "u: Set[ℕ], " + fn, "    pre ∀s ⊆ u. rule(s)↓\n    post true")
    # 同じ前提を普通の関数から渡す場合と、証明の中で使う場合を比較する。
    args = "u: Set[ℕ], s: Set[u], " + fn
    for pre in ("rule(s)↓", "∀x ⊆ u. rule(x)↓", "true"):
        lemma(f"proof from {pre}", args, f"    pre {pre}\n    post rule(s)↓")
        decl = f"fn useRule({args}): ℕ"
        check(f"function from {pre}", {
            "test.spec.wh": decl + "\n    pre " + pre,
            "test.wh": (f"impl {decl} {{ demand(u, s, rule) }}\n"
                        f"fn demand({args}): ℕ\n    pre rule(s)↓\n{{ 1 }}"),
        })
    lemma("other argument", "u: Set[ℕ], s: Set[u], t: Set[u], " + fn,
          "    pre rule(s)↓\n    post rule(t)↓")
    lemma("termination without value", args, "    pre rule(s)↓\n    post rule(s) = rule(s)")

    params = "line: Text, out: Seq[Text], c: Char, breaks: ℕ"
    before = "    pre (∑(j ∈ indices(out)) 1) = breaks\n"
    joined = r'''    post (∑(j ∈ indices(if c = "\n"[0] then out ++ [line] else out)) 1) =
        breaks + (if c = "\n"[0] then 1 else 0)'''
    branches = r'''    post c = "\n"[0] ⇒ (∑(j ∈ indices(out ++ [line])) 1) = breaks + 1
    post c ≠ "\n"[0] ⇒ (∑(j ∈ indices(out)) 1) = breaks'''
    lemma("count (joined)", params, before + joined)
    lemma("count (branches)", params, before + branches)
    lemma("count (missing row)", params, before + branches.replace("out ++ [line]", "out"))
    lemma("count (wrong contents)", params, before + branches.replace("[line]", '[""]'))
    lemma("concatenation", "prefix: Text, line: Text, c: Char",
          "    post prefix ++ (line ++ [c]) = (prefix ++ line) ++ [c]")
    lemma("prefix", "src: Text, i: ℕ",
          r'''    post i ∈ indices(src) ⇒
        (∑(j ∈ indices(src) | j < i + 1 ∧ src[j] = "\n"[0]) 1) =
        (∑(j ∈ indices(src) | j < i ∧ src[j] = "\n"[0]) 1) + (if src[i] = "\n"[0] then 1 else 0)''')


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--wheel", type=Path, default=HERE.parents[2] / "tmp/wheel/wheel")
    probe(parser.parse_args().wheel.resolve(), *sources())
