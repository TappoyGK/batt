"""wheel1 をコマンドとしてビルドし、出力する判定行と C を確かめる。

    python3 -B wheel/wheel1/check_emit.py <コンパイラの実行ファイル> [<clang の引数>...]

- 自己再ビルド: 渡したコンパイラが出した C から作った wheel1 と、それが出した C から作った wheel1 が、同じ C を出す。
- 適合例: 二つの wheel1 を adapter.py につなぎ、本体を調べる例を期待値と比べる。
- 無作為なプログラムと check_meaning.py の RUNS: 渡したコンパイラと、作った wheel1 が出した C を Clang でビルドして動かし、
  解釈器の結果と手で決めた答えに比べる。受理する例をまとめ、一例を一モジュールとして一度にビルドする。
- check の出力: 上の入力と WRITTEN で、渡したコンパイラと終了コード、判定、残る検査を比べる。

環境変数 SEED で無作為な入力を、SHOW で表示する食い違いの数を変える。
"""
import amount
from amount import QUICK, many
from concurrent.futures import ThreadPoolExecutor
import os
from pathlib import Path
import random
import subprocess
import sys
import tempfile

HERE = Path(__file__).resolve().parent
sys.path[:0] = [str(HERE.parent / "design"), str(HERE)]
from check_conformance import DIRECTORY, compare, package, read_json, run_adapter  # noqa: E402
from check_meaning import runs, same_rows, given as checked, written  # noqa: E402
from check_types import write  # noqa: E402
import random_programs  # noqa: E402

PROGRAMS, GROUP, CALLS = many(1200), 60, 6
CC = [os.environ.get("CC", "clang"), "-std=c23", "-Wall", "-Wextra", "-Werror"]


def emit(compiler, folder, target):
    with open(target, "wb") as out:
        done = subprocess.run([compiler, "emit", folder], stdout=out, stderr=subprocess.PIPE)
    if done.returncode:
        sys.exit(f"{compiler} cannot emit {folder}: {done.stderr.decode()}")


def command(source, target, flags):
    subprocess.run([*CC, *flags, "-DWHEEL_HOST", "-include", source, "-o", target, HERE / "host.c",
                    "-Wl,-stack_size,0x10000000"], check=True)  # Makefile と同じ大きさのスタック


def as_module(files, name):
    return {f"{name}.{p.split('.', 1)[1]}": text for p, text in files.items()}


def random_calls(seed):
    p, r = random_programs.Program(seed), random.Random(seed)
    for f in p.functions:
        every = p.inputs(f)
        for args in r.sample(every, min(CALLS, len(every))):
            want = p.outcome(f, args)
            if len(want) == 3:
                failed, has, v = want
                want = ("fail " if failed else "ret ") + (random_programs.show(v).replace("−", "-") if has else "none")
            yield f.name, [random_programs.show(a).replace("−", "-") for a in args], want


def hand_calls(calls):
    for args, want in calls:
        yield "probe", args.split(", "), want if " " in want else (want, None)


def matches(done, want, name):
    out = done.stdout.decode().rstrip("\n")
    if isinstance(want, str):
        return done.returncode == 0 and out == want
    what, byte = want
    words = out.split(" ")
    return done.returncode == 1 and len(words) == 4 and words[0] == "violation" and words[1].removeprefix(name + ".") == what \
        and words[2].startswith(name + ".") and byte in (None, int(words[3]))


def run_group(compilers, folder, index, group, flags):
    base = Path(folder, f"group{index}")
    source = base / "package"
    source.mkdir(parents=True)
    for i, (files, _) in enumerate(group):
        write(source, as_module(files, f"m{i}"), ())
        for extra in ("paths", "roots"):
            (source / extra).unlink(missing_ok=True)
    problems, count = [], 0
    for which, compiler in compilers.items():
        emit(compiler, source, base / f"{which}.c")
        subprocess.run([*CC, *flags, "-o", base / which, base / f"{which}.c"], check=True)
        for i, (files, calls) in enumerate(group):
            for function, args, want in calls:
                done = amount.run([base / which, f"m{i}.{function}", *args], stdout=subprocess.PIPE, stderr=subprocess.PIPE)
                count += 1
                if not matches(done, want, f"m{i}"):
                    problems.append(f"{which}: {function}({', '.join(args)}) should be {want}, and is {done.returncode} "
                                    f"{done.stdout.decode()}{done.stderr.decode()[:500]}\n{files['m.spec.wh'][-600:]}{files['m.wh'][:900]}")
    return count, problems


def witnessed(seed, verdict):
    """無作為なプログラムが、拒否した位置で本当に違反する引数があるか。モデルは、呼び出しの引数の違反に位置を付けない。"""
    kind, (_, byte) = verdict
    p = random_programs.Program(seed)
    found = (p.outcome(f, args) for f in p.functions for args in p.inputs(f))
    return any(len(x) == 2 and (x[1] == byte or kind == "membership" and x == ("ℕ", None)) for x in found)


