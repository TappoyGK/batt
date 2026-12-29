"""式と出口の組み合わせを無作為に作り、仕様07から直接書いた解釈器と、生成した C の答えを比べる。

    python3 -B wheel/wheel1/check_exits.py <wheel1 の実行ファイル> [clang の引数]...

枝の中の束縛と途中の出口、値としての if、if let、match、or、?、fail { … }、組と入れ子のパターンを混ぜる。
同じプログラムを emit と emit --direct の両方で C にする。パターンの網羅は、値を並べた総当たりと比べる。
"""
from concurrent.futures import ThreadPoolExecutor
import itertools
import os
from pathlib import Path
import random
import subprocess
import sys
import tempfile

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
from amount import CORES, discarding, many, run as start  # noqa: E402

INPUTS = (-2, -1, 0, 1, 2, 3)
CALLEES = """
fn look(n: ℤ): ℤ or none
    may fail
{
    if n > 2 then n
    else if n > 0 then fail n
    else if n = 0 then none
    else fail none
}

fn calm(n: ℤ): ℤ or none
    failed ⇔ false
{
    if n > 0 then n × 2 else none
}

fn quiet(n: ℤ): ℤ or none
    may fail
    post ¬failed
{
    if n > 1 then n × 3 else if n > −1 then none else fail none
}

fn read(n: ℤ): ℤ
    may fail
{
    if n > 1 then fail n + 10 else n
}

fn sure(n: ℤ): ℤ
    post ¬failed
≔ n − 1

fn send(n: ℤ): R
    may fail
{
    if n > 2 then Ok(n)
    else if n > 1 then fail Err(n)
    else if n > 0 then fail Both(Ok(n), Err(n))
    else if n = 0 then Err(7)
    else Both(Err(n), Both(Ok(0), Ok(n)))
}

fn seek(n: ℤ): R or none
    may fail
{
    if n > 1 then fail Ok(n) else if n = 1 then fail none else if n = 0 then none else Err(n)
}
"""


class Leave(Exception):
    """関数から出る。failed と、値の列。"""


def look(n):
    return (False, [n]) if n > 2 else (True, [n]) if n > 0 else (n != 0, [])


def send(n):
    ok, err = (lambda k: ("Ok", k)), (lambda k: ("Err", k))
    return ((False, ok(n)) if n > 2 else (True, err(n)) if n > 1 else (True, ("Both", ok(n), err(n))) if n > 0
            else (False, err(7)) if n == 0 else (False, ("Both", err(n), ("Both", ok(0), ok(n)))))


CALLS = {
    "look": look, "calm": lambda n: (False, [n * 2] if n > 0 else []), "quiet": lambda n: (False, [n * 3]) if n > 1 else (n < 0, []),
    "read": lambda n: (n > 1, [n + 10 if n > 1 else n]), "sure": lambda n: (False, [n - 1]),
    "send": lambda n: (send(n)[0], [send(n)[1]]),
    "seek": lambda n: (True, [("Ok", n)]) if n > 1 else (n == 1, []) if n >= 0 else (False, [("Err", n)]),
}
# 型、値がないことがあるか、直接使えるか
KINDS = {"look": ("ℤ", True, False), "calm": ("ℤ", True, True), "quiet": ("ℤ", True, True), "read": ("ℤ", False, False),
         "sure": ("ℤ", False, True), "send": ("R", False, False), "seek": ("R", True, False)}


# パターン

def values(depth):
    small = [("Ok", 1), ("Err", 1)]
    return small if not depth else small + [("Both", a, b) for a in values(depth - 1) for b in values(depth - 1)]


SAMPLES = {"R": values(2), "(R, R)": list(itertools.product(values(1), repeat=2))}


def match(p, v):
    """合えば束縛した値の列、合わなければ None。"""
    if p == "_":
        return []
    if isinstance(p, str):
        return [v]
    head, *parts = p
    if head != "(":
        if v[0] != head:
            return None
        v = v[1:]
    out = []
    for q, w in zip(parts, v):
        found = match(q, w)
        if found is None:
            return None
        out += found
    return out


def names(p):
    return [] if p == "_" else [p] if isinstance(p, str) else [n for q in p[1:] for n in names(q)]


def written(p):
    return p if isinstance(p, str) else ("" if p[0] == "(" else p[0]) + "(" + ", ".join(map(written, p[1:])) + ")"


