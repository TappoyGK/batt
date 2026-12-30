"""wheel1 の最適化を、結果と生成手順の両方で調べる。

    python3 -B wheel/wheel1/check_optimize.py <wheel1 の実行ファイル>

- 命中処理の 3 パッケージ 26 呼び出し（check_impact.py）を、最適化の有無と Clang の設定ごとに照合する。
- wheel/wheel1/optimization.md の 8 条件を計数用のビルドで一度ずつ動かし、走査、途中の集合と表、写像の複製、確保を数える。
- 下の CASES: 選んだ手順と複製の回数が手で決めたものと同じで、結果が Python で計算した答えと同じこと。
- 無作為な更新の式: 選んだ手順によらず、結果が Python で計算した答えと同じこと。
- SCANS: 走査を省くか、まとめて調べる絞り込みと条件の答えが、大きい数や違う並びでも正しいこと。
  型に属さない引数を、更新のループの中で確かめる場合にも断ること。
- explain が示す箇所が、生成した C にあること。

環境変数 SEED で無作為な入力を変え、COUNTS に 1 を渡すと 8 条件の計数を表で示す。
"""
import amount
from amount import QUICK
from collections import defaultdict
from concurrent.futures import ProcessPoolExecutor, ThreadPoolExecutor
import os
from pathlib import Path
import random
import re
import subprocess
import sys
import tempfile

HERE = Path(__file__).resolve().parent
sys.path[:0] = [str(HERE), str(HERE.parent / "design")]
import adapter  # noqa: E402
import check_impact  # noqa: E402
from check_collections import Read  # noqa: E402
from check_conformance import compare  # noqa: E402

CC = [os.environ.get("CC", "clang"), "-std=c23", "-Wall", "-Wextra", "-Werror"]
SAFE = ["-O0"] if QUICK else ["-O1", "-fsanitize=address,undefined", "-fno-sanitize-recover=all"]
ROW, SUMS, SEARCH = "update by row", "sums by key", "search for each target"
INPUTS, RANDOM, EACH = (40, 120, 12) if not QUICK else (8, 24, 3)

# 命中処理の書き方を変えたもの。関数の本体、選ぶ手順、更新での写像の複製の回数、答え。
# 答えは (hp, 弾の列 [(相手, 威力)], n) から返す値で、World は HP の辞書で書く。
W = "World"
HEAD = "w: World, hits: Set[Bullet], target: hits → w.alive, power: hits → ℕ, n: ℕ"
SUM = "∑(b ∈ hits | target[b] = p) power[b]"


def hp(new, kind="max(0, w.hp[p] − {})"):
    return "w with { hp[p ∈ { target[b] | b ∈ hits }] ≔ " + kind.format(new) + " }"


def steps(returns, states, start, end, new, more=""):
    """w から始めて、new を三度くり返す再帰。v は前の段の結果。"""
    return (f"{{\n    fn go(i: ℕ, v: {{ x ∈ World | x.players = w.players }}{states}): {returns}\n    {{\n        if i ∉ indices([1, 2, 3]) then {end}\n"
            f"        else\n            let x: World ≔ {new.replace('w with', 'v with')}\n            go(i + 1, x{more})\n    }}\n    go(0, {start})\n}}")


def each(f):
    """相手ごとの威力の合計を f に渡す。"""
    def answer(h, hits, n):
        sums = defaultdict(int)
        for q, x in hits:
            sums[q] += x
        return {p: f(v, sums[p], n) if p in sums else v for p, v in h.items()}
    return answer


def floor(h, s, n):
    return max(0, h - s)


def others(h, hits, n):
    return {p: max(0, v - sum(x for q, x in hits if q != p)) if any(q == p for q, _ in hits) else v for p, v in h.items()}


def strong(h, hits, n):
    return each(floor)(h, [(q, x) for q, x in hits if x > n], n)


def capped(h, hits, n):
    return each(floor)(h, [(q, 1 if x > n else x) for q, x in hits], n)


def own_hp(h, hits, n):
    return each(floor)(h, [(q, h[q]) for q, _ in hits], n)


def turns(h, hits, n):
    total = 0
    for _ in range(n):
        h = each(lambda v, s, n: v + s)(h, hits, n)
        total += sum(h.values())
    return h, total


def repeated(h, hits, n, times):
    for _ in range(times):
        h = each(floor)(h, hits, n)
    return h


def totalled(h, hits, n, times):
    total = 0
    for _ in range(times):
        h = each(floor)(h, hits, n)
        total += sum(h.values())
    return h, total


