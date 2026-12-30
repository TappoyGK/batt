"""変わらない関数を調べ直さない check --saved と emit --parts が、すべてを調べたときと同じ答えを出すかを調べる。

    python3 -B wheel/wheel1/check_renewal.py <wheel1 の実行ファイル>

通るソースを一度調べて保存し、字句を一つ変える、宣言を消す、足す、入れ替える、位置をずらすなどした版を両方で調べて、
終了コード、出力、誤りの説明を比べる。emit --parts も、前の版の C を引き継いだ結果と、新しく作った結果を比べる。
変えた版も通れば、そこからさらに元へ戻した版も調べる。無作為では当たらない変更は、FIXED に決めておく。
短い版では、規則ごとの例を 1/5 にする。題材は、規則ごとの例と、wheel1 のモジュールを参照先ごと切り出したもの。
"""
from collections import Counter
from concurrent.futures import ThreadPoolExecutor
import os
from pathlib import Path
import random
import re
import shutil
import sys
import tempfile

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import amount  # noqa: E402
from features import FEATURES  # noqa: E402
from check_parts import SHARED  # noqa: E402

COMPILER = Path(sys.argv[1]).resolve()
WRONG = []
WORD = re.compile(r'//[^\n]*|"(?:[^"\\]|\\.)*"|[^\W\d]\w*|\d+(?:\.\d+)?|[^\s\w]')
SWAPS = ["< ≤ > ≥ = ≠", "+ −", "∧ ∨", "∈ ∉", "∀ ∃", "true false", "ℕ ℤ", "pre post", "then else", "⇒ ⇔", "∪ ∩"]
OTHERS = {x: [y for y in row.split() if y != x] for row in SWAPS for x in row.split()}
HEAD = re.compile(r"^(?=(?:impl )?(?:fn|proof|record|type|entity)\b)", re.M)
# 型引数のある関数の契約は、同じファイルの反復の本体を見て示す。その本体だけが変わると、字句の変わらない関数の検査が増減し、
# それを写した別のファイルの C も変わる。反例は小さい入力にないので、拒否にはならず検査が残る。
LOOPED = """fn sum(xs: Seq[ℤ], i: ℕ, out: ℤ): ℤ
≔ if i ∈ indices(xs) then sum(xs, i + 1, %s) else out

impl fn g[A](x: A, xs: Seq[ℤ]): ℤ ≔ sum(xs, 0, 0)
impl fn h[A](x: A, xs: Seq[ℤ]): ℤ ≔ g(x, xs)
"""
PROVEN, KEPT = LOOPED % "out + 1", LOOPED % "(if xs[i] = 1000 then −5 else out + 1)"


def copying(name, body):
    return {"k.spec.wh": "fn g[A](x: A, xs: Seq[ℤ]): ℤ\n    post result ≥ 0\nfn h[A](x: A, xs: Seq[ℤ]): ℤ\n", "k.wh": body,
            "m.spec.wh": "fn f(xs: Seq[ℤ]): ℤ\n", "m.wh": f"use k\nimpl fn f(xs: Seq[ℤ]): ℤ ≔ k.{name}(true, xs)\n"}


# 無作為な変更ではまず当たらない変更。順に変えて、前の版から引き継ぐ。どの版も通り、C は毎回変わる。
FIXED = [(f"契約の検査を写した C {name}", [copying(name, x) for x in (PROVEN, KEPT, PROVEN)]) for name in ("g", "h")]

# 調べるのに時間のかからないモジュール
MODULES = ["descent", "sets", "seqs", "source", "lexer", "ratio", "table", "spelling", "grid", "solve"]


def answer(folder, *options):
    done = amount.run([str(x) for x in (COMPILER, "check", *options, folder)], capture_output=True, text=True)
    return done.returncode, done.stdout, done.stderr


def parted(folder, out):
    """実装のファイルごとに分けた C。out に前の版があれば引き継ぐ。"""
    done = amount.run([str(x) for x in (COMPILER, "emit", "--parts", out, folder)], capture_output=True, text=True)
    return done.returncode, done.stdout, done.stderr, {p.name: p.read_text() for p in sorted(out.glob("*.c"))} if done.returncode == 0 else {}


def differing(want, got):
    """違うファイルだけを、短く示す。"""
    return want[:3], [name for name in sorted(want[3].keys() | got[3].keys()) if want[3].get(name) != got[3].get(name)], got[:3]


