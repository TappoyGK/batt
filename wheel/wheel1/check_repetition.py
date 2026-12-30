"""末尾再帰を中間言語の反復に直しても値が変わらないことと、直してよいものだけを直すことを調べる。

    python3 -B wheel/wheel1/check_repetition.py <wheel1 の実行ファイル>

答えは、同じ計算を Python で書いたもの。反復になったかは、出した C に列の長さまで数える for があるかで見分ける。
設計側の fold-choice.md の例も、書き換えずに渡す。
"""
from concurrent.futures import ThreadPoolExecutor
from itertools import product
from pathlib import Path
import re
import subprocess
import sys

HERE = Path(__file__).resolve().parent
sys.path[:0] = [str(HERE.parent / "design" / "proposals"), str(HERE.parent / "design")]
import check_fold_choice as choice  # noqa: E402
import check_fold_tx as transactions  # noqa: E402
import check_local_fn as local  # noqa: E402
from probe_control import invoke  # noqa: E402

INPUTS = [xs for n in range(6) for xs in product((-2, 0, 3), repeat=n)]
LOOP = re.compile(r"for \(size_t i(\d+) = 0; i\1 < r\1; i\1\+\+\)")
WALK = "    fn walk(i: ℕ, n: ℤ): ℤ\n    {\n        %s\n    }\n"
ADD = "if i ∈ indices(xs) then walk(i + 1, n + xs[i]) else n"


def visit(lines, more=""):
    return "impl fn visit(xs: Seq[ℤ]): ℤ {\n" + lines + "}\n" + more


def until(xs, stop, start=0):
    for x in xs:
        if stop(x, start):
            return start
        start += x
    return start


def below(xs):
    n = 0
    for x in xs:
        if n >= 3:
            return n * 2
        n += x
    return n * 2