TURNS = f"""fn turns(seen: Seq[World], w: World, hits: Set[Bullet], target: hits → w.players, power: hits → ℕ, n: ℕ): (World, ℤ)
    failed ⇔ false
{{
    if n = 0 then (w, ∑(i ∈ indices(seen)) ∑(p ∈ seen[i].players) seen[i].hp[p])
    else
        let v: World ≔ {hp(SUM, "w.hp[p] + {}")}
        turns(seen ++ [v], v, hits, target, power, n − 1)
}}
"""
# 列を順に読み、途中で終わることがある計算。終わった段の状態と、読み終えたときの状態で、違う式を返す。
STAIRS = """fn stairs(x: ℕ, n: ℕ): ℕ
    failed ⇔ false
{
    fn go(i: ℕ, s: ℕ, t: ℕ): ℕ
    {
        if i ∉ indices([1, 0, 2, 3]) then s + t
        else if [1, 0, 2, 3][i] > x then s × 10 + t
        else if [1, 0, 2, 3][i] = n then i
        else go(i + 1, s + i, t + n)
    }
    go(0, 0, n)
}
fn within(x: ℕ, n: ℕ): Bool
    failed ⇔ false
{
    fn go(i: ℕ): Bool
    {
        if i ∉ indices([1, 0, 2]) then false
        else if [1, 0, 2][i] + n = x then true
        else go(i + 1)
    }
    go(0)
}
"""


def stairs(x, n):
    s, t = 0, n
    for i, e in enumerate([1, 0, 2, 3]):
        if e > x:
            return s * 10 + t
        if e == n:
            return i
        s, t = s + i, t + n
    return s + t


