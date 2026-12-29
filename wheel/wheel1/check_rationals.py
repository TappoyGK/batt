"""有理数と刻みを、Python の Fraction と照合する。

    python3 -B wheel/wheel1/check_rationals.py <wheel1 の実行ファイル>

計算: 桁の多い数も含む四則、比較、刻みへの所属。
刻み: 二つの刻みの値の一次式を、別の刻みで受け取る関数。いつも属するなら受理し、属さない値があれば拒否すること。
条件: 事前条件と枝を持つ一次式。受理したものは、事後条件に合わない値を返さないこと。
"""
from collections import Counter
from concurrent.futures import ThreadPoolExecutor
from fractions import Fraction as Q
from math import gcd
import os
from pathlib import Path
import random
import re
import subprocess
import sys
import tempfile

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import amount  # noqa: E402
from amount import many  # noqa: E402

SAFE = ["-O1"] if amount.QUICK else ["-O1", "-fsanitize=address,undefined", "-fno-sanitize-recover=all"]
FAILS = "    failed ⇔ false\n"


def run(*command):
    done = amount.run([str(x) for x in command], capture_output=True)
    return done.returncode, done.stdout.decode(), done.stderr.decode()


def write(folder, name, public, body):
    base = Path(folder, name)
    base.mkdir(parents=True, exist_ok=True)
    (base / "m.spec.wh").write_text(public)
    (base / "m.wh").write_text(body)
    return base


def build(compiler, base, name):
    code, out, err = run(compiler, "emit", base)
    if code:
        sys.exit(f"emit {name}: {out}{err}")
    source, program = Path(f"{base}.c"), Path(f"{base}.out")
    source.write_text(out)
    subprocess.run([os.environ.get("CC", "clang"), "-std=c23", "-Wall", "-Wextra", "-Werror", *SAFE, "-o", program, source], check=True)
    return program


def spelled(x):
    """引数の綴り。割り切れるときは小数でも書く。"""
    return f"{x.numerator} ÷ {x.denominator}"


def seen(text):
    """答えの値。約分してあり、割り切れる値だけを小数で書くこと。"""
    text = text.removeprefix("ret ").strip()
    if text in ("true", "false"):
        return text == "true"
    if "÷" not in text:
        return Q(text) if "." in text else f"{text} without a point"
    a, b = map(int, text.split(" ÷ "))
    rest = b
    for p in (2, 5):
        while rest % p == 0:
            rest //= p
    return Q(a, b) if gcd(a, b) == 1 and rest > 1 else f"{text} in another form"


# 計算

OPS = {"add": ("ℚ", "x + y", lambda x, y: x + y), "sub": ("ℚ", "x − y", lambda x, y: x - y), "mul": ("ℚ", "x × y", lambda x, y: x * y),
       "div": ("ℚ", "if y = 0.0 then 0.0 else x ÷ y", lambda x, y: x / y if y else Q(0)), "less": ("Bool", "x < y", lambda x, y: x < y),
       "same": ("Bool", "x = y", lambda x, y: x == y), "least": ("Bool", "x ≥ y", lambda x, y: x >= y), "minus": ("ℚ", "−x + y", lambda x, y: y - x),
       "fine": ("Bool", "x ∈ Fine", lambda x, y: (x * 128).denominator == 1), "third": ("Bool", "x ∈ Third", lambda x, y: (x * 3 / 7).denominator == 1),
       "text": ("ℚ", "x", lambda x, y: x)}


