"""仕様の規則ごとの例を動かし、処理系がどこまで実装しているかの一覧を作る。

    python3 -B wheel/wheel1/check_features.py <wheel1 の実行ファイル> [--write] [--all]

一覧は features.md。保存した一覧と違えば失敗し、--write なら書き直す。--all は例ごとの結果を表示する。
どの例も通らない未対応の理由も並べ、例の抜けを見つける。
"""
from concurrent.futures import ThreadPoolExecutor
import os
from pathlib import Path
import re
import subprocess
import sys
import tempfile

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import amount  # noqa: E402
from features import FEATURES, SEARCHES  # noqa: E402

COMPILER = Path(sys.argv[1]).resolve() if len(sys.argv) > 1 else None
CHAPTERS = {"01": "01-lexical.md", "02": "02-expressions.md", "03": "03-declarations.md", "04": "04-names.md", "05": "05-types.md",
            "06": "06-operations.md", "07": "07-evaluation.md", "08": "08-contracts.md", "09": "09-effects.md", "10": "10-tests.md"}


def run(*command):
    # 例ごとに作るプログラムは一度しか呼ばないので、使い続けるのは処理系だけにする。
    start = amount.run if command[0] == COMPILER else subprocess.run
    done = start([str(x) for x in command], capture_output=True, text=True)
    return done.returncode, done.stdout, done.stderr


def why(err, out):
    found = re.search(r"wheel1 does not support (.*) yet", err)
    return found[1] if found else (err.strip() or out.strip()).splitlines()[0] if err.strip() or out.strip() else "no message"


def tried(compiler, folder, example, searched):
    """(通ったか, 段階と理由)。未対応は unsupported、仕様と違う答えは wrong。"""
    example, target = example if len(example) == 2 else (example, "m.f")
    sources, calls, want = example
    for name, text in sources.items():
        path = folder / "in" / name
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(text)
    code, out, err = run(compiler, "check", folder / "in")
    if code == 3:
        return "unsupported", "check", why(err, out)
    if (code == 0) != (want != "reject") or code not in (0, 1):
        return "wrong", "check", f"{want} is expected: {out.strip().splitlines()[0] if out.strip() else code} {err.strip()[:200]}"
    # proved は、受け入れるだけでなく、実行時に調べる契約が残らないこと。spared は、残る検査を補助関数の本体から省けること。
    left = [x for x in out.splitlines() if x.startswith("contract ")]
    if want == "proved" and left:
        return "wrong", "check", f"no check is expected to remain: {left[0]}"
    spared = [x for x in out.splitlines() if x.startswith("spared ")]
    if want == "spared" and (not spared or any(x.startswith(("contract ", "check ")) for x in out.splitlines())):
        return "wrong", "check", f"every check is expected to be spared: {out.strip()[:200]}"
    if searched:
        code, out, err = run(compiler, "search", target, folder / "in")
        return ("ok", "", "") if code == 0 else ("unsupported" if code == 3 else "wrong", "search", why(err, out))
    if not calls:
        # 呼び出しのない例も、emit か、C と接続する app で C にできることを見る。
        if want == "reject":
            return "ok", "", ""
        joined = any(".platform." in x for x in sources)
        code, out, err = run(compiler, "app" if joined else "emit", folder / "in")
        if code:
            return "unsupported" if code == 3 else "wrong", "C", why(err, out)
        err = unbuilt(compiler, folder, out) if joined else ""
        return ("wrong", "C", err[:200]) if err else ("ok", "", "")
    for way in ([], ["--direct"]):
        code, out, err = run(compiler, "emit", *way, folder / "in")
        if code:
            return "unsupported" if code == 3 else "wrong", "C", why(err, out)
        if way and out == (folder / "p.c").read_text():
            break  # 同じ C なら、答えも同じ。
        err = amount.compiled(out, folder / "p")
        if err:
            return "wrong", "C", err[:200]
        for args, answer, *name in calls:
            code, out, err = run(folder / "p", f"m.{(name or ['f'])[0]}", *split(args))
            # 違反は、破られた検査の種類だけを例に書いてもよい。
            if answer not in (out.strip(), " ".join(out.split()[:2]) if out.startswith("violation ") else None):
                return "wrong", "run", f"f({args}) should be {answer}: {out.strip()} {err.strip()[:200]} {' '.join(way)}"
    return "ok", "", ""