CASES = {
    "plain": (W, hp(SUM), ROW, 0, each(floor)),
    "swapped": (W, hp(SUM.replace("target[b] = p", "p = target[b]")), ROW, 0, each(floor)),
    "weaker": (W, hp(SUM.replace("power[b]", "max(0, power[b] − 1)")), ROW, 0,
               lambda h, hits, n: each(floor)(h, [(q, max(0, x - 1)) for q, x in hits], n)),
    "beyond": (W, hp(SUM.replace("power[b]", "max(0, power[b] − 18446744073709551616)")), ROW, 0,
               lambda h, hits, n: each(floor)(h, [(q, max(0, x - 2**64)) for q, x in hits], n)),
    "heal": (W, hp(SUM, "w.hp[p] + {}"), ROW, 0, each(lambda h, s, n: h + s)),
    "healFirst": (W, hp(SUM, "{} + w.hp[p]"), ROW, 0, each(lambda h, s, n: h + s)),
    "lesser": (W, hp(SUM, "(if w.hp[p] < {0} then 0 else w.hp[p] − {0})"), ROW, 0, each(floor)),
    "picked": (W, hp(SUM.replace("power[b]", "(if power[b] > n then 1 else power[b])")), ROW, 0, capped),
    "strong": (W, "w with { hp[p ∈ { target[b] | b ∈ hits ∧ power[b] > n }] ≔ max(0, w.hp[p] − "
                  "∑(b ∈ hits | target[b] = p ∧ power[b] > n) power[b]) }", ROW, 0, strong),
    "early": (W, hp(SUM.replace("power[b]", "stairs(power[b], n)")), ROW, 0, lambda h, hits, n: each(floor)(h, [(q, stairs(x, n)) for q, x in hits], n)),
    "earlySums": (W, hp(SUM.replace("power[b]", "stairs(power[b], n)"), "max(1, w.hp[p] − {})"), SUMS, 1,
                  lambda h, hits, n: each(lambda h, s, n: max(1, h - s))(h, [(q, stairs(x, n)) for q, x in hits], n)),
    "earlyTest": (W, "w with { hp[p ∈ { target[b] | b ∈ hits ∧ within(power[b], n) }] ≔ max(0, w.hp[p] − "
                     "∑(b ∈ hits | target[b] = p ∧ within(power[b], n)) power[b]) }", ROW, 0,
                  lambda h, hits, n: each(floor)(h, [(q, x) for q, x in hits if x - n in (0, 1, 2)], n)),
    # 根拠のない変形はしない。
    "others": (W, hp(SUM.replace("= p", "≠ p")), SEARCH, 1, others),
    "unequalRows": (W, hp(SUM.replace("= p", "= p ∧ power[b] > n")), SEARCH, 1, strong),
    "byTarget": (W, hp(SUM.replace("power[b]", "(power[b] × w.hp[p])")), SEARCH, 1, each(lambda h, s, n: max(0, h - s * h))),
    "twice": (W, hp(SUM, "max(0, w.hp[p] − {0} − {0})"), SUMS, 1, each(lambda h, s, n: max(0, h - 2 * s))),
    "double": (W, hp(SUM, "max(0, w.hp[p] − ({} + n))"), SUMS, 1, each(lambda h, s, n: max(0, h - s - n))),
    "fromZero": (W, hp(SUM, "max(0, n − {})"), SUMS, 1, each(lambda h, s, n: max(0, n - s))),
    "atLeastOne": (W, hp(SUM, "max(1, w.hp[p] − {})"), SUMS, 1, each(lambda h, s, n: max(1, h - s))),
    # 領域を使い回せるか。
    "both": (f"({W}, {W})", "{\n    let v: World ≔ " + hp(SUM) + "\n    (w, v)\n}", ROW, 1, lambda *a: (a[0], each(floor)(*a))),
    "kept": (f"({W}, ℕ)", "{\n    let was: w.players → ℕ ≔ w.hp\n    let v: World ≔ " + hp(SUM)
             + "\n    (v, ∑(p ∈ dom(was)) was[p])\n}", ROW, 1, lambda *a: (each(floor)(*a), sum(a[0].values()))),
    "counted": (f"({W}, ℕ)", "{\n    let was: ℕ ≔ ∑(p ∈ w.players) w.hp[p]\n    let v: World ≔ " + hp(SUM) + "\n    (v, was)\n}", ROW, 0,
                lambda *a: (each(floor)(*a), sum(a[0].values()))),
    "survivors": (f"({W}, ℕ)", "{\n    let v: World ≔ " + hp(SUM) + "\n    (v, ∑(p ∈ w.alive) 1)\n}", ROW, 1,
                  lambda *a: (each(floor)(*a), sum(v > 0 for v in a[0].values()))),
    "ownHp": (W, hp(SUM.replace("power[b]", "w.hp[target[b]]")), ROW, 1, own_hp),
    "maybe": (W, "if n > 1 then w else " + hp(SUM), ROW, 0, lambda h, hits, n: h if n > 1 else each(floor)(h, hits, n)),
    "passed": (W, "plain(w, hits, target, power, n)", None, 0, each(floor)),
    # some に相手がある弾だけ、some を読める。
    "partial": (W, "{\n    let some: ℤ ⇀ ℕ ≔ { x ↦ 1 | x ∈ {0, 1, 2} ∧ x > n }\n    " + hp(SUM.replace("= p)", "= p ∧ power[b] ∈ dom(some))").replace(
        "power[b]", "@").replace("@ ∈", "power[b] ∈").replace("@", "(∑(c ∈ {b} | power[c] ∈ dom(some)) some[power[b]])")).replace(
        "| b ∈ hits }", "| b ∈ hits ∧ power[b] ∈ dom(some) }") + "\n}", ROW, 0,
                lambda h, hits, n: each(floor)(h, [(q, 1) for q, x in hits if n < x <= 2], n)),
    # 反復の中でも同じ手順を選ぶ。一段の初めの状態は、前の段の外でも使えるので、段ごとに一度写す。
    "folded": (W, steps(W, "", "w", "v", hp(SUM, "max(0, v.hp[p] − {})")), ROW, 3, lambda h, hits, n: repeated(h, hits, n, 3)),
    "foldedTotal": (f"({W}, ℤ)", steps(f"({W}, ℤ)", ", t: ℤ", "w, 0", "(v, t)", hp(SUM, "max(0, v.hp[p] − {})"), ", t + ∑(p ∈ x.players) x.hp[p]"), ROW, 3,
                    lambda h, hits, n: totalled(h, hits, n, 3)),
    # 一段ごとの更新は、最初に一度だけ写した領域に書く。
    "foldedTwice": (W, steps(W, "", "w", "v", hp(SUM, "max(0, v.hp[p] − {0} − {0})")), SUMS, 1, lambda h, hits, n: repeated(h, [(q, 2 * x) for q, x in hits], n, 3)),
    # 二周目からは、前の周の結果を seen も持つ。
    "again": (f"({W}, ℤ)", "turns([], w, hits, target, power, n)", None, 3, lambda h, hits, n: turns(h, hits, n)),
    # 一度目の結果が w と領域を分け合わないことは、呼び出し側からは分からない。
    "passedTwice": (f"({W}, {W})", "(plain(w, hits, target, power, n), heal(w, hits, target, power, n))", None, 2,
                    lambda *a: (each(floor)(*a), each(lambda h, s, n: h + s)(*a))),
}
# 写像を二つ持つレコード。二つが同じ領域のことがあるのは、式で組み立てたときだけ。
PAIR = "w: World, hits: Set[Bullet], target: hits → w.players, power: hits → ℕ, n: ℕ".replace("World", "Pair")
PAIRS = {
    "pair": (PAIR, "(Pair, ℕ)", "{\n    let v: Pair ≔ " + hp(SUM) + "\n    (v, ∑(p ∈ w.players) w.mp[p])\n}"),
    "samePair": (HEAD, "(Pair, ℕ)", "{\n    let r: Pair ≔ Pair { players ≔ w.players, hp ≔ w.hp, mp ≔ w.hp }\n    pair(r, hits, target, power, n)\n}"),
}
TYPES = """entity Player
entity Bullet
record World {
    players: Set[Player]
    hp: players → ℕ
    alive ≔ { p ∈ players | hp[p] > 0 }
}
record Debt {
    players: Set[Player]
    hp: players → ℤ
    alive ≔ { p ∈ players | hp[p] > −9 }
}
record Pair {
    players: Set[Player]
    hp: players → ℕ
    mp: players → ℕ
}
"""
MAX = "fn max(a: ℤ, b: ℤ): ℤ\n    failed ⇔ false\n≔ if a ≥ b then a else b\n"


# 無作為な更新の式。書いた式と、弾 b、相手 p、HP の辞書 h、弾の列 hits、n から計算する関数の組

TESTS = [("power[b] > n", lambda b, h, hits, n: hits[b][1] > n), ("power[b] > 1", lambda b, h, hits, n: hits[b][1] > 1),
         ("w.hp[target[b]] > 3", lambda b, h, hits, n: h[hits[b][0]] > 3)]