def anything_left(ps, t):
    return [v for v in SAMPLES[t] if all(match(p, v) is None for p in ps)]


def is_typed(e):
    """どの枝も途中で出るか none なら、期待する型のない位置では型が決まらない。"""
    bodies = {"if": e[2:4], "iflet": e[4:6]}.get(e[0]) or ([b for _, b in e[2]] if e[0] == "match" else None)
    if e[0] == "or":
        return is_typed(e[1]) or is_typed(e[2])
    return bodies is None or any(way == "tail" and x is not None and is_typed(x) for _, (way, x) in bodies)


class Maker:
    def __init__(self, seed):
        self.r, self.count = random.Random(seed), 0
        self.type, self.optional = self.r.choice(("ℤ", "ℤ", "R")), self.r.random() < .5

    def name(self):
        self.count += 1
        return f"v{self.count}"

    def pattern(self, t, depth=2):
        """型と名前の組も返す。"""
        if t == "(R, R)":
            (a, xs), (b, ys) = self.pattern("R", 1), self.pattern("R", 1)
            return ("(", a, b), xs + ys
        k = self.r.random()
        if t == "ℤ" or depth == 0 or (k < .4 and depth < 2):
            if self.r.random() < .4:
                return "_", []
            n = self.name()
            return n, [(n, t)]
        head = self.r.choice(("Ok", "Err", "Both"))
        if head != "Both":
            p, xs = self.pattern("ℤ")
            return (head, p), xs
        (a, xs), (b, ys) = self.pattern("R", depth - 1), self.pattern("R", depth - 1)
        return ("Both", a, b), xs + ys

    def patterns(self, t):
        ps = []
        for _ in range(self.r.randrange(1, 5)):
            p, xs = self.pattern(t)
            left = anything_left([q for q, _ in ps], t)
            if any(match(p, v) is not None for v in left):
                ps.append((p, xs))
        return ps + ([("_", [])] if anything_left([q for q, _ in ps], t) else [])

    # 式。absent は値がなくてもよいこと、direct は値を直接使う位置。

    def integer(self, env):
        known = [n for n, t in env if t == "ℤ"]
        k = self.r.random()
        if k < .7 and known:
            return ("name", self.r.choice(known))
        if k < .85:
            return ("literal", self.r.randrange(-2, 5))
        return ("both", self.r.choice("+−"), self.integer(env), self.integer(env))

    def truth(self, env):
        return ("both", self.r.choice("<≤=≠"), self.integer(env), self.integer(env))

    def plain(self, t, env):
        if t == "ℤ":
            return self.integer(env)
        known = [n for n, u in env if u == "R"]
        k = self.r.random()
        if known and k < .5:
            return ("name", self.r.choice(known))
        if k < .8:
            return ("case", self.r.choice(("Ok", "Err")), self.integer(env))
        return ("case", "Both", self.plain("R", env), self.plain("R", env))

    def call(self, t, env, absent, direct, must=False):
        fits = [f for f, (u, a, d) in KINDS.items() if u == t and (a or not must) and (absent or not a) and (d or not direct)]
        return ("call", self.r.choice(fits), self.expr("ℤ", env, 3, False, True) if self.r.random() < .2 else self.integer(env)) if fits else None

    def expr(self, t, env, depth, absent, direct, must=False):
        """must なら、型の上で値がないことのある式だけを作る。"""
        k = self.r.random()
        if depth > 3 or k < .25:
            return self.call(t, env, absent, direct, must) or (self.absence(t, env, depth, direct) if must else self.plain(t, env))
        inner = depth + 1
        if k < .4:
            return ("if", self.truth(env), self.body(t, env, inner, absent, direct, must), self.body(t, env, inner, absent, direct))
        if k < .6:
            u = "ℤ" if direct else self.r.choice(("ℤ", "R"))
            n = self.name()
            return ("iflet", n, u, self.expr(u, env, inner, True, direct, True), self.body(t, env + [(n, u)], inner, absent, direct, must),
                    self.body(t, env, inner, absent, direct))
        if k < .75 and not (direct and t == "R"):
            return ("or", self.expr(t, env, inner, True, direct, True), self.expr(t, env, inner, absent, direct, must))
        if k < .9:
            u = self.r.choice(("R", "(R, R)"))
            subject = ("tuple", self.plain("R", env), self.plain("R", env)) if u != "R" else self.known("R", env, inner, False, direct)
            arms = [(p, self.body(t, env + xs, inner, absent, direct, must and not i)) for i, (p, xs) in enumerate(self.patterns(u))]
            return ("match", subject, arms)
        if direct:
            return self.absence(t, env, depth, direct) if must else self.plain(t, env)
        return self.conversion(t, env, absent, must)

    def known(self, *args):
        while True:
            e = self.expr(*args)
            if is_typed(e):
                return e

    def absence(self, t, env, depth, direct):
        return ("if", self.truth(env), ([], ("tail", None)), ([], ("tail", self.plain(t, env))))

    def conversion(self, t, env, absent, must):
        c = self.call(t, env, absent, False, must)
        arms, gone = [], KINDS[c[1]][1]
        ps = self.patterns("R") if t == "R" else [("_", [])]
        if t == self.type:
            ps = ps[:self.r.randrange(0, len(ps) + 1)]
        for p, xs in ps:
            arms.append((p, self.given(env + xs)))
        if gone and (not self.optional or self.r.random() < .5):
            arms.append(("none", self.given(env)))
        self.r.shuffle(arms) if t != "R" else None
        return ("convert", c, arms) if arms else c

    def given(self, env):
        return None if self.optional and self.r.random() < .3 else self.plain(self.type, env)

    def body(self, t, env, depth, absent, direct, must=False):
        lets = []
        for _ in range(self.r.choice((0, 0, 1, 1, 2)) if depth < 4 else 0):
            k, u = self.r.random(), self.r.choice(("ℤ", "R"))
            if not direct and k < .25 and self.optional:
                n = self.name()
                lets.append(("let", n, u, self.expr(u, env, depth + 1, True, False, True), True))
                env = env + [(n, u)]
            elif not direct and k < .5 and self.type == "R":
                p, xs = self.pattern("R")
                if anything_left([p], "R"):
                    lets.append(("case", p, "R", self.known("R", env, depth + 1, self.optional, False), True))
                    env = env + xs
            elif k < .65:
                a, b = self.name(), self.name()
                lets.append(("tuple", (a, b), "", ("tuple", self.plain("ℤ", env), self.plain("R", env)), False))
                env = env + [(a, "ℤ"), (b, "R")]
            else:
                n = self.name()
                lets.append(("let", n, u, self.expr(u, env, depth + 1, False, direct), False))
                env = env + [(n, u)]
        k = self.r.random()
        if must or (absent and k < .1):
            return lets, ("tail", None)
        if not direct and k < .3:
            way = self.r.choice(("ret", "fail"))
            return lets, (way, None if self.optional and self.r.random() < .3 else self.expr(self.type, env, depth + 1, False, False))
        return lets, ("tail", self.expr(t, env, depth, absent, direct))