def unbuilt(compiler, folder, text):
    """C と接続するプログラムを、書いてあるヘッダーと合わせて調べたときのエラー。実体の中身は相手側が書くので、実行はしない。"""
    for name in set(re.findall(r'#include "(.*)\.h"', text)) - {"platform", "numbers"}:
        code, out, err = run(compiler, "header", next((folder / "in").rglob(name + ".wh")).relative_to(folder / "in"), folder / "in")
        if code:
            return why(err, out)
        (folder / f"{name}.h").write_text(out)
    (folder / "app.c").write_text(text)
    return run("clang", "-std=c23", "-fsyntax-only", "-I", folder, "-I", HERE / "include", folder / "app.c")[2]


def split(args):
    out, depth, quoted = [""], 0, False
    for c in args:
        quoted ^= c == '"'
        depth += 0 if quoted else (c in "([{") - (c in ")]}")
        if c == "," and not depth and not quoted:
            out.append("")
        else:
            out[-1] += c
    return [x.strip() for x in out] if args else []


def unseen(reasons):
    """処理系のソースにあって、どの例も出さなかった理由"""
    known = set()
    for path in amount.sources():
        for line in path.read_text().splitlines():
            if "nsupported" in line and path.name != "report.wh":
                known |= set(re.findall(r'"([^"]+)"', line.split("nsupported", 1)[1])[:1])
    return sorted(x for x in known if not x.startswith(".") and not any(x in r for r in reasons))


def main():
    if len(sys.argv) < 2:
        sys.exit(__doc__)
    compiler = COMPILER
    items = [(x, False) for x in FEATURES] + [(x, True) for x in SEARCHES]
    jobs = [(i, k, e, s) for i, ((_, _, examples), s) in enumerate(items) for k, e in enumerate(examples)]
    with tempfile.TemporaryDirectory(prefix="wheel-features-") as base, ThreadPoolExecutor(os.cpu_count()) as pool:
        found = list(pool.map(lambda x: tried(compiler, Path(base, f"{x[0]}-{x[1]}"), x[2], x[3]), jobs))
    rows, wrong, reasons = [], [], []
    for i, ((place, title, examples), _) in enumerate(items):
        mine = [r for (n, *_), r in zip(jobs, found) if n == i]
        good = sum(r[0] == "ok" for r in mine)
        state = "例は通る" if good == len(mine) else "未完成"
        missing = list(dict.fromkeys(f"`{r[2]}`" + ("（C の出力）" if r[1] == "C" else "") if r[0] == "unsupported" else "仕様と違う答え" for r in mine if r[0] != "ok"))
        rows.append((place, title, state, f"{good}/{len(mine)}", "、".join(missing)))
        reasons += [r[2] for r in mine if r[0] == "unsupported"]
        for k, r in enumerate(mine):
            if r[0] == "wrong" or "--all" in sys.argv:
                wrong.append(f"{place} {title} [{k}] {r[0]} {r[1]}: {r[2]}")
    print("\n".join(wrong))
    count = {s: sum(r[2] == s for r in rows) for s in ("例は通る", "未完成")}
    lines = [f"規則 {len(rows)} 件のうち、通らない例がある未完成の規則は {count['未完成']} 件。残る {count['例は通る']} 件は置いた例が通るだけで、完成とは限らない。例は {len(jobs)} 個のうち {sum(r[0] == 'ok' for r in found)} 個が通る。", "",
             "| 仕様 | 規則 | 状態 | 通る例 | 足りないもの |", "| --- | --- | --- | --- | --- |"]
    lines += [f"| [{p}](../design/spec/{CHAPTERS[p[:2]]}) | {t.replace('|', chr(92) + '|')} | {s} | {n} | {m.replace('|', chr(92) + '|')} |" for p, t, s, n, m in rows]
    table = "\n".join(lines) + "\n"
    rest = unseen(reasons)
    page, mark = HERE / "features.md", "<!-- ここから check_features.py が書く -->\n"
    text = f"{table}\n例が触れていない未対応の理由は {len(rest)} 種類ある。\n\n" + "".join(f"- `{x}`\n" for x in rest)
    old = page.read_text() if page.exists() else mark
    if "--write" in sys.argv:
        page.write_text(old.split(mark)[0] + mark + text)
    elif old.split(mark)[-1] != text:
        sys.exit("features.md is not up to date; run with --write")
    print(lines[0])


if __name__ == "__main__":
    main()