AMOUNTS = [
    ("power[b]", lambda b, h, hits, n: hits[b][1]), ("power[b]", lambda b, h, hits, n: hits[b][1]), ("1", lambda b, h, hits, n: 1),
    ("(power[b] + n)", lambda b, h, hits, n: hits[b][1] + n), ("(power[b] − 2)", lambda b, h, hits, n: hits[b][1] - 2),
    ("max(0, power[b] − 2)", lambda b, h, hits, n: max(0, hits[b][1] - 2)), ("(power[b] × power[b])", lambda b, h, hits, n: hits[b][1] ** 2),
    ("(if power[b] > n then n else 1)", lambda b, h, hits, n: n if hits[b][1] > n else 1), ("w.hp[target[b]]", lambda b, h, hits, n: h[hits[b][0]]),
    ("(∑(c ∈ hits | target[c] = target[b]) power[c])", lambda b, h, hits, n: sum(x for q, x in hits if q == hits[b][0])),
]
STEPS = [
    ("max(0, w.hp[p] − {})", lambda v, s, n: max(0, v - s)), ("max(0, w.hp[p] − {})", lambda v, s, n: max(0, v - s)),
    ("max(0, w.hp[p] + {})", lambda v, s, n: max(0, v + s)), ("max(0, {} − w.hp[p])", lambda v, s, n: max(0, s - v)),
    ("max(0, w.hp[p] − (n + {}))", lambda v, s, n: max(0, v - s - n)), ("max(0, w.hp[p] − {} − n)", lambda v, s, n: max(0, v - s - n)), ("max(0, w.hp[p] − {0} + {0})", lambda v, s, n: max(0, v)),
    ("(if {0} ≥ w.hp[p] then 0 else w.hp[p] − {0})", lambda v, s, n: 0 if s >= v else v - s), ("max(0, {})", lambda v, s, n: max(0, s)),
]
FREE = [("w.hp[p] − {}", lambda v, s, n: v - s), ("w.hp[p] + {}", lambda v, s, n: v + s), ("{} + w.hp[p]", lambda v, s, n: v + s)]
ENDS = [("{ let v: K ≔ V; v }", lambda new, h: new)] * 3 + [
    ("{ let v: K ≔ V; (v, w) }", lambda new, h: (new, h)), ("{ let v: K ≔ V; (w, v) }", lambda new, h: (h, new)),
    ("{ let v: K ≔ V; (v, ∑(p ∈ w.players) w.hp[p]) }", lambda new, h: (new, sum(h.values()))),
    ("{ let v: K ≔ V; (v, ∑(p ∈ v.players) v.hp[p]) }", lambda new, h: (new, sum(new.values()))),
    ("{ let was: ℤ ≔ ∑(p ∈ w.players) w.hp[p]; let v: K ≔ V; (v, was) }", lambda new, h: (new, sum(h.values()))),
]


def guess(r):
    """型、結果の型、本体、答え"""
    kind, low = r.choice(("World", "World", "World", "Debt")), r.random() < .3
    first = r.choice([None, None, *TESTS])
    second = first if r.random() < .8 else r.choice([None, *TESTS])
    equal = r.random() < .9
    amount, value = r.choice(AMOUNTS)
    step, act = r.choice(STEPS + (FREE * 2 if kind == "Debt" else []))
    end, last = r.choice(ENDS)
    same = r.choice(("target[b] = p", "p = target[b]")) if equal else "target[b] ≠ p"
    tests = [same] + ([second[0]] if second else [])
    r.shuffle(tests)
    total = f"(∑(b ∈ hits | {' ∧ '.join(tests)}) {amount})"
    update = f"w with {{ hp[p ∈ {{ target[b] | b ∈ hits{' ∧ ' + first[0] if first else ''} }}] ≔ {step.format(total)} }}"
    body = end.replace("K", kind).replace("V", update).replace("{ let", "{\n    let").replace("; ", "\n    ").removesuffix(" }") + "\n}"

    def answer(h, hits, n):
        def holds(test, b):
            return test is None or test[1](b, h, hits, n)
        hit = {q for b, (q, _) in enumerate(hits) if holds(first, b)}
        new = {p: act(v, sum(value(b, h, hits, n) for b, (q, _) in enumerate(hits) if (q == p) == equal and holds(second, b)), n) if p in hit else v
               for p, v in h.items()}
        return last(new, h)
    tail = body.splitlines()[-2].strip()
    returns = kind if tail == "v" else f"({kind}, {kind})" if tail in ("(v, w)", "(w, v)") else f"({kind}, ℤ)"
    return kind, low, returns, body, answer


def guesses(compiler, folder):
    """無作為な関数のうち受理したものと、未対応の数。どれも必ず所属するので、拒否されれば誤り。"""
    seed = os.environ.get("SEED", "1")
    every = {f"guess{i}": guess(random.Random(f"{seed} guess {i}")) for i in range(RANDOM)}

    def one(name):
        return run(compiler, "check", write(folder, "one/" + name, package({name: every[name]}, {})))
    with ThreadPoolExecutor(6) as pool:
        found = dict(zip(every, pool.map(one, every)))
    problems = [f"{out}{err}\n{every[name][3]}" for name, (code, out, err) in found.items() if code not in (0, 3)]
    good = {name: x for name, x in every.items() if found[name][0] == 0}
    return good, RANDOM - len(good) - len(problems), problems


