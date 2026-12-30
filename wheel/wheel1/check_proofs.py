"""証明と通常の effect の検査を、手で決めた答えと、無作為な証明を小さい入力で計算した結果と比べる。

    python3 -B wheel/wheel1/check_proofs.py <wheel1 の実行ファイル>

- PROOFS、EFFECTS: 受理、拒否する規則、未対応の別と、反例の入力を手で決めた答えと比べる。
- 無作為な証明: 受理したものには、範囲内のどの入力でも偽になる手順や結論がないこと。
  拒否したものには反例があり、示した入力があれば、その入力で偽になること。

環境変数 SEED で無作為な入力を変える。
"""
import amount
from amount import CORES, many
from collections import Counter
from concurrent.futures import ProcessPoolExecutor
import itertools
import os
from pathlib import Path
import random
import subprocess
import sys
import tempfile

RANDOM = many(6000)
EXAMPLES = Path(__file__).resolve().parent.parent / "design" / "examples"


def read(folder):
    return {p.name: p.read_text() for p in sorted((EXAMPLES / folder).glob("*.wh"))}


def check(compiler, files, roots=()):
    with tempfile.TemporaryDirectory(prefix="wheel-proof-") as folder:
        for name, text in files.items():
            Path(folder, name).write_text(text)
        options = [x for r in roots for x in ("--root", r)]
        done = amount.run([compiler, "check", *options, folder], capture_output=True, text=True)
    lines = [line.split(" ") for line in done.stdout.splitlines()]
    if done.returncode == 3 and "wheel1 does not support" in done.stderr:
        return "unsupported", [], done.stderr.splitlines()[0]
    if not lines or done.returncode not in (0, 1):
        return "crash", done.returncode, done.stderr[-300:]
    way = lines[0][0]
    if way == "accept":
        return "accept", lines[1:], ""
    return lines[0][1], lines[0][2:], [x[1:] for x in lines[1:]]


# 手で決めた答え

def proof(signature, clauses, steps, more="", spec=""):
    kept = "".join(f"\n    {c}" for c in clauses.split("; ") if c)
    body = steps.replace("; ", "\n")
    return {"m.spec.wh": f"{spec}\nproof p{signature}{kept}\n", "m.wh": f"{more}\nimpl proof p{signature} {{\n{body}\n}}\n"}


