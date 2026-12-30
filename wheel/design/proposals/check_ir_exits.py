"""再帰を反復に変換しても、取引外の四つの出口が保存されるかを確認する。"""
import argparse
from itertools import product
from pathlib import Path
import re

from check_local_fn import HERE, invoke, run


def programs():
    doc = (HERE.parent / "ir.md").read_text(encoding="utf-8")
    section = doc.split("### 再帰と反復\n", 1)[1].split("\n## ", 1)[0]
    first, second = re.findall(r"^`{3}wheel\n(.*?)^`{3}$", section, re.M | re.S)
    assert first.count("then ret walk(") == second.count("then broken(n)") == 1
    assert second.count("): ℤ") == 3 and second.count("fail n") == 1
    yield "explicit", first
    yield "tail", first.replace("then ret walk(", "then walk(")
    yield "delegate", second
    yield "receive", second.replace("then broken(n)", "then ret broken(n)")
    for case in ("ret", "fail"):
        yield case + " none", second.replace("): ℤ", "): ℤ or none").replace("fail n", case + " none")


def expected(case, xs):
    if case in ("explicit", "tail"):
        status = "ret" if case == "explicit" and xs else "fail"
        return f"{status} {sum(xs)}"
    for i, x in enumerate(xs):
        if x < 0:
            if case.endswith("none"):
                return case
            status = "fail" if case == "delegate" else "ret"
            return f"{status} {sum(xs[:i])}"
    return f"ret {sum(xs)}"


def package(src):
    return {"pair.spec.wh": src.split(" {", 1)[0].removeprefix("impl ") + "\n    may fail\n",
            "pair.wh": src}


def verify(wheel):
    failures = []
    inputs = [xs for length in range(5) for xs in product((-1, 0, 2), repeat=length)]
    cases = list(programs())
    for case, code in cases:
        files = package(code)
        result = invoke(wheel, files)
        if result.returncode:
            failures.append(f"{case}: check {result.stderr.strip()}")
            continue
        rows = [(xs, expected(case, xs)) for xs in inputs]
        for direct in (False, True):
            try:
                run(wheel, files, rows, direct)
            except AssertionError as err:
                mode = "emit --direct" if direct else "emit"
                failures.append(f"{case} {mode} (input, expected, actual) {err}")
    if failures:
        raise SystemExit("\n".join(failures))
    print(f"IR exits: {len(cases)} programs × {len(inputs)} inputs × 2 modes OK")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--wheel", type=Path, default=HERE.parents[2] / "tmp/wheel/wheel",
                        help="検査する wheel1 の実行ファイル")
    args = parser.parse_args()
    verify(args.wheel.resolve())