def package(more, cases):
    spec, body = [TYPES], [MAX]

    def add(name, params, returns, value):
        spec.append(f"fn {name}({params}): {returns}\n    failed ⇔ false\n")
        body.append(f"impl fn {name}({params}): {returns} " + (value if value.startswith("{") else "≔ " + value) + "\n")
    for name, (returns, value, *_) in cases.items():
        add(name, HEAD, returns, value)
    if cases:
        body.append(TURNS + STAIRS)
        for name, (params, returns, value) in PAIRS.items():
            add(name, params, returns, value)
        add("signed", HEAD.replace("power: hits → ℕ", "power: hits → ℤ"), W, hp(SUM))
        add("debt", HEAD.replace("World", "Debt"), "Debt", hp(SUM))
        add("debtSum", HEAD.replace("World", "Debt").replace("power: hits → ℕ", "power: hits → ℤ"), "Debt", hp(SUM, "w.hp[p] − {}"))
    for name, (kind, low, returns, body_, _) in more.items():
        params = HEAD.replace("World", kind)
        add(name, params.replace("power: hits → ℕ", "power: hits → ℤ") if low else params, returns, body_)
    return {"m.spec.wh": "".join(spec), "m.wh": "".join(body)}


EXPECTED = {name: (choice, copies, answer, "World", 0) for name, (_, _, choice, copies, answer) in CASES.items()} | {
    "signed": (SUMS, 1, each(floor), "World", -1),
    "pair": (ROW, 0, lambda *a: (each(floor)(*a), sum(a[0].values())), "Pair", 0),
    "samePair": (None, 1, lambda *a: (each(floor)(*a), sum(a[0].values())), "World", 0),
    "debt": (ROW, 0, each(floor), "Debt", 0),
    "debtSum": (ROW, 0, each(lambda h, s, n: h - s), "Debt", -1),
}


def run(*command, **options):
    done = amount.run([str(x) for x in command], capture_output=True, **options)
    return done.returncode, done.stdout.decode(), done.stderr.decode()


def build(compiler, folder, name, package_, way, flags):
    source, program = Path(folder, name + ".c"), Path(folder, name)
    code, out, err = run(compiler, "emit", *way, package_)
    if code:
        sys.exit(f"emit {name}: {out}{err}")
    source.write_text(out)
    subprocess.run([*CC, *flags, "-o", program, source], check=True)
    return program, out


def write(folder, name, files):
    base = Path(folder, name)
    for path, text in files.items():
        (base / path).parent.mkdir(parents=True, exist_ok=True)
        (base / path).write_text(text)
    return base


def spelled(h, hits, kind="World"):
    """個体は #番号。行き先と威力は、弾を逆の順に並べた写像で渡す。"""
    pairs, values = list(enumerate(hits)), "{" + ", ".join(f"#{p} ↦ {v}" for p, v in h.items()) + "}"
    return [f"{kind} {{ players ≔ {{{', '.join(f'#{p}' for p in h)}}}, hp ≔ {values}{', mp ≔ ' + values if kind == 'Pair' else ''} }}",
            "{" + ", ".join(f"#{b}" for b, _ in pairs) + "}", "{" + ", ".join(f"#{b} ↦ #{p}" for b, (p, _) in pairs) + "}",
            "{" + ", ".join(f"#{b} ↦ {x}" for b, (_, x) in reversed(pairs)) + "}"]


# 命中処理

def impact_calls(compiler, folder):
    """最適化の有無と Clang の設定ごとに、check_impact.py の全呼び出し"""
    requests, expected = check_impact.suite()
    direct = Path(folder, "direct")
    direct.write_text(f'#!/bin/sh\nif [ "$1" = emit ]; then shift; exec "{compiler}" emit --direct "$@"; fi\nexec "{compiler}" "$@"\n')
    direct.chmod(0o755)
    jobs = [(way, flags, key) for way in (compiler, direct) for flags in ([SAFE] if QUICK else (["-O0"], ["-O2"], SAFE)) for key in requests]
    with ThreadPoolExecutor(6) as pool:
        got = list(pool.map(lambda job: adapter.observe(str(job[0]), job[1], requests[job[2]]), jobs))
    problems = []
    for i in range(0, len(jobs), len(requests)):
        observed = {jobs[i + k][2]: got[i + k] for k in range(len(requests))}
        problems += [f"{jobs[i][0].name} {jobs[i][1]}: {e}" for e in compare(expected, observed)]
    # 名前を変えても同じ手順を選び、威力が負になり得れば変える。
    for key, choice in ("original", ROW), ("renamed", ROW), ("signed", SUMS):
        _, notes, _ = run(compiler, "explain", write(folder, "impact/" + key, requests[key]["files"]))
        found = re.findall(r"^plan .*?: ([a-z ]+): .* — chosen$", notes, re.M)
        if found != [choice]:
            problems.append(f"{key}: chooses {found}, and should choose {choice}")
    return problems, sum(len(requests[key]["calls"]) for _, _, key in jobs)


