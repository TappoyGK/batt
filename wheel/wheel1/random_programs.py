"""意味層の照合に使う無作為なプログラムと、仕様から直接書いた解釈器。

Program は型付きの式の木を持ち、wheel の原文と、入力ごとの正しい結果を出す。結果は出口か、最初の違反である。
"""
import itertools
import random

SPACE = {"ℤ": [-2, -1, 0, 1, 2, 3, 4], "ℕ": [0, 1, 2, 3, 4], "Bool": [False, True]}


class Violation(Exception):
    """守られなかった型か節と、その位置。引数の位置は None。"""


def shape(t):
    return "Bool" if t == "Bool" else "ℤ"


# 式

def integer(r, env, depth=0):
    names = [n for n, t in env if t in "ℤℕ"]
    k = r.random()
    if depth > 1 or k < .75:
        return ("name", r.choice(names)) if names and r.random() < .75 else ("literal", r.choice([0, 1, 3, 3]))
    if k < .8:
        return ("−", integer(r, env, depth + 1))
    return ("both", r.choice("+−×"), integer(r, env, depth + 1), integer(r, env, depth + 1))


def truth(r, env, depth=0):
    names = [n for n, t in env if t == "Bool"]
    k = r.random()
    if depth > 1 or k < .5:
        return ("name", r.choice(names)) if names and r.random() < .85 else ("literal", r.random() < .5)
    if k < .6:
        return ("¬", truth(r, env, depth + 1))
    if k < .8:
        return ("both", r.choice("∧∨⇒⇔"), truth(r, env, depth + 1), truth(r, env, depth + 1))
    return ("both", r.choice("=≠<≤>≥"), integer(r, env, depth + 1), integer(r, env, depth + 1))


def value(r, env, t):
    return truth(r, env) if t == "Bool" else integer(r, env)


def show(v):
    return ("true" if v else "false") if isinstance(v, bool) else str(v).replace("-", "−")


def text(e):
    match e:
        case ("name", n):
            return n
        case ("literal", v):
            return show(v)
        case ("call", f, args):
            return f"{f}({', '.join(map(text, args))})"
        case ("both", op, a, b):
            return f"({text(a)} {op} {text(b)})"
        case (op, a):
            return f"({op}{text(a)})"


BOTH = {"+": lambda a, b: a + b, "−": lambda a, b: a - b, "×": lambda a, b: a * b,
        "∧": lambda a, b: a and b, "∨": lambda a, b: a or b, "⇒": lambda a, b: not a or b, "⇔": lambda a, b: a == b,
        "=": lambda a, b: a == b, "≠": lambda a, b: a != b, "<": lambda a, b: a < b, "≤": lambda a, b: a <= b,
        ">": lambda a, b: a > b, "≥": lambda a, b: a >= b}


def result(e, env):
    match e:
        case ("name", n):
            return env[n]
        case ("literal", v):
            return v
        case ("both", op, a, b):
            return BOTH[op](result(a, env), result(b, env))
        case ("−", a):
            return -result(a, env)
        case ("¬", a):
            return not result(a, env)


# 関数

class Let:
    def __init__(self, name, ty, value, passes):
        self.name, self.ty, self.value, self.passes, self.at = name, ty, value, passes, None


class If:
    def __init__(self, test, yes, no):
        self.test, self.yes, self.no = test, yes, no


class Leave:
    """way は空、ret、fail のどれか。value がなければ none。"""

    def __init__(self, way, value):
        self.way, self.value, self.at = way, value, None


class Function:
    def __init__(self, r, name, others):
        self.name = name
        self.params = [(n, r.choice(["ℤ", "ℤ", "ℕ", "Bool", "Bool"])) for n in "nmpq"[:r.randint(1, 4)]]
        self.returns = r.choice(["ℤ", "ℤ", "ℕ", "Bool"])
        self.optional = r.random() < .5
        self.others = others
        self.body = self.block(r, self.params, 0)
        self.clauses = list(self.contract(r)) if r.random() < .5 else []
        self.places = []

    def signature(self):
        params = ", ".join(f"{n}: {t}" for n, t in self.params)
        return f"fn {self.name}({params}): {self.returns}{' or none' if self.optional else ''}"

    def contract(self, r):
        if self.optional and r.random() < .5:
            yield "defined", truth(r, self.params)
        if r.random() < .3:
            yield "failed", truth(r, self.params) if r.random() < .6 else ("literal", False)
        if r.random() < .5:
            if r.random() < .7:
                yield "post", ("both", "=", ("name", "result"), value(r, self.params, self.returns))
            else:
                yield "post", truth(r, self.params + [("result", self.returns)])

    def call(self, r, env, want=None):
        some = [f for f in self.others if want is None or shape(f.returns) == shape(want)]
        if not some:
            return None, None
        f = r.choice(some)
        return f, ("call", f.name, [value(r, env, t) for _, t in f.params])

    def block(self, r, env, depth):
        lets, env = [], list(env)
        for _ in range(r.choice([0, 0, 1, 2])):
            f, e = self.call(r, env) if r.random() < .7 else (None, None)
            if f and (not f.optional or self.optional):
                t = f.returns
            else:
                f, t = None, r.choice(["ℤ", "Bool"])
                e = value(r, env, t)
            if t != "Bool":
                t = r.choice("ℤℕℤ")
            name = "_" if r.random() < .1 else f"v{len(env)}"
            lets.append(Let(name, t, e, bool(f and f.optional)))
            if name != "_":
                env.append((name, t))
        k = r.random()
        if depth < 2 and k < .4:
            return lets, If(truth(r, env), self.block(r, env, depth + 1), self.block(r, env, depth + 1))
        if self.optional and k < .5:
            return lets, Leave(r.choice(["", "ret", "fail"]), None)
        way = r.choice(["", "", "", "ret", "fail"])
        f, e = self.call(r, env, self.returns) if r.random() < .4 else (None, None)
        if f and (not f.optional or self.optional and not way):
            return lets, Leave(way, e)
        return lets, Leave(way, value(r, env, self.returns))