HELPER = "\nfn go(%s): ℤ\n{\n    %s\n}\n"
# 名前、ソース、答え、反復になるか
CASES = [
    ("和", visit(WALK % ADD + "    walk(0, 0)\n"), sum, True),
    ("逆の条件", visit(WALK % "if i ∉ indices(xs) then n else walk(i + 1, n + xs[i])" + "    walk(0, 5)\n"), lambda xs: 5 + sum(xs), True),
    ("途中の出口", visit(WALK % "if i ∉ indices(xs) then n\n        else if xs[i] < 0 then n\n        else walk(i + 1, n + xs[i])" + "    walk(0, 0)\n"),
     lambda xs: until(xs, lambda x, _: x < 0), True),
    ("残りの条件", visit(WALK % "if i ∈ indices(xs) ∧ n < 3 then walk(i + 1, n + xs[i]) else n × 2" + "    walk(0, 0)\n"), below, True),
    ("match", visit(WALK % "if i ∉ indices(xs) then n\n        else match shade(xs[i]) {\n            Zero ↦ n\n            Other ↦ walk(i + 1, n + xs[i])\n        }" + "    walk(0, 0)\n",
                    "\ntype Shade ≔ Zero | Other\n\nfn shade(x: ℤ): Shade ≔ if x = 0 then Zero else Other\n"), lambda xs: until(xs, lambda x, _: x == 0), True),
    ("状態なし", visit("    fn walk(i: ℕ): ℤ\n    {\n        if i ∉ indices(xs) then 9\n        else if xs[i] > 0 then i\n        else walk(i + 1)\n    }\n    walk(0)\n"),
     lambda xs: next((i for i, x in enumerate(xs) if x > 0), 9), True),
    ("状態の入れ替え", visit("    fn walk(a: ℤ, i: ℕ, b: ℤ): ℤ\n    {\n        if i ∈ indices(xs) then walk(b, i + 1, a + xs[i]) else a × 10 + b\n    }\n    walk(1, 0, 2)\n"),
     lambda xs: (lambda f: f(f, 1, 2, xs))(lambda f, a, b, r: f(f, b, a + r[0], r[1:]) if r else a * 10 + b), True),
    ("束縛の右辺", visit(WALK % ADD + "    let m: ℤ ≔ walk(0, 1)\n    m × 2\n"), lambda xs: (sum(xs) + 1) * 2, True),
    ("枝の中の呼び出し", visit(WALK % ADD + "    if 0 ∈ indices(xs) then walk(0, 4) else 7\n"), lambda xs: sum(xs) + 4 if xs else 7, True),
    ("二か所から呼ぶ", visit(WALK % ADD + "    walk(0, 1) + walk(0, 2)\n"), lambda xs: 2 * sum(xs) + 3, True),
    ("非公開関数", visit("    go(xs, 0, 0)\n", HELPER % ("ys: Seq[ℤ], i: ℕ, n: ℤ", "if i ∈ indices(ys) then go(ys, i + 1, n + ys[i]) else n")), sum, True),
    ("外側と同じ名前の引数", visit("    let n: ℤ ≔ 3\n    let ys: Seq[ℤ] ≔ xs ++ [n]\n    go(ys, 0, n)\n",
                          HELPER % ("xs: Seq[ℤ], i: ℕ, n: ℤ", "if i ∈ indices(xs) then go(xs, i + 1, n + xs[i]) else n")), lambda xs: sum(xs) + 6, True),
    ("引数が互いの名前を使う", visit("    let a: ℤ ≔ 2\n    let b: ℤ ≔ 5\n    go(b, a, xs, 0, 0)\n",
                           HELPER % ("a: ℤ, b: ℤ, xs: Seq[ℤ], i: ℕ, n: ℤ", "if i ∈ indices(xs) then go(a, b, xs, i + 1, n + a) else n × 100 + b")), lambda xs: 500 * len(xs) + 2, True),
    ("宣言の後で束縛し直す", visit("    let k: ℤ ≔ 2\n" + WALK % "if i ∈ indices(xs) then walk(i + 1, n + k) else n" + "    let k: ℤ ≔ 50\n    walk(0, k)\n"),
     lambda xs: 50 + 2 * len(xs), True),
    ("状態と後の行が同じ名前", visit("    let n: ℤ ≔ 7\n" + WALK % "if i ∈ indices(xs) then walk(i + 1, n + xs[i]) else n × 2" + "    let m: ℤ ≔ walk(0, 0)\n    m + n\n"),
     lambda xs: 2 * sum(xs) + 7, True),
    ("段の中で宣言した名前", visit(WALK % "if i ∈ indices(xs) then\n            let y: ℤ ≔ xs[i] × 2\n            walk(i + 1, n + y)\n        else n" + "    let y: ℤ ≔ walk(0, 0)\n    y + 1\n"),
     lambda xs: 2 * sum(xs) + 1, True),
    ("入れ子", visit("    fn outer(i: ℕ, n: ℤ): ℤ\n    {\n        fn inner(j: ℕ, m: ℤ): ℤ\n        {\n            if j ∈ indices(xs) then inner(j + 1, m + xs[j]) else m\n        }\n"
                   "        if i ∈ indices(xs) then outer(i + 1, inner(0, n)) else n\n    }\n    outer(0, 0)\n"), lambda xs: len(xs) * sum(xs), True),
    # 直すと意味が変わるもの、確かめられないもの
    ("1 から", visit(WALK % ADD + "    walk(1, 0)\n"), lambda xs: sum(xs[1:]), False),
    ("0 からと 1 から", visit(WALK % ADD + "    walk(0, 0) + walk(1, 0)\n"), lambda xs: sum(xs) + sum(xs[1:]), False),
    ("二つずつ", visit(WALK % "if i ∈ indices(xs) then walk(i + 2, n + xs[i]) else n" + "    walk(0, 0)\n"), lambda xs: sum(xs[::2]), False),
    ("添字を返す", visit(WALK % "if i ∈ indices(xs) then walk(i + 1, n + xs[i]) else i + n" + "    walk(0, 0)\n"), lambda xs: len(xs) + sum(xs), False),
    ("末尾でない", visit(WALK % "if i ∈ indices(xs) then walk(i + 1, n) + xs[i] else n" + "    walk(0, 1)\n"), lambda xs: sum(xs) + 1, False),
    ("添字を束縛し直す", visit(WALK % "if i ∈ indices(xs) then\n            let i: ℕ ≔ i + 1\n            walk(i + 1, n + 1)\n        else n" + "    walk(0, 0)\n"),
     lambda xs: (len(xs) + 1) // 2, False),
    ("列が変わる", visit("    go(xs, 0, 0)\n", HELPER % ("ys: Seq[ℤ], i: ℕ, n: ℤ",
                    "if i ∈ indices(ys) then go([ys[k] | k ∈ indices(ys) ∧ ys[k] ≥ 0], i + 1, n + ys[i]) else n")),
     lambda xs: (xs[0] if xs else 0) + sum([x for x in xs if x >= 0][1:]), False),
    ("列を束縛し直す", visit(WALK % "if i ∈ indices(xs) then\n            let xs: Seq[ℤ] ≔ []\n            walk(i + 1, n + 1 + (∑(k ∈ indices(xs)) 1))\n        else n" + "    walk(0, 0)\n"), len, False),
]
STOPS = "\nproof stops(xs: Seq[ℤ])\n    post visit(xs)↓\n{\n    assert true\n}\n\n"
SPIN = "\nfn spin(x: ℤ): ℤ { spin(x) }\n"


def ran(wheel, code, answer, loops):
    files = local.testfile("visit", code)
    done = invoke(wheel, files)
    assert done.returncode == 0, (done.stdout, done.stderr)
    rows = [(xs, f"ret {answer(xs)}") for xs in INPUTS]
    for direct in (False, True):
        local.run(wheel, files, rows, direct)
    return 2 * len(rows)


def shaped(wheel, code, answer, loops, folder):
    folder.mkdir(parents=True)
    for name, text in local.testfile("visit", code).items():
        (folder / name).write_text(text, encoding="utf-8")
    c = subprocess.run([wheel, "emit", "--direct", folder], capture_output=True, text=True, check=True).stdout
    assert (LOOP.search(c) is not None) == loops, "反復になるはず" if loops else "再帰のままのはず"
    return 1


def expect(wheel, files, start):
    done = invoke(wheel, files)
    assert (done.stdout + done.stderr).find(start) >= 0, (start, done.stdout[:200], done.stderr[:200])
    return 1


def designed(wheel):
    """設計側の例。補助関数の中の反復にも、公開した trace と停止の証明が届く。"""
    test, book = choice.examples(), transactions.examples()[0]
    raw = choice.recursion(test)
    good = [{**book, "scan.wh": test["localBatch"]}, choice.variant("local", test), raw]
    count = sum(expect(wheel, files, "accept") for files in good)
    for old, new in (("read!(src; keys[i])", 'read!(src; "x")'), ("read!(src; keys[i])", "src!get(keys[i])"), ("i + 1", "i + 2"),
                     ("out ++ [value]", "[value] ++ out"), ("read, 0, []", "read, 1, []"),
                     ("let value:", "let _: Text ≔ read!(src; keys[i])\n        let value:")):
        assert old in raw["scan.wh"]
        count += expect(wheel, {**raw, "scan.wh": raw["scan.wh"].replace(old, new, 1)}, "contract: trace")
    reduce = "impl fn visit(xs: Seq[ℤ]): ℤ {\n    reduce(xs, 0, (n, x) ↦ %s)\n}\n" + STOPS + test["reduce"]
    count += expect(wheel, local.testfile("visit", reduce % "n + x"), "accept")
    return count + expect(wheel, local.testfile("visit", reduce % "spin(n + x)" + SPIN), "contract: ↓")


def limited(wheel):
    """本体の中で宣言した関数の作用も、外側の関数の上限に入っていなければならない。"""
    base = choice.recursion(choice.examples())
    code = "\nfn sly(s: port.Feed; k: Text): Text %s\n{\n    fn one(s: port.Feed; k: Text): Text !{s!get}\n    {\n        s!get(k)\n    }\n    one!(s; k)\n}\n"
    return sum(expect(wheel, {**base, "scan.wh": base["scan.wh"] + code % limit}, answer)
               for limit, answer in (("!{s!get}", "accept"), ("!{}", "permission: get"), ("", "permission: get")))


def guarded(wheel):
    """本体を呼び出し元に写しても、補助関数に書いた型、作用の上限、名前の規則が効く。"""
    walk = HELPER % ("ys: Seq[ℤ], i: ℕ, n: ℤ", "if i ∈ indices(ys) then go(ys, i + 1, n + ys[i]) else n")
    twice = visit(WALK % ADD + WALK % ADD + "    walk(0, 0)\n")
    wrong = visit("    go(xs, 0, 0)\n", HELPER % ("xs: Seq[Text], i: ℕ, n: ℤ", "if i ∈ indices(xs) then go(xs, i + 1, n + 1) else n"))
    count = sum(expect(wheel, local.testfile("visit", code), start) for code, start in (
        (visit("    go(xs, 0, 0)\n", walk), "accept"), (visit("    go(xs, 0, 0)\n", walk + walk), "duplicate"), (twice, "duplicate"), (wrong, "arguments")))
    raw = choice.recursion(choice.examples())
    head, tail = raw["scan.wh"].split("fn each", 1)
    assert "!{src!get}" in tail, tail
    return count + expect(wheel, {**raw, "scan.wh": head + "fn each" + tail.replace("!{src!get}", "!{}", 1)}, "permission")


def main():
    from tempfile import TemporaryDirectory
    wheel = Path(sys.argv[1]).resolve()
    bad, total = 0, 0
    with TemporaryDirectory() as root, ThreadPoolExecutor(8) as pool:
        jobs = [(name, pool.submit(ran, wheel, code, answer, loops)) for name, code, answer, loops in CASES]
        jobs += [(name + " の形", pool.submit(shaped, wheel, *case, Path(root) / str(i))) for i, (name, *case) in enumerate(CASES)]
        jobs += [("設計側の例", pool.submit(designed, wheel)), ("作用の上限", pool.submit(limited, wheel)), ("補助関数の規則", pool.submit(guarded, wheel))]
        for name, job in jobs:
            try:
                total += job.result()
            except Exception as err:  # noqa: BLE001
                bad += 1
                print(name, "が違う:", str(err)[:500])
    print(f"wheel1 repetition: {len(CASES)} 例、{total} 通り、違い {bad}")
    return bad > 0


if __name__ == "__main__":
    raise SystemExit(main())
