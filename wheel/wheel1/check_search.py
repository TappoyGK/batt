"""関数の入力の列挙を、手で決めた答え、値の集合、random_programs.py の解釈器と比べる。

    python3 -B wheel/wheel1/check_search.py <wheel1 の実行ファイル>

- 適合例の damage と、その変更: 件数と反例。最適化の有無で同じこと。
- 列挙: 型ごとに番号から作った値を並べ、同じ値が二度出ないこと、有限の型はすべての値が、
  無限の型は小さい値のすべてが出ること。
- 無作為なプログラム: 反例は解釈器でも違反で、番号順に試し終えた入力は違反しないこと。
- 外部の操作: 操作の応答を Python で数え上げ、完了した経路の数と、違反する経路の有無が同じこと。
- 関数の引数: 手で決めた例の結果と、Bool から Bool への関数をすべて数え上げた結果に、違反の有無が合うこと。
- 処理系のソース: 区間、有理数、列の計算が満たすはずの性質として書いた非公開関数に、反例がないこと。
- 再開: 続きから始めること。関数、依存先、契約が変われば最初から調べること。壊れた記録を使わないこと。

環境変数 SEED で無作為な入力を変える。
"""
import amount
from amount import CORES, many
from collections import Counter
from concurrent.futures import ProcessPoolExecutor
import itertools
import json
import os
import random
from pathlib import Path
import re
import subprocess
import sys
import tempfile

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import random_programs  # noqa: E402

GAME = HERE.parent / "design" / "examples" / "game"
FLAGS = ["-std=c23", "-Wall", "-Wextra", "-Werror", "-O0"]
PROGRAMS, OUTSIDE, GIVEN_FUNCTIONS = many(600), many(200), many(100)
DUEL = {name: (GAME / name).read_text() for name in ("port.spec.wh", "duel.spec.wh", "duel.wh")}


def write(folder, files):
    Path(folder).mkdir(exist_ok=True)
    for name, text in files.items():
        Path(folder, name).parent.mkdir(exist_ok=True)
        Path(folder, name).write_text(text)
    return folder


def made(compiler, folder, target, direct=False):
    done = amount.run([compiler, "search", *(["--direct"] if direct else []), target, folder], capture_output=True, text=True)
    return done.returncode, done.stdout if done.returncode == 0 else done.stderr


def build(base, source, name="p"):
    err = amount.compiled(source, Path(base, name), FLAGS)
    assert not err, err
    return Path(base, name)


def ran(program, *args):
    done = subprocess.run([program, *map(str, args)], capture_output=True, text=True, timeout=60)
    return done.stdout.splitlines()


def altered(files, name, old, new):
    assert files[name].count(old) == 1, (name, old)
    return {**files, name: files[name].replace(old, new)}


# 名前、ファイル、対象、最初の番号と件数と候補の数、答えの行の先頭
# 防具の値を、契約から決まらない関数で渡す。検査では違反と決まらず、探索で動かして初めて分かる。
def worn(n):
    files = altered(DUEL, "duel.wh", "if defense = port.C then 3 else 0", f"if defense = port.C then worn({n}) else worn(0)")
    return {**files, "duel.wh": files["duel.wh"] + "\nfn worn(n: ℕ): ℕ\n    failed ⇔ false\n≔ n\n"}


WEAK = worn(2)
OWN = {"m.spec.wh": "fn open(n: ℤ): ℤ\n    failed ⇔ false\n",
       "m.wh": "impl fn open(n: ℤ): ℤ ≔ n\nfn hidden(n: ℤ): ℤ\n    failed ⇔ false\n    post result < 5\n{ open(n) }\n"
               "fn used(n: ℤ): ℤ\n    failed ⇔ false\n{ if n = 3 then hidden(7) else n }\n"
               "type Two ≔ { n ∈ ℕ | n < 2 }\nfn small(n: Two, b: Bool): Two\n    failed ⇔ false\n{ n }\n"}
FAILS = "    failed ⇔ false\n"
SAME = {"m.spec.wh": f"fn f(n: ℤ): ℤ\n{FAILS}fn f(b: Bool): Bool\n{FAILS}fn g[T: Eq](x: T, y: T): Bool\n{FAILS}",
        "m.wh": "impl fn f(n: ℤ): ℤ ≔ n\nimpl fn f(b: Bool): Bool ≔ b\nimpl fn g[T: Eq](x: T, y: T): Bool ≔ x = y\n"}
BORN = {"m.spec.wh": f"entity P\nfn f(p: P, s: Set[P]): Bool !{{fresh P}}\n{FAILS}    post result\nfn has(p: P, s: Set[P]): Bool\n{FAILS}    post result ⇔ calls(p, s)\n"
                     f"fn calls(p: P, s: Set[P]): Bool\n{FAILS}",
        "m.wh": "impl fn f(p: P, s: Set[P]): Bool !{fresh P} {\n    let q: P ≔ fresh P\n    has(q, s) = has(p, ∅) ∧ q ≠ p\n}\n"
                "impl fn has(p: P, s: Set[P]): Bool ≔ p ∈ s\nimpl fn calls(p: P, s: Set[P]): Bool ≔ s ≠ ∅ ∧ p ∈ s\n"}