def counts(text):
    """段階と仕事の種類ごとの、回数と大きさの和"""
    out = defaultdict(dict)
    for line in text.splitlines():
        phase, what, times, size = line.split("\t")
        out[phase][what] = int(times), int(size)
    return out


def conditions(compiler, folder):
    problems, table = [], []
    package_ = HERE.parent / "design/fixtures/impact"
    program, _ = build(compiler, folder, "counted", package_, [], ["-O2", "-DWH_COUNT"])

    def one(x):
        size, spread, name = x
        h = {p: 100 for p in range(size)}
        hits = [(i % size if spread else 0, 1 + i % 7) for i in range(4 * size)]
        code, out, err = run(program, "scene." + name, *spelled(h, hits))
        new = each(floor)(h, hits, 0)
        return x, code, out, counts(err), h, new
    todo = [(size, spread, name) for size in (64, 4096) for spread in (True, False) for name in ("advance", "replay")]
    with ThreadPoolExecutor(4) as pool:
        for (size, spread, name), code, out, seen, h, new in pool.map(one, todo):
            label = f"{name}, {size} players, {'spread' if spread else 'one target'}"
            worlds = [{int(p): int(v) for p, v in re.findall(r"#(\d+) ↦ (\d+)", part)} for part in re.findall(r"hp ≔ \{([^{}]*)\}", out)]
            alive = [{int(p) for p in re.findall(r"#(\d+)", part)} for part in re.findall(r"alive ≔ \{([^{}]*)\}", out)]
            want = [new] if name == "advance" else [h, new]
            if code or worlds != want or alive != [{p for p, v in w.items() if v > 0} for w in want]:
                problems.append(f"{label}: a wrong result, exit {code}")
                continue
            update = seen["update"]
            loops = {k: v for k, v in update.items() if k.startswith("loop ")}
            copies = update.get("copy", (0, 0))
            expected = (0, 0) if name == "advance" else (1, size)
            rows = {k: v for k, v in loops.items() if k.endswith(" rows")}
            skips = {k: v for k, v in update.items() if k.startswith("skip ")}
            if list(rows.values()) != [(1, 4 * size)]:
                problems.append(f"{label}: the update has these loops over the bullets: {rows}")
            # 定義域の照合が HP の下限も求めるので、非負の検査と生存者の絞り込みは人を調べない。
            if any(v != (1, size) for k, v in loops.items() if k not in rows) or len(loops) != 3 or sorted(skips.values()) != [(1, size)] * 2:
                problems.append(f"{label}: the update looks at the players again: {loops}, {skips}")
            if update.get("cover") != (1, size):
                problems.append(f"{label}: the domain is compared so often: {update.get('cover')}")
            # 威力は逆の順に渡す。読み取りの間に作った索引に、最後の 1 件だけを加える。
            if "keys" in update or update.get("index", (0, 0)) != (1, 1):
                problems.append(f"{label}: the update makes an index or a set of keys: {dict(update)}")
            if copies[0] != expected[0] or expected[1] and copies[1] % expected[1]:
                problems.append(f"{label}: copies of the map: {copies}")
            if name == "advance" and "allocate" in update:
                problems.append(f"{label}: the update allocates {update['allocate']}")
            table.append((label, {phase: seen[phase] for phase in ("read", "update", "output")}))
    return problems, table


# 書き方を変えたもの

def sample(r, kind, low):
    size = r.choice((1, 2, 3, 12))
    small = [0, 1, 3, 10] + ([-5, -1] if kind == "Debt" else [])
    h = {p: r.choice(small + [2**63 - 1, 2**64 + 5]) for p in range(size)}
    alive = [p for p, v in h.items() if v > (-9 if kind == "Debt" else 0)]
    powers = [0, 1, 2, 3, 7, 2**63 - 1, 2**64, 2**64 + 1] + ([-1, -7, -2**63] if low else [])
    hits = [(r.choice(alive), r.choice(powers)) for _ in range(r.choice((0, 1, 2, 5, 20)))] if alive else []
    return h, hits, r.randint(0, 3)


def seen_value(v):
    if isinstance(v, tuple):
        return tuple(map(seen_value, v))
    return {int(k.removeprefix("#")): x for _, k, x in v["hp"]} if isinstance(v, dict) else v


