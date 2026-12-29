"""行分割の proof を読む実験。扱わない宣言・式は未証明とする。"""
import argparse
import re
import subprocess
from tempfile import TemporaryDirectory
from pathlib import Path

from check_fold import FoldReader, HERE, LF, ROWS, TEXT, CHAR
from check_expressions import parse
from check_names import provide


class Unproved(Exception):
    pass


def need(ok, reason):
    if not ok:
        raise Unproved(reason)


# この例で扱う命題。どの命題を要求し、帰納の仮定として使うかは proof が決める。
END = r'0 ∉ indices(src) ∨ src[(∑(i ∈ indices(src)) 1) − 1] = "\n"[0]'
STOP = parse("scan(src)↓")
COPY = parse("written(scan(src).rows) ++ scan(src).line = src")
ROWS_OK = parse(r'∀i ∈ indices(scan(src).rows). ∀j ∈ indices(scan(src).rows[i]). scan(src).rows[i][j] ≠ "\n"[0]')
LINE_OK = parse(r'∀j ∈ indices(scan(src).line). scan(src).line[j] ≠ "\n"[0]')
COUNT = parse(r'(∑(i ∈ indices(scan(src).rows)) 1) = (∑(i ∈ indices(src) | src[i] = "\n"[0]) 1)')
ENDED = parse(f'scan(src).line = "" ⇔ ({END})')
FINAL = parse(f'written(lines(src)) = (if {END} then src else src ++ "\\n")')
CLEAN = parse(r'∀i ∈ indices(lines(src)). ∀j ∈ indices(lines(src)[i]). lines(src)[i][j] ≠ "\n"[0]')
SHORTER = parse("[src[i] | i ∈ indices(src) ∧ i < n − 1]")
PRIOR = object()  # written(以前の完成行)。長さも内容も仮定しない。


def term(node, env):
    """連結を平坦化する。記号を含む文字列は、非空な断片の組で表す。"""
    match node:
        case '""':
            return ()
        case '"\\n"':
            return (LF,)
        case ("index", '"\\n"', "0"):
            return LF
        case ("index", "src" | "rows" as source, "i"):
            return env[source, "i"]
        case str(name) if name in env:
            return env[name]
        case ("body", ("tail", e)):
            return term(e, env)
        case ("record", "Parts", ("≔", "line", line), ("≔", "rows", rows)):
            return {"line": term(line, env), "rows": term(rows, env)}
        case (".", "s", field) if field in ("line", "rows"):
            return env["s"][field]
        case ("seq", *items):
            return tuple(term(x, env) for x in items)
        case ("++", left, right):
            return term(left, env) + term(right, env)
        case ("if", ("=", a, b) as test, yes, no) if test in (
            parse(r'src[i] = "\n"[0]'), parse('s.line = ""')
        ):
            return term(yes if term(a, env) == term(b, env) else no, env)
    raise Unproved(f"unsupported expression {node}")


def fold(decl, source, state):
    # ここで扱う等式は純粋な直返しに限る。範囲外で入力名を読めるのは入力[i]だけ。
    _, (kind, loop) = decl.body
    need(kind == "tail" and loop[0] == "fold" and not decl.contracts, "not a direct fold")
    _, ((name, _, init),), i, domain, step = loop
    need((name, i, domain) == (state, "i", ("call", "indices", source)), "bindings")

    def stable(e):
        if e == ("index", source, i):
            return True
        if isinstance(e, tuple):
            return all(stable(x) for x in e)
        return e != source

    # 初期値はこの例では閉じた値に限る。入力[i] も初期化には使えない。
    def closed(e):
        if isinstance(e, tuple):
            return all(closed(x) for x in e)
        return e not in {source, i, state}

    need(closed(init) and stable(step), "whole input")
    return term(init, {}), lambda prev, item: term(step, {state: prev, (source, i): item})


def claims(proof):
    need(proof.kind == "proof" and all(k == "post" for k, _ in proof.contracts), "proof clauses")
    return {p for _, p in proof.contracts}