def outside(contracts, signature, body):
    """外部の操作 Io!a と Io!b を使う、一つの関数"""
    limit = "!{io!a, io!b}"
    return {"port.effect.wh": "effect Io\n\n" + contracts, "m.spec.wh": f"on sys\n\nfn f(io: port.Io; {signature[0]} {limit}\n{signature[1]}",
            "sys.platform.wh": f"use port\n\nentry fn main(io: port.Io; b: Bool): Bool or none {limit}\n",
            "main.entry.wh": f"on sys\n\nimpl fn main(io: port.Io; b: Bool): Bool or none {limit} {{ b }}\n",
            "m.wh": f"on sys\n\nimpl fn f(io: port.Io; {signature[0]} {limit} {{\n{body}}}\n"}


NO_B = f"fn Io!b(): Bool\n{FAILS}"
GIVEN = [
    ("a signature", SAME, "m.f(Bool)", (0, 100, 100), ["exhaustive 2 2 0"]),
    ("a type argument", SAME, "m.g[Bool]", (0, 100, 100), ["exhaustive 4 4 0"]),
    ("a type argument and a signature", SAME, "m.g[Seq[ℤ]](Seq[ℤ], Seq[ℤ])", (0, 100, 100), ["sampled 100 100 0"]),
    ("a type with a call", {"m.spec.wh": f"type E ≔ {{ n ∈ ℕ | ok(n) }}\nfn ok(n: ℕ): Bool\n{FAILS}fn f(e: E, b: Bool): ℕ\n{FAILS}    post result = g(e)\nfn g(n: ℕ): ℕ\n{FAILS}",
                            "m.wh": "impl fn ok(n: ℕ): Bool ≔ n < 3\nimpl fn f(e: E, b: Bool): ℕ ≔ if e = 2 ∧ b then 7 else e\nimpl fn g(n: ℕ): ℕ ≔ n\n"}, "m.f", (0, 100, 100),
     ["violation post m.spec.wh", "counterexample 7 5 2", "argument 0 2", "argument 1 true"]),
    ("individuals", BORN, "m.f", (0, 2000, 2000), ["sampled 2000 2000 0"]),
    ("an answer that breaks it", outside(f"fn Io!a(n: ℤ): ℤ\n{FAILS}{NO_B}", ("n: Bool): ℤ", FAILS + "    post result ≠ 2\n"), "    io!a(7)\n"), "m.f", (0, 100, 100),
     ["violation post m.spec.wh", "counterexample", "argument 0 false", "call port.Io!a", "on 0", "given 7", "gives 2"]),
    ("a failure that is passed on", outside(f"fn Io!a(n: ℤ): Bool or none\n    may fail\n{NO_B}", ("n: Bool): Bool or none", FAILS), "    let x: Bool ≔ io!a(7)?\n    x\n"), "m.f", (0, 100, 100),
     ["violation failed m.spec.wh", "counterexample", "argument 0 false", "call port.Io!a", "on 0", "given 7", "gives failed none"]),
    ("no answer at all", outside(f"fn Io!a(n: ℤ): Bool\n{FAILS}    post result ∧ ¬result\n{NO_B}", ("n: Bool): Bool", FAILS), "    io!a(7)\n"), "m.f", (0, 100, 100),
     ["unanswered 0 0 0", "argument 0 false", "call port.Io!a", "on 0", "given 7"]),
    ("new individuals", {**(NEW := outside(f"entity P\nfn Io!a(s: Set[P]): P\n{FAILS}    post created(result)\nfn Io!b(p: P): P\n{FAILS}    post result = p\n",
                                           ("p: port.P): Bool", FAILS + "    post result\n"), "    let q: port.P ≔ io!a({p})\n    let r: port.P ≔ io!b(q)\n    r ≠ p\n")),
                         "port.effect.wh": NEW["port.effect.wh"].replace("effect Io\n\nentity P\n", "entity P\n\neffect Io\n\n")}, "m.f", (0, 5, 100000), ["sampled"]),
    ("damage", DUEL, "duel.damage", (0, 100, 100), ["exhaustive 16 16 0"]),
    ("damage, fifteen", DUEL, "duel.damage", (0, 15, 100), ["incomplete 15 15 0"]),
    ("damage, sixteen", DUEL, "duel.damage", (0, 16, 100), ["exhaustive 16 16 0"]),
    ("powers", DUEL, "duel.powers", (0, 100, 100), ["exhaustive 4 4 0"]),
    ("remaining", DUEL, "duel.remaining", (0, 50, 1000), ["sampled"]),
    ("weaker armor", WEAK, "duel.damage", (0, 100, 100), ["violation post duel.spec.wh", "counterexample", "argument 0 A", "argument 1 C"]),
    ("a private function", OWN, "m.hidden", (0, 100, 100), ["violation post m.wh", "counterexample 9 9 0", "argument 0 5"]),
    ("the caller of it", OWN, "m.used", (0, 100, 100), ["violation post m.wh", "counterexample 5 5 0", "argument 0 3"]),
    ("outside the type", OWN, "m.small", (0, 100, 40), ["sampled 40 4 36"]),
]