# 入力、契約、手順、答え。答えの後は反例の入力。二乗が負でないことは、設計の 13 章の表のとおり、符号で分ける手順が要る。
PROOFS = """
(n: ℕ) | post n + 1 > 0 | assert n ≥ 0 | accept
(n: ℤ) | post n + 1 > n | assert true | accept
(n: ℤ) | post n > 0 | assert true | contract | n value 0
(n: ℤ) | pre n > 1; post n > 0 | assert n ≥ 2 | accept
(n: ℤ) | pre n > 0; post n > 0 | assert n ≥ 2 | assert | n value 1
(n: ℕ) | post n < 9 | assert true | unproven
(n: ℤ) | post n × n ≥ 0 | assert true | unproven
(n: ℤ) | post n × n ≥ 0 | if n ≥ 0 then assert n × n ≥ 0 else assert n × n ≥ 0 | accept
(n: ℤ) | post n × n ≠ 2 | assert true | unproven
(n: ℤ) | post n ≥ 0 ∨ n < 0 | if n ≥ 0 then assert n + 1 > 0 else assert n < 0 | accept
(n: ℤ) | post n ≥ 0 | if n ≥ 0 then assert true else assert n < 0 | contract | n value −1
(n: ℤ) | post true | if n > 1 then assert n > 2 else assert true | assert | n value 2
(n: ℤ) | post true | let m: ℕ ≔ n; assert m ≥ 0 | membership | n value −1
(n: ℕ) | post n + n = 2 × n | let m: ℕ ≔ n + n; assert m = 2 × n | accept
(b: Bool) | post b ∨ ¬b | assert true | accept
(b: Bool) | post b | assert true | contract | b value false
(a: ℤ, b: ℤ) | pre a < b; post a + 1 ≤ b | assert b − a > 0 | accept
(a: ℤ, b: ℤ) | pre a < b; post a + 1 < b | assert true | contract | a value −1; b value 0
(xs: Seq[ℤ]) | post (∑(i ∈ indices(xs)) 1) ≥ 0 | assert true | accept
(xs: Seq[ℤ]) | post (∑(i ∈ indices(xs)) 1) > 0 | assert true | contract | xs length 0
(xs: Seq[ℤ]) | pre 0 ∈ indices(xs); post (∑(i ∈ indices(xs)) 1) > 0 | assert true | accept
(xs: Seq[ℤ]) | pre 0 ∈ indices(xs); post (∑(i ∈ indices(xs)) 1) > 1 | assert true | contract | xs length 1
(xs: Seq[ℤ]) | post (∑(i ∈ indices(xs)) 3) = (∑(i ∈ indices(xs)) 1) × 3 | assert true | accept
(n: ℕ) | post twice(n) = n + n | assert true | accept
(n: ℕ) | post twice(n) > n | assert true | contract | n value 0
(n: ℕ) | post twice(n)↓ | assert true | accept
(n: ℕ) | post least(n) ≤ 5 | assert true | accept
(n: ℤ) | post half(n)↓ | assert true | accept
(n: ℕ) | post spin(n)↓ | assert true | contract
(n: ℕ) | post spin(n) = 0 | assert true | unproven
(n: ℕ) | post n > 0 | p(n) | proof
(n: ℤ) | post n > 0 | above(n) | contract | n value 0
(n: ℤ) | pre n > 3; post n > 1 | above(n) | accept
(o: Only) | post true | match o { Only(n) ↦ assert n = n } | accept
(s: Side) | post true | match s { Left(n) ↦ assert n ≥ 0; Right ↦ assert true } | accept
(s: Side) | post true | match s { Left(n) ↦ assert n ≥ 0 } | type
(n: ℤ) | post n | assert true | type
(n: ℤ) | post true | assert n | type
(n: ℤ) | post true | above(n, n) | arguments
"""
SPEC = """type Only ≔ Only(ℤ)
type Side ≔ Left(ℕ) | Right
fn twice(n: ℕ): ℕ
    failed ⇔ false
    post result = 2 × n
fn least(n: ℕ): ℕ
    failed ⇔ false
fn half(n: ℤ): ℤ
    may fail
fn spin(n: ℕ): ℕ
    failed ⇔ false
    post result = 0"""
MORE = """impl fn twice(n: ℕ): ℕ ≔ n + n
impl fn least(n: ℕ): ℕ { if n < 5 then n else 5 }
impl fn half(n: ℤ): ℤ { if n > 0 then n else fail 1 }
impl fn spin(n: ℕ): ℕ ≔ spin(n)
proof above(n: ℤ)
    pre n > 1
    post n > 0
{
    assert n ≥ 2
}"""


def altered(folder, *changes):
    files = read(folder)
    for name, old, new in changes:
        assert files[name].count(old) == 1, (name, old)
        files[name] = files[name].replace(old, new)
    return files


