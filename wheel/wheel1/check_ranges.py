"""範囲を付けた整数を、Python の整数で計算した答えと比べる。

    python3 -B wheel/wheel1/check_ranges.py <wheel1 の実行ファイル>

- 境目: 範囲ごとに、C の型の幅、両端の値の往復、一つ外の値での停止。列、位置からの写像、レコード、操作の結果。
- 演算: 無作為な範囲と式。どの答えも、最適化の有無で変わらず、Python の答えと同じ。
  64 ビットに収まらない範囲も混ぜ、検査を省いた演算が収まるものだけであることを、サニタイザでも確かめる。
- 推論: 積の範囲から結果の型への所属を示せること、一つでも狭い型には示せないこと。

環境変数 SEED で無作為な例を変える。
"""
from amount import ways
from concurrent.futures import ThreadPoolExecutor
import os
from pathlib import Path
import random
import sys
import tempfile

from check_effects import CC, HERE, SAFE, asked, need, write

WAYS = ways([([], ["-O2"]), (["--direct"], ["-O0"]), ([], SAFE)])
LEAST, MOST = -9223090561878065152, 2**63 - 1
WIDTHS = [
    ("uint8", 0, 2**8 - 1), ("uint16", 0, 2**16 - 1), ("uint32", 0, 2**32 - 1), ("int8", -2**7, 2**7 - 1),
    ("int16", -2**15, 2**15 - 1), ("int32", -2**31, 2**31 - 1), ("int64", LEAST, MOST),
]


def width(low, high):
    return next((name for name, a, b in WIDTHS if a <= low and high <= b), None)


def number(n):
    return str(n) if n >= 0 else f"−{-n}"


def literal(n):
    return f"({n + 1}LL - 1)" if n < 0 else f"{n}LL"


def spelled(name):
    return {"u": "UInt", "i": "Int"}[name[0]] + name.lstrip("uint")


def subset(name, low, high, pick):
    low_text = pick.choice([f"{number(low)} ≤ n", f"n ≥ {number(low)}", f"{number(low - 1)} < n"])
    high_text = pick.choice([f"n ≤ {number(high)}", f"{number(high)} ≥ n", f"n < {number(high + 1)}"])
    parts = [low_text, high_text]
    pick.shuffle(parts)
    return f"type {name} ≔ {{ n ∈ ℤ | {parts[0]} ∧ {parts[1]} }}\n"


def built(wheel, folder, out, options, flags, main):
    (out / "include").mkdir(parents=True)
    for file in [*folder.glob("*.effect.wh"), *folder.glob("*.platform.wh"), *folder.glob("*.spec.wh")]:
        code, text, error = asked(wheel, "header", file.name, folder)
        need(code == 0, f"no header of {file}", error)
        (out / "include" / file.with_suffix(".h").name).write_text(text)
    code, text, error = asked(wheel, "app", *options, folder)
    need(code == 0, f"no program of {folder}", error)
    (out / "app.c").write_text(text)
    (out / "main.c").write_text(main)
    done = asked(*CC, *flags, "-I", out / "include", "-I", HERE / "include", "-o", out / "app", out / "app.c", out / "main.c", HERE / "allocator.c")
    need(done[0] == 0, f"{out}: clang", done[2])
    return out / "app", text


START = """#include "p.platform.h"
#include "platform.h"
#include <stdio.h>
#include <stdlib.h>
#define NEED(x) do { if (!(x)) { fprintf(stderr, "line %d\\n", __LINE__); exit(9); } } while (0)
"""