def by_hand(item):
    compiler, (name, files, target, args, want), direct = item
    with tempfile.TemporaryDirectory(prefix="wheel-search-") as base:
        code, source = made(compiler, write(Path(base, "in"), files), target, direct)
        if code:
            return "by hand", f"{name}: {source}"
        got = ran(build(base, source), *args)
    fits = len(got) == len(want) and all(g == w or g.startswith(w + " ") or g.startswith(w + "\t") for g, w in zip(got, want))
    return "by hand", None if fits else f"{name}, direct {direct}: {got}"


# 列挙。型、番号の数、必ず出る値。有限なら、出る値はこれだけ。

INTS = [str(n) for n in range(-3, 4)]
TYPES = """type Color ≔ Red | Green | Blue
type Mixed ≔ Pair(Color, Bool) | Number(ℤ) | None1 | Both(ℤ, Bool)
type Tree ≔ Leaf | Node(Tree, Tree)
record Point { x: ℤ, up: Bool, c: Color }
record Flags { a: Bool, b: Color }
type Wide ≔ Wide(ℤ, ℤ, ℤ)
"""
COLORS, BOOLS = ["Red", "Green", "Blue"], ["false", "true"]
TREES = {"Leaf"}
for _ in range(2):
    TREES |= {f"Node({a}, {b})" for a in TREES for b in TREES}


def maps(keys, values, most):
    """keys の一部から values への写像のうち、キーが most 個までのもの"""
    return ["{" + ", ".join(f"{k} ↦ {v}" for k, v in zip(ks, vs)) + "}"
            for n in range(most + 1) for ks in itertools.combinations(keys, n) for vs in itertools.product(values, repeat=n)]


# 整数は 0、1、-1 の順に番号が付き、キーもその順に入る。
NEAR = ["0", "1", "-1"]
LISTS = [f"[{', '.join(x)}]" for n in range(4) for x in itertools.product(BOOLS, repeat=n)]
ENUMERATED = [
    ("Color", 99, True, COLORS),
    ("Flags", 99, True, [f"Flags {{ a ≔ {a}, b ≔ {b} }}" for a in BOOLS for b in COLORS]),
    ("Flags, Color, Bool", 99, True, ["|".join(x) for x in itertools.product(
        [f"Flags {{ a ≔ {a}, b ≔ {b} }}" for a in BOOLS for b in COLORS], COLORS, BOOLS)]),
    ("ℤ", 200, False, INTS),
    ("ℤ, ℤ", 3000, False, ["|".join(x) for x in itertools.product(INTS, INTS)]),
    ("Bool, ℤ", 200, False, ["|".join(x) for x in itertools.product(BOOLS, INTS)]),
    ("Seq[Bool]", 200, False, LISTS),
    ("Seq[ℤ]", 5000, False, [f"[{', '.join(x)}]" for n in range(3) for x in itertools.product(INTS[2:6], repeat=n)]),
    ("Mixed", 2000, False, [f"Pair({a}, {b})" for a in COLORS for b in BOOLS] + [f"Number({n})" for n in INTS]
     + ["None1"] + [f"Both({n}, {b})" for n in INTS for b in BOOLS]),
    ("Tree", 3000, False, sorted(TREES)),
    ("Point", 2000, False, [f"Point {{ x ≔ {n}, up ≔ {b}, c ≔ {c} }}" for n in INTS for b in BOOLS for c in COLORS]),
    ("Wide", 20000, False, [f"Wide({', '.join(x)})" for x in itertools.product(INTS[2:5], repeat=3)]),
    ("Seq[Mixed]", 3000, False, ["[]", "[None1]", "[Number(0)]"]),
    ("Set[Bool]", 99, True, ["{}", "{false}", "{true}", "{false, true}"]),
    ("Set[ℤ]", 2000, False, ["{}"] + [f"{{{n}}}" for n in INTS]),
    ("Set[Seq[Bool]], Bool", 2000, False, [f"{x}|{b}" for x in ("{}", "{[]}", "{[], [false]}") for b in BOOLS]),
    ("Set[Char], Bool", 2000, False, [f"{{}}|{b}" for b in BOOLS]),
    ("Bool ⇀ Color", 99, True, maps(BOOLS, COLORS, 2)),
    ("ℤ ⇀ Bool", 2000, False, maps(NEAR, BOOLS, 2)),
    ("Bool ⇀ ℤ", 2000, False, maps(BOOLS, NEAR, 1)),
    ("ℤ ⇀ ℤ", 2000, False, maps(NEAR, NEAR, 1)),
    ("Char", 60000, False, ["Code(0)", "Code(55295)", "Code(57344)"]),
]


