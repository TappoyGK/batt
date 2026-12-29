"""関数の入力の列挙を、手で決めた答え、値の集合、random_programs.py の解釈器と比べる。

    python3 -B wheel/wheel1/check_search.py <wheel1 の実行ファイル>

- 適合例の damage と、その変更: 件数と反例。最適化の有無で同じこと。
- 列挙: 型ごとに番号から作った値を並べ、同じ値が二度出ないこと、有限の型はすべての値が、
  無限の型は小さい値のすべてが出ること。
- 無作為なプログラム: 反例は解釈器でも違反で、番号順に試し終えた入力は違反しないこと。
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
PROGRAMS = many(600)
DUEL = {name: (GAME / name).read_text() for name in ("port.spec.wh", "duel.spec.wh", "duel.wh")}


def write(folder, files):
    Path(folder).mkdir(exist_ok=True)
    for name, text in files.items():
        Path(folder, name).write_text(text)
    return folder


def made(compiler, folder, target, direct=False):
    done = amount.run([compiler, "search", *(["--direct"] if direct else []), target, folder], capture_output=True, text=True)
    return done.returncode, done.stdout if done.returncode == 0 else done.stderr


def build(base, source, name="p"):
    Path(base, f"{name}.c").write_text(source)
    subprocess.run(["clang", *FLAGS, "-o", Path(base, name), Path(base, f"{name}.c")], check=True)
    return Path(base, name)


def ran(program, *args):
    done = subprocess.run([program, *map(str, args)], capture_output=True, text=True, timeout=60)
    return done.stdout.splitlines()


def altered(files, name, old, new):
    assert files[name].count(old) == 1, (name, old)
    return {**files, name: files[name].replace(old, new)}


# 名前、ファイル、対象、最初の番号と件数と候補の数、答えの行の先頭
WEAK = altered(DUEL, "duel.wh", "if defense = port.C then 3 else 0", "if defense = port.C then 2 else 0")
OWN = {"m.spec.wh": "fn open(n: ℤ): ℤ\n    failed ⇔ false\n",
       "m.wh": "impl fn open(n: ℤ): ℤ ≔ n\nfn hidden(n: ℤ): ℤ\n    failed ⇔ false\n    post result < 5\n{ open(n) }\n"
               "fn used(n: ℤ): ℤ\n    failed ⇔ false\n{ if n = 3 then hidden(7) else n }\n"
               "type Two ≔ { n ∈ ℕ | n < 2 }\nfn small(n: Two, b: Bool): Two\n    failed ⇔ false\n{ n }\n"}
GIVEN = [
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
        shown = head + "[[maybe_unused]] static void use(void) { wh_trying = wh_try(0); wh_report(\"\"); wh_number(\"\"); }\n" \
            f"int main(void) {{ for (uint64_t n = 0; n < {count}; n++) {{ wh_show(n); printf(\"end\\n\"); }} }}\n"
        text = subprocess.run([build(base, shown)], capture_output=True, text=True, check=True).stdout
    rows = ["|".join(line.split(" ", 2)[2] for line in row.splitlines()) for row in text.split("end\n")[:-1]]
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
            strict = altered(DUEL, "duel.spec.wh", "port.A ↦ if defense = port.C then 2 else 8", "port.A ↦ if defense = port.C then 2 else 7")
            run(strict, "duel.damage", 100, "counterexample new")
            run(DUEL, "duel.damage", 100, "exhaustive new 16 reused 0")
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
    items = [("resumed", (compiler, x)) for x in ("kept", "fixed", "strict", "endless", None, {"next": 12}, {"key": ""}, {"checked": -1, "next": -1}, {"next": "x"})]
    items += [("by_hand", (compiler, x, d)) for x in GIVEN for d in (False, True)]
    items += [("enumerated", (compiler, x)) for x in ENUMERATED]
    items += [("interpreted", (compiler, i)) for i in range(seed * 100000, seed * 100000 + PROGRAMS)]
    with ProcessPoolExecutor(CORES) as pool:
        results = list(pool.map(call, items))
    problems = [p for _, p in results if p]
    for p in problems[:12]:
        print(p)
    print(dict(Counter(way for way, _ in results)))
    sys.exit(f"{len(problems)} problems" if problems else 0)


if __name__ == "__main__":
    main()
