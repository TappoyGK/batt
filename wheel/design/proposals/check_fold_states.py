"""複数状態の fold を、同じ仮定での帰納と C の実行の両方で検査する。"""
import argparse
from collections import Counter
from itertools import product
from pathlib import Path
import re
import subprocess
from tempfile import TemporaryDirectory

from check_fold_exits import DRIVER
from check_fold_inference import FoldReader, HERE, REVISION, Trial, build, change, expression
from check_fold_inference import results, select, snapshot


def normalize(bindings, body):
    """一つの組をすぐ分解する形も、並べた状態と同じ束縛に直す。"""
    if len(bindings) == 1:
        ((pair, (tag, *types), (start, *values)),) = bindings
        kind, (pattern, *items), value = body[1]
        assert tag == start == pattern == "tuple" and kind == "let" and pair == value
        assert [typ for _, _, typ in items] == types
        bindings = [(name, typ, init) for (_, name, typ), init in zip(items, values, strict=True)]
        body = ("body", *body[2:])
    assert len(bindings) >= 2
    assert all(t == "ℕ" and isinstance(v, str) and v.isdecimal() for _, t, v in bindings)
    return [n for n, _, _ in bindings], [v for _, _, v in bindings], body


def total(names, start, i, steps):
    # どの続行枝でも、組全体に古い各状態が一回ずつ現れ、定数の合計が同じか。
    def collect(x, used):
        if x in names:
            used[x] += 1
            return 0
        if isinstance(x, str) and x.isdecimal():
            return int(x)
        if x[0] == "+":
            return collect(x[1], used) + collect(x[2], used)
        raise ValueError(x)

    increments = set()
    for step in steps:
        used = Counter()
        try:
            increments.add(sum(collect(x, used) for x in step))
        except ValueError:
            return ""
        if used != Counter(names):
            return ""
    if len(increments) != 1:
        return ""
    amount, = increments
    initial = sum(map(int, start))
    part = i if amount == 1 else f"{amount} × {i}"
    rhs = str(initial) if not amount else f"{initial} + {part}" if initial else part
    return " + ".join(names) + " = " + rhs


def project(tree, fields, xs, i):
    """結果と列の長さは現在の状態と位置に、全称の範囲は既に読んだ位置に限る。"""
    def render(x):
        match x:
            case (".", "result", key):
                return fields[key]
            case "result":
                return fields["result"]
            case ("∑", ("in", _, ("call", "indices", seq)), "1") if seq == xs:
                return i
            case ("∀", ("∈", j, ("call", "indices", seq)), pred) if seq == xs:
                assert j not in {xs, i, *fields.values()}
                return f"∀{j} ∈ indices({xs}). {j} < {i} ⇒ {render(pred)}"
            case ("index", seq, offset) if seq == xs:
                return f"{xs}[{render(offset)}]"
            case (op, a, b) if op in ("+", "−", "×", "≤", "≥", "<", ">", "=", "≠", "⇒", "∧"):
                return f"({render(a)} {op} {render(b)})"
            case str(name):
                return name
        raise ValueError(x)
    return render(tree)


