"""fold の整数状態と公開事後条件から、帰納法で試す候補を作る設計実験。"""
import argparse
from dataclasses import dataclass, replace
from itertools import product
from pathlib import Path
import re
import subprocess
from tempfile import TemporaryDirectory

from check_fold_exits import compare_outputs, execute
from check_fold_proof import FoldReader, HERE
from check_premises import REVISION, build, snapshot
from probe_control import invoke


@dataclass
class Trial:
    spec: str
    start: str
    bounds: str
    state: str
    prefix: tuple[str, ...]
    body: str

    def files(self, state=True, prefix=True):
        conditions = [self.bounds, self.state if state else "", *(self.prefix if prefix else ())]
        before = "".join("    pre " + s + "\n" for s in conditions if s)
        return {"first.spec.wh": self.spec, "first.wh": self.start + before + self.body}


def expression(node):
    match node:
        case str(name):
            return name
        case ("index", xs, i):
            return f"{expression(xs)}[{expression(i)}]"
        case ("call", f, arg):
            return f"{f}({expression(arg)})"
        case (op, left, right) if op in ("+", "−", "×", "=", "≠", ">", "<", "≤", "≥", "∧", "∨"):
            return f"({expression(left)} {op} {expression(right)})"
    raise ValueError(node)


def addition(node, state):
    """加算だけの式を「状態変数の出現回数、定数の和」に分解する。"""
    if node == state:
        return 1, 0
    if isinstance(node, str) and node.isdecimal():
        return 0, int(node)
    if isinstance(node, tuple) and node[0] == "+":
        a, b = addition(node[1], state)
        c, d = addition(node[2], state)
        return a + c, b + d
    raise ValueError(node)


def numeric(state, start, i, updates):
    if not updates:
        return "", False
    try:
        terms = [addition(x, state) for x in updates]
    except ValueError:
        return "", False
    if any(k != 1 for k, _ in terms):
        return "", False

    def bound(step):
        if step == 0:
            return start
        term = i if step == 1 else f"{step} × {i}"
        return term if start == "0" else f"{start} + {term}"

    deltas = [v for _, v in terms]
    low, high = bound(min(deltas)), bound(max(deltas))
    if low == high:
        return f"{state} = {low}", start == "0" and deltas[0] == 1
    return f"{low} ≤ {state} ∧ {state} ≤ {high}", False


def processed(contracts, xs, i, state, equal):
    # 公開した結果の条件を、処理済みの列に対する状態の候補として読む。
    # 二種類とも P は xs の指定位置と定数を比較する場合に限る。
    earlier, boundary = [], []
    for kind, clause in contracts:
        if kind != "post":
            continue
        match clause:
            case ("∀", ("∈", j, ("call", "indices", seq)), ("⇒", ("<", k, "result"),
                  (op, ("index", row, pos), value))) if j == k == pos and j not in {state, i}:
                terms, start, at = earlier, f"∀{j} ∈ indices({xs}). {j} < {state}", j
            case ("⇒", ("∈", "result", ("call", "indices", seq)),
                  (op, ("index", row, "result"), value)):
                if equal:  # 状態と添字が等しければ、この前件は偽。
                    continue
                terms, start, at = boundary, f"{state} < {i}", state
            case _:
                continue
        if seq == row == xs and op in ("=", "≠", "<", ">") and isinstance(value, str) and value.isdecimal():
            terms.append(f"{start} ⇒ {xs}[{at}] {op} {value}")
    return tuple(earlier + boundary)