def written():
    for line in PROOFS.strip().split("\n"):
        signature, clauses, steps, answer, *given = [x.strip() for x in line.split(" |")]
        want = [x.split(" ") for x in given[0].split("; ")] if given else None
        yield line, proof(signature, clauses, steps, MORE, SPEC), (), answer, want
    # 13-proofs の「変更後にどこまで検査し直すか」
    both = ("counter.wh", "client.wh")
    yield "proofs", altered("proofs"), (), "accept", None
    yield "dec with another body", altered("proofs", ("counter.wh", "h − 1", "(h + 1) − 2")), (), "accept", None
    yield "dec with a wrong body", altered("proofs", ("counter.wh", "h − 1", "h")), (), "contract", None
    yield "a false step", altered("proofs", ("counter.wh", "h ≥ 1", "h ≥ 2")), (), "assert", [["h", "value", "1"]]
    yield "dec calls itself", altered("proofs", ("counter.wh", "h − 1", "dec(h)")), (), "contract", None
    yield "another premise", altered("proofs", ("counter.spec.wh", "proof decValue(h: Positive)", "proof decValue(h: Positive)\n    pre h > 1")), \
        (), "contract", [["h", "value", "1"]]
    yield "another domain", altered("proofs", ("counter.spec.wh", "n > 0", "n > 1")), (), "membership", [["h", "value", "1"]]
    yield "roots", altered("proofs"), both, "accept", None
    # 使った証明の本体がなければ、示したとは言わない。
    yield "a missing proof", altered("proofs"), ("client.wh",), "unproven", None
    # 枝の中だけで正しい式を、枝を出た後の呼び出しの値にしない。
    lift = "impl fn lift(n: ℤ): ℕ { if n > 1 then n − 1 else 0 }\n"
    for name, steps, want in (("implication", "assert a > 5 ⇒ lift(a) ≥ 0; assert lift(a) = a − 1", "assert"),
                              ("impossible implication", "assert 1 = 2 ⇒ lift(a) ≠ a; assert lift(a) ≤ a", "assert"),
                              ("branch", "if a > 5 then assert lift(a) = a − 1 else assert true; assert lift(a) = a − 1", "assert"),
                              ("same call", "assert a > 5 ⇒ lift(a) = a − 1; assert lift(a) = lift(a) ∧ (a > 5 ⇒ lift(a) = a − 1)", "accept")):
        files = proof("(a: ℤ)", "post true", steps)
        yield f"a value known only in a branch: {name}", {"m.spec.wh": files["m.spec.wh"] + "fn lift(n: ℤ): ℕ\n    failed ⇔ false\n", "m.wh": files["m.wh"] + lift}, (), want, None
    # 別のモジュールの関数の値は公開の結論からしか分からず、その値で届く枝を決められない。
    lib = {"lib.spec.wh": "fn f(n: ℤ): ℤ\n    failed ⇔ false\nproof g(n: ℤ)\n    post f(n)↓\n    post f(n) ≥ 0\n"
                          "fn b(n: ℤ): Bool\n    failed ⇔ false\nproof h(n: ℤ)\n    post b(n)↓\n    post b(n) ⇔ b(n)\n",
           "lib.wh": "impl fn f(n: ℤ): ℤ ≔ 0\nimpl proof g(n: ℤ) {\nassert true\n}\n"
                     "impl fn b(n: ℤ): Bool ≔ false\nimpl proof h(n: ℤ) {\nassert true\n}\n"}
    for name, step, want in (("a known part of a value", "assert lib.f(n) + 1 > 0", "accept"),
                             ("an unknown value", "if lib.f(n) > 5 then assert n ≠ n else assert true", "unproven"),
                             ("an unknown truth", "if lib.b(n) then assert n ≠ n else assert true", "unproven")):
        user = proof("(n: ℤ)", "post true", f"lib.g(n); lib.h(n); {step}")
        yield name, {**lib, "m.spec.wh": "use lib\n" + user["m.spec.wh"], "m.wh": "use lib\n" + user["m.wh"]}, (), want, None
    loop = altered("proofs")
    loop["counter.wh"] = "use client\n" + loop["counter.wh"].replace("assert h ≥ 1", "client.smaller(h)")
    yield "proofs in a circle", loop, (), "proof", None
    # 偽の結論を、輪になった証明が互いの根拠にする。どの長さの輪でも拒否する。
    for size in (2, 3, 4):
        ring = {}
        for i in range(size):
            to = f"r{(i + 1) % size}"
            ring[f"r{i}.spec.wh"] = "proof p(n: ℤ)\n    post n > 0\n"
            ring[f"r{i}.wh"] = f"use {to}\nimpl proof p(n: ℤ) {{\n{to}.p(n)\n}}\n"
        yield f"a circle of {size} proofs", ring, (), "proof", None