def enumerated(item):
    compiler, (types, count, finite, want) = item
    params = ", ".join(f"a{i}: {t}" for i, t in enumerate(types.split(", ")))
    files = {"m.spec.wh": f"{TYPES}fn f({params}): ℤ\n    failed ⇔ false\n", "m.wh": f"impl fn f({params}): ℤ ≔ 0\n"}
    with tempfile.TemporaryDirectory(prefix="wheel-search-") as base:
        code, source = made(compiler, write(Path(base, "in"), files), "m.f")
        if code:
            return "enumerated", f"{types}: {source}"
        head, tail = source.rsplit("WH_SEARCH(", 1)
        size = re.match(r"WH_FINITE\((\d+)u\)", tail)
        if bool(size) != finite and types != "Char":
            return "enumerated", f"{types}: domain {tail}"
        count = min(count, int(size[1])) if size else count
        # 型の値にならない番号は飛ばす。
        shown = head + "[[maybe_unused]] static void use(void) { wh_trying = wh_try(0); wh_report(\"\"); wh_number(\"\"); }\n" \
            f"int main(void) {{ for (uint64_t n = 0; n < {count}; n++) {{ wh_begin(); wh_show(n); if (wh_nothing) printf(\"nothing\\n\"); printf(\"end\\n\"); }} }}\n"
        text = subprocess.run([build(base, shown)], capture_output=True, text=True, check=True).stdout
    rows = ["|".join(line.split(" ", 2)[2] for line in row.splitlines()) for row in text.split("end\n")[:-1] if not row.endswith("nothing\n")]
    problems = [f"twice: {x}" for x, n in Counter(rows).items() if n > 1][:3] + [f"missing: {x}" for x in want if x not in set(rows)][:3]
    if finite and len(rows) != len(want):
        problems.append(f"{len(rows)} values")
    return "enumerated", f"{types}: {problems}" if problems else None


# 無作為なプログラム

def values_of(lines):
    return [{"true": True, "false": False}[x] if x in ("true", "false") else int(x) for x in (line.split(" ", 2)[2] for line in lines)]


def rank(v):
    return 2 * v - 1 if v > 0 else -2 * v


def interpreted(item):
    compiler, seed = item
    p = random_programs.Program(seed)
    f = p.functions[seed % len(p.functions)]
    with tempfile.TemporaryDirectory(prefix="wheel-search-") as base:
        folder = write(Path(base, "in"), p.files)
        found = []
        for direct in (False, True):
            code, source = made(compiler, folder, f"m.{f.name}", direct)
            if code == 3:
                return "random unsupported", None
            if code:
                return "random rejected", None    # 同じパッケージの別の関数の誤りを含む
            found.append(ran(build(base, source), 0, 1000000, 3000))
    if found[0] != found[1]:
        return "random", f"seed {seed} {f.name}: {found}"
    got = found[0]
    if got[0].startswith("violation"):
        args = values_of(got[2:])
        want = p.outcome(f, args)
        fits = len(want) == 2 and want[0] == got[0].split(" ")[1].removeprefix("m.")
        return "random counterexample", None if fits else f"seed {seed} {f.name}{args}: {got}, and it is {want}"
    if f.params and len(f.params) > 2 and not got[0].startswith("exhaustive"):
        small = [x for x in p.inputs(f) if all(rank(v) < 8 for v in x if type(v) is int)]
    else:
        small = p.inputs(f)
    broken = [x for x in small if len(p.outcome(f, x)) == 2]
    return "random without violation", f"seed {seed} {f.name}: {got}, and {broken[:2]} break it" if broken else None


# 外部の操作。式と契約は (綴り, 値を求める関数) の組で書く。

def outside_program(seed):
    """操作の契約、本体の手順、事後条件を無作為に選ぶ。a は必ず値を返し、b は値を返さないことがある。"""
    rng = random.Random(seed)
    laws = [("", lambda x, r: True), ("    post result = x\n", lambda x, r: r == x), ("    post x ⇒ result\n", lambda x, r: r or not x),
            ("    post result ⇒ x\n", lambda x, r: x or not r)]
    impossible = [("    post result\n    post x\n", lambda x, r: r and x)]
    gives = [("", lambda x: None), ("    defined ⇔ x\n", lambda x: x), ("    defined ⇔ ¬x\n", lambda x: not x)]
    # 応答のない操作と、破られやすい事後条件は、少なめにする。
    a, b, given = rng.choice(laws * 3 + impossible), rng.choice(laws), rng.choice(gives)

    def expr(names):
        x, y = rng.choice(names), rng.choice(names)
        return rng.choice([(x, lambda e: e[x]), (f"¬{x}", lambda e: not e[x]), (f"({x} ∧ {y})", lambda e: e[x] and e[y]),
                           (f"({x} ∨ {y})", lambda e: e[x] or e[y]), (f"({x} ≠ {y})", lambda e: e[x] != e[y])])

    def block(names, depth, indent):
        lines, steps, names = [], [], list(names)
        for _ in range(rng.randint(1, 2)):
            op, arg, name = rng.choice("ab"), expr(names), f"v{len(names)}"
            lines.append(f"{indent}let {name}: Bool ≔ io!{op}({arg[0]}){'?' if op == 'b' else ''}\n")
            steps.append((op, arg[1], name))
            names.append(name)
        if depth and rng.random() < 0.6:
            test = expr(names)
            (yes, one), (no, two) = (block(names, depth - 1, indent + "    ") for _ in range(2))
            return f"{''.join(lines)}{indent}if {test[0]} then\n{yes}{indent}else\n{no}", (steps, test[1], one, two)
        last = expr(names)
        return f"{''.join(lines)}{indent}{last[0]}\n", (steps, last[1])

    text, body = block(["p", "q"], 1, "    ")
    post = expr(["p", "q", "result"]) if rng.random() < 0.4 else ("(result ∨ ¬result)", lambda e: True)

    def paths(node, env, told):
        """(終わり方, 操作と応答) の列。終わり方は done、violation、unanswered。"""
        steps, last, *branches = node
        for i, (op, arg, name) in enumerate(steps):
            x = arg(env)
            answers = [r for r in (False, True) if (a if op == "a" else b)[1](x, r) and not (op == "b" and given[1](x) is False)]
            if op == "b" and given[1](x) is not True:
                answers.append(None)
            if not answers:
                return [("unanswered", [*told, (op, x)])]
            found = []
            for r in answers:
                now = [*told, (op, x, r)]
                found += [("done", now)] if r is None else paths((steps[i + 1:], last, *branches), {**env, name: r}, now)
            return found
        if branches:
            return paths(branches[0 if last(env) else 1], env, told)
        return [("done" if post[1]({**env, "result": last(env)}) else "violation", told)]

    contracts = f"fn Io!a(x: Bool): Bool\n{FAILS}{a[0]}fn Io!b(x: Bool): Bool or none\n{FAILS}{given[0]}{b[0]}"
    files = outside(contracts, ("p: Bool, q: Bool): Bool or none", f"{FAILS}    post {post[0]}\n"), text)
    return files, [(p, q, *x) for p in (False, True) for q in (False, True) for x in paths(body, {"p": p, "q": q}, [])]


