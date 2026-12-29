"""行分割の fold を二通りの再帰に展開し、wheel1 の証明と実行を比較する。"""
import argparse
from itertools import product
import json
from pathlib import Path
import re
import subprocess
from tempfile import TemporaryDirectory

from check_fold_proof import (COPY, COUNT, ENDED, HERE, LINE_OK, ROWS_OK, FoldReader,
                              Unproved, changed, fold, need, recursive, without)
from check_premises import REVISION, build, snapshot
from probe_control import invoke


def prefix(src):
    """第1節の二つ専用。命題の正否はこの変換では決めない。"""
    decls = FoldReader(src.encode()).unit(".wh").declarations
    need(tuple(d.name for d in decls) == (
        "Parts", "scan", "written", "lines", "scanned", "exact"), "declarations")

    def simple(x):
        # 入力名の検査は fold()。呼び出し、捕捉、作用、途中での脱出などは扱わない。
        if isinstance(x, tuple):
            need(x[0] in {"body", "tail", "if", "=", "index", "record", "≔", "++", ".", "seq"},
                 "not a pure step")
            for child in x[1:]:
                simple(child)

    for decl, seq, state in [(decls[1], "src", "s"), (decls[2], "rows", "text")]:
        fold(decl, seq, state)
        simple(decl.body[1][1][-1])

    def replace(m):
        state, typ, init, seq, body = m.groups()
        name = {"src": "scan", "rows": "written"}[seq]
        return f"""    let n: ℕ ≔ ∑(k ∈ indices({seq})) 1
    if n = 0 then {init}
    else
        let i: ℕ ≔ n − 1
        let {state}: {typ} ≔ {name}([{seq}[j] | j ∈ indices({seq}) ∧ j < i])
{body}"""

    pattern = r"^    fold \((\w+): (\w+) ≔ ([^\n]+)\) \(i ∈ indices\((\w+)\)\) \{\n(.*?)\n    \}$"
    result, n = re.subn(pattern, replace, src, flags=re.M | re.S)
    need(n == 2, "two folds")
    return changed(result, "fn lines(", "impl fn lines(")


def programs():
    doc = (HERE / "fold-proof.md").read_text(encoding="utf-8")
    src, scan, scanned, exact = re.findall(r"^\x60{3}wheel\n(.*?)^\x60{3}$", doc, re.M | re.S)
    # 照合する例には、最終文字を毎回読む誤った更新を含めない。
    try:
        prefix(changed(src, "if src[i] =", "if src[(∑(j ∈ indices(src)) 1) − 1] ="))
    except Unproved as exc:
        assert str(exc) == "whole input"
    else:
        raise AssertionError("the update reads the whole input")

    longer = src
    for name, steps in (("scanned", scanned), ("exact", exact)):
        signature = f"proof {name}(src: Text)"
        assert steps.startswith(signature + " {")
        start = longer.index("\n{", longer.index(signature))
        end = longer.index("\n}", start) + 2
        longer = longer[:start] + "\n" + steps.split(") ", 1)[1].rstrip() + longer[end:]
    assert re.findall(r"^    post .*?(?=^    post |^\{)", src, re.M | re.S) == re.findall(
        r"^    post .*?(?=^    post |^\{)", longer, re.M | re.S)
    assert len(re.findall("^    post ", src, re.M)) == 9
    assert scan in prefix(src)
    return {"forward": (recursive(src), recursive(longer)), "prefix": (prefix(src), prefix(longer))}


def files(code):
    return {"rows.spec.wh": "fn lines(src: Text): Seq[Text]\n", "rows.wh": code}


def check(wheel, name, code, expect):
    result = invoke(wheel, files(code))
    report = result.stdout.strip()
    status = report.splitlines()[0] if report else ""
    if expect == "accept":
        ok = result.returncode == 0 and status == "accept"
        if "proof scanned(" in code:
            names = re.findall(r"^proof (\S+) ", report, re.M)
            ok = ok and names == ["rows.scanned", "rows.exact"]
    else:
        ok = result.returncode == 1 and status.startswith(f"reject {expect} rows.wh ")
    if not ok:
        raise AssertionError((name, expect, report, result.stderr))
    print(f"{name}: {status}")