FS = """effect Fs
type Out ≔ Data(ℕ) | Missing
fn Fs!read(path: ℕ): Out
fn Fs!write(path: ℕ, n: ℕ): Out
"""
# 宣言、本体、答え、必要な操作
EFFECTS = """
(f: fs.Fs; n: ℕ): fs.Out !{f!read} | f!read(n) | accept | 0 read
(f: fs.Fs; n: ℕ): fs.Out !{f!read, f!write} | f!read(n) | accept | 0 read
(f: fs.Fs; n: ℕ): fs.Out | f!read(n) | permission
(f: fs.Fs; n: ℕ): fs.Out !{f!write} | f!read(n) | permission
(f: fs.Fs, g: fs.Fs; n: ℕ): fs.Out !{f!read} | g!read(n) | permission
(f: fs.Fs, g: fs.Fs; n: ℕ): fs.Out !{g!read} | g!read(n) | accept | 1 read
(f: fs.Fs; n: ℕ): fs.Out !{f!read} | if n > 0 then f!read(n) else f!write(n, n) | permission
(f: fs.Fs; n: ℕ): fs.Out !{f!read, f!write} | if n > 0 then f!read(n) else f!write(n, n) | accept | 0 read; 0 write
(f: fs.Fs; n: ℕ): fs.Out !{f!read} | if n < 0 then f!write(n, n) else f!read(n) | permission
(f: fs.Fs; n: ℕ): fs.Out !{f!read} | let a: fs.Out ≔ f!read(n); a | accept | 0 read
(f: fs.Fs; n: ℕ): fs.Out !{f!read} | helper!(f; n) | accept | 0 read
(f: fs.Fs; n: ℕ): fs.Out | helper!(f; n) | permission
(f: fs.Fs, g: fs.Fs; n: ℕ): fs.Out !{f!read} | helper!(g; n) | permission
(f: fs.Fs, g: fs.Fs; n: ℕ): fs.Out !{g!read} | helper!(g; n) | accept | 1 read
(f: fs.Fs; n: ℕ): fs.Out !{f!read} | helper(n) | arguments
(f: fs.Fs; n: ℕ): fs.Out !{f!read} | f!erase(n) | name
(f: fs.Fs; n: ℕ): fs.Out !{f!read} | f!read(n, n) | arguments
(f: fs.Fs; n: ℤ): fs.Out !{f!read} | f!read(−1) | membership
(f: fs.Fs; n: ℕ): ℕ | n | accept
(f: fs.Fs; n: ℕ): fs.Fs | f | effect
(f: fs.Fs; n: fs.Fs): ℕ | 0 | effect
(f: fs.Fs; n: ℕ): Seq[fs.Fs] | [] | effect
"""


def effects():
    for line in EFFECTS.strip().split("\n"):
        signature, body, answer, *needs = [x.strip() for x in line.split(" |")]
        text = body.replace("; ", "\n") if body.startswith("let") else body
        files = {"fs.effect.wh": FS, "v.platform.wh": "use fs\n", "m.spec.wh": f"on v\nfn run{signature}\n    may fail\n",
                 "m.wh": f"on v\nimpl fn run{signature} {{\n{text}\n}}\n"
                         "fn helper(d: fs.Fs; n: ℕ): fs.Out !{d!read}\n    may fail\n{\nd!read(n)\n}\n"}
        want = sorted(needs[0].split("; ")) if needs else []
        yield line, files, (), answer, want


def against_answer(item):
    compiler, way, (name, files, roots, answer, extra) = item
    kind, detail, given = check(compiler, files, roots)
    if kind != answer:
        return way, f"{name}\n    expected {answer}, got {kind} {detail} {given}"
    if way == "effects" and kind == "accept":
        got = sorted(f"{x[2]} {x[3]}" for x in detail if x[0] == "effect" and x[1] == "m.run")
        return way, None if got == extra else f"{name}\n    needs {got}"
    if way == "proofs" and extra and given != extra:
        return way, f"{name}\n    given {given}"
    return way, None