def variants(compiler, folder):
    more, unsupported, problems = guesses(compiler, folder)
    package_ = write(folder, "variants", package(more, CASES))
    code, notes, err = run(compiler, "explain", package_)
    if code:
        return [f"explain: {notes}{err}"], 0
    choices, marks = defaultdict(set), set()
    for line in notes.splitlines():
        layer, _, _, name, *_ = line.split(" ")
        if layer == "plan" and line.endswith(" — chosen"):
            choices[name.removeprefix("m.").removesuffix(":")].add(line.split(": ")[1])
        marks |= set(re.findall(r'"(plan f\w+\.v\d+)" in the C', line))
    with ThreadPoolExecutor(3) as pool:
        jobs = [("optimized", [], SAFE), ("plain", ["--direct"], SAFE), ("work", [], ["-O0" if QUICK else "-O1", "-DWH_COUNT"])]
        built = list(pool.map(lambda x: build(compiler, folder, "v-" + x[0], package_, x[1], x[2]), jobs))
    text = built[0][1]
    problems += [f"explain names {m}, which is not in the C" for m in marks if f"// {m}\n" not in text]
    problems += [f"the C has {m}, which explain does not name" for m in set(re.findall(r"// (plan \S+)\n", text)) - marks]
    for name, (choice, *_) in EXPECTED.items():
        if choices[name] != ({choice} if choice and choice != SEARCH else set()) | ({SEARCH} & choices[name] if choice == SEARCH else set()):
            problems.append(f"{name}: chooses {choices[name]}, and should choose {choice}")
    seed = int(os.environ.get("SEED", "1"))
    jobs = []
    for name, (_, copies, answer, kind, low) in EXPECTED.items():
        r = random.Random(f"{seed} {name}")
        jobs += [(name, copies, answer, kind, *sample(r, kind, low)) for _ in range(INPUTS)]

    for name, (kind, low, _, _, answer) in more.items():
        r = random.Random(f"{seed} {name}")
        jobs += [(name, None, answer, kind, *sample(r, kind, low)) for _ in range(EACH)]

    def one(job):
        name, copies, answer, kind, h, hits, n = job
        args = [*spelled(h, hits, kind), str(n)]
        want, found = answer(h, hits, n), []
        for program, _ in built:
            code, out, err = run(program, "m." + name, *args)
            got = seen_value(Read(out.removeprefix("ret ").rstrip("\n")).value()) if code == 0 and out.startswith("ret ") else f"exit {code}: {out}{err[:500]}"
            if got != want:
                found.append(f"{program.name} {name}({' | '.join(args)}) is {got}, and should be {want}")
            elif program.name == "v-work" and (done := counts(err)["update"].get("copy", (0, 0))[0]) > (copies if copies is not None else 1):
                found.append(f"{name}({' | '.join(args)}) copies {done} times, and should {copies}")
        return found, counts(err)["update"].get("copy", (0, 0))[0]
    most = defaultdict(int)
    with ThreadPoolExecutor(6) as pool:
        for job, (found, done) in zip(jobs, pool.map(one, jobs)):
            problems += found
            most[job[0]] = max(most[job[0]], done)
    problems += [f"{name}: copies at most {most[name]} times, and {x[1]} was expected" for name, x in EXPECTED.items() if most[name] != x[1]]
    chosen = [x for name, some in choices.items() if name.startswith("guess") for x in some]
    print(f"random updates: {', '.join(f'{x} {chosen.count(x)}' for x in (ROW, SUMS, SEARCH))}, no choice {len(more) - len(chosen)}, unsupported {unsupported}")
    return problems, len(jobs) * len(built)


# 値の下限、キーの並びの一致、まとめて調べる道を使う走査。引数は集合 s、その上の写像 a と数 n。
SCANS = {
    "few": ("Set[ℤ]", "{ p ∈ s | a[p] < 5 }", lambda s, a, n: {p for p in s if a[p] < 5}),
    "most": ("Set[ℤ]", "{ p ∈ s | a[p] > 0 }", lambda s, a, n: {p for p in s if a[p] > 0}),
    "least": ("Set[ℤ]", "{ p ∈ s | a[p] ≥ 3 }", lambda s, a, n: {p for p in s if a[p] >= 3}),
    "within": ("Set[ℤ]", "{ p ∈ s | a[p] > 0 ∧ a[p] ≠ n }", lambda s, a, n: {p for p in s if a[p] > 0 and a[p] != n}),
    "all": ("Bool", "∀p ∈ dom(a). a[p] ≥ 3", lambda s, a, n: all(v >= 3 for v in a.values())),
    # 絞り込んだ集合は、s と違う場所から始まる。
    "again": ("Set[ℤ]", "{\n    let t: Set[ℤ] ≔ { p ∈ s | p > n }\n    { p ∈ t | a[p] > 0 }\n}", lambda s, a, n: {p for p in s if p > n and a[p] > 0}),
}


ENTRIES = "plain", "heal", "both", "healFirst"


def scan_sample(r):
    size, first = r.choice((0, 1, 3, 64, 65, 130, 200)), r.choice((0, 0, -7))
    s = [first + i for i in range(size)]
    values = r.choice(([1, 2, 3, 9], [3, 4, 9], [0, 1, 7], [5, 2**70], [1, 2**70], [6, 8], [7, 2**63 - 1, 2**64], [4]))
    a = {p: r.choice(values) for p in s}
    if s and r.random() < .4:
        a[r.choice(s)] = r.choice((0, 2, 2**70))
    order = list(s)
    if r.random() < .3:
        r.shuffle(order)
    return s, {p: a[p] for p in order}, r.choice((-3, 1, 4))