def told(lines):
    """反例の行から、引数と、操作ごとの引数と応答"""
    names = {"true": True, "false": False, "none": None}
    args = [names[x.split(" ", 2)[2]] for x in lines if x.startswith("argument ")]
    calls = []
    for x in lines:
        if x.startswith("call "):
            calls.append((x[-1],))
        elif x.startswith(("given ", "gives ")):
            calls[-1] += (names[x[6:]],)
    return (*args, calls)


def answered(item):
    compiler, seed = item
    files, want = outside_program(seed)
    with tempfile.TemporaryDirectory(prefix="wheel-search-") as base:
        folder = write(Path(base, "in"), files)
        code, source = made(compiler, folder, "m.f", seed % 2 == 0)
        if code == 1:
            # 違反が必ず起きると、静的に分かったもの
            return "operations rejected", None if any(x[2] == "violation" for x in want) else f"seed {seed}: {source}"
        if code:
            return "operations", f"seed {seed}: {source}"
        got = ran(build(base, source), 0, 1000000, 1000000)
    status = got[0].split(" ")[0]
    if status in ("violation", "unanswered"):
        fits = (*told(got)[:2], status, told(got)[2]) in want
        return f"operations with {status}", None if fits else f"seed {seed}: {got}, and the paths are {want}"
    fits = status == "exhaustive" and int(got[0].split(" ")[2]) == len(want) and all(x[2] == "done" for x in want)
    return "operations, exhaustive", None if fits else f"seed {seed}: {got}, and the paths are {want}"


# 処理系のソースに書いた性質

LAWS = ["span.joinsRight", "span.computesRight", "ratio.floorsRight", "ratio.reducesRight", "seqs.findsRight[ℤ]", "seqs.dividesRight[Bool]"]