# 無作為な証明。式は (綴り, Python の式) の組。

RANGE = {"ℤ": range(-4, 5), "ℕ": range(0, 7), "Bool": (False, True)}


class Proofs:
    def __init__(self, seed):
        self.r = random.Random(seed)
        self.items = []
        for name in ("low", "high"):
            self.items.append(self.routine(name))
        spec, body = [], []
        for p in self.items:
            head = f"proof {p['name']}({', '.join(f'{x}: {t}' for x, t in p['inputs'])})"
            clauses = "".join(f"\n    pre {c[0]}" for c in p["pre"]) + "".join(f"\n    post {c[0]}" for c in p["post"])
            spec.append(head + clauses)
            body.append(f"impl {head} {{\n" + "\n".join(self.text(s) for s in p["steps"]) + "\n}")
        self.files = {"m.spec.wh": "\n".join(spec) + "\nfn lift(n: ℤ): ℕ\n    failed ⇔ false\n",
                      "m.wh": "\n".join(body) + "\nimpl fn lift(n: ℤ): ℕ { if n > 1 then n − 1 else 0 }\n"}

    def number(self, names, depth=1):
        r, ints = self.r, [x for x, t in names if t != "Bool"]
        if depth == 0 or r.random() < .4:
            if ints and r.random() < .7:
                x = r.choice(ints)
                return x, x
            n = r.randrange(3)
            return str(n), str(n)
        if r.random() < .2:
            a = self.number(names, 0)
            return f"lift({a[0]})", f"max({a[1]} - 1, 0)"
        a, b = self.number(names, depth - 1), self.number(names, depth - 1)
        sign, py = r.choice((("+", "+"), ("−", "-")))
        return f"({a[0]} {sign} {b[0]})", f"({a[1]} {py} {b[1]})"

    def truth(self, names, depth=1):
        r, bools = self.r, [x for x, t in names if t == "Bool"]
        if depth and r.random() < .35:
            a, b = self.truth(names, 0), self.truth(names, 0)
            sign, py = r.choice((("∧", "{} and {}"), ("∨", "{} or {}"), ("⇒", "(not {}) or {}")))
            return f"({a[0]} {sign} {b[0]})", "(" + py.format(a[1], b[1]) + ")"
        if bools and r.random() < .3:
            x = r.choice(bools)
            return r.choice(((x, x), (f"¬{x}", f"(not {x})")))
        a, b = self.number(names), self.number(names)
        sign, py = r.choice((("=", "=="), ("≠", "!="), ("<", "<"), ("≤", "<="), (">", ">"), ("≥", ">=")))
        return f"{a[0]} {sign} {b[0]}", f"({a[1]} {py} {b[1]})"

    def likely(self, names):
        """反例の少ない条件も混ぜる。"""
        if self.r.random() < .12:
            return self.truth(names)
        a = self.number(names)
        n = self.r.randrange(3)
        return self.r.choice(((f"{a[0]} + {n} ≥ {a[0]}", "True"), (f"{a[0]} < {n} ∨ {a[0]} ≥ {n}", "True"),
                              (f"lift({a[0]}) ≥ 0", "True"), (f"lift({a[0]}) ≤ {a[0]}", f"max({a[1]} - 1, 0) <= {a[1]}")))

    def routine(self, name):
        r = self.r
        inputs = list(zip("abc", r.choices(("ℤ", "ℕ", "Bool"), (4, 3, 1), k=r.randrange(1, 4))))
        names, steps = list(inputs), []
        for i in range(r.randrange(1, 4)):
            if r.random() < .25:
                t = r.choice(("ℤ", "ℕ"))
                steps.append(("let", f"x{i}", t, self.number(names)))
                names.append((f"x{i}", t))
            else:
                steps.append(self.step(name, names, 1))
        pre = [self.truth(inputs) for _ in range(r.randrange(3))]
        return {"name": name, "inputs": inputs, "pre": pre, "post": [self.likely(inputs)], "steps": steps}

    def step(self, name, names, depth):
        r = self.r
        if depth and r.random() < .3:
            return "if", self.truth(names), self.step(name, names, 0), self.step(name, names, 0)
        if name == "high" and r.random() < .4:
            return "use", [self.given(names, t) for _, t in self.items[0]["inputs"]]
        return "assert", self.likely(names)

    def given(self, names, t):
        return self.truth(names, 0) if t == "Bool" else self.number(names)

    def text(self, s):
        match s:
            case "let", x, t, v:
                return f"let {x}: {t} ≔ {v[0]}"
            case "if", d, a, b:
                return f"if {d[0]} then {self.text(a)} else {self.text(b)}"
            case "use", xs:
                return f"low({', '.join(x[0] for x in xs)})"
            case "assert", x:
                return f"assert {x[0]}"

    def breaks(self, p, values):
        """この入力で偽になる手順か結論があるか。前提の外なら None。"""
        env = dict(zip((x for x, _ in p["inputs"]), values))
        if any(t == "ℕ" and env[x] < 0 for x, t in p["inputs"]) or not all(eval(c[1], {}, env) for c in p["pre"]):
            return None

        def go(s):
            match s:
                case "let", x, t, v:
                    env[x] = eval(v[1], {}, env)
                    return t == "ℕ" and env[x] < 0
                case "if", d, a, b:
                    return go(a if eval(d[1], {}, env) else b)
                case "use", xs:
                    low = self.items[0]
                    inner = {n: eval(x[1], {}, env) for (n, _), x in zip(low["inputs"], xs)}
                    return any(t == "ℕ" and inner[n] < 0 for n, t in low["inputs"]) or not all(eval(c[1], {}, inner) for c in low["pre"])
                case "assert", x:
                    return not eval(x[1], {}, env)
        return any(go(s) for s in p["steps"]) or not all(eval(c[1], {}, env) for c in p["post"])

    def broken(self, p):
        return any(self.breaks(p, v) for v in itertools.product(*(RANGE[t] for _, t in p["inputs"])))