def translate(spec, src):
    public = FoldReader(spec.encode()).unit(".spec.wh").declarations[-1]
    fun, proof = FoldReader(src.encode()).unit(".wh").declarations
    assert fun.kind == "impl fn" and fun.name == public.name and fun.signature == public.signature
    assert proof.name == "stops" and all(k == "post" for k, _ in public.contracts)
    _, (_, (_, xs, element)), (_, output, effects) = fun.signature
    assert element == ("apply", "Seq", "ℤ") and effects == ("limit",)
    _, (let, (tag, *items), loop), (last, finish) = fun.body
    op, bindings, i, domain, body = loop
    assert (let, tag, last, op, domain) == ("let", "tuple", "tail", "fold", ("call", "indices", xs))
    names, values, body = normalize(bindings, body)
    assert len({xs, i, *names}) == 2 + len(names) and not re.search(r"\bwalk\b", src + spec)
    assert all(ty == "ℕ" for _, _, ty in items)
    bound = [name for _, name, _ in items if name != "_"]
    assert len(bound) == len(set(bound))
    end = {n: state for (_, n, _), state in zip(items, names, strict=True) if n != "_"}
    if isinstance(finish, str):
        assert output == "ℕ"
        final = end[finish]
        fields = {"result": final}
    else:
        assert finish[:2] == ("record", output)
        assert len({key for _, key, _ in finish[2:]}) == len(finish[2:])
        fields = {k: end[v] for _, k, v in finish[2:]}
        final = output + " { " + ", ".join(f"{k} ≔ {v}" for k, v in fields.items()) + " }"

    steps = []

    def branch(block, level):
        _, (kind, term) = block
        assert kind == "tail"
        indent = " " * level
        if term[0] == "if":
            _, cond, yes, no = term
            return (indent + "if " + expression(cond) + " then\n" + branch(yes, level + 4) +
                    "\n" + indent + "else\n" + branch(no, level + 4))
        assert term[0] == "tuple" and len(term) == len(names) + 1
        steps.append(term[1:])
        # 同じ引数の束縛の下で、全成分を計算してから再帰する。
        args = ", ".join(map(expression, term[1:]))
        return indent + f"walk({xs}, {i} + 1, {args})"

    step = branch(body, 8)
    head = src.split(" {\n", 1)[0]
    assert head.startswith("impl fn ") and spec.count(head[5:] + "\n") == 1
    clauses = spec.split(head[5:] + "\n")[1]
    args = ", ".join(n + ": ℕ" for n in names)
    start = (head + f" ≔ walk({xs}, 0, " + ", ".join(values) + ")\n"
             + f"fn walk({xs}: Seq[ℤ], {i}: ℕ, {args}): {output}\n")
    rest = src.split("\n}", 1)[1]
    tail = f"{clauses}{{\n    if {i} ∉ indices({xs}) then {final}\n    else\n{step}\n}}{rest}"
    j = next(n for n in ("j", "k", "m", "p") if n not in {xs, i, *names})
    bounds = f"{i} ≤ (∑({j} ∈ indices({xs})) 1)"
    joint = total(names, values, i, steps)
    prefix = tuple(project(x, fields, xs, i) for _, x in public.contracts)
    return Trial(spec, start, bounds, joint, prefix, tail)


def examples():
    doc = (HERE / "fold-states.md").read_text(encoding="utf-8")
    a, split, packed, b, small, c, lines = re.findall(r"^\x60{3}wheel\n(.*?)^\x60{3}$", doc, re.M | re.S)
    return (a, split), (a, packed), (b, small), (c, lines)


def triple(pair):
    spec, src = pair
    spec = (spec.replace("    second: ℕ", "    second: ℕ\n    third: ℕ")
                .replace("result.first + result.second =", "result.first + result.second + result.third =")
                .replace("result.first ≤ result.second + 1",
                         "result.third ≤ result.second\n    post result.first ≤ result.third + 1"))
    src = (src.replace("a: ℕ, b: ℕ", "a: ℕ, b: ℕ, c: ℕ")
              .replace("right: ℕ ≔ 0", "right: ℕ ≔ 0, last: ℕ ≔ 0")
              .replace("(right + 1, left)", "(last + 1, left, right)")
              .replace("second ≔ b }", "second ≔ b, third ≔ c }"))
    return spec, src


def mutations(split, small, lines):
    return [
        ("new first used", change(split, "(right + 1, left)", "(right + 1, right + 1)")),
        ("new second used", change(split, "(right + 1, left)", "(left + 1, left)")),
        ("other side first", change(split, "(right + 1, left)", "(right, left + 1)")),
        ("wrong side hidden", change(small, "(right + 1, left)", "(right, left + 1)")),
        ("reset first", change(lines, "full + line + 1", "full + 1")),
        ("wrong separator", change(lines, "xs[i] = 10", "xs[i] = 11")),
        ("never close", change(lines, "(full + line + 1, 0)", "(full, line + 1)")),
        ("always close", change(lines, "(full, line + 1)", "(full + line + 1, 0)")),
    ]