def controls(wheel, code):
    checks = [
        ("initial", 'line ≔ "", rows ≔ []', 'line ≔ "x", rows ≔ []', "assert"),
        ("wrong order", "s.line ++ [src[i]]", "[src[i]] ++ s.line", "unproven"),
        ("lost row", "rows ≔ s.rows ++ [s.line]", 'rows ≔ s.rows ++ [""]', "unproven"),
        ("extra row", "rows ≔ s.rows ++ [s.line]", "rows ≔ s.rows ++ [s.line] ++ [s.line]", "unproven"),
        ("delimiter", r'if src[i] = "\n"[0]', r'if src[i] = "a"[0]', "unproven"),
        ("write", r'rows[i] ++ "\n"', r'rows[i] ++ "a"', "unproven"),
        ("finish", "else s.rows ++ [s.line]", "else s.rows", "unproven"),
        ("count", r'| src[i] = "\n"[0]', r'| src[i] = "a"[0]', "unproven"),
        ("rows", r'.rows[i][j] ≠ "\n"[0]', r'.rows[i][j] ≠ "a"[0]', "unproven"),
        ("line", r'.line[j] ≠ "\n"[0]', r'.line[j] ≠ "a"[0]', "unproven"),
        ("final rows", r'lines(src)[i][j] ≠ "\n"[0]', r'lines(src)[i][j] ≠ "a"[0]', "unproven"),
        ("same input", "scanned([src[i] | i ∈ indices(src) ∧ i < n − 1])", "scanned(src)", "proof"),
        ("wrong cut", "∧ i < n − 1]", "∧ i ≤ n − 1]", "unproven"),
        ("scan cycle", "scan([src[j] | j ∈ indices(src) ∧ j < i])", "scan(src)", "unproven"),
        ("write cycle", "written([rows[j] | j ∈ indices(rows) ∧ j < i])", "written(rows)", "unproven"),
    ]
    for label, old, new, expect in checks:
        check(wheel, label, changed(code, old, new), expect)
    for label, claim in [("copy", COPY), ("rows", ROWS_OK), ("line", LINE_OK), ("end", ENDED)]:
        check(wheel, "missing " + label, without(code, claim), "unproven")
    check(wheel, "without count", without(code, COUNT), "accept")


def samples():
    texts = ["".join(s) for n in range(5) for s in product("a字\n", repeat=n)]
    texts += ["a\n\n字🌕\r\n", "abc\r\ndef", '"', "a\\b"]
    rows = []
    for text in texts:
        parts = text.split("\n")
        rows.append(parts if parts[-1] else parts[:-1])
    normalized = [s + ("\n" if s and not s.endswith("\n") else "") for s in texts]
    # この版のコマンド入力に Text を渡せないため、照合する値をソースに置く。
    return len(texts), f"""
impl fn sample(): Seq[ℕ] {{
    let xs: Seq[Text] ≔ {json.dumps(texts, ensure_ascii=False)}
    let ys: Seq[Seq[Text]] ≔ {json.dumps(rows, ensure_ascii=False)}
    let zs: Seq[Text] ≔ {json.dumps(normalized, ensure_ascii=False)}
    [i | i ∈ indices(xs) ∧ (lines(xs[i]) ≠ ys[i] ∨ written(lines(xs[i])) ≠ zs[i])]
}}
"""


def execute(wheel, label, body):
    size, sample = samples()
    data = files(body)
    data["rows.spec.wh"] += "fn sample(): Seq[ℕ]\n"
    data["rows.wh"] += sample
    with TemporaryDirectory() as directory:
        root = Path(directory)
        for path, text in data.items():
            (root / path).write_text(text, encoding="utf-8")
        exe = root / "sample"
        for options in ([], ["--direct"]):
            c = subprocess.run([wheel, "emit", *options, root], stdout=subprocess.PIPE,
                               timeout=60, check=True)
            subprocess.run(["clang", "-std=c23", "-O0", "-x", "c", "-", "-o", exe],
                           input=c.stdout, timeout=60, check=True)
            run = subprocess.run([exe, "rows.sample"], capture_output=True, text=True,
                                 check=True, timeout=30)
            assert run.stdout.strip() == "ret []", (label, options, run.stdout, run.stderr)
        print(f"{label}: {size} inputs, both emit and emit --direct matched lines and written")


def compare(base, trial):
    cases = programs()
    for version, wheel in (("base", base), ("trial", trial)):
        for form, (original, longer) in cases.items():
            label = f"{version} {form}"
            body = original.split("proof scanned(")[0]
            accepted = version == "trial" and form == "prefix"
            check(wheel, label + " functions", body, "accept")
            check(wheel, label + " original proof", original, "unproven")
            check(wheel, label + " extended proof", longer, "accept" if accepted else "unproven")
            execute(wheel, label, longer if accepted else body)
    controls(trial, cases["prefix"][1])


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Run without -O.")
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--wheel", type=Path, default=HERE.parents[2] / "tmp/wheel/wheel",
                        help="二つの処理系をビルドする wheel")
    args = parser.parse_args()
    seed = args.wheel.resolve()
    with TemporaryDirectory() as folder:
        dest = Path(folder)
        package = snapshot(dest)
        print(f"wheel1 {REVISION}, built by {seed}", flush=True)
        build(seed, package, dest / "base")
        subprocess.run(["git", "apply", HERE / "fold.patch"], cwd=package, check=True)
        build(seed, package, dest / "trial")
        compare(dest / "base", dest / "trial")