def translate(spec, src):
    """一つの整数列と一つの自然数状態。明示した出口と続行を構文木で分ける。"""
    public, = FoldReader(spec.encode()).unit(".spec.wh").declarations
    fun = FoldReader(src.encode()).unit(".wh").declarations[0]
    assert fun.kind == "impl fn" and fun.name == public.name and fun.signature == public.signature
    assert all(kind in ("post", "may") for kind, _ in public.contracts)
    _, (_, (_, xs, element)), (_, result, effects) = fun.signature
    assert element == ("apply", "Seq", "ℤ") and result in ("ℕ", ("or", "ℕ", "none"))
    assert effects == ("limit",)
    _, (binding, (_, count, ty), loop), (last, finish) = fun.body
    assert (binding, ty, last) == ("let", "ℕ", "tail")
    op, ((state, typ, init),), i, domain, body = loop
    assert (op, typ, domain) == ("fold", "ℕ", ("call", "indices", xs))
    assert isinstance(init, str) and init.isdecimal()
    assert len({xs, i, state, count, "walk"}) == 5 and not re.search(r"\bwalk\b", src + spec)
    assert finish in (count, ("+", count, "1"), "0")
    updates = []

    def branch(block, spaces):
        pad = " " * spaces
        out = ""
        for kind, (_, name, t), value in block[1:-1]:
            assert kind in ("let", "let?") and t == "ℤ" and name not in {xs, state, i}
            out += f"{pad}let {name}: {t} ≔ {expression(value)}" + ("?" if kind == "let?" else "") + "\n"
        kind, term = block[-1]
        if kind in ("ret", "fail"):
            return out + pad + kind + " " + expression(term)
        assert kind == "tail"
        if term[0] == "if":
            _, condition, yes, no = term
            return (out + pad + "if " + expression(condition) + " then\n" + branch(yes, spaces + 4)
                    + "\n" + pad + "else\n" + branch(no, spaces + 4))
        updates.append(term)
        return out + pad + f"walk({xs}, {i} + 1, {expression(term)})"

    step = branch(body, 8)
    head, clauses = spec.split("\n", 1)
    assert src.startswith("impl " + head + " {")
    rest = src.split("\n}", 1)[1]
    returns = head.split("): ", 1)[1]
    start = (f"impl {head} ≔ walk({xs}, 0, {init})\n"
             f"fn walk({xs}: Seq[ℤ], {i}: ℕ, {state}: ℕ): {returns}\n")
    final = state if finish == count else "0" if finish == "0" else state + " + 1"
    tail = f"{clauses}{{\n    if {i} ∉ indices({xs}) then {final}\n    else\n{step}\n}}{rest}"
    j = next(name for name in ("j", "k", "m", "p") if name not in {xs, state, i})
    invariant, equal = numeric(state, init, i, updates)
    return Trial(spec, start, f"{i} ≤ (∑({j} ∈ indices({xs})) 1)",
                 invariant, processed(public.contracts, xs, i, state, equal), tail)


def examples():
    def blocks(file):
        doc = (HERE / file).read_text(encoding="utf-8")
        return re.findall(r"^\x60{3}wheel\n(.*?)^\x60{3}$", doc, re.M | re.S)

    spec, visit, _, optional, read = blocks("fold-exits.md")
    ls, leading, fs, frame = blocks("fold-inference.md")
    return (spec, visit), (optional, read), (ls, leading), (fs, frame)


def change(pair, old, new):
    spec, src = pair
    assert src.count(old) == 1
    return spec, src.replace(old, new)


def controls(visit, lead, frame):
    return [
        ("initial", change(visit, "done: ℕ ≔ 0", "done: ℕ ≔ 1")),
        ("stuck count", change(visit, "done + 1", "done")),
        ("missed first", change(visit, "ret done", "done + 1")),
        ("wrong exit", change(visit, "fail done", "ret done")),
        ("counts later zeros", change(lead, "n = k ∧ ", "")),
        ("bad branch", change(lead, "else n", "else n + 1")),
        ("wrong stride", change(frame, "bytes + 2", "bytes + 3")),
    ]


def results(wheel, case):
    run = invoke(wheel, case)
    lines = run.stdout.splitlines()
    if run.returncode:
        # 試した内部関数についての失敗。元のプログラムの違反とは限らない。
        assert run.returncode == 1 and lines[0].startswith("reject contract "), run
        return "reject"
    assert lines[0] == "accept" and lines[-1].startswith("proof first.stops first.wh "), run
    checks = lines[1:-1]
    assert all(line.startswith(("contract ", "check ")) for line in checks), run
    return "pending" if checks else "proved"


def select(wheel, trial):
    """候補の組を最大四通り試す。検査が一つでも残る案は使わない。"""
    for state in ([True, False] if trial.state else [False]):
        for prefix in ([True, False] if trial.prefix else [False]):
            if results(wheel, trial.files(state, prefix)) == "proved":
                return state, prefix
    return None


