"""ケースで決まる値についての命題を無作為に作り、総当たりの真偽と、証明の受理を比べる。

    python3 -B wheel/wheel1/check_matches.py <wheel1 の実行ファイル> [種 [件数]]

- 偽の命題を受理したら誤り。
- 真の命題を示せないことは誤りにせず、件数だけを示す。
"""
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import random
import subprocess
import sys
from tempfile import TemporaryDirectory

import amount

HELPERS = """type End ≔ Open | At(ℤ)
fn above(a: End, n: ℤ): Bool
≔ match a {
    Open ↦ true
    At(m) ↦ m ≤ n
}
fn first(a: End, b: End): End
≔ match a {
    At(_) ↦ a
    _ ↦ b
}
fn plus(a: End): End
≔ match a {
    At(m) ↦ At(m + 1)
    _ ↦ Open
}
fn low(a: End, b: End): End
≔ match (a, b) {
    (At(m), At(n)) ↦ At(if m ≤ n then m else n)
    _ ↦ Open
}
fn size(a: End, x: ℤ): ℤ
≔ match a {
    At(m) ↦ m
    Open ↦ x
}
"""
ENDS = (None, -1, 0, 1, 2)
NUMBERS = (-1, 0, 1, 2)


def end(r, depth):
    """End の式と、(a, b, n, x) からの値"""
    k = r.randrange(5 if depth else 2)
    if k < 2:
        return "ab"[k], lambda v: v[k]
    s, f = end(r, depth - 1)
    if k == 2:
        return f"plus({s})", lambda v: None if f(v) is None else f(v) + 1
    t, g = end(r, depth - 1)
    if k == 3:
        return f"first({s}, {t})", lambda v: g(v) if f(v) is None else f(v)
    return f"low({s}, {t})", lambda v: None if f(v) is None or g(v) is None else min(f(v), g(v))


def number(r):
    k = r.randrange(4)
    if k < 2:
        return "nx"[k], lambda v: v[2 + k]
    s, f = end(r, 1)
    return f"size({s}, x)", lambda v: v[3] if f(v) is None else f(v)


def claim(r, depth):
    k = r.randrange(8 if depth else 4)
    if k < 3:
        (s, f), (t, g) = end(r, 1), number(r)
        return f"above({s}, {t})", lambda v: f(v) is None or f(v) <= g(v)
    if k == 3:
        (s, f), (t, g) = number(r), number(r)
        return f"{s} ≤ {t}", lambda v: f(v) <= g(v)
    if k == 4:
        s, f = claim(r, depth - 1)
        return f"¬({s})", lambda v: not f(v)
    (s, f), (t, g) = claim(r, depth - 1), claim(r, depth - 1)
    word = {5: "∧", 6: "∨", 7: "⇒"}[k]
    return f"({s}) {word} ({t})", {5: lambda v: f(v) and g(v), 6: lambda v: f(v) or g(v), 7: lambda v: not f(v) or g(v)}[k]


STEPS = [
    "{ auto }",
    "{\n    match a {\n        Open ↦ assert true\n        At(_) ↦ assert true\n    }\n}",
    "{\n    match a {\n        Open ↦ match b {\n            Open ↦ assert true\n            At(_) ↦ assert true\n        }\n        At(_) ↦ match b {\n            Open ↦ assert true\n            At(_) ↦ assert true\n        }\n    }\n}",
]
INPUTS = [(a, b, n, x) for a in ENDS for b in ENDS for n in NUMBERS for x in NUMBERS]


def claims(r, n):
    """前提、結論、手順、真か。前提を満たす入力がないものは除く。偽の命題を半分にする。"""
    count = {True: 0, False: 0}
    while min(count.values()) < n // 2:
        given = [claim(r, 1) for _ in range(r.randrange(1, 4))]
        goal = r.choice(given)[0:2] if r.random() < 0.1 else claim(r, 2)
        met = [v for v in INPUTS if all(f(v) for _, f in given)]
        true = all(goal[1](v) for v in met)
        if met and count[true] < n // 2:
            count[true] += 1
            yield [s for s, _ in given], goal[0], r.choice(STEPS), true


def main():
    seed, n = int((sys.argv[2:] or ["1"])[0]), int((sys.argv[3:] or [0])[0]) or amount.many(6000)
    jobs = list(enumerate(claims(random.Random(seed), n)))

    with TemporaryDirectory() as root:
        def tried(job):
            i, (given, goal, steps, true) = job
            folder = Path(root, str(i))
            folder.mkdir()
            (folder / "m.spec.wh").write_text("")
            text = "proof p(a: End, b: End, n: ℤ, x: ℤ)\n" + "".join(f"    pre {s}\n" for s in given) + f"    post {goal}\n{steps}\n"
            (folder / "m.wh").write_text(HELPERS + text)
            done = amount.run([sys.argv[1], "check", folder], capture_output=True, text=True)
            kind = "示した" if done.returncode == 0 else done.stderr.strip().split(": ", 1)[-1].split(":")[0]
            return true, kind, text

        with ThreadPoolExecutor(amount.CORES) as pool:
            found = list(pool.map(tried, jobs))
    wrong = [x for x in found if (x[1] == "示した" and not x[0]) or (x[1] == "contract" and x[0]) or x[1] not in ("示した", "contract", "unproven")]
    for true, kind, text in wrong[:5]:
        print(f"{'真' if true else '偽'} {kind}\n{text}")
    print(f"matches: {len(found)} 例（真 {sum(x[0] for x in found)}、示した {sum(x[1] == '示した' for x in found)}）、違い {len(wrong)}")
    sys.exit(1 if wrong else 0)


if __name__ == "__main__":
    main()