def verify(src):
    unit = FoldReader(src.encode()).unit(".wh")
    parts, scan, written, lines, scanned, exact = unit.declarations
    need(tuple(d.name for d in unit.declarations) == (
        "Parts", "scan", "written", "lines", "scanned", "exact"), "declarations")
    empty, more = fold(scan, "src", "s")
    blank, append = fold(written, "rows", "text")
    need(blank == (), "written base")
    need(lines.body[1] == ("let", (":", "s", "Parts"), ("call", "scan", "src"))
         and len(lines.body) == 3 and lines.body[2][0] == "tail", "lines")
    need(scanned.body == ("steps", ("let", (":", "n", "ℕ"), parse("∑(i ∈ indices(src)) 1")),
                          ("if", ("=", "n", "0"), ("assert", "true"), ("proof", "scanned", SHORTER))),
         "induction needs a strictly shorter prefix")
    need(exact.body == ("steps", ("proof", "scanned", "src")), "missing proof call")
    facts, goals = claims(scanned), claims(exact)

    def write(rows):
        # written(prefix ++ [row]) にも同じ一段の展開を適用する。
        out = blank
        for row in rows:
            if row is ROWS:
                need(not out, "previous rows must be first")
                out = (PRIOR,)
            else:
                out = append(out, row)
        return out

    def clean(line, given):
        return all(ch is CHAR or (ch is TEXT and LINE_OK in given) for ch in line)

    def clean_rows(rows, given):
        return all(ROWS_OK in given if r is ROWS else clean(r, given) for r in rows)

    def stage(label, s, prefix, previous, ch):
        # 帰納の仮定は短い入力にだけ適用する。空の場合は一切使えない。
        given = facts if previous else set()
        done, tail = s["rows"], s["line"]
        preserved = (not previous or COPY in given) and write(done) + tail == prefix
        counted = (not previous or COUNT in given) and done.count(ROWS) == int(previous)
        counted = counted and len(done) - int(previous) == int(ch == LF)
        # term が扱えるのは必ず値を返す有限の式だけ。帰納段では、直前の
        # 呼び出しも停止すると示してから、その値に本体を一度適用する。
        stopped = (not previous or STOP in given) and isinstance(done, tuple) and isinstance(tail, tuple)
        need(stopped, label + ": no state")
        checks = {STOP: stopped, COPY: preserved, COUNT: counted,
                  ROWS_OK: clean_rows(done, given), LINE_OK: clean(tail, given),
                  ENDED: (not tail) == (not previous or ch == LF)}
        for claim in facts:
            need(checks.get(claim), f"{label}: {claim}")

    stage("initial", empty, (), False, None)
    for tail in ((), (TEXT,)):
        old = {"rows": (ROWS,), "line": tail}
        for ch in (LF, CHAR):
            stage("newline" if ch == LF else "ordinary", more(old, ch),
                  (PRIOR,) + tail + (ch,), True, ch)

        # exact は証明済みの scanned の post だけを使う。
        answer = term(lines.body[2][1], {"s": old})
        checks = {parse("lines(src)↓"): STOP in facts,
                  FINAL: {COPY, ENDED} <= facts and write(answer) == (PRIOR,) + tail + ((LF,) if tail else ()),
                  CLEAN: clean_rows(answer, facts)}
        for goal in goals:
            need(checks.get(goal), f"finish: {goal}")
    return facts, goals


def changed(src, old, new):
    need(src.count(old) == 1, old)
    return src.replace(old, new)


def without(src, claim):
    # 一つの post 全体を消し、改行で続く部分だけが残らないようにする。
    parts = re.split(r"(?=^    post |^\{)", src, flags=re.M)
    kept = [p for p in parts if not (p.startswith("    post ") and parse(p.strip()[5:]) == claim)]
    assert len(kept) + 1 == len(parts)
    return "".join(kept)


