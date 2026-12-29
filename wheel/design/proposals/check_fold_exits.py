"""二つの fold の途中の出口を、wheel1 の一時コピーで検査する。"""
import argparse
from itertools import product
from pathlib import Path
import re
import subprocess
from tempfile import TemporaryDirectory

from check_fold_proof import HERE, FoldReader, changed
from check_fold_trial import check, programs
from check_premises import REVISION, build, snapshot
from probe_control import invoke


def lower(spec, src):
    """第1・3節専用。続行だけを再帰にし、完走の枝に後続の式を移す。"""
    decl = FoldReader(src.encode()).unit(".wh").declarations[0]
    _, (_, count, loop), finish = decl.body
    assert count == (":", "count", "ℕ")
    assert loop[:4] == ("fold", (("done", "ℕ", "0"),), "i", ("call", "indices", "xs"))
    assert finish in (("tail", "count"), ("tail", ("+", "count", "1")))
    head, start = src.split(" {\n    let count: ℕ ≔ fold (done: ℕ ≔ 0) (i ∈ indices(xs)) {\n")
    step, rest = start.split("\n    }\n    ", 1)
    end, others = rest.split("\n}", 1)
    step = changed(step, "else done + 1", "else walk(xs, i + 1, done + 1)")
    end = changed(end, "count", "done")
    # done = i は実験者が選んだ不変条件。位置の範囲も、第1・3節専用。
    header = spec.splitlines()[0].replace("visit(xs: Seq[ℤ])", "walk(xs: Seq[ℤ], i: ℕ, done: ℕ)")
    contract = "    pre done = i ∧ i ≤ (∑(j ∈ indices(xs)) 1)\n    may fail\n"
    if "    post " in spec:
        contract += "    post result ≥ i\n" + spec[spec.index("    post "):].replace(
            "(j < result)", "(i ≤ j ∧ j < result)")
    body = f"""{head} ≔ walk(xs, 0, 0)
{header}
{contract}{{
    if i ∉ indices(xs) then {end}
    else
{step}
}}{others}"""
    return {"first.spec.wh": spec, "first.wh": body}


def cases():
    doc = (HERE / "fold-exits.md").read_text(encoding="utf-8")
    spec, src, example, optional, second = re.findall(r"^\x60{3}wheel\n(.*?)^\x60{3}$", doc, re.M | re.S)
    first = lower(spec, src)
    assert first["first.wh"].split("\nproof stops")[0] == example
    return first, lower(optional, second)


def inspect(wheel, label, case, pending=None, rejection=None):
    run = invoke(wheel, case)
    lines = run.stdout.splitlines()
    print(label, *lines[:3])
    if rejection:
        assert run.returncode == 1 and lines[0].startswith("reject contract first.wh "), run
        assert run.stderr.strip().endswith("contract: " + rejection), run
        return
    assert run.returncode == 0 and lines[0] == "accept", run
    assert lines[-1].startswith("proof first.stops first.wh "), run
    expected = []
    if pending:
        pos = case["first.wh"].encode().index(("post " + pending).encode())
        expected.append(f"contract first.walk post first.wh {pos}")
    assert lines[1:-1] == expected, run


DRIVER = r"""
int main(void) {
    int size;
    while (scanf("%d", &size) == 1) {
        wh_int items[64];
        if (size < 0 || size > 64) return 20;
        for (int i = 0; i < size; ++i) {
            int x;
            if (scanf("%d", &x) != 1) return 21;
            items[i] = wh_small(x);
        }
        wh_t0 xs = { .len = (size_t)size, .items = items };
        wh_exit_int e = wheel_first_visit(xs);
        printf(e.failed ? "fail " : "ret ");
        if (e.defined) wh_print_int(e.value);
        else printf("none");
        printf("\n");
    }
    return 0;
}
"""


def execute(wheel, case, inputs, direct=False, observe=False):
    # 同じ引数と出口を使う別の fold も、公開された名前で呼ぶ。
    decl, = FoldReader(case["first.spec.wh"].encode()).unit(".spec.wh").declarations
    driver = DRIVER.replace("wheel_first_visit", "wheel_first_" + decl.name)
    with TemporaryDirectory() as folder:
        dest = Path(folder)
        for path, text in case.items():
            (dest / path).write_text(text, encoding="utf-8")
        opts = ["--direct"] if direct else []
        c = subprocess.run([wheel, "emit", *opts, dest], check=True, timeout=30,
                           stdout=subprocess.PIPE, text=True).stdout
        if observe:
            # この版の C の列アクセスにだけ位置の記録を挟む。実行時検査が残る例では使わない。
            c, n = re.subn(r"\.items\[(v\d+\.small)\]",
                           r'.items[(printf("%lld ", (long long)\1), \1)]', c)
            assert n == 1 and c.partition("// first." + decl.name)[2].count(".items[") == 1, "unexpected access sites in the emitted code"
        binary = dest / "visit"
        subprocess.run(["clang", "-std=c23", "-O0", "-DWHEEL_HOST", "-x", "c", "-", "-o", binary],
                       input=c + driver, text=True, check=True, timeout=60)
        data = "".join(" ".join(map(str, [len(xs), *xs])) + "\n" for xs in inputs)
        return subprocess.run([binary], input=data, capture_output=True, text=True, timeout=30)