class Program:
    def __init__(self, seed):
        self.r = random.Random(seed)
        self.functions = []
        for i in range(self.r.randint(1, 3)):
            self.functions.append(Function(self.r, "f" + "abc"[i], list(self.functions)))
        self.named = {f.name: f for f in self.functions}
        self.spec = self.source = ""
        for f in self.functions:
            self.write(f)
        self.files = {"m.spec.wh": self.spec, "m.wh": self.source}

    def write(self, f):
        self.spec += f.signature() + ("\n" if any(k == "failed" for k, _ in f.clauses) else "\n    may fail\n")
        for kind, e in f.clauses:
            f.places.append(len(self.spec.encode()) + 4)
            self.spec += f"    {kind} {'' if kind == 'post' else '⇔ '}{text(e)}\n"
        self.source += f"impl {f.signature()} {{\n"
        self.write_block(f.body)
        self.source += "\n}\n"

    def write_block(self, block):
        lets, last = block
        for x in lets:
            x.at = len(self.source.encode())
            self.source += f"let {x.name}: {x.ty} ≔ {text(x.value)}{'?' if x.passes else ''}\n"
        if isinstance(last, If):
            self.source += f"if {text(last.test)} then\n"
            self.write_block(last.yes)
            self.source += "\nelse\n"
            self.write_block(last.no)
        else:
            last.at = len(self.source.encode())
            self.source += (last.way + " " if last.way else "") + (text(last.value) if last.value else "none")

    def inputs(self, f):
        return list(itertools.product(*[SPACE[t] for _, t in f.params]))

    def outcome(self, f, args):
        """(異常か、値があるか、値) か Violation の中身"""
        try:
            return self.run(f, args)
        except Violation as v:
            return v.args[0]

    def run(self, f, args):
        start = {n: a for (n, _), a in zip(f.params, args)}
        env, (lets, last) = dict(start), f.body
        while True:
            for x in lets:
                failed, has, v = self.outside(x.value, env)
                if not has:
                    return self.leave(f, start, failed, False, None, None)
                if x.ty == "ℕ" and v < 0:
                    raise Violation(("ℕ", x.at))
                env[x.name] = v
            if not isinstance(last, If):
                break
            lets, last = last.yes if result(last.test, env) else last.no
        if last.value is None:
            return self.leave(f, start, last.way == "fail", False, None, last.at)
        failed, has, v = self.outside(last.value, env)
        return self.leave(f, start, last.way == "fail" if last.way else failed, has, v, last.at)

    def outside(self, e, env):
        if e[0] != "call":
            return False, True, result(e, env)
        f = self.named[e[1]]
        args = []
        for (_, t), x in zip(f.params, e[2]):
            args.append(result(x, env))
            if t == "ℕ" and args[-1] < 0:
                raise Violation(("ℕ", None))
        return self.run(f, args)

    def leave(self, f, start, failed, has, v, at):
        if has and f.returns == "ℕ" and v < 0:
            raise Violation(("ℕ", at))
        order = ["defined", "failed", "post"]
        for (kind, e), place in sorted(zip(f.clauses, f.places), key=lambda x: order.index(x[0][0])):
            kept = not has or result(e, {**start, "result": v}) if kind == "post" else \
                result(e, start) == (has if kind == "defined" else failed)
            if not kept:
                raise Violation((kind, place))
        return failed, has, v


# 設計側の case_model が読める形。引数と束縛の所属だけを扱う。

READING = """fn zz(n: ℤ): ℤ or none
fn nn(n: ℕ): ℕ or none
fn nz(n: ℕ): ℤ
fn zn(n: ℤ, p: Bool): ℕ
"""
CALLS = {"zz": ("ℤ", True), "nn": ("ℕ", True), "nz": ("ℕ", False), "zn": ("ℤB", False)}


def bindings(seed):
    r = random.Random(seed)
    names = ["n", "m"]

    def atom():
        return r.choice(names[-3:] + names + ["3", "0"] + (["−1"] if r.random() < .15 else []))

    def call():
        f = r.choice(list(CALLS))
        args = [atom() if k != "B" else r.choice(["p", "true"]) for k in CALLS[f][0]]
        return f"r.{f}({', '.join(args)})", CALLS[f][1]

    lines = []
    for i in range(r.randint(1, 5)):
        e, optional = call() if r.random() < .6 else (atom(), False)
        name = r.choice([f"v{i}", f"v{i}", "_"])
        lines.append(f"    let {name}: {r.choice('ℕℤ')} ≔ {e}{'?' if optional else ''}")
        if name != "_":
            names.append(name)
    lines.append("    " + r.choice(["", "", "ret ", "fail "]) + (call() if r.random() < .4 else (atom(), False))[0])
    signature = f"fn f(n: ℤ, m: ℕ, p: Bool): {r.choice('ℕℤ')}{r.choice([' or none', ' or none', ''])}"
    source = f"use reading as r\n\nimpl {signature} {{\n" + "\n".join(lines) + "\n}\n"
    return {"reading.spec.wh": READING, "client.spec.wh": signature + "\n    may fail\n", "client.wh": source}