def examples(src):
    facts, goals = verify(src)
    assert len(facts) == 6 and len(goals) == 3
    print("scan: base, both branches and finish proved in the model")
    # 行数は他の証明から独立。行数だけでは中身の取り違えに気付かない。
    assert len(verify(without(src, COUNT))[0]) == 5
    dropped = changed(src, "rows ≔ s.rows ++ [s.line]", 'rows ≔ s.rows ++ [""]')
    only_count = dropped
    for fact in (COPY, ROWS_OK, LINE_OK, ENDED, FINAL, CLEAN):
        only_count = without(only_count, fact)
    assert verify(only_count)[0] == {STOP, COUNT}
    for label, text, where in [
        ("initial", changed(src, "rows ≔ []", 'rows ≔ [""]'), "initial"),
        ("missing text", dropped, "newline"),
        ("wrong order", changed(src, "s.line ++ [src[i]]", "[src[i]] ++ s.line"), "ordinary"),
        ("finish", changed(src, "else s.rows ++ [s.line]", "else s.rows"), "finish"),
        ("render", changed(src, 'rows[i] ++ "\\n"', 'rows[i]'), "newline"),
        ("no decrease", changed(src, "[src[i] | i ∈ indices(src) ∧ i < n − 1]", "src"), "induction"),
        ("no lemma", changed(src, "    scanned(src)\n", "    assert true\n"), "missing proof"),
        ("look ahead", changed(src, "if src[i] =", "if src[(∑(j ∈ indices(src)) 1) − 1] ="), "whole input"),
        ("no copy", without(src, COPY), "finish"),
        ("no row condition", without(src, ROWS_OK), "finish"),
        ("no line condition", without(src, LINE_OK), "newline"),
        ("no suffix condition", without(src, ENDED), "finish"),
    ]:
        try:
            verify(text)
        except Unproved as exc:
            assert str(exc).startswith(where), (label, exc)
        else:
            raise AssertionError(label)
        print(f"{label}: blocked at {where}")

    # 最終文字を見て区切る誤った関数。短い列の状態を再利用できない。
    def bad(part, complete, state=("", ())):
        line, rows = state
        for c in part:
            if complete[-1] == LF:
                line, rows = "", rows + (line,)
            else:
                line += c
        return line, rows

    assert bad("a\n", "a\n") == ("", ("", ""))
    assert bad("\n", "a\n", bad("a", "a")) == ("", ("a",))


def recursive(src):
    """比較用。上の二つの純粋な fold から各一段の式を取り出し、末尾再帰に置く。"""
    def replace(m):
        state, typ, init, seq, body = m.groups()
        seqtype, helper = {"src": ("Text", "scanFrom"), "rows": ("Seq[Text]", "writtenFrom")}[seq]
        return f"""    {helper}({seq}, 0, {init})
}}

fn {helper}({seq}: {seqtype}, i: ℕ, {state}: {typ}): {typ} {{
    if i ∉ indices({seq}) then {state}
    else
        let more: {typ} ≔
{body}
        {helper}({seq}, i + 1, more)"""

    pattern = r"^    fold \((\w+): (\w+) ≔ ([^\n]+)\) \(i ∈ indices\((\w+)\)\) \{\n(.*?)\n    \}$"
    source, count = re.subn(pattern, replace, src, flags=re.M | re.S)
    assert count == 2
    return source.replace("fn lines(", "impl fn lines(")


def compare(src, wheel):
    main, proofs = recursive(src).split("proof scanned(")
    for name, body in (("functions", main), ("proofs", main + "proof scanned(" + proofs)):
        files = {"rows.spec.wh": "fn lines(src: Text): Seq[Text]", "rows.wh": body}
        provide(files)
        if not wheel:
            continue
        with TemporaryDirectory() as directory:
            for path, text in files.items():
                (Path(directory) / path).write_text(text, encoding="utf-8")
            run = subprocess.run([wheel, "check", directory], capture_output=True, text=True, timeout=30)
            print(name, run.stdout.strip(), run.stderr.strip())
            if run.returncode:
                if name == "functions" or not run.stdout.startswith(("reject unproven", "unsupported")):
                    run.check_returncode()


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Run without -O.")
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--wheel", type=Path, help="比較用の末尾再帰版を実際の wheel check にも渡す")
    args = parser.parse_args()
    text = (HERE / "fold-proof.md").read_text(encoding="utf-8")
    program, = re.findall(r"^\x60{3}wheel\n(record Parts.*?)^\x60{3}$", text, re.M | re.S)
    examples(program)
    compare(program, args.wheel)