def expected(xs, optional):
    for i, x in enumerate(xs):
        if optional and x in (2, -2):
            return i + 1, "ret none" if x == 2 else "fail none"
        if x and not (optional and x == -3):
            return i + 1, f"ret {i}" if x > 0 else f"fail {i}"
    return len(xs), f"ret {len(xs) + int(optional)}"


def compare_outputs(wheel, case, optional):
    alphabet, lengths = ((0, 1, -1, 2, -2, -3), 5) if optional else ((0, 1, -1), 7)
    inputs = [xs for n in range(lengths) for xs in product(alphabet, repeat=n)]
    for direct, observe in product((False, True), repeat=2):
        result = execute(wheel, case, inputs, direct, observe)
        result.check_returncode()
        for xs, got in zip(inputs, result.stdout.splitlines(), strict=True):
            count, exit_text = expected(xs, optional)
            visits = "".join(f"{i} " for i in range(count)) if observe else ""
            assert got == visits + exit_text, (xs, got, visits, exit_text)
    print(f"optional={optional}: {len(inputs)} inputs, both emission modes, with and without observation")


def controls(wheel, case):
    def replace(old, new):
        return {**case, "first.wh": changed(case["first.wh"], old, new)}

    for label, old, new, reason in [
        ("positive fails", "ret done", "fail done", "post"),
        ("negative succeeds", "fail done", "ret done", "post"),
        ("stop at zero", "if x > 0", "if x ≥ 0", "post"),
        ("jump", "i + 1, done + 1", "i + 2, done + 2", "pre"),
        ("wrong count", "i + 1, done + 1", "i + 1, done", "pre"),
        ("cycle", "i + 1, done + 1", "i, done", "↓"),
    ]:
        inspect(wheel, label, replace(old, new), rejection=reason)

    call = "walk(xs, i + 1, done + 1)"
    for label, old, new, pending, xs, wrong in [
        ("skip positive", "ret done", call, "∀j", (0, 1, -1), "fail 2"),
        ("skip negative", "fail done", call, "∀j", (0, -1, 1), "ret 2"),
        ("ret call", "else " + call, "else ret " + call, "failed", (0, -1, 1), "ret 1"),
    ]:
        bad = replace(old, new)
        inspect(wheel, label, bad, pending=pending)
        result = execute(wheel, bad, [xs])
        pos = bad["first.wh"].encode().index(("post " + pending).encode())
        assert result.returncode == 1 and result.stdout.strip() == f"violation post first.wh {pos}", result
        # 公開・非公開の両方から該当の一節だけを抜くと、どの誤りを見逃すか。
        weak = {path: re.sub("^    post " + pending + ".*\n", "", text, flags=re.M)
                for path, text in bad.items()}
        inspect(wheel, label + " without clause", weak)
        leaked = execute(wheel, weak, [xs])
        assert leaked.returncode == 0 and leaked.stdout.strip() == wrong, leaked


def compare(base, trial):
    first, second = cases()
    inspect(base, "before", first, pending="∀j")
    inspect(trial, "after", first)
    inspect(trial, "also none", second)
    check(trial, "line splitter", programs()["prefix"][1], "accept")
    compare_outputs(trial, first, False)
    compare_outputs(trial, second, True)
    controls(trial, first)


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Run without -O.")
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--wheel", type=Path, default=HERE.parents[2] / "tmp/wheel/wheel",
                        help="二つの処理系をビルドする wheel")
    args = parser.parse_args()
    seed = args.wheel.resolve()
    with TemporaryDirectory() as folder:
        dest = Path(folder)
        package = snapshot(dest)
        print(f"wheel1 {REVISION}, built by {seed}", flush=True)
        for label in ("fold", "fold-exits"):
            subprocess.run(["git", "apply", HERE / (label + ".patch")], cwd=package, check=True)
            build(seed, package, dest / label)
        compare(dest / "fold", dest / "fold-exits")