def by_range(item):
    compiler, seed = item
    x = Proofs(seed)
    kind, detail, given = check(compiler, x.files)
    shown = f"seed {seed}: {kind} {detail} {given}\n{x.files['m.spec.wh']}\n{x.files['m.wh']}"
    if kind in ("unsupported", "unproven"):
        return "random unsupported", None
    if kind == "accept":
        return "random accept", shown if any(x.broken(p) for p in x.items) else None
    if kind not in ("assert", "contract", "membership"):
        return "random " + kind, shown
    if given:
        values = {n: {"true": True, "false": False}.get(v) if v in ("true", "false") else int(v.replace("−", "-")) for n, _, v in given}
        for p in x.items:
            if [n for n, _ in p["inputs"]] == list(values) and x.breaks(p, values.values()):
                return "random reject", None
        return "random reject", shown
    return "random reject", None if any(x.broken(p) for p in x.items) else shown


def call(item):
    return globals()[item[0]](item[1])


def main():
    if len(sys.argv) != 2:
        sys.exit(__doc__)
    compiler, seed = os.path.abspath(sys.argv[1]), int(os.environ.get("SEED", "1"))
    items = [("against_answer", (compiler, "proofs", x)) for x in written()]
    items += [("against_answer", (compiler, "effects", x)) for x in effects()]
    items += [("by_range", (compiler, i)) for i in range(seed * 10000, seed * 10000 + RANDOM)]
    with ProcessPoolExecutor(CORES) as pool:
        results = list(pool.map(call, items, chunksize=8))
    problems = [p for _, p in results if p]
    for p in problems[:12]:
        print(p)
    print(dict(Counter(way for way, _ in results)))
    sys.exit(f"{len(problems)} problems" if problems else 0)


if __name__ == "__main__":
    main()