# 原文

def text(e, d=1):
    pad = "    " * d
    match_ = lambda b: body_text(b, d + 1)
    kind = e[0]
    if kind == "name":
        return e[1]
    if kind == "literal":
        return str(e[1]).replace("-", "−") if e[1] >= 0 else f"(−{-e[1]})"
    if kind == "both":
        return f"({text(e[2], d)} {e[1]} {text(e[3], d)})"
    if kind == "case":
        return f"{e[1]}({', '.join(text(x, d) for x in e[2:])})"
    if kind == "tuple":
        return f"({text(e[1], d)}, {text(e[2], d)})"
    if kind == "call":
        return f"{e[1]}({text(e[2], d)})"
    if kind == "if":
        return f"(if {text(e[1], d)} then{match_(e[2])}{pad}else{match_(e[3])}{pad})"
    if kind == "iflet":
        return f"(if let {e[1]}: {e[2]} ≔ {text(e[3], d)} then{match_(e[4])}{pad}else{match_(e[5])}{pad})"
    if kind == "or":
        return f"({text(e[1], d)} or {text(e[2], d)})"
    if kind == "match":
        return f"(match {text(e[1], d)} {{\n" + "".join(f"{pad}{written(p)} ↦{match_(b)}" for p, b in e[2]) + f"{pad}}})"
    arms = "".join(f"{pad}{p if p == 'none' else written(p)} ↦ {'none' if y is None else text(y, d)}\n" for p, y in e[2])
    return f"{text(e[1], d)} fail {{\n{arms}{pad}}}"