def borders(wheel, top, pick):
    """範囲ごとに一つの型を作り、値、列、写像、レコード、操作の結果で往復させる。"""
    ranges = [(a, b) for _, a, b in WIDTHS] + [(a, b + 1) for _, a, b in WIDTHS[:-1]] + [(a - 1, b) for _, a, b in WIDTHS[:-1]]
    ranges += [tuple(sorted(pick.randrange(-2**pick.randrange(1, 62), 2**pick.randrange(1, 62)) for _ in range(2))) for _ in range(8)]
    # 62 ビットを超える幅と、内部の一語に入らない範囲は、上限のない整数の形で渡す。
    types, entries, bodies, calls, cases = "", "", "", "", []
    effect = "effect Io\n"
    for i, (low, high) in enumerate(ranges):
        name = width(low, high)
        c = f"{name}_t"
        types += subset(f"R{i}", low, high, pick) + f"record B{i} {{\n    a: R{i}\n    b: Bool\n}}\n"
        effect += f"fn Io!give{i}(n: q.R{i}): q.R{i}\n"
        entries += (f"entry fn one{i}(x: q.R{i}): q.R{i}\n    failed ⇔ false\n    post result = x\n"
                    f"entry fn many{i}(xs: Seq[q.R{i}]): indices(xs) → q.R{i}\n    failed ⇔ false\n"
                    f"entry fn box{i}(x: q.B{i}): q.B{i}\n    failed ⇔ false\n"
                    f"entry fn ask{i}(e: io.Io; x: q.R{i}): q.R{i} !{{e!give{i}}}\n    failed ⇔ false\n")
        bodies += (f"impl fn one{i}(x: q.R{i}): q.R{i} {{ x }}\n"
                   f"impl fn many{i}(xs: Seq[q.R{i}]): indices(xs) → q.R{i} {{ {{k ↦ xs[k] | k ∈ indices(xs)}} }}\n"
                   f"impl fn box{i}(x: q.B{i}): q.B{i} {{ q.B{i} {{ a ≔ x.a, b ≔ ¬x.b }} }}\n"
                   f"impl fn ask{i}(e: io.Io; x: q.R{i}): q.R{i} !{{e!give{i}}} {{ e!give{i}(x) }}\n")
        seq = f"Wheel__Seq__{spelled(name)}"
        calls += (f"Wheel_{spelled(name)}__Exit Wheel_io_Io_give{i}(Wheel_Allocator *a, Wheel_io_Io *self, {c} v0) {{ (void)a, (void)self; "
                  f"return (Wheel_{spelled(name)}__Exit){{ .defined = true, .value = asked == {i} ? ({c})given : v0 }}; }}\n"
                  f"static void t{i}(Wheel_Allocator *a, long long n) {{\n"
                  f"    static_assert(_Generic(Wheel_p__Entry_one{i}(a, 0).value, {c}: 1, default: 0));\n"
                  f"    auto r = Wheel_p__Entry_one{i}(a, ({c})n); NEED(r.defined && !r.failed && r.value == n);\n"
                  f"    {c} xs[70]; for (int k = 0; k < 70; k++) xs[k] = ({c})(k % 3 ? n : {literal(low)});\n"
                  f"    auto m = Wheel_p__Entry_many{i}(a, ({seq}){{ 70, xs }}); NEED(m.value.len == 70);\n"
                  f"    for (int k = 0; k < 70; k++) NEED(m.value.items[k] == xs[k]);\n"
                  f"    auto b = Wheel_p__Entry_box{i}(a, (Wheel_q_B{i}){{ ({c})n, true }}); NEED(b.value.a == n && !b.value.b);\n"
                  f"    asked = {i}, given = n; NEED(Wheel_p__Entry_ask{i}(a, nullptr, ({c}){literal(low)}).value == n); asked = -1;\n}}\n"
                  f"static void m{i}(Wheel_Allocator *a, long long n) {{ {c} xs[70]; for (int k = 0; k < 70; k++) xs[k] = ({c})(k == 66 ? n : {literal(low)}); Wheel_p__Entry_many{i}(a, ({seq}){{ 70, xs }}); }}\n"
                  f"static void o{i}(Wheel_Allocator *a, long long n) {{ asked = {i}, given = n; Wheel_p__Entry_ask{i}(a, nullptr, ({c}){literal(low)}); }}\n"
                  f"static void s{i}(Wheel_Allocator *a, long long n) {{ Wheel_p__Entry_one{i}(a, ({c})n); }}\n")
        a, b = next((a, b) for w, a, b in WIDTHS if w == name)
        cases += [("t", i, n, True) for n in {low, high, (low + high) // 2}]
        cases += [(way, i, n, False) for n in (low - 1, high + 1) if a <= n <= b for way in "mos"]
    folder = write(top / "border", {
        "q.spec.wh": types, "io.effect.wh": "use q\n" + effect, "p.platform.wh": "use q\nuse io\n" + entries,
        "main.entry.wh": "on p\nuse q\n" + bodies})
    table = "".join(f"    if (i == {i}) {{ if (w == 't') t{i}(a, n); if (w == 'm') m{i}(a, n); if (w == 'o') o{i}(a, n); if (w == 's') s{i}(a, n); }}\n" for i in range(len(ranges)))
    main = START + "struct Wheel_io_Io { int unused; };\nstatic int asked = -1; static long long given;\n" + calls + (
        "int main(int argc, char **argv) {\n    NEED(argc == 4);\n    const char w = argv[1][0]; const int i = atoi(argv[2]); const long long n = atoll(argv[3]);\n"
        "    Wheel_Allocator *a = Wheel_Allocator__create();\n" + table + "    Wheel_Allocator__destroy(a);\n    puts(\"ok\");\n}\n")

    def way(k):
        app, _ = built(wheel, folder, top / f"border{k}", *WAYS[k], main)
        for w, i, n, fine in cases:
            code, out, error = asked(app, w, i, n)
            if fine:
                need(code == 0 and out == "ok\n", f"border way {k}: {w}{i} {ranges[i]} {n}", code, error)
            else:
                need(code != 0 and "outside the bounds" in error, f"border way {k}: {w}{i} {ranges[i]} took {n}", code, error)
    with ThreadPoolExecutor() as pool:
        list(pool.map(way, range(len(WAYS))))
    return len(cases)


def expression(pick, depth, names):
    if depth == 0 or pick.random() < 0.2:
        if pick.random() < 0.8:
            name = pick.choice(names)
            return name, lambda env: env[name]
        n = pick.randrange(-9, 10)
        return (str(n) if n >= 0 else f"(−{-n})"), lambda env: n
    op = pick.choice("++−×")
    a, f = expression(pick, depth - 1, names)
    b, g = expression(pick, depth - 1, names)
    return f"({a} {op} {b})", {"+": lambda env: f(env) + g(env), "−": lambda env: f(env) - g(env), "×": lambda env: f(env) * g(env)}[op]


def sums(wheel, top, pick):
    """上限のない整数を結果とし、範囲の両端とその近くで計算する。"""
    count = 24
    types, entries, bodies, calls, wanted = "", "", "", "", []
    for i in range(count):
        ranges = []
        for k in range(3):
            size = 2**pick.choice([3, 8, 16, 31, 32, 40, 62])
            low = pick.choice([0, -size, -size + 1, pick.randrange(-size, size)])
            high = max(low, pick.choice([size - 1, size, pick.randrange(-size, size)]))
            ranges.append((low, high))
            types += subset(f"T{i}x{k}", low, high, pick)
        text, f = expression(pick, 3, ["a", "b", "c", "xs[k]"])
        op, compare = pick.choice([("<", int.__lt__), ("≤", int.__le__), ("=", int.__eq__), ("≠", int.__ne__), (">", int.__gt__), ("≥", int.__ge__)])
        head = f"fn f{i}(a: q.T{i}x0, b: q.T{i}x1, c: q.T{i}x2, xs: Seq[q.T{i}x0]): indices(xs) → q.Out"
        entries += f"entry {head}\n    failed ⇔ false\n"
        # 途中の値を変数に入れたものと、比較も混ぜる。
        bodies += f"impl {head} {{ let d: q.T{i}x0 ≔ a\n    {{k ↦ q.Out {{ n ≔ {text}, less ≔ a {op} b, more ≔ d × b − c }} | k ∈ indices(xs)}} }}\n"
        c = [f"{width(*r)}_t" for r in ranges]
        points = [sorted({low, high, min(high, low + 1), pick.randint(low, high)}) for low, high in ranges]
        calls += f"    {{ const {c[0]} xs[] = {{ {', '.join(literal(n) for n in points[0])} }};\n"
        for a in points[0]:
            for b in points[1]:
                for z in points[2]:
                    calls += (f"    SHOW(Wheel_p__Entry_f{i}(a, {literal(a)}, {literal(b)}, {literal(z)}, "
                              f"(Wheel__Seq__{spelled(c[0][:-2])}){{ {len(points[0])}, xs }}));\n")
                    for x in points[0]:
                        env = {"a": a, "b": b, "c": z, "xs[k]": x}
                        wanted.append(f"{f(env)} {int(compare(a, b))} {a * b - z}")
        calls += "    }\n"
    folder = write(top / "sums", {"q.spec.wh": types + "record Out {\n    n: ℤ\n    less: Bool\n    more: ℤ\n}\n",
                                  "p.platform.wh": "use q\n" + entries, "main.entry.wh": "on p\nuse q\n" + bodies})
    main = START + """static void show(Wheel_Int n) {
    if (n.large == nullptr) { printf("%lld", (long long)n.small); return; }
    if (n.large->negative) putchar('-');
    for (size_t i = n.large->len; i-- > 0;) printf(i + 1 == n.large->len ? "%u" : "%09u", n.large->digits[i]);
}
#define SHOW(call) do { auto r = call; NEED(r.defined && !r.failed); for (size_t i = 0; i < r.value.len; i++) show(r.value.items[i].n), printf(" %d ", r.value.items[i].less), show(r.value.items[i].more), putchar('\\n'); } while (0)
int main(void) {
    Wheel_Allocator *a = Wheel_Allocator__create();
""" + calls + "    Wheel_Allocator__destroy(a);\n}\n"

    def way(k):
        app, text = built(wheel, folder, top / f"sums{k}", *WAYS[k], main)
        code, out, error = asked(app)
        need(code == 0, f"sums way {k}", code, error)
        for i, (got, want) in enumerate(zip(out.splitlines(), wanted, strict=True)):
            need(got == want, f"sums way {k}: answer {i} is {got}, not {want}")
        return text.count(".small * ")
    with ThreadPoolExecutor() as pool:
        direct = list(pool.map(way, range(len(WAYS))))
    need(direct[0] > direct[1], "no operation without a test", direct)
    return len(wanted)


def proofs(wheel, top, pick):
    """積の範囲がちょうど収まる結果の型は受け入れ、両端の一方でも狭ければ、示したことにしない。"""
    count = 12
    text, bodies, tight = "", "", []
    for i in range(count):
        ranges = [tuple(sorted(pick.randrange(-2000, 2000) for _ in range(2))) for _ in range(2)]
        ends = [a * b for a in ranges[0] for b in ranges[1]]
        tight.append((ranges, min(ends), max(ends)))
    def asks(i, low, high):
        ranges = tight[i][0]
        if low > high:
            return None
        spec = "".join(subset(f"T{k}", *r, pick) for k, r in enumerate([*ranges, (low, high)]))
        folder = write(top / f"proof{i}_{low}_{high}", {
            "m.spec.wh": spec + "fn f(a: T0, b: T1): T2\n    failed ⇔ false\n", "m.wh": "impl fn f(a: T0, b: T1): T2 { a × b }\n"})
        code, out, *_ = asked(wheel, "check", folder)
        return code or "\ncheck " in out  # 残した検査があれば、示したことにはならない
    def one(i):
        _, low, high = tight[i]
        need(asks(i, low, high) == 0, f"product {tight[i]} was not shown")
        for a, b in ((low + 1, high), (low, high - 1)):
            need(asks(i, a, b) != 0, f"product {tight[i]} was accepted within {a} and {b}")
    with ThreadPoolExecutor() as pool:
        list(pool.map(one, range(count)))
    return 3 * count


def refusals(wheel, top):
    """範囲で表せない条件は、入口の引数なら調べて渡し、操作の結果なら未対応と答える。"""
    spec = "type Odd ≔ { n ∈ ℕ | n ≠ 7 }\n"
    entry = {"q.spec.wh": spec, "p.platform.wh": "use q\nentry fn f(x: q.Odd): q.Odd\n    failed ⇔ false\n", "main.entry.wh": "on p\nuse q\nimpl fn f(x: q.Odd): q.Odd { x }\n"}
    main = START + """int main(int argc, char **argv) {
    NEED(argc == 2);
    Wheel_Allocator *a = Wheel_Allocator__create();
    printf("%lld\\n", (long long)Wheel_p__Entry_f(a, (Wheel_Int){ .small = atoi(argv[1]) }).value.small);
    Wheel_Allocator__destroy(a);
}
"""
    app, _ = built(wheel, write(top / "odd", entry), top / "oddly", *WAYS[0], main)
    need(asked(app, 8)[:2] == (0, "8\n"), "a value that keeps the condition was not taken")
    need(asked(app, 7)[0] != 0, "a value that breaks the condition was taken")
    folder = write(top / "given", {
        "q.spec.wh": spec, "io.effect.wh": "use q\neffect Io\nfn Io!give(): q.Odd\n", "p.platform.wh": "use io\nuse q\nentry fn f(e: io.Io; x: Bool): q.Odd !{e!give}\n    failed ⇔ false\n",
        "main.entry.wh": "on p\nuse q\nimpl fn f(e: io.Io; x: Bool): q.Odd !{e!give} { e!give() }\n"})
    code, _, error = asked(wheel, "app", folder)
    need(code == 3, "a condition on what C gives was not refused as unsupported", code, error)


def main():
    wheel = Path(sys.argv[1]).resolve()
    seed = int(os.environ.get("SEED", "1"))
    with tempfile.TemporaryDirectory() as name:
        top = Path(name)
        with ThreadPoolExecutor() as pool:
            parts = [pool.submit(borders, wheel, top, random.Random(seed)), pool.submit(sums, wheel, top, random.Random(seed + 1)),
                     pool.submit(proofs, wheel, top, random.Random(seed + 2)), pool.submit(refusals, wheel, top)]
            done = [p.result() for p in parts]
    print(f"ranges: {done[0]} calls across the border, {done[1]} sums, {done[2]} products, as expected (seed {seed})")


main()