def scans(compiler, folder):
    """走査の答えと、命中処理が断るはずの引数。最適化の有無で比べる。"""
    problems, head = [], "s: Set[ℤ], a: s → ℕ, n: ℤ"
    spec = "".join(f"fn {name}({head}): {ty}\n    failed ⇔ false\n" for name, (ty, _, _) in SCANS.items())
    body = "".join(f"impl fn {name}({head}): {ty} " + (x if x.startswith("{\n") else "≔ " + x) + "\n" for name, (ty, x, _) in SCANS.items())
    lines = write(folder, "scans", {"m.spec.wh": spec, "m.wh": body})
    # n がなければ、型に属するかの検査は更新のループに入る。
    head = HEAD.removesuffix(", n: ℕ")
    hits = write(folder, "entries", {
        "m.spec.wh": TYPES + "".join(f"fn {k}({head}): {CASES[k][0]}\n    failed ⇔ false\n" for k in ENTRIES),
        "m.wh": MAX + "".join(f"impl fn {k}({head}): {CASES[k][0]} " + (x if (x := CASES[k][1]).startswith("{") else "≔ " + x) + "\n" for k in ENTRIES)})
    with ThreadPoolExecutor(4) as pool:
        ways = [(x, package_, way) for x, package_ in (("s", lines), ("e", hits)) for way in ([], ["--direct"])]
        built = [x[0] for x in pool.map(lambda x: build(compiler, folder, f"{x[0]}{len(x[2])}", x[1], x[2], SAFE), ways)]
    r, jobs = random.Random(os.environ.get("SEED", "1") + " scans"), []
    for name, (ty, _, answer) in SCANS.items():
        for _ in range(INPUTS):
            s, a, n = scan_sample(r)
            args = ["{" + ", ".join(map(str, s)) + "}", "{" + ", ".join(f"{p} ↦ {v}" for p, v in a.items()) + "}", str(n)]
            want = answer(s, a, n)
            jobs += [(program, "m." + name, args, want) for program in built[:2]]
    for name in ENTRIES:
        for _ in range(INPUTS):
            h = {p: r.choice((1, 5, 100, 2**70)) for p in range(r.choice((1, 4, 70)))}
            shots = [[r.choice(list(h)), r.choice((0, 1, 7, 2**64))] for _ in range(r.choice((1, 6, 200)))]
            wrong, k = r.randrange(8), r.randrange(len(shots))
            if wrong == 0:
                shots[k][1] = r.choice((-1, -2**63, -2**70))
            elif wrong == 1:
                shots[k][0] = len(h) + 3
            elif wrong == 2:
                h[shots[k][0]] = 0
            elif wrong == 3:
                h[r.choice(list(h))] = -1
            args = spelled(h, shots)
            if r.random() < .5:
                args[3] = "{" + ", ".join(args[3][1:-1].split(", ")[::-1]) + "}"
            if wrong == 4:
                args[3] = re.sub(rf"#{k} ↦ -?\d+", f"#{k + len(shots)} ↦ 1", args[3])
            elif wrong == 5:
                args[0] = args[0].replace("hp ≔ {#0 ↦", f"hp ≔ {{#{len(h)} ↦", 1)
            want = None if wrong < 6 else CASES[name][4](h, [tuple(x) for x in shots], 0)
            jobs += [(program, "m." + name, args, want) for program in built[2:]]

    def one(job):
        program, name, args, want = job
        code, out, err = run(program, name, *args)
        if want is None:
            ok = code == 4 and not out
        elif isinstance(want, bool):
            ok = code == 0 and out == f"ret {str(want).lower()}\n"
        elif name.removeprefix("m.") in ENTRIES:
            ok = code == 0 and seen_value(Read(out.removeprefix("ret ").rstrip("\n")).value()) == want
        else:
            found = re.findall(r"-?\d+", out)
            ok = code == 0 and len(found) == len(want) and set(map(int, found)) == want
        return None if ok else f"{program.name} {name}({' | '.join(args)[:600]}): exit {code}: {out[:300]}{err[:500]}, and should be {want}"
    with ThreadPoolExecutor(4) as pool:
        problems += filter(None, pool.map(one, jobs))
    return problems, len(jobs)


def main():
    if len(sys.argv) != 2:
        sys.exit(__doc__)
    compiler = Path(sys.argv[1]).resolve()
    with tempfile.TemporaryDirectory(prefix="wheel1-") as folder:
        # 答えの計算はどれも Python なので、スレッドでは同時に進まない。
        with ProcessPoolExecutor(4) as pool:
            jobs = [pool.submit(f, compiler, folder) for f in (impact_calls, conditions, variants, scans)]
            (wrong, calls), (more, table), (rest, runs), (last, looked) = [job.result() for job in jobs]
    if os.environ.get("COUNTS"):
        for label, phases in table:
            print(label)
            for phase, seen in phases.items():
                print(f"  {phase}: " + "; ".join(f"{k} {t}×, {n}" for k, (t, n) in seen.items()))
    problems = wrong + more + rest + last
    for p in problems[:int(os.environ.get("SHOW", "10"))]:
        print("---", p, sep="\n")
    if problems:
        sys.exit(f"{len(problems)} problems")
    print(f"wheel1 optimization: {calls} impact calls, {len(table)} counted conditions, {len(EXPECTED)} variants and random updates in {runs} runs, {looked} scans and refusals")


if __name__ == "__main__":
    main()