def body_text(b, d):
    pad, lines = "    " * d, "\n"
    for kind, p, t, e, passes in b[0]:
        left = f"{p}: {t}" if kind == "let" else written(p) if kind == "case" else f"({p[0]}: ℤ, {p[1]}: R)"
        lines += f"{pad}let {left} ≔ {text(e, d)}{'?' if passes else ''}\n"
    way, e = b[1]
    return lines + pad + ("" if way == "tail" else way + " ") + ("none" if e is None else text(e, d)) + "\n"


# 仕様07の評価。式は (failed, 値の列) を渡す。

def run(e, env):
    kind = e[0]
    if kind == "name":
        return False, [env[e[1]]]
    if kind == "literal":
        return False, [e[1]]
    if kind == "both":
        a, b = use(e[2], env), use(e[3], env)
        return False, [{"+": a + b, "−": a - b, "<": a < b, "≤": a <= b, "=": a == b, "≠": a != b}[e[1]]]
    if kind == "case":
        return False, [(e[1], *(use(x, env) for x in e[2:]))]
    if kind == "tuple":
        return False, [(use(e[1], env), use(e[2], env))]
    if kind == "call":
        return CALLS[e[1]](use(e[2], env))
    if kind == "if":
        return run_body(e[2] if use(e[1], env) else e[3], env)
    if kind == "iflet":
        _, found = run(e[3], env)
        return run_body(e[4], env | {e[1]: found[0]}) if found else run_body(e[5], env)
    if kind == "or":
        end = run(e[1], env)
        return end if end[1] else run(e[2], env)
    if kind == "match":
        v = use(e[1], env)
        for p, b in e[2]:
            found = match(p, v)
            if found is not None:
                return run_body(b, env | dict(zip(names(p), found)))
    failed, found = run(e[1], env)
    if failed:
        for p, y in e[2]:
            got = ([] if p == "none" else None) if not found else None if p == "none" else match(p, found[0])
            if got is not None:
                raise Leave(True, [] if y is None else [use(y, env | (dict(zip(names(p), got)) if found else {}))])
        raise Leave(True, found)
    return failed, found


def use(e, env):
    _, (v,) = run(e, env)
    return v


def run_body(b, env):
    for kind, p, _, e, passes in b[0]:
        failed, found = run(e, env)
        if not found:
            raise Leave(failed, found)
        if kind == "case":
            got = match(p, found[0])
            if got is None:
                raise Leave(failed, found)
            env = env | dict(zip(names(p), got))
        else:
            env = env | (dict(zip(p, found[0])) if kind == "tuple" else {p: found[0]})
    way, e = b[1]
    if way == "tail":
        return (False, []) if e is None else run(e, env)
    raise Leave(way == "fail", [] if e is None else [use(e, env)])


def answer(b, n):
    try:
        failed, found = run_body(b, {"n": n})
    except Leave as end:
        failed, found = end.args
    return ("fail " if failed else "ret ") + (shown(found[0]) if found else "none")


def shown(v):
    return str(v) if isinstance(v, int) else f"{v[0]}({', '.join(map(shown, v[1:]))})"


def program(seeds):
    """seeds の関数を並べたモジュールと、呼び出しごとの答え"""
    head = "type R ≔ Ok(ℤ) | Err(ℤ) | Both(R, R)\n"
    source, wanted = CALLEES, []
    for s in seeds:
        m = Maker(s)
        b = m.body(m.type, [("n", "ℤ")], 0, m.optional, False)
        sign = f"fn f{s}(n: ℤ): {m.type}{' or none' if m.optional else ''}\n"
        head += "\n" + sign + "    may fail\n"
        source += f"\nimpl {sign}{{{discarding(body_text(b, 1))}}}\n"
        wanted += [(f"m.f{s}", n, answer(b, n)) for n in INPUTS]
    return {"m.spec.wh": head, "m.wh": source}, wanted