def run(wheel, files, inputs, direct, overwrite=False):
    """固定した版の C の呼び出し口。出力は整数か自然数二〜三個のレコード。"""
    decls = FoldReader(files["first.spec.wh"].encode()).unit(".spec.wh").declarations
    driver = DRIVER.replace("wheel_first_visit", "wheel_first_" + decls[-1].name)
    if decls[0].kind == "record":
        fields = decls[0].signature[1]
        show = ' printf(" "); '.join(f"wh_print_int(e.value.p{i});" for i in range(len(fields)))
        driver = driver.replace("wh_exit_int e", "wh_exit_1 e").replace("wh_print_int(e.value);", "{ " + show + " }")
    with TemporaryDirectory() as folder:
        dest = Path(folder)
        for path, text in files.items():
            (dest / path).write_text(text, encoding="utf-8")
        opts = ["--direct"] if direct else []
        c = subprocess.run([wheel, "emit", *opts, dest], stdout=subprocess.PIPE, text=True,
                           check=True, timeout=60).stdout
        if overwrite:
            # 検証を終えた後に意図的に代入を壊し、実行時の比較が検出できることを確かめる。
            assert c.count("v4 = a3;") == 1 and "wh_int a3 = v3;" in c
            assert c.index("v3 = a2;") < c.index("v4 = a3;")
            c = c.replace("v4 = a3;", "v4 = v3;")
        binary = dest / "sample"
        subprocess.run(["clang", "-std=c23", "-O0", "-DWHEEL_HOST", "-x", "c", "-", "-o", binary],
                       input=c + driver, text=True, check=True, timeout=60)
        data = "".join(" ".join(map(str, [len(xs), *xs])) + "\n" for xs in inputs)
        answer = subprocess.run([binary], input=data, text=True, capture_output=True, check=True, timeout=30)
        return answer.stdout.splitlines()


def check(wheel):
    split, packed, small, lines = examples()
    variants = [split, small, lines, triple(split)]
    pair, single, measure, three = trials = [translate(*v) for v in variants]
    assert translate(*packed) == pair
    assert single.state == pair.state == "left + right = i"
    assert three.state == "left + right + last = i"
    assert measure.state == "full + line = i"

    # 公開契約から作れる候補だけで十分なら、合計の条件を重複させない。
    programs = []
    for trial in trials:
        public = results(wheel, trial.files(state=False))
        assert public == ("reject" if trial is single else "proved")
        assert results(wheel, trial.files(prefix=False)) != "proved"
        files = trial.files(state=(public != "proved"))
        assert results(wheel, files) == "proved"
        print(trial.state, "prefix only:", public, "final: proved")
        programs.append(files)

    for label, pair in mutations(split, small, lines):
        trial = translate(*pair)
        verdict = results(wheel, trial.files())
        pending = label in ("reset first", "wrong separator", "never close")
        assert verdict == ("pending" if pending else "reject"), (label, verdict)
        assert select(wheel, trial) is None, label
        print(label, verdict)

    # 合計しか要求しないと、二番目の側から配る誤実装も契約を満たす。
    weak = split[0].split("    post result.second ≤")[0]
    flipped = translate(*change((weak, split[1]), "(right + 1, left)", "(right, left + 1)"))
    assert results(wheel, flipped.files(state=False)) == "proved"
    assert run(wheel, flipped.files(state=False), [[7]], False) == ["ret 0 1"]

    # 配る個数は列の長さだけで決まる。測る例では改行の位置を全通り変える。
    inputs = [tuple(range(n)) for n in range(65)]
    texts = [xs for n in range(10) for xs in product((65, 10), repeat=n)]
    for direct in (False, True):
        for parts, files in [(2, programs[0]), (3, programs[3])]:
            expected = ["ret " + " ".join(str(len(xs[j::parts])) for j in range(parts)) for xs in inputs]
            assert run(wheel, files, inputs, direct) == expected
        assert run(wheel, programs[1], inputs, direct) == [f"ret {len(xs[::2])}" for xs in inputs]
        expected = []
        for xs in texts:
            tail = xs[::-1].index(10) if 10 in xs else len(xs)
            expected.append(f"ret {len(xs) - tail} {tail}")
        assert run(wheel, programs[2], texts, direct) == expected
        assert run(wheel, programs[0], [[7]], direct, overwrite=True) == ["ret 1 1"]
    print(f"split, firstSize and three: {len(inputs)} lengths each, measure: {len(texts)} inputs, both emission modes")
    print("weak contract and damaged assignment distinguished")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Run without -O.")
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--wheel", type=Path, default=HERE.parents[2] / "tmp/wheel/wheel",
                        help="一時版をビルドする wheel")
    args = parser.parse_args()
    with TemporaryDirectory() as folder:
        dest = Path(folder)
        package = snapshot(dest)
        for label in ("fold", "fold-exits", "fold-inference"):
            subprocess.run(["git", "apply", HERE / (label + ".patch")], cwd=package, check=True)
        seed = args.wheel.resolve()
        print(f"wheel1 {REVISION}, built by {seed}", flush=True)
        build(seed, package, dest / "trial")
        check(dest / "trial")