# 名前、結果、m.wh、調べる関数
CHOSEN = [
    ("違う", "counterexample", "fn f(g: fn(ℤ): ℤ, x: ℤ): ℤ\n    post result = x\n≔ g(x)\n", "m.f"),
    ("二度呼ぶ", "sampled", "fn f(g: fn(ℤ): ℤ, x: ℤ): ℤ\n    post result = 0\n≔ g(x) − g(x)\n", "m.f"),
    ("真偽 有限", "exhaustive", "fn f(g: fn(Bool): Bool, x: Bool): Bool\n    post result = result\n≔ g(g(g(x)))\n", "m.f"),
    ("真偽 三度", "exhaustive", "fn f(g: fn(Bool): Bool, x: Bool): Bool\n    post result ⇔ g(x)\n≔ g(g(g(x)))\n", "m.f"),
    ("真偽 二度", "counterexample", "fn f(g: fn(Bool): Bool, x: Bool): Bool\n    post result ⇔ g(x)\n≔ g(g(x))\n", "m.f"),
    ("列", "counterexample", "fn f(xs: Seq[ℤ], g: fn(ℤ): Bool): Seq[ℤ]\n    post ∀i ∈ indices(result). g(result[i])\n≔ [xs[i] | i ∈ indices(xs) ∧ (g(xs[i]) ∨ i = 1)]\n", "m.f"),
    ("ない", "counterexample", "fn f(g: fn(ℤ): ℤ or none, x: ℤ): ℤ\n    post result ≠ 7\n≔ g(x) or 7\n", "m.f"),
    ("契約", "counterexample", "fn f(g: fn(x: ℤ): ℤ post result > x, x: ℤ): ℤ\n    post result > x + 1\n≔ g(x)\n", "m.f"),
    ("契約 正しい", "sampled", "fn f(g: fn(x: ℤ): ℤ post result > x, x: ℤ): ℤ\n    post result > x\n≔ g(x)\n", "m.f"),
    ("範囲", "sampled", "fn f(g: fn(ℤ): ℕ, x: ℤ): ℤ\n    post result ≥ 0\n≔ g(x)\n", "m.f"),
    ("列の中", "counterexample", "fn f(gs: Seq[fn(ℤ): ℤ], x: ℤ): ℤ\n    post result ≠ 1\n≔ if 0 ∈ indices(gs) then gs[0](x) else 0\n", "m.f"),
    ("関数を渡す", "sampled", "fn f(h: fn(fn(ℤ): ℤ): ℤ, x: ℤ): ℤ\n    post result = 0\n≔ h(y ↦ y) − h(y ↦ y)\n", "m.f"),
    ("失敗しない", "counterexample", "fn f(g: fn(x: ℤ): ℤ failed ⇔ false, x: ℤ): ℤ\n    post result ≠ 2\n≔ g(x)\n", "m.f"),
    ("外の値", "counterexample", "fn f(n: ℤ, g: fn(x: ℤ): ℤ post result > n, x: ℤ): ℤ\n    post result > n + 1\n≔ g(x)\n", "m.f"),
    ("外の値 正しい", "sampled", "fn f(n: ℤ, g: fn(x: ℤ): ℤ post result > n, x: ℤ): ℤ\n    post result > n\n≔ g(x)\n", "m.f"),
    ("添字", "sampled", "fn f(xs: Seq[ℤ], g: fn(ℤ): indices(xs), x: ℤ): ℤ\n    post result ∈ indices(xs)\n≔ g(x)\n", "m.f"),
    ("レコード", "counterexample", "record R {\n    g: fn(x: ℤ): ℤ post result > x\n}\n\nfn f(r: R, x: ℤ): ℤ\n    post result > x + 1\n≔\n    let g: fn(x: ℤ): ℤ post result > x ≔ r.g\n    g(x)\n", "m.f"),
    ("関数を渡す 違反", "counterexample", "fn f(h: fn(fn(ℤ): ℤ): ℤ, x: ℤ): ℤ\n    post result = 0\n≔ h(y ↦ y + x)\n", "m.f"),
    ("返す関数の契約", "sampled", "fn f(h: fn(n: ℤ): (fn(x: ℤ): ℤ post result > n), x: ℤ): ℤ\n    post result > x\n≔\n    let g: fn(y: ℤ): ℤ post result > x ≔ h(x)\n    g(0)\n", "m.f"),
    ("関数を返す", "counterexample", "fn f(h: fn(ℤ): (fn(ℤ): ℤ), x: ℤ): ℤ\n    post result ≠ 1\n≔\n    let g: fn(ℤ): ℤ ≔ h(x)\n    g(x)\n", "m.f"),
    ("型引数", "sampled", "fn f[T, U](xs: Seq[T], g: fn(T): U): Seq[U]\n    post indices(result) = indices(xs)\n≔ [g(xs[i]) | i ∈ indices(xs)]\n", "m.f[ℤ, Bool]"),
    ("二つ", "counterexample", "fn f(g: fn(ℤ): ℤ, h: fn(ℤ): ℤ, x: ℤ): ℤ\n    post result = 0\n≔ g(h(x)) − h(g(x))\n", "m.f"),
    ("合成 有限", "exhaustive", "fn f(g: fn(Bool): Bool, h: fn(Bool): Bool, x: Bool): Bool\n    post true\n≔ g(h(x))\n", "m.f"),
    ("二引数", "counterexample", "fn f(g: fn(ℤ, ℤ): ℤ, x: ℤ, y: ℤ): ℤ\n    post result = g(y, x)\n≔\n    let z: ℤ ≔ g(y, x)\n    g(x, y)\n", "m.f"),
    ("失敗する", "counterexample", "fn f(g: fn(ℤ): ℤ or none failed ⇔ false, x: ℤ): ℤ or none\n    defined ⇔ true\n≔ g(x)\n", "m.f"),
    ("失敗 節", "counterexample", "fn f(g: fn(n: ℤ): ℤ failed ⇔ n > 0, x: ℤ): ℤ\n    failed ⇔ false\n≔ g(x)\n", "m.f"),
    ("pre", "counterexample", "fn f(g: fn(n: ℤ): ℤ pre n > 0, x: ℤ): ℤ\n≔ g(x)\n", "m.f"),
    ("集合", "sampled", "fn f(s: Set[ℤ], g: fn(ℤ): Set[ℤ]): Set[ℤ]\n    post true\n≔ ⋃(x ∈ s) g(x)\n", "m.f"),
    ("畳み込み", "counterexample", "fn f(xs: Seq[ℤ], a: ℤ, g: fn(ℤ, ℤ): ℤ): ℤ\n    post result = a\n≔\n    fn go(i: ℕ, a: ℤ): ℤ\n    ≔ if i ∉ indices(xs) then a else go(i + 1, g(a, xs[i]))\n    go(0, a)\n", "m.f"),
]


def chosen(item):
    compiler, name, want, text, target = item
    with tempfile.TemporaryDirectory() as base:
        code, source = made(compiler, write(Path(base, "s"), {"m.spec.wh": "", "m.wh": text}), target)
        if code:
            return "functions", f"{name}: {source}"
        lines = ran(build(base, source), 0, 2000, 100000)
    got = "counterexample" if lines[0].startswith("violation") else lines[0].split(" ")[0]
    return "functions", None if got == want else f"{name}: {want} のはずが {lines}"