def verdicts(old, new, folder, index, files, seed):
    base = Path(folder, f"check{index}")
    write(base, files, ())
    for extra in ("paths", "roots"):
        (base / extra).unlink(missing_ok=True)
    a, b = checked(new, base, ()), checked(old, base, ())
    same = a[0] == b[0] and (same_rows(a[1], b[1]) if a[0] == "accept" else a[0] == "unsupported" or a[1][0] == b[1][0])
    # 前の世代が読まない刻みの型と ∈ ℕ は、作った wheel1 だけが判定する。
    if not same and b[0] == "unsupported" and "does not support" in b[1] and ("this type" in b[1] or "in an expression" in b[1]):
        same = True
    # 積の符号と、同じ積が等しいことは、前の世代にはないことがある。受理なら、作った wheel1 の C を動かした結果をモデルと比べる。
    # その先の誤りまで進んで拒否したなら、モデルで違反する引数を探す。
    if not same and b[0] == "unsupported" and "×" in files["m.spec.wh"] + files["m.wh"] and \
            "deciding whether" in b[1] and ("this value is in ℕ" in b[1] or "keeps this" in b[1]):
        same = a[0] == "accept" or isinstance(seed, int) and witnessed(seed, a)
    return a[0], b[0] == "accept", None if same else f"wheel1: {a}\ngiven: {b}\n{files['m.spec.wh'][-600:]}{files['m.wh'][:900]}"


def main():
    if len(sys.argv) < 2:
        sys.exit(__doc__)
    old, flags = Path(sys.argv[1]).resolve(), sys.argv[2:]
    seed = int(os.environ.get("SEED", "1")) * 100000
    cases = {k: c for k, c in read_json(DIRECTORY / "cases.json").items() if c["inspect"] == "functions"}
    with tempfile.TemporaryDirectory(prefix="wheel1-") as folder, ThreadPoolExecutor(6) as pool:
        first, second, third = (Path(folder, f"c{i}.c") for i in (1, 2, 3))
        one, two = Path(folder, "one"), Path(folder, "two")
        if QUICK:
            one = two = old
        else:
            emit(old, HERE, first)
            command(first, one, flags)
            emit(one, HERE, second)
            command(second, two, flags)
            emit(two, HERE, third)
            if second.read_bytes() != third.read_bytes():
                sys.exit("the C that wheel1 emits for itself changes when it is built from that C")

        # 公開関数のないパッケージと、分割したモジュール
        for name, files, call, want in (
                ("none", {}, "m.f", None),
                ("parts", {"m.spec.wh": "fn f(n: ℤ): ℤ\nfn g(n: ℤ): ℤ\n", "m.wh/a.wh": "impl fn f(n: ℤ): ℤ ≔ h(n)\n",
                           "m.wh/b.wh": "impl fn g(n: ℤ): ℤ ≔ n\nfn h(n: ℤ): ℤ ≔ n + 1\n"}, "m.f", b"ret 5\n")):
            base = Path(folder, name)
            base.mkdir()
            write(base, files, ())
            for extra in ("paths", "roots"):
                (base / extra).unlink(missing_ok=True)
            emit(two, base, Path(folder, f"{name}.c"))
            subprocess.run([*CC, *flags, "-o", Path(folder, f"{name}.x"), Path(folder, f"{name}.c")], check=True)
            done = amount.run([Path(folder, f"{name}.x"), call, "4"], stdout=subprocess.PIPE, stderr=subprocess.PIPE)
            if done.returncode != (4 if want is None else 0) or done.stdout != (want or b""):
                sys.exit(f"{name}: {done}")

        def conform(program):
            adapter = [sys.executable, "-B", HERE / "adapter.py", program, *flags]
            return compare({k: c["expect"] for k, c in cases.items()}, run_adapter(adapter, {k: package(c) for k, c in cases.items()}))

        problems = [p for found in pool.map(conform, {one, two}) for p in found]

        inputs = [(random_programs.Program(i).files, i) for i in range(seed, seed + PROGRAMS)]
        inputs += [(files, calls) for files, _, calls in runs()]
        inputs += [(files, None) for files, _, _ in written()]
        results = list(pool.map(lambda x: verdicts(old, two, folder, *x), [(i, f, e) for i, (f, e) in enumerate(inputs)]))
        problems += [p for *_, p in results if p]
        def grouped(both):
            some = [(files, list(random_calls(extra) if isinstance(extra, int) else hand_calls(extra)))
                    for (files, extra), (kind, too, _) in zip(inputs, results) if kind == "accept" and too == both and extra is not None]
            return [({"given": old, "wheel1": two} if both and old != two else {"wheel1": two}, some[i:i + GROUP]) for i in range(0, len(some), GROUP)]
        groups = grouped(True) + grouped(False)
        accepted = sum(len(group) for _, group in groups)
        alone = sum(len(group) for compilers, group in groups if len(compilers) == 1)
        done = list(pool.map(lambda x: run_group(x[1][0], folder, x[0], x[1][1], flags), enumerate(groups)))
        problems += [p for _, found in done for p in found]
        fixed = "" if QUICK else f"C of itself is a fixed point ({second.stat().st_size} bytes), "
    for p in problems[:int(os.environ.get("SHOW", "5"))]:
        print("---", p, sep="\n")
    if problems:
        sys.exit(f"{len(problems)} problems")
    print(f"wheel1 emit: {fixed}{len(cases)} conformance cases twice, {len(inputs)} verdicts, "
          f"{accepted} programs in C, {alone} of them only by wheel1, {sum(n for n, _ in done)} calls")


if __name__ == "__main__":
    main()