def compiled(compiler, folder, files, flags):
    for name, body in files.items():
        (folder / name).write_text(body)
    out = []
    for i, way in enumerate(([], ["--direct"])):
        done = start([compiler, "emit", *way, folder], capture_output=True, text=True)
        if done.returncode:
            return done.stderr + done.stdout, []
        if i and done.stdout == (folder / "p0.c").read_text():
            break  # 同じ C なら、答えも同じ。
        (folder / f"p{i}.c").write_text(done.stdout)
        built = subprocess.run(["clang", "-std=c23", *flags, "-o", folder / f"p{i}", folder / f"p{i}.c"], capture_output=True, text=True)
        if built.returncode:
            return built.stderr[:1000], []
        out.append(folder / f"p{i}")
    return "", out


def group(compiler, base, seeds, flags):
    folder = Path(base, f"g{seeds[0]}")
    folder.mkdir()
    files, wanted = program(seeds)
    error, programs = compiled(compiler, folder, files, flags)
    if error:
        if len(seeds) > 1:
            return [x for s in seeds for x in group(compiler, folder, [s], flags)]
        return [f"{error}\n{files['m.wh'][len(CALLEES):]}"]
    out = []
    for exe in programs:
        for name, n, want in wanted:
            done = start([exe, name, str(n)], capture_output=True, text=True)
            if done.stdout.strip() != want:
                one, _ = program([int(name[3:])])
                out.append(f"{exe.name} {name}({n}) should be {want}: {done.stdout.strip()} {done.stderr.strip()[:300]}\n{one['m.wh'][len(CALLEES):]}")
    return out


def covering(compiler, base, seed):
    """無作為な枝の並びの網羅と重なり"""
    m = Maker(seed)
    t = m.r.choice(("R", "(R, R)"))
    ps = [m.pattern(t) for _ in range(m.r.randrange(1, 6))]
    if m.r.random() < .4:
        ps.append(("_", []))
    seen, want = [], ""
    for p, _ in ps:
        left = anything_left(seen, t)
        if all(match(p, v) is None for v in left):
            want = "type"
            break
        seen.append(p)
    want = want or ("type" if anything_left(seen, t) else "")
    folder = Path(base, f"c{seed}")
    folder.mkdir()
    (folder / "m.spec.wh").write_text(f"type R ≔ Ok(ℤ) | Err(ℤ) | Both(R, R)\nfn f(x: {t}): ℤ\n")
    body = "".join(f"    {written(p)} ↦ {i}\n" for i, (p, _) in enumerate(ps))
    # 四つに一つは使わない変数を残す。型より先に、最初の変数の位置で断る。
    unused = next((i for i, (p, _) in enumerate(ps) if names(p)), None) if seed % 4 == 0 else None
    body = body if unused is not None else discarding(body)
    (folder / "m.wh").write_text(f"impl fn f(x: {t}): ℤ {{\n    match x {{\n{body}    }}\n}}\n")
    done = start([compiler, "check", folder], capture_output=True, text=True)
    got = done.stdout.strip().splitlines()[0]
    # どちらも誤りの種類は type。抜けは match、重なりは枝の位置で示す。
    line = 2 if want and len(seen) == len(ps) else len(seen) + 3
    if unused is not None:
        want = "unused"
        right = got.startswith("reject unused m.wh") and got.split()[4] == str(unused + 3)
    else:
        right = got.startswith("reject type m.wh") and got.split()[4] == str(line) if want else got == "accept"
    return [] if right else [f"should be {want or 'accept'}: {got} {done.stderr}\n{body}"]


def main():
    if len(sys.argv) < 2:
        sys.exit(__doc__)
    compiler, flags = Path(sys.argv[1]).resolve(), sys.argv[2:] or ["-O0"]
    first, size = int(os.environ.get("SEED", 1)) * 100000, 25
    groups = [list(range(first + i * size, first + (i + 1) * size)) for i in range(many(80))]
    with tempfile.TemporaryDirectory(prefix="wheel-exits-") as base, ThreadPoolExecutor(CORES) as pool:
        jobs = [pool.submit(group, compiler, base, g, flags) for g in groups]
        jobs += [pool.submit(covering, compiler, base, first + i) for i in range(many(2000))]
        problems = [x for j in jobs for x in j.result()]
    print("\n".join(sorted(problems, key=len)[:6]))
    print(f"{len(groups) * size} functions, {len(groups) * size * len(INPUTS) * 2} calls, {many(2000)} matches, {len(problems)} problems")
    sys.exit(1 if problems else 0)


if __name__ == "__main__":
    main()