def number(r):
    size = r.choice((1, 2, 9, 10, 18, 19, 27, 28, 40, 90))
    top = r.choice((r.randrange(10 ** size), 10 ** size - r.randrange(2), 2 ** (3 * size) + r.randrange(-1, 2), (10 ** 9) ** (size // 9) * r.randrange(1, 10)))
    return top * r.choice((1, -1))


def fraction(r):
    bottom = r.choice((1, 1, 2, 3, 128, 1000, 2 ** r.randrange(90), 7 ** r.randrange(40), abs(number(r)) or 1))
    return Q(number(r) * r.choice((1, 1, bottom)) + r.randrange(2), bottom)


def calculations(compiler, folder, seed):
    types = "type Fine ≔ 2⁻⁷ × ℤ\ntype Third ≔ (7 ÷ 3) × ℤ\n"
    base = write(folder, "ops", types + "".join(f"fn {n}(x: ℚ, y: ℚ): {t}\n{FAILS}" for n, (t, _, _) in OPS.items()),
                 "".join(f"impl fn {n}(x: ℚ, y: ℚ): {t} ≔ {b}\n" for n, (t, b, _) in OPS.items()))
    program = build(compiler, base, "ops")
    r, problems, count = random.Random(f"{seed} ops"), [], many(2000)
    for _ in range(count):
        x = fraction(r)
        y = r.choice((x, x + Q(1, 10 ** 30), x * fraction(r), fraction(r), fraction(r), Q(0)))
        name = r.choice(list(OPS))
        code, out, err = run(program, "m." + name, spelled(x), spelled(y))
        want = OPS[name][2](x, y)
        if code or seen(out) != want:
            problems.append(f"{name} {x} {y}: {out}{err}, and should be {want}")
    return problems, Counter(calculations=count)


# 刻み

def step(r):
    """(綴り、値、有理数か)"""
    n, d = r.choice((1, 1, 2, 3, 4, 6, 10, 25)), r.choice((1, 2, 3, 4, 5, 8, 10, 100))
    if d == 1 and r.random() < .6:
        return f"{n} × ℤ", Q(n), False
    if n == 1 and d > 1 and r.random() < .5:
        return f"{d}⁻¹ × ℤ", Q(1, d), True
    return f"({n} ÷ {d}) × ℤ", Q(n, d), True


def literal(x, rational):
    size = f"{abs(x.numerator)}" if not rational else f"({abs(x.numerator)} ÷ {x.denominator})"
    return f"(−{size})" if x < 0 else size


def steps(compiler, folder, seed, k):
    r = random.Random(f"{seed} step {k}")
    (a, s, p), (b, t, q) = step(r), step(r)
    m, n = Q(r.randrange(-6, 7), r.choice((1, 1, 2, 3))), Q(r.randrange(-6, 7), r.choice((1, 1, 2, 5)))
    rational = p or q or m.denominator > 1 or n.denominator > 1 or r.random() < .3
    c = r.choice((Q(0), Q(0), Q(r.randrange(-6, 7), r.choice((1, 2, 4)) if rational else 1)))
    if rational:
        d = r.choice((abs(m * s), abs(n * t), abs(c), Q(1, 2), Q(1, 100), Q(3))) / r.choice((1, 1, 2, 3)) or Q(1)
        d, target = d, f"({d.numerator} ÷ {d.denominator}) × ℤ"
    else:
        d = Q(r.choice((1, 2, 3, 4)))
        target = f"{d.numerator} × ℤ"
    # 定数は、値の型に合わせて有理数か整数で書く。
    body = f"x × {literal(m, m.denominator > 1 or (rational and not (p or q)))} + y × {literal(n, n.denominator > 1)} − {literal(-c, rational)}"
    fits = all((x / d).denominator == 1 for x in (m * s, n * t, c))
    head = f"fn f(x: {a}, y: {b}): {target}"
    base = write(folder, f"step{k}", f"{head}\n{FAILS}", f"impl {head} ≔ {body}\n")
    code, out, err = run(compiler, "check", base)
    good = code == 0 and "check" not in out if fits else code == 1 and out.startswith("reject membership")
    return [] if good else [f"{head} ≔ {body}: exit {code}: {out}{err}, and should be {'accepted' if fits else 'rejected'}"], Counter({"steps kept" if fits else "steps broken": 1})


# 条件

def linear(r, names):
    parts = [(Q(r.randrange(-3, 4), r.choice((1, 1, 2, 3))), n) for n in names]
    c = Q(r.randrange(-6, 7), r.choice((1, 2)))
    text = " + ".join(f"{n} × {literal(m, True)}" for m, n in parts) + f" + {literal(c, True)}"
    return text, lambda env: sum(m * env[n] for m, n in parts) + c


COMPARE = {"<": lambda a, b: a < b, "≤": lambda a, b: a <= b, ">": lambda a, b: a > b, "≥": lambda a, b: a >= b, "=": lambda a, b: a == b, "≠": lambda a, b: a != b}


def comparison(r, names, ops="<≤>≥=≠"):
    (a, f), (b, g), op = linear(r, names), linear(r, names), r.choice(ops)
    return f"{a} {op} {b}", lambda env: COMPARE[op](f(env), g(env))


def conditional(r, k):
    """結果が事後条件を満たすように、条件から作った関数と、でたらめに作った関数"""
    types = {n: r.choice(("ℚ", "ℤ", "0.5 × ℤ", "2 × ℤ")) for n in "xy"}
    names = list(types)
    pre, holds = comparison(r, names, "<≤>≥")
    test, chosen = comparison(r, names)
    (yes, f), (no, g) = linear(r, names), linear(r, names)
    low, bound = linear(r, names)
    if r.random() < .7:
        # 枝の条件から従うもの
        op = r.choice("<≤>≥")
        a, left = linear(r, names)
        test, chosen = f"{a} {op} {low}", lambda env: COMPARE[op](left(env), bound(env))
        (yes, f), (no, g) = ((a, left), (low, bound)) if op in ">≥" else ((low, bound), (a, left))
    head = f"f{k}(x: {types['x']}, y: {types['y']}): ℚ"
    slack = r.choice(("", "", " − 1", " + 0.5"))
    more = {"": 0, " − 1": -1, " + 0.5": Q(1, 2)}[slack]
    public = f"fn {head}\n{FAILS}    pre {pre}\n    post result ≥ {low}{slack}\n"
    body = f"impl fn {head} {{\n    if {test} then {yes} else {no}\n}}\n"
    return public, body, types, holds, lambda env: f(env) if chosen(env) else g(env), lambda env, v: v >= bound(env) + more


def value_shown(text):
    """処理系が示した値"""
    top, *bottom = text.replace("−", "-").strip("()").split(" ÷ ")
    return Q(top) / (Q(bottom[0]) if bottom else 1)


def conditions(compiler, folder, seed):
    count = many(400)
    r = random.Random(f"{seed} conditions")
    all_ = [conditional(r, k) for k in range(count)]

    def accepted(k):
        code, out, err = run(compiler, "check", write(folder, f"if{k}", all_[k][0], all_[k][1]))
        if code not in (0, 1, 3):
            sys.exit(f"{all_[k][0]}{all_[k][1]}{out}{err}")
        return code, dict(re.findall(r"^given (\S+) value (.+)$", out, re.M))
    with ThreadPoolExecutor(6) as pool:
        codes, given = zip(*pool.map(accepted, range(count)))
    kept = [k for k in range(count) if codes[k] == 0]
    program = build(compiler, write(folder, "ifs", "".join(all_[k][0] for k in kept), "".join(all_[k][1] for k in kept)), "ifs")
    problems, table = [], Counter({"conditions refused": codes.count(1), "conditions unsupported": codes.count(3)})
    scale = {"ℚ": lambda: Q(r.randrange(-24, 25), r.choice((1, 2, 3, 6))), "ℤ": lambda: Q(r.randrange(-6, 7)),
             "0.5 × ℤ": lambda: Q(r.randrange(-12, 13), 2), "2 × ℤ": lambda: Q(2 * r.randrange(-4, 5))}
    for k in kept:
        public, body, types, holds, value, fits = all_[k]
        for _ in range(12):
            env = {n: scale[t]() for n, t in types.items()}
            code, out, err = run(program, f"m.f{k}", *(str(env[n].numerator) if t in ("ℤ", "2 × ℤ") else spelled(env[n]) for n, t in types.items()))
            want = value(env)
            if not holds(env):
                good, kind = code not in (0, 1), "calls outside"
            elif fits(env, want):
                good, kind = code == 0 and seen(out) == want, "calls"
            else:
                good, kind = code == 1 and out.startswith("violation post"), "calls stopped"
            table[kind] += 1
            if not good:
                problems.append(f"{public}{body}{env}: exit {code}: {out}{err}, {kind}, {want}")
    # 拒否と一緒に示した入力は、型と pre を満たし、事後条件を破る。示さない拒否では、小さい入力から探す。
    grid = {"ℚ": None, "ℤ": 1, "0.5 × ℤ": Q(1, 2), "2 × ℤ": 2}
    for k in range(count):
        if codes[k] == 1:
            _, _, types, holds, value, fits = all_[k]
            shown = {n: value_shown(v) for n, v in given[k].items()}
            table["counterexamples shown"] += bool(shown)
            tries = [shown] if shown else ({n: scale[t]() for n, t in types.items()} for _ in range(3000))
            if not any(set(env) == set(types) and all(grid[t] is None or (env[n] / grid[t]).denominator == 1 for n, t in types.items()) and holds(env) and not fits(env, value(env)) for env in tries):
                problems.append(f"{all_[k][0]}{all_[k][1]}: refused, and {given[k] or 'no input'} does not break it")
    return problems, table


def main():
    if len(sys.argv) != 2:
        sys.exit(__doc__)
    compiler, seed = Path(sys.argv[1]).resolve(), os.environ.get("SEED", "1")
    with tempfile.TemporaryDirectory(prefix="wheel1-") as folder, ThreadPoolExecutor(6) as pool:
        jobs = [pool.submit(calculations, compiler, folder, seed), pool.submit(conditions, compiler, folder, seed)]
        jobs += [pool.submit(steps, compiler, folder, seed, k) for k in range(many(700))]
        problems, table = [], Counter()
        for job in jobs:
            more, counts = job.result()
            problems += more
            table += counts
    for p in problems[:int(os.environ.get("SHOW", "8"))]:
        print("---", p, sep="\n")
    print("wheel1 rationals: " + ", ".join(f"{n} {k}" for k, n in sorted(table.items())))
    if problems:
        sys.exit(f"{len(problems)} problems")


if __name__ == "__main__":
    main()