def run_cases(wheel, files, answer):
    inputs = [xs for n in range(7) for xs in product((0, 1, -1), repeat=n)]
    expected = [answer(xs) for xs in inputs]
    for direct in (False, True):
        run = execute(wheel, files, inputs, direct=direct)
        run.check_returncode()
        assert run.stdout.splitlines() == expected
    print(f"{len(inputs)} inputs: matched with and without --direct")


def compare(before, wheel):
    visit, optional, lead, frame = examples()
    first, read, leading, size = (translate(*case) for case in (visit, optional, lead, frame))
    assert first.state == read.state == "done = i"
    assert leading.state == "0 ≤ n ∧ n ≤ k" and len(leading.prefix) == 2
    assert size.state == "bytes = 8 + 2 × k"
    for trial in (first, leading):
        assert results(before, trial.files()) == "pending"
    for trial in (first, read, leading, size):
        print(trial.state, *trial.prefix)
        assert select(wheel, trial) == (True, bool(trial.prefix))
    assert results(wheel, first.files(state=False)) == "reject"
    assert results(wheel, first.files(prefix=False)) == "pending"
    assert results(wheel, read.files(state=False)) == "proved"
    for clause in leading.prefix:
        partial = replace(leading, prefix=(clause,))
        assert results(wheel, partial.files()) != "proved", clause

    # 名前と加算の表記を変える。同じ条件が出ることと実際の受理を両方確かめる。
    renamed = re.sub(r"\bi\b", "pos", visit[1].replace("done", "passed").replace("passed + 1", "1 + passed"))
    other = translate(visit[0], renamed)
    assert other.state == "passed = pos" and select(wheel, other) == (True, True)
    # 状態自身を二度使う更新と、入力に依存する増分に定数の規則を適用しない。
    for expr in ("bytes + bytes", "bytes + words[k]"):
        assert translate(*change(frame, "bytes + 2", expr)).state == ""

    # 反復で数えた個数と最後に返す位置は別かもしれない。常に 0 を返す例。
    unused = (lead[0].replace("    post result ∈ indices(samples) ⇒ samples[result] ≠ 0\n", ""),
              lead[1].replace("if n = k ∧ samples[k] = 0 then n + 1 else n", "n + 1")
                     .replace("    total\n", "    0\n"))
    ignored = translate(*unused)
    assert results(wheel, ignored.files()) == "pending"
    assert select(wheel, ignored) == (True, False)
    print("discarded a spurious prefix condition")

    for label, pair in controls(visit, lead, frame):
        trial = translate(*pair)
        verdict = results(wheel, trial.files())
        assert verdict == ("pending" if label in {"missed first", "counts later zeros", "bad branch"} else "reject")
        assert select(wheel, trial) is None, label
        print(label, verdict, trial.state)

    def stop(xs):
        return next((i for i, x in enumerate(xs) if x), len(xs))

    def search(xs):
        i = stop(xs)
        return ("fail " if i < len(xs) and xs[i] < 0 else "ret ") + str(i)

    run_cases(wheel, first.files(), search)
    run_cases(wheel, leading.files(), lambda xs: f"ret {stop(xs)}")
    run_cases(wheel, size.files(), lambda xs: f"ret {8 + 2 * len(xs)}")
    run_cases(wheel, ignored.files(prefix=False), lambda xs: "ret 0")
    compare_outputs(wheel, read.files(), True)


def compilers(seed, dest):
    package = snapshot(dest)
    for label in ("fold", "fold-exits", "fold-inference"):
        subprocess.run(["git", "apply", HERE / (label + ".patch")], cwd=package, check=True)
        if label != "fold":
            build(seed, package, dest / label)
    return dest / "fold-exits", dest / "fold-inference"


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Run without -O.")
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--wheel", type=Path, default=HERE.parents[2] / "tmp/wheel/wheel",
                        help="二つの処理系をビルドする wheel")
    args = parser.parse_args()
    with TemporaryDirectory() as folder:
        seed = args.wheel.resolve()
        print(f"wheel1 {REVISION}, built by {seed}", flush=True)
        compare(*compilers(seed, Path(folder)))