def function_program(seed):
    """Bool から Bool への関数 g と h を何度か呼ぶ式と、それについての条件。"""
    rng = random.Random(seed)

    def expr(depth):
        way = rng.choice(["x", "x", "¬"] if depth == 0 else ["g", "h", "g", "h", "∧", "∨", "≠", "¬"])
        if way == "x":
            return "x", lambda g, h, x: x
        a, one = expr(max(depth - 1, 0)) if depth or way != "¬" else ("x", lambda g, h, x: x)
        if way == "¬":
            return f"(¬{a})", lambda g, h, x: not one(g, h, x)
        if way in "gh":
            return f"{way}({a})", (lambda g, h, x: g[one(g, h, x)]) if way == "g" else (lambda g, h, x: h[one(g, h, x)])
        b, two = expr(depth - 1)
        return f"({a} {way} {b})", {"∧": lambda g, h, x: one(g, h, x) and two(g, h, x), "∨": lambda g, h, x: one(g, h, x) or two(g, h, x),
                                    "≠": lambda g, h, x: one(g, h, x) != two(g, h, x)}[way]

    (a, one), (b, two) = expr(3), expr(2)
    # h には、g の値より小さくならない契約を付けることがある。
    bound = rng.random() < 0.5
    law = "\n    post x ⇒ result\n" if bound else ""
    if rng.random() < 0.5:
        a, one = f"{b} ∨ {a}", lambda g, h, x, one=one: two(g, h, x) or one(g, h, x)
    text = f"fn f(g: fn(x: Bool): Bool, h: fn(x: Bool): Bool{law}, x: Bool): Bool\n    post result\n≔ ¬({b}) ∨ ({a})\n"
    tables = [dict(zip((False, True), v)) for v in itertools.product((False, True), repeat=2)]
    broken = any(two(g, h, x) and not one(g, h, x) for g in tables for h in tables if not bound or h[True] for x in (False, True))
    return text, broken


def chosen_at_random(item):
    compiler, seed = item
    text, broken = function_program(seed)
    with tempfile.TemporaryDirectory() as base:
        code, source = made(compiler, write(Path(base, "s"), {"m.spec.wh": "", "m.wh": text}), "m.f")
        if code:
            return "functions", f"{seed}: {source}\n{text}"
        lines = ran(build(base, source), 0, 100000, 1000000)
    want = "violation" if broken else "exhaustive"
    return f"functions, {want}", None if lines[0].startswith(want) else f"{seed}: {want} のはずが {lines}\n{text}"


def files_of(name):
    """モジュールの公開ヘッダーと実装。実装はフォルダに分けてあることもある。"""
    whole = HERE / f"{name}.wh"
    return [x for x in (HERE / f"{name}.spec.wh", whole, *sorted(whole.glob("*.wh"))) if x.is_file()]


def law(item):
    compiler, target = item
    # 対象のモジュールと、それが使うモジュールだけを調べる。
    modules = [target.split(".")[0]]
    for name in modules:
        texts = [path.read_text() for path in files_of(name)]
        modules += sorted({x for text in texts for x in re.findall(r"(?m)^use (\w+)$", text)} - set(modules))
    with tempfile.TemporaryDirectory(prefix="wheel-search-") as base:
        files = {path.relative_to(HERE).as_posix(): path.read_text() for name in modules for path in files_of(name)}
        code, source = made(compiler, write(Path(base, "in"), files), target)
        if code:
            return "laws", f"{target}: {source}"
        got = ran(build(base, source), 0, 3000, 100000)
    return "laws", None if got[0].startswith("sampled 3000 3000 ") else f"{target}: {got}"


# 関数の引数の契約と、残りの引数にも答えがあると示せるか。示せなければ、違反は条件付きになる。
ANSWERED = [
    ("いつもある", "counterexample", "x: ℤ): ℤ post result > x", "result > x + 1"),
    ("0 と比べて大きい方", "counterexample", "x: ℤ): ℕ post result > x", "result > x + 1"),
    ("条件が二つ", "counterexample", "x: ℤ): ℤ post result ≥ x post result ≥ 3", "result > 3"),
    ("型の条件", "counterexample", "x: ℤ): {k ∈ ℤ | k > 3}", "result > 4"),
    ("負の引数にはない", "conditional", "x: ℤ): ℕ post result < x", "result < x − 1"),
    ("平方数にしかない", "conditional", "x: ℤ): ℤ post result × result = x", "result ≠ 1"),
    ("空になる型", "conditional", "x: ℤ): {k ∈ ℤ | k > x ∧ k < 3}", "result ≠ 1"),
]


def assumed(item):
    compiler, name, want, kind, goal = item
    problems = []
    with tempfile.TemporaryDirectory(prefix="wheel-search-") as base:
        record, folder = Path(base, "record"), Path(base, "in")
        kind = kind.replace(" post", "\n        post")
        write(folder, {"m.spec.wh": "", "m.wh": f"fn f(g: fn({kind}, x: ℤ): ℤ\n    post {goal}\n≔ g(x)\n"})
        # 二度目は、記録から同じ違反を再生する。
        for again in ("", " 0"):
            done = subprocess.run([sys.executable, "-B", HERE / "search.py", "--inputs", "300", "--record", record, compiler, "m.f", folder], capture_output=True, text=True)
            if not done.stdout.startswith(f"{want} new{again}") or ("\nassumed " in done.stdout) != (want == "conditional"):
                problems.append(f"{name}: expected {want}, got {(done.stdout or done.stderr)[:200]}")
    return "assumed", "\n".join(problems) or None


