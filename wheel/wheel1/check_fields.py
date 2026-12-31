"""関数を持つ項目の契約がほかの項目を使うレコードを、項目の順と式を掛け合わせて作り、違反の順を確かめる。

    python3 -B wheel/wheel1/check_fields.py <wheel1 の実行ファイル>

項目の式は書いた順に計算し、関数の契約は、すべての項目が決まった後で、呼んだときに調べる。
"""
from itertools import permutations, product
from pathlib import Path
import subprocess
import sys
from tempfile import TemporaryDirectory

HELPERS = """record P {
    run: fn(x: ℤ): ℤ
        post result ≥ k
    k: ℤ
}
record Q {
    run: fn(x: ℤ): ℤ
        post result ≥ k
    go: fn(x: ℤ): ℤ
        post result ≥ k
    k: ℤ
}
fn pick(n: ℤ): (fn(ℤ): ℤ)
    pre n × n × n ≠ 0 − 997 × 997 × 997
≔ if n > 3 then (x ↦ x × x + 100) else (x ↦ x × x)
fn up(x: ℤ): ℤ ≔ x × x + 100
fn slow(n: ℕ): ℤ
    pre n × n + n × 7 ≠ 1020100 + 7070
≔ 3 − n
"""


class Broken(Exception):
    """契約に反して止まる。引数は、違反の種類と、契約を書いた関数か型"""


def slow(n):
    if n == 1010:
        raise Broken("pre", "slow")
    return 3 - n


def pick(n):
    if n == -997:
        raise Broken("pre", "pick")
    return (lambda x: x * x + 100) if n > 3 else (lambda x: x * x)


# 関数の項目の式。n から関数を作る
RUNS = {
    "pick(slow(n))": lambda n: pick(slow(n)),
    "up": lambda n: lambda x: x * x + 100,
    "x ↦ x × x + 1": lambda n: lambda x: x * x + 1,
    "if slow(n) > 0 then (x ↦ x × x) else (x ↦ x × x + 1)": lambda n: (lambda x: x * x) if slow(n) > 0 else (lambda x: x * x + 1),
    "[up, pick(slow(n))][1]": lambda n: pick(slow(n)),
    "[x ↦ x × x, x ↦ x × x + 1][if slow(n) > 0 then 1 else 0]": lambda n: (lambda x: x * x + 1) if slow(n) > 0 else (lambda x: x * x),
    "{1 ↦ pick(slow(n))}[1]": lambda n: pick(slow(n)),
}
# k の式。n = 1000 では pick と slow の両方が違反し得るので、どちらを先に示すかで順が分かる
KEYS = {"slow(n + 10)": lambda n: slow(n + 10), "1": lambda n: 1, "n − 1": lambda n: n - 1}
INPUTS = (0, 1, 2, 5, 1000, 1010)


def cases():
    """型の名前、書いた順の (項目, 式)、更新か"""
    for run, key, update in product(RUNS, KEYS, (False, True)):
        for order in permutations([("run", run), ("k", key)]):
            yield "P", order, update
    some = list(RUNS)[::3]
    for run, go, update in product(some, some, (False, True)):
        for order in permutations([("run", run), ("go", go), ("k", "slow(n + 10)")]):
            yield "Q", order, update
    for run in RUNS:
        yield "P", (("run", run),), True
    for key in KEYS:
        yield "P", (("k", key),), True


def written(kind, order, update):
    fields = ", ".join(f"{name} ≔ {text}" for name, text in order)
    if not update:
        return f"{kind} {{ {fields} }}"
    base = "P { run ≔ up, k ≔ 0 }" if kind == "P" else "Q { run ≔ up, go ≔ up, k ≔ 0 }"
    return f"{base} with {{ {fields} }}"


def answer(kind, order, n):
    made = {"run": RUNS["up"](n), "go": RUNS["up"](n), "k": 0}
    try:
        for name, text in order:
            made[name] = (KEYS if name == "k" else RUNS)[text](n)
        total = made["k"]
        for name in ("run", "go")[:1 if kind == "P" else 2]:
            got = made[name](1)
            if got < made["k"]:
                raise Broken("post", kind)
            total += got
        return f"ret {total}"
    except Broken as e:
        return " ".join(e.args)


def main():
    wheel = str(Path(sys.argv[1]).resolve())
    rows = list(cases())
    with TemporaryDirectory() as root:
        folder = Path(root, "src")
        folder.mkdir()
        (folder / "m.spec.wh").write_text("".join(f"fn f{i}(n: ℕ): ℤ\n" for i in range(len(rows))))
        bodies = "".join(f"impl fn f{i}(n: ℕ): ℤ\n{{\n    let p: {r[0]} ≔ {written(*r)}\n    p.k + p.run(1){' + p.go(1)' if r[0] == 'Q' else ''}\n}}\n" for i, r in enumerate(rows))
        source = HELPERS + bodies
        (folder / "m.wh").write_text(source)
        done = subprocess.run([wheel, "emit", folder], capture_output=True, text=True)
        assert done.returncode == 0, done.stdout[:300] + done.stderr
        Path(root, "m.c").write_text(done.stdout)
        subprocess.run(["clang", "-std=c23", "-w", "-O0", "-o", Path(root, "m"), Path(root, "m.c")], check=True)

        def owner(at):
            """違反の位置から、契約を書いた宣言の名前"""
            before = source.encode()[:int(at)].decode().splitlines()
            return next(line.split("(")[0].split()[1] for line in reversed(before) if line.startswith(("fn ", "record ")))

        def ran(i, n):
            out = subprocess.run([Path(root, "m"), f"m.f{i}", str(n)], capture_output=True, text=True).stdout.split()
            return f"{out[1]} {owner(out[3])}" if out[0] == "violation" else " ".join(out)

        wrong = [(written(*r), n, got, want) for i, r in enumerate(rows) for n in INPUTS if (got := ran(i, n)) != (want := answer(r[0], r[1], n))]
    for x in wrong[:20]:
        print(*x)
    print(f"fields: {len(rows)} 例、{len(rows) * len(INPUTS)} 通り、違い {len(wrong)}")
    sys.exit(1 if wrong else 0)


if __name__ == "__main__":
    main()
