"""生成したプログラムが、使い終わったメモリを返すことを確かめる。

    python3 -B wheel/wheel1/check_memory.py <wheel1 の実行ファイル>

CASES の関数を、片付けを始める量を 1 MB に下げた版と、片付けない版で動かす。
答えはどちらも、Python で計算したものと同じであること。片付けない版は 100 MB 以上を使い（例が十分に大きいことの確認）、
片付ける版は、例ごとに決めた上限を超えないこと。
コンパイラ自身も調べる。契約のある関数を多く並べたモジュールを emit --parts で分けて出し、使用量が関数の数の二乗で増えないこと。
再帰の一段ごとに、呼び出しの時点で使いかけの塊一つ（64 KB）までは残る。calls の上限はその分だけ大きい。
移した値を後で壊していないことは、check_all.py の stress の組が、呼び出しのたびに片付けて確かめる。
"""
import os
from pathlib import Path
import subprocess
import sys
import tempfile

import amount

PUBLIC = """fn turns(n: ℕ): ℤ
    failed ⇔ false

fn grows(n: ℕ): ℤ
    failed ⇔ false

fn maps(n: ℕ): ℤ
    failed ⇔ false

fn calls(n: ℕ): ℤ
    failed ⇔ false

fn functions(n: ℕ): ℤ
    failed ⇔ false
"""
BODY = """record Pair {
    left: Seq[ℤ]
    right: Seq[ℤ]
}

fn row(n: ℕ): Seq[ℤ]
≔ [i + n | i ∈ indices(doubled(8, [0]))]

fn doubled(k: ℕ, xs: Seq[ℤ]): Seq[ℤ]
≔ if k = 0 then xs else doubled(k − 1, xs ++ xs)

fn total(xs: Seq[ℤ]): ℤ
≔ ∑(i ∈ indices(xs)) xs[i]

// 毎回新しい列に取り替える繰り返し
impl fn turns(n: ℕ): ℤ
≔ turning(n, Pair { left ≔ [], right ≔ [] })

fn turning(n: ℕ, p: Pair): ℤ
≔ if n = 0 then total(p.left) + total(p.right) else turning(n − 1, Pair { left ≔ p.right, right ≔ row(n) })

// 後ろに足し続ける列は残し、途中の値だけを返す繰り返し
impl fn grows(n: ℕ): ℤ
≔ total(growing(n, []))

fn growing(n: ℕ, xs: Seq[ℤ]): Seq[ℤ]
≔ if n = 0 then xs else growing(n − 1, xs ++ [total(row(n))])

// 同じキーを書き換え続ける写像
impl fn maps(n: ℕ): ℤ
≔ mapping(n, { k ↦ [] | k ∈ {0, 1, 2} })

fn mapping(n: ℕ, m: ℤ ⇀ Seq[ℤ]): ℤ
≔ if n = 0 then ∑(k ∈ dom(m)) total(m[k]) else mapping(n − 1, { k ↦ (if k = 0 then row(n) else m[k]) | k ∈ dom(m) })

// 末尾でない呼び出しの中で使った値
impl fn calls(n: ℕ): ℤ
≔ if n = 0 then 0 else turns(400) + total(row(n)) + calls(n − 1)

// 関数の値を通して使う値
impl fn functions(n: ℕ): ℤ
≔ applying(n, x ↦ total(row(x)), 0)

fn applying(n: ℕ, f: fn(x: ℕ): ℤ, sum: ℤ): ℤ
≔ if n = 0 then sum else applying(n − 1, f, sum + f(n))
"""


# emit --parts を調べるモジュールの関数の数と、使用量の上限（MB）
COUNT, MOST = 400, 400


def row(n):
    return sum(x + n for x in range(256))


def last(n):
    """最後の二つの列の合計。"""
    return row(1) + (row(2) if n > 1 else 0) if n else 0


# 名前、回数、答え、片付ける版の上限（MB）
CASES = [
    ("turns", 60000, last(60000), 12),
    ("grows", 60000, sum(row(n) for n in range(1, 60001)), 20),
    ("maps", 60000, row(1), 12),
    ("calls", 300, sum(last(400) + row(n) for n in range(1, 301)), 40),
    ("functions", 60000, sum(row(n) for n in range(1, 60001)), 12),
]


def peak(program, *args):
    """答えと、最大の使用量（MB）。"""
    child = subprocess.Popen([program, *map(str, args)], stdout=subprocess.PIPE, text=True)
    out = child.stdout.read()
    _, status, usage = os.wait4(child.pid, 0)
    child.returncode = os.waitstatus_to_exitcode(status)
    return out.strip(), usage.ru_maxrss / (1 << 20 if sys.platform == "darwin" else 1 << 10)


def split(compiler, folder):
    """契約のある関数を COUNT 個、前の関数を呼ぶ形で並べ、emit --parts の最大の使用量（MB）を返す。"""
    base = Path(folder, "many")
    base.mkdir()
    (base / "m.spec.wh").write_text(f"fn f{COUNT}(n: ℕ): ℕ\n    pre n > {COUNT}\n")
    more = "".join(f"fn f{i}(n: ℕ): ℕ\n    pre n > {i}\n≔ {f'f{i - 1}(n)' if i else 'n'}\n\n" for i in range(COUNT))
    (base / "m.wh").write_text(f"{more}impl fn f{COUNT}(n: ℕ): ℕ ≔ f{COUNT - 1}(n)\n")
    out = Path(folder, "parts")
    out.mkdir()
    said, used = peak(compiler, "emit", "--parts", out, base)
    if not list(out.glob("*.c")):
        sys.exit(f"emit --parts: {said}")
    return used


def main():
    if len(sys.argv) != 2:
        sys.exit(__doc__)
    compiler, wrong, seen = Path(sys.argv[1]).resolve(), [], []
    with tempfile.TemporaryDirectory() as folder:
        base = Path(folder, "p")
        base.mkdir()
        (base / "m.spec.wh").write_text(PUBLIC)
        (base / "m.wh").write_text(BODY)
        done = amount.run([str(compiler), "emit", str(base)], capture_output=True)
        if done.returncode:
            sys.exit(f"emit: {done.stdout.decode()}{done.stderr.decode()}")
        source = Path(folder, "m.c")
        source.write_bytes(done.stdout)
        making = {name: subprocess.Popen([os.environ.get("CC", "clang"), "-std=c23", "-Wall", "-Wextra", "-Werror", "-O1", f"-DWH_LIMIT={limit}",
                                          "-o", str(Path(folder, name)), str(source)])
                  for name, limit in (("frees", "((size_t)1<<20)"), ("keeps", "((size_t)1<<50)"))}
        if any([job.wait() for job in making.values()]):
            sys.exit("clang")
        for name, count, want, most in CASES:
            for way in making:
                out, used = peak(Path(folder, way), f"m.{name}", count)
                seen.append(f"{name} {way} {used:.0f}")
                if out != f"ret {want}":
                    wrong.append(f"{name} {way}: {out[:80]}, expected {want}")
                if way == "frees" and used > most:
                    wrong.append(f"{name}: {used:.0f} MB, at most {most}")
                if way == "keeps" and used < 100:
                    wrong.append(f"{name}: only {used:.0f} MB without giving back")
        used = split(compiler, folder)
        seen.append(f"emit --parts {used:.0f}")
        if used > MOST:
            wrong.append(f"emit --parts: {used:.0f} MB, at most {MOST}")
    print("\n".join(wrong + [f"wheel1 memory: {len(CASES)} functions, MB: {', '.join(seen)}"]))
    sys.exit(1 if wrong else 0)


if __name__ == "__main__":
    main()