# 再開

def resumed(item):
    compiler, part = item
    problems = []
    with tempfile.TemporaryDirectory(prefix="wheel-search-") as base:
        record = Path(base, "record")
        folder = Path(base, "in")

        def run(files, target, inputs, want):
            write(folder, files)
            done = subprocess.run([sys.executable, "-B", HERE / "search.py", "--inputs", str(inputs), "--record", record, compiler, target, folder],
                                  capture_output=True, text=True)
            line = done.stdout.splitlines()[0] if done.stdout else done.stderr
            if not line.startswith(want):
                problems.append(f"expected {want}, got {line}")

        if part == "kept":
            run(DUEL, "duel.damage", 8, "incomplete new 8 reused 0")
            run(DUEL, "duel.damage", 100, "exhaustive new 8 reused 8")
            run(DUEL, "duel.damage", 100, "exhaustive new 0 reused 16")
            # 依存先の本体、契約、型の変更
            same = altered(DUEL, "duel.wh", "then 0 else hp − loss", "then 0 else hp − loss + 0")
            run(same, "duel.damage", 8, "incomplete new 8 reused 0")
            run(WEAK, "duel.damage", 100, "counterexample new")
        elif part == "fixed":
            # 直した後は、前の反例を先に試してから最初から調べる。
            run(DUEL, "duel.damage", 100, "exhaustive new 16 reused 0")
            run(WEAK, "duel.damage", 100, "counterexample new")
            run(WEAK, "duel.damage", 100, "counterexample new 0")
            run(DUEL, "duel.damage", 100, "exhaustive new 16 reused 0")
        elif part == "strict":
            run(DUEL, "duel.damage", 100, "exhaustive new 16 reused 0")
            strict = altered(worn(3), "duel.spec.wh", "port.B ↦ if defense = port.C then 4 else 7", "port.B ↦ if defense = port.C then 4 else 6")
            run(strict, "duel.damage", 100, "counterexample new")
            run(DUEL, "duel.damage", 100, "exhaustive new 16 reused 0")
        elif part == "operations":
            # 応答の数え上げも、途中から続けて最後まで終える。
            asks = outside(f"fn Io!a(x: Bool): Bool\n{FAILS}{NO_B}", ("p: Bool): Bool", FAILS), "    let x: Bool ≔ io!a(p)\n    let y: Bool ≔ io!a(x)\n    x ∧ y\n")
            run(asks, "m.f", 3, "incomplete new 3 reused 0")
            run(asks, "m.f", 100, "exhaustive new 5 reused 3")
        elif part == "endless":
            # 終わらない入力は、完了した件数に含めない。
            loop = {"m.spec.wh": "fn f(n: Bool): ℤ\n    failed ⇔ false\n", "m.wh": "impl fn f(n: Bool): ℤ { if n then f(n) else 0 }\n"}
            write(folder, loop)
            done = subprocess.run([sys.executable, "-B", HERE / "search.py", "--seconds", "1", compiler, "m.f", folder], capture_output=True, text=True)
            if not done.stdout.startswith("incomplete new 0"):
                problems.append(f"a function without an end: {done.stdout}{done.stderr}")
        else:
            run(DUEL, "duel.damage", 100, "exhaustive new 16 reused 0")
            changes = [part] if part else []
            # 記録を直接書き換えたもの
            for change in changes:
                record.write_text(json.dumps({**json.loads(record.read_text()), **change}))
                run(DUEL, "duel.damage", 100, "exhaustive new 16 reused 0")
            if not part:
                record.write_text("{")
                run(DUEL, "duel.damage", 100, "exhaustive new 16 reused 0")
    return "resumed", "\n".join(problems) or None


def call(item):
    return globals()[item[0]](item[1])


def main():
    if len(sys.argv) != 2:
        sys.exit(__doc__)
    compiler, seed = os.path.abspath(sys.argv[1]), int(os.environ.get("SEED", "1"))
    items = [("assumed", (compiler, *x)) for x in ANSWERED]
    items += [("resumed", (compiler, x)) for x in ("kept", "fixed", "strict", "operations", "endless", None, {"next": 12}, {"key": ""}, {"checked": -1, "next": -1}, {"next": "x"})]
    items += [("by_hand", (compiler, x, d)) for x in GIVEN for d in (False, True)]
    items += [("law", (compiler, x)) for x in LAWS]
    items += [("enumerated", (compiler, x)) for x in ENUMERATED]
    items += [("interpreted", (compiler, i)) for i in range(seed * 100000, seed * 100000 + PROGRAMS)]
    items += [("answered", (compiler, i)) for i in range(seed * 100000, seed * 100000 + OUTSIDE)]
    items += [("chosen", (compiler, *x)) for x in CHOSEN]
    items += [("chosen_at_random", (compiler, i)) for i in range(seed * 100000, seed * 100000 + GIVEN_FUNCTIONS)]
    with ProcessPoolExecutor(CORES) as pool:
        results = list(pool.map(call, items))
    problems = [p for _, p in results if p]
    for p in problems[:12]:
        print(p)
    print(dict(Counter(way for way, _ in results)))
    sys.exit(f"{len(problems)} problems" if problems else 0)


if __name__ == "__main__":
    main()