def changed(rng, texts):
    """一か所だけ変えた版"""
    path = rng.choice(sorted(texts))
    text = texts[path]
    parts = HEAD.split(text)
    way = rng.choice(["word"] * 6 + ["name"] * 3 + ["drop", "line", "add", "swap", "shift", "use"])
    words = [m for m in WORD.finditer(text) if not m[0].startswith("//")]
    if way == "word":
        some = [m for m in words if m[0] in OTHERS or m[0].isdecimal()]
        if not some:
            return None
        m = rng.choice(some)
        new = rng.choice(OTHERS[m[0]]) if m[0] in OTHERS else str(max(0, int(m[0]) + rng.choice([-1, 1, 7])))
        text = text[:m.start()] + new + text[m.end():]
    elif way == "name":
        some = [m for m in words if m[0][0].isalpha()]
        if not some:
            return None
        m = rng.choice(some)
        text = text[:m.start()] + rng.choice(some)[0] + text[m.end():]
    elif way == "drop" and len(parts) > 1:
        del parts[rng.randrange(1, len(parts))]
        text = "".join(parts)
    elif way == "swap" and len(parts) > 2:
        i = rng.randrange(1, len(parts) - 1)
        parts[i], parts[i + 1] = parts[i + 1].rstrip("\n") + "\n\n", parts[i].rstrip("\n") + "\n"
        text = "".join(parts)
    elif way == "add" and len(parts) > 1:
        i = rng.randrange(1, len(parts))
        name = re.match(r"(?:impl )?\w+ (\w+)", parts[i])
        if name is None:
            return None
        parts.insert(i, parts[i].replace(name[1], name[1] + "2").rstrip("\n") + "\n\n")
        text = "".join(parts)
    elif way == "line":
        rows = text.split("\n")
        some = [i for i, x in enumerate(rows) if x.startswith("    ")]
        if not some:
            return None
        del rows[rng.choice(some)]
        text = "\n".join(rows)
    elif way == "shift":
        i = rng.randrange(1, len(parts)) if len(parts) > 1 else 0
        parts[i] = "// ずらす\n" + parts[i]
        text = "".join(parts)
    elif way == "use":
        text = "\n".join(x for x in text.split("\n") if not x.startswith("use ")) if rng.random() < .3 else text.replace("use ", "use  ", 1)
    return way, texts | {path: text}


def write(folder, texts):
    shutil.rmtree(folder, ignore_errors=True)
    for path, text in texts.items():
        (folder / path).parent.mkdir(parents=True, exist_ok=True)
        (folder / path).write_text(text)


def compared(d, what, first, texts):
    """すべてを調べた答えと、d に残した前の版から決めた答えを比べる。すべてを調べた終了コードと C を返す。"""
    write(d / "in", texts)
    want, got = answer(d / "in"), answer(d / "in", "--saved", d / "s")
    if want != got:
        WRONG.append((what, want, got, first, texts))
    shutil.rmtree(d / "new", ignore_errors=True)
    whole, part = parted(d / "in", d / "new"), parted(d / "in", d / "parts")
    if whole != part:
        WRONG.append((f"{what} の C", differing(whole, part), "", first, texts))
    return want[0], whole[3]


def followed(name, versions):
    with tempfile.TemporaryDirectory() as d:
        before = None
        for k, texts in enumerate(versions):
            code, c = compared(Path(d), f"{name} {k}", versions[max(0, k - 1)], texts)
            assert code == 0 and (before is None or before["m.c"] != c["m.c"]), f"{name} {k}: 例が調べたい形になっていない"
            before = c


def tried(job):
    name, texts, seed, n = job
    rng, seen, first = random.Random(f"{seed} {name}"), Counter(), texts
    with tempfile.TemporaryDirectory() as d:
        d = Path(d)

        def same(what, texts):
            return compared(d, f"{name} {what}", first, texts)[0]

        if same("最初", texts) != 0 or not (d / "s").exists() or not (d / "parts").exists():
            return seen
        shutil.copy(d / "s", d / "first")
        shutil.copytree(d / "parts", d / "firsts")
        for k in range(n):
            x = changed(rng, texts)
            if x is None or x[1] == texts:
                continue
            shutil.copy(d / "first", d / "s")
            shutil.rmtree(d / "parts")
            shutil.copytree(d / "firsts", d / "parts")
            code = same(f"{k} {x[0]}", x[1])
            seen["通る" if code == 0 else "未対応" if code == 3 else "拒否"] += 1
            if code == 0 and rng.random() < .3:
                same(f"{k} {x[0]} の後で戻す", texts)
    return seen


def closed(names):
    """モジュールと、その参照先の公開宣言と実装"""
    all_, found = amount.texts(), {}
    todo = list(names)
    while todo:
        m = todo.pop()
        for path, text in all_.items():
            if (path in (f"{m}.spec.wh", f"{m}.wh") or path.startswith(f"{m}.wh/")) and path not in found:
                found[path] = text
                todo += re.findall(r"^use (\w+)", text, re.M)
    return found


def main():
    jobs = [(f"{number} {title} {k}", x[0], 1, 2 if amount.QUICK else 12) for number, title, xs in FEATURES for k, x in enumerate(xs)]
    assert all(isinstance(x[1], dict) for x in jobs)
    jobs = jobs[::5] if amount.QUICK else jobs
    jobs = [(m, closed([m]), 1, 3 if amount.QUICK else 40) for m in MODULES] + [("モジュールをまたぐ例", SHARED[0], 1, 12 if amount.QUICK else 300)] + jobs
    for x in FIXED:
        followed(*x)
    seen = Counter()
    with ThreadPoolExecutor(amount.CORES) as pool:
        for x in pool.map(tried, jobs):
            seen += x
    if WRONG:
        keep = Path(tempfile.gettempdir()) / "renewal"
        shutil.rmtree(keep, ignore_errors=True)
        for i, (name, want, got, first, texts) in enumerate(WRONG[:20]):
            write(keep / str(i) / "first", first)
            write(keep / str(i) / "in", texts)
            print(f"{i} {name}\n  全部: {want}\n  一部: {got}"[:900])
        sys.exit(f"違い {len(WRONG)} 件。{keep}")
    assert seen["通る"] and seen["拒否"]
    print(f"wheel1 renewal: 題材 {len(jobs)} 件、決めた変更 {len(FIXED)} 件、変えた版 {dict(seen)}、違い 0")


if __name__ == "__main__":
    main()
