"""wheel1 の意味層をビルドし、独立な解釈器、仕様 05 の照合モデル、渡したコンパイラ、手で決めた答えと比べる。

    python3 -B wheel/wheel1/check_meaning.py <コンパイラの実行ファイル> [<clang の引数>...]

- 無作為なプログラム: 拒否には反例があること。受理したものは、命令列を machine.py で動かした出口と違反が、
  random_programs.py の解釈器とすべての入力で同じこと。
- 引数と束縛の所属: 受理、拒否、残る検査の位置をモデルと比べる。
- 下の RUNS: 命令列を動かした結果を、手で決めた答えと比べる。
- 上の三つ、下の WRITTEN とその字句を入れ替えたもの、wheel1 のソースの字句を入れ替えたもの:
  受理、拒否、未対応の別と、残る検査を、渡したコンパイラと比べる。
- 本体を調べる適合例: 状態、残る検査、呼び出しの結果を期待値と比べる。
- wheel1 の命令列を machine.py で動かし、生成 C の出力と比べる。

環境変数 SEED で無作為な入力を、SHOW で表示する食い違いの数を変える。
"""
import amount
from amount import CORES, QUICK, many, module
from collections import Counter
from concurrent.futures import ProcessPoolExecutor
import os
from pathlib import Path
import random
import shutil
import subprocess
import sys
import tempfile
import threading

HERE = Path(__file__).resolve().parent
sys.path[:0] = [str(HERE.parent / "design"), str(HERE)]
from case_model import observe  # noqa: E402
from check_conformance import DIRECTORY, canonical, package, read_json  # noqa: E402
from check_modules import InvalidModule  # noqa: E402
from check_parser import Shown  # noqa: E402
from check_types import closure, mutate, plain as typed_bodies, write  # noqa: E402
from machine import Machine, Stopped, plain, same_form, shown  # noqa: E402
import random_programs  # noqa: E402

PROGRAMS, BINDINGS, WRITTEN_CHANGES, TYPED_CHANGES, OWN_CHANGES = map(many, (1500, 800, 1500, 800, 300))

HEADER = """type S ≔ Box(ℕ, ℤ) | Row(Seq[S]) | Dot
type Only ≔ Only(ℤ)
type Small ≔ { n ∈ ℕ | n < 10 }
type Tiny ≔ { n ∈ Small | n > 0 }
record R { x: ℤ, size: ℕ }
record Q { r: R, few: Small }
fn id(n: ℤ): ℤ
    failed ⇔ false
    post result = n
fn any(n: ℤ): ℤ
    failed ⇔ false
fn up(n: ℤ): ℕ
    failed ⇔ false
fn some(n: ℤ): ℤ or none
    defined ⇔ n > 0
    failed ⇔ n < 0
    post result > n
fn maybe(n: ℤ): ℤ or none
fn seq(n: ℤ): Seq[ℕ]
    failed ⇔ false
fn make(n: ℤ): S
    failed ⇔ false
"""
SUPPLIED = """
impl fn id(n: ℤ): ℤ ≔ n
impl fn any(n: ℤ): ℤ ≔ n − 1
impl fn up(n: ℤ): ℕ { if n < 0 then 0 else n }
impl fn some(n: ℤ): ℤ or none { if n > 0 then n + 1 else if n < 0 then fail none else none }
impl fn maybe(n: ℤ): ℤ or none { if n = 2 then none else n }
impl fn seq(n: ℤ): Seq[ℕ] ≔ [0, 1]
impl fn make(n: ℤ): S ≔ Box(0, n)
"""
# 入力と結果の型、契約、本体、答え。答えは no-checks、checks、membership、contract、unsupported。
# defined と failed の条件は、呼び出し側で出口を分けるときにも使う。some の契約を写せば、検査は残らない。
# 示せず、反例も見つからない条件には、検査が残る。
WRITTEN = """
(n: ℤ): ℕ | | n | membership
(n: ℕ): ℕ | | n + 1 | no-checks
(n: ℕ): ℕ | | n − 1 | membership
(n: ℤ): ℕ | | if n ≥ 0 then n else −n | no-checks
(n: ℤ): ℕ | | if n > 0 then n − 1 else 0 | no-checks
(n: ℤ): ℕ | | any(n) | checks
(n: ℤ): ℕ | | up(n) | no-checks
(n: ℤ): ℕ | | id(3) | no-checks
(n: ℤ): ℕ | | let a: ℤ ≔ any(n); let b: ℕ ≔ a; b | checks
(n: ℤ): Small | | 9 | no-checks
(n: ℤ): Small | | 10 | membership
(n: Small): Small | | n | no-checks
(n: Small): ℕ | | n | no-checks
(n: Tiny): Small | | n − 1 | no-checks
(n: Small): Tiny | | n | membership
(n: Even): ℤ | | n | no-checks
(n: ℤ): Even | | n | membership
(n: ℤ): Tiny | | if n > 0 ∧ n < 10 then n else 1 | no-checks
(n: ℤ): Tiny | | any(n) | checks
(n: ℤ): ℤ | failed ⇔ false | n | no-checks
(n: ℤ): ℤ | failed ⇔ false | fail n | contract
(n: ℤ): ℤ | failed ⇔ n > 0 | if n > 0 then fail n else n | no-checks
(n: ℤ): ℤ | failed ⇔ n > 0 | if n > 1 then fail n else n | contract
(n: ℤ): ℤ | post result = n | n | no-checks
(n: ℤ): ℤ | post result = n | n + 1 | contract
(n: ℤ): ℤ | post result = n | id(n) | no-checks
(n: ℤ): ℤ | post result = n | any(n) | checks
(n: ℤ): ℤ | post result ≥ n; post result ≥ 0 | if n ≥ 0 then n else 0 | no-checks
(n: ℤ): ℤ or none | defined ⇔ n > 0 | if n > 0 then n else none | no-checks
(n: ℤ): ℤ or none | defined ⇔ n > 0 | n | contract
(n: ℤ): ℤ or none | defined ⇔ true | none | contract
(n: ℤ): ℤ or none | defined ⇔ n > 0; failed ⇔ n < 0; post result > n | some(n) | no-checks
(n: ℤ): ℤ or none | defined ⇔ n > 0 | maybe(n) | checks
(n: ℤ): ℕ or none | failed ⇔ n < 0 | let a: ℕ ≔ some(n)?; a | no-checks
(n: ℤ): ℕ or none | failed ⇔ n < 0 | let a: ℤ ≔ maybe(n)?; up(a) | checks
(n: ℤ): ℤ | post result > n | if let a: ℤ ≔ some(n) then a else n + 1 | no-checks
(n: ℤ): ℕ | | if let a: ℤ ≔ maybe(n) then a else 0 | checks
(xs: Seq[ℕ]): ℕ | | if 0 ∈ indices(xs) then xs[0] else 0 | no-checks
(xs: Seq[ℤ]): ℕ | | if 0 ∈ indices(xs) then xs[0] else 0 | membership
(xs: Seq[ℤ]): ℤ | | xs[0] | contract
(xs: Seq[ℕ], n: ℕ): Seq[ℕ] | | xs ++ [n, 1] | no-checks
(xs: Seq[ℕ], n: ℤ): Seq[ℕ] | | [n] | membership
(xs: Seq[ℕ], n: ℤ): ℤ | | let ys: Seq[ℤ] ≔ [n, 1] ++ xs; ys[1] | no-checks
(xs: Seq[ℕ], n: ℤ): ℕ | | let ys: Seq[ℕ] ≔ seq(n); if n ∈ indices(ys) then ys[n] + n else 0 | no-checks
(s: S): ℕ | | match s { Box(a, _) ↦ a; Row(_) ↦ 1; Dot ↦ 0 } | no-checks
(s: S): ℕ | | match s { Box(_, b) ↦ b; _ ↦ 0 } | membership
(n: ℤ): S | | Box(n, 0) | membership
(n: ℤ): S | | Box(up(n), n) | no-checks
(n: ℤ): S | | Box(any(n), n) | checks
(n: ℤ): S | | let Box(a, b) ≔ make(n)?; Box(a + 1, b) | no-checks
(n: ℤ): S | post result = Dot | let Box(_, _) ≔ make(n)?; Dot | checks
(o: Only): ℤ | post Only(result) = o | let Only(n) ≔ o; n | no-checks
(r: R): ℕ | | r.size | no-checks
(r: R): ℕ | | r.x | membership
(r: R): R | post result.x = r.x | R { x ≔ r.x, size ≔ r.size + 1 } | no-checks
(r: R): R | | R { x ≔ 0, size ≔ −1 } | membership
(r: R): R | | R { size ≔ any(1), x ≔ any(2) } | checks
(q: Q): ℕ | post result < 10 | q.few | no-checks
(q: Q): ℕ | | q.r.size + q.few | no-checks
(c: Char): ℕ | post result < 1114112 | let Code(n) ≔ c; n | no-checks
(c: Char): Text | | let Code(n) ≔ c; if n < 100 then [Code(n + 1)] else [c] | no-checks
(n: ℤ): Char | | Code(n) | contract
(n: ℤ): Bool | post result ⇔ n > 0 | n > 0 | no-checks
(n: ℤ): Bool | post result | n > 0 ∨ n ≤ 0 | no-checks
(n: ℤ): Bool | | any(n) > 0 ∧ up(n) > 1 ∨ n ∈ {1, 2} | no-checks
(n: ℤ): Bool | post result ⇒ n ≥ 0 | n ∈ ℕ | no-checks
(n: ℤ): ℕ | | (if n > 0 then n else 0) + 1 | no-checks
(n: ℤ): ℕ | | if n > 5 then probe(n − 1) else 5 | no-checks
(n: ℤ): ℤ | post result = 2 × n + 1 | n + id(n) + 1 | no-checks
(n: ℤ): ℤ | post 2 × result ≠ 3 | n | no-checks
(n: ℤ): ℕ | | let a: Bool ≔ n > 0 ∧ up(n) > 0; −1 | membership
(n: ℤ): ℕ | | let a: Bool ≔ n > 0 ∧ n < 9; −1 | membership
"""
# 入力と結果の型、契約、本体、呼び出しと結果。違反は型か節の名前だけを書く。
RUNS = """
(n: ℤ): ℤ | post result = n | if n > 3 then probe(n − 1) else n | 3: ret 3; 4: post; 5: post
(n: ℤ, m: ℤ): ℤ | failed ⇔ false | if n > 0 then probe(n − 1, m + n) else m | 4, 0: ret 10; 0, 7: ret 7
(n: ℤ, m: ℤ): ℤ | | if n > 0 then probe(m, n − 1) else m | 1, 0: ret 0; 2, 5: ret 3; 0, 9: ret 9
(n: ℤ): ℤ or none | defined ⇔ n < 9 | if n > 0 then probe(n − 1) else n | 0: ret 0; 5: ret 0; 9: defined
(n: ℤ): ℤ or none | | let a: ℤ ≔ maybe(n)?; fail a + 1 | 1: fail 2; 2: ret none
(n: ℤ): ℕ or none | | let a: ℤ ≔ some(n)?; a − 3 | 0: ret none; -1: fail none; 5: ret 3; 1: ℕ
(n: ℤ): ℤ | | if let a: ℤ ≔ maybe(n) then a × 2 else −7 | 2: ret -7; 3: ret 6
(n: ℤ): S | | let Box(a, b) ≔ (make(n))?; Row([Box(a + 1, b), Dot]) | 5: ret Row([Box(1, 5), Dot])
(n: ℤ): Bool | | n > 2 ∨ up(n) = 0 ∨ any(n) = 1 | 3: ret true; 0: ret true; 1: ret false; 2: ret true
(n: ℤ): ℤ | | (if n ∈ {1, 2} then any(n) else id(n) + 10) × 2 | 1: ret 0; 2: ret 2; 3: ret 26
(n: ℤ): Seq[ℕ] | | let ys: Seq[ℕ] ≔ seq(n); if n ∈ indices(ys) then ys ++ [ys[n] + 5] else [] | 0: ret [0, 1, 5]; 1: ret [0, 1, 6]; 2: ret []
(n: ℤ): R | | let r: R ≔ R { size ≔ 3, x ≔ n }; R { x ≔ r.size, size ≔ up(r.x) } | 4: ret R { x ≔ 3, size ≔ 4 }
(n: ℤ): R | | R { size ≔ any(n), x ≔ n } | 1: ret R { x ≔ 1, size ≔ 0 }; 0: ℕ
(n: ℤ): Tiny | | any(n) | 1: Tiny; 2: ret 1; 10: ret 9; 11: Tiny
(n: ℤ): Seq[ℕ] | | [any(n), 1] ++ [up(n)] | 1: ret [0, 1, 1]; 0: Seq[ℕ]
(n: ℤ): ℤ | | n × 123456789012345678901 − 0007 | 1: ret 123456789012345678894; -2: ret -246913578024691357809
(n: ℤ): ℤ | | n × n × n × n | 100000: ret 100000000000000000000; -3: ret 81
(n: ℤ): Text | | if n = 0 then "" else "日\\"\\\\\\n" ++ (if n > 1 then "é\\0😀" else "%d") | 1: ret "日\\"\\\\\\n%d"; 2: ret "日\\"\\\\\\né\\0😀"
(n: ℤ): Text | | if "a\\t" = "a" ++ [Code(9)] ∧ "ab" ≠ "ac" then "same" else "other" | 0: ret "same"
(n: ℤ): Bool | | [Box(0, n), Row([Dot])] = [make(n)] ++ [Row([Dot])] | 4: ret true
(n: ℤ): Q | | Q { few ≔ 3, r ≔ R { x ≔ n, size ≔ 1 } } | 2: ret Q { r ≔ R { x ≔ 2, size ≔ 1 }, few ≔ 3 }
"""

def text_of(signature, clauses, body):
    lines = body.replace("; ", "\n")
    # 異常終了の条件を書かない例は、どちらの出口も許す。
    kept = "".join(f"\n    {c}" for c in clauses.split("; ") if c) + ("" if "failed ⇔" in clauses.replace("post failed ⇔", "") else "\n    may fail")
    # 刻みの型は、使う例だけに入れる。
    steps = "type Even ≔ 2 × ℤ\n" if "Even" in signature else ""
    return {"m.spec.wh": f"{HEADER}{steps}fn probe{signature}{kept}\n",
            "m.wh": f"impl fn probe{signature} {{\n{lines}\n}}\n{SUPPLIED}"}


def runs():
    for line in RUNS.strip().split("\n"):
        signature, clauses, body, calls = [x.strip() for x in line.split(" |")]
        yield text_of(signature, clauses, body), ("m.wh",), [x.split(": ") for x in calls.split("; ")]


def by_hand(program, calls):
    machine = Machine(program)
    for args, want in calls:
        try:
            failed, has, v = machine.call("m", "probe", [int(x) for x in args.split(", ")])
            got = ("fail" if failed else "ret", plain(v) if has else "none")
        except Stopped as s:
            got = s.args[0][0].removeprefix("m.")
        if " " in want:
            way, value = want.split(" ", 1)
            number = value.removeprefix("-").isdigit()
            want = way, "none" if value == "none" else int(value) if number else same_form(Shown(value).value())
        if got != want:
            return f"probe({args}) is {want}, and wheel1 gives {got}"
    return None


def written():
    for line in WRITTEN.strip().split("\n"):
        signature, clauses, body, answer = [x.strip() for x in line.split(" |")]
        yield text_of(signature, clauses, body), ("m.wh",), answer


# 実行

def fails_typing(program, base):
    done = amount.run([program, "host.typing", "@paths", "@paths", "@roots"], cwd=base, stdout=subprocess.PIPE)
    return not done.stdout.startswith(b"ret Accepted")


def meant(program, base):
    done = amount.run([program, "host.program", "@paths", "@paths", "@roots"], cwd=base, stdout=subprocess.PIPE,
                          stderr=subprocess.PIPE)
    out = done.stdout.decode()
    if not out.startswith("ret ") or out == "ret none\n":
        return "crash", f"{done.returncode} {out[:200]} {done.stderr.decode()[-400:]}", None
    kind, x = Shown(out[4:]).value()
    if kind == "Unsound":
        reason, at = x["reason"][0], x["at"]
        way = "unsupported" if reason == "Unsupported" else reason.lower()
        return way, (x["what"], at["file"], at["at"]["byte"]), x["given"]
    rows = []
    for c in x["checks"]:
        rows.append(("check", name_of(c), c["kind"], shown(c["ty"]), c["at"]["file"], c["at"]["at"]["byte"]))
    for c in x["kept"]:
        rows.append(("spared" if c["spared"] else "contract", name_of(c), c["kind"], c["at"]["file"], c["at"]["at"]["byte"]))
    return "accept", rows, x


def name_of(c):
    return f"{c['module'].removesuffix('.spec.wh').removesuffix('.wh')}.{c['name']}"


def given(compiler, base, roots):
    options = [x for r in roots if not r.endswith(".spec.wh") for x in ("--root", r)]
    done = amount.run([compiler, "check", *options, "."], cwd=base, stdout=subprocess.PIPE, stderr=subprocess.PIPE)
    lines = [x.split(" ") for x in done.stdout.decode().splitlines()]
    if not lines:
        return "crash", done.stderr.decode()
    if lines[0][0] == "accept":
        # 証明の行は、残した検査ではない。
        return "accept", [(*x[:-1], int(x[-1])) for x in lines[1:] if x[0] != "proof"]
    return (lines[0][1], (lines[0][2], int(lines[0][3]))) if lines[0][0] == "reject" else ("unsupported", done.stderr.decode())


def near(kind, mine, other):
    """引数と項目の位置は、前の世代と違うことがある。"""
    return mine == other or kind in ("argument", "field") and mine < other


def same_rows(a, b):
    key = lambda x: (x[0] != "check", x[:-1])  # noqa: E731
    a, b = sorted(a, key=key), sorted(b, key=key)
    return len(a) == len(b) and all(x[:-1] == y[:-1] and near(x[2], x[-1], y[-1]) for x, y in zip(a, b))


def against_given(a, b):
    """食い違いがなければ、数えるための分類"""
    (mine, detail, _), (other, place) = a, b
    if "crash" in (mine, other):
        return None
    if mine == "accept":
        return "accept" if other == "accept" and same_rows(detail, place) else "wheel1 decides more" if other == "unsupported" else None
    if mine in ("membership", "contract"):
        what, file, byte = detail
        if other == mine and file == place[0] and near(what, byte, place[1]):
            return "same reject"
        return "wheel1 decides more" if other == "unsupported" else None
    if mine == "unsupported":
        return "unsupported" if other not in ("accept", "membership", "contract") else None
    return "reject before this" if other != "accept" else None


def shown_input(f, given):
    """拒否と一緒に示した入力。小さい入力の範囲の外にもある。"""
    found = dict(x.split(" value ") for x in given)
    if set(found) != {n for n, _ in f.params} or any((found[n] in ("true", "false")) != (t == "Bool") for n, t in f.params):
        return []
    return [tuple(found[n] == "true" if t == "Bool" else int(found[n].replace("−", "-")) for n, t in f.params)]


def by_interpreter(seed, a):
    """拒否には反例があり、受理したものは同じように動く。"""
    p = random_programs.Program(seed)
    kind, detail, program = a
    if kind == "unsupported":
        return None
    if kind in ("membership", "contract"):
        what, _, byte = detail
        for f in p.functions:
            for args in p.inputs(f) + shown_input(f, program):
                got = p.outcome(f, args)
                if len(got) == 2 and (got[0] == "ℕ") == (kind == "membership") and got[1] in (byte, None):
                    return None
        return f"no input breaks {detail}"
    if kind != "accept":
        return f"rejected: {kind} {detail}"
    machine = Machine(program)
    for f in p.functions:
        for args in p.inputs(f):
            want = p.outcome(f, args)
            try:
                got = machine.call("m", f.name, args)
            except Stopped as s:
                got = s.args[0][0], s.args[0][1][1]
                if len(want) == 2 and want[1] is None:
                    want = want[0], got[1]
            if got != want:
                return f"{f.name}{args} is {want}, and wheel1 gives {got}"
    return None


def by_model(files, roots, a):
    try:
        model = observe({"files": files, "inspect": "functions", "roots": list(roots)})
    except InvalidModule as problem:
        return str(problem) if a[0] == "accept" else None
    except ValueError as problem:
        # モデルは let のほかの検査の位置を答えない。
        place = str(problem).split(": ")[-1]
        found = a[0] == "accept" and any(x[2] == ("argument" if "(" in place else place) for x in a[1])
        return None if found or a[0] == "unsupported" else str(problem)
    kind, detail, _ = a
    if model["status"] == "reject":
        # 型と所属の両方に誤りがあれば、wheel1 は型を先に答える。
        # 前の呼び出しが終わるとは限らないときの違反は、未対応と答える。
        # 前の呼び出しが終わらなければ違反の位置に届かないので、wheel1 は実行時の検査を残す。モデルは定数の違反を届くものとして答える。
        waits = kind == "accept" and model.get("rule") == "membership" and len(detail) > 0
        return None if waits or kind not in ("accept", "contract") else str(model)
    lets = [x[-1] for x in detail if x[2] == "let"] if kind == "accept" else []
    return None if kind == "unsupported" or kind == "accept" and lets == [c["byte"] for c in model["checks"]] else str(model)


def compare(item):
    compiler, program, folder, index, way, files, roots, extra = item
    base = Path(folder, str(index))
    write(base, files, roots)
    (base / "paths").write_text("\n".join(sorted(files)))
    (base / "roots").write_text("\n".join(roots))
    a = meant(program, base)
    b = given(compiler, base, roots)
    kind, problem = against_given(a, b), None
    if kind is None and a[0] == "unsupported" and b[0] in ("membership", "contract") and fails_typing(program, base):
        kind = "types first"
    shutil.rmtree(base)
    if kind is None:
        problem = f"given: {b}"
    elif way == "random":
        problem = by_interpreter(extra, a)
    elif way == "bindings":
        problem = by_model(files, roots, a)
    elif way == "runs":
        problem = by_hand(a[2], extra) if a[0] == "accept" else "expected to be accepted"
    elif way == "written":
        got = ("checks" if a[1] else "no-checks") if a[0] == "accept" else a[0]
        problem = None if got == extra else f"expected {extra}"
    return way, kind, problem, f"{a[0]} {str(a[1])[:700]}"


def inputs():
    seed = int(os.environ.get("SEED", "1"))
    r = random.Random(seed)
    out = []
    for i in range(seed * 100000, seed * 100000 + PROGRAMS):
        out.append(("random", random_programs.Program(i).files, ("m.wh",), i))
    for i in range(seed * 100000, seed * 100000 + BINDINGS):
        out.append(("bindings", random_programs.bindings(i), ("client.wh",), None))
    answers = list(written())
    out += [("written", files, roots, answer) for files, roots, answer in answers]
    out += [("runs", *x) for x in runs()]
    for _ in range(WRITTEN_CHANGES):
        files, roots, _ = r.choice(answers)
        out += [("changed", f, roots, None) for f in changed(r, files, "\n" + SUPPLIED)]
    bodies = list(typed_bodies())
    for _ in range(TYPED_CHANGES):
        files, roots = r.choice(bodies)
        out += [("typed", f, roots, None) for f in changed(r, files, "\n}\n", 1)]
    own = amount.texts()
    parts = [(closure(own, p), (p,)) for p in sorted(own) if "/" not in p and not p.endswith(".spec.wh") and len(own[p]) < 25000]
    for _ in range(OWN_CHANGES):
        files, roots = r.choice(parts)
        out += [("own", f, roots, None) for f in mutate(r, files, roots[0], 1)]
    return out


def changed(r, files, end, keep=0):
    """本体だけを変え、後の補助の関数は変えない。契約も四回に一回変える。"""
    head, tail = files["m.wh"].split(end, 1)
    if keep:
        head, end = head + "\n}", "\n"
    if not keep and r.random() < .25 and "\n    " in files["m.spec.wh"].split("fn probe")[1]:
        first, probe = files["m.spec.wh"].split("fn probe")
        signature, clauses = probe.split("\n", 1)
        for f in mutate(r, {"c": clauses}, "c", 1):
            yield {**files, "m.spec.wh": f"{first}fn probe{signature}\n{f['c']}"}
        return
    for f in mutate(r, {"m.wh": head}, "m.wh", 1):
        yield {**files, "m.wh": f["m.wh"] + end + tail}


# wheel1 自身

def run_own(program):
    """wheel1 の命令列を動かし、生成 C と同じ値になることを確かめる。"""
    names = sorted(amount.texts())
    small = ["code.spec.wh", "names.spec.wh", "source.spec.wh", "source.wh"]
    with tempfile.TemporaryDirectory(prefix="wheel1-") as folder:
        base = Path(folder)
        write(base, {n: (HERE / n).read_text() for n in names}, ())
        (base / "paths").write_text("\n".join(names))
        (base / "small").write_text("\n".join(small))
        (base / "roots").write_text("")
        (base / "broken.wh").write_text("fn f(n: ℤ): ℕ {\n  if n > 0 then \"\\q\" else\n")
        kind, detail, meaning = meant(program, base)
        if kind != "accept":
            sys.exit(f"wheel1 does not accept itself: {kind} {detail}")
        machine = Machine(meaning)
        data = {n: tuple((base / n).read_bytes()) for n in [*names, "small", "roots", "broken.wh"]}
        many = tuple(data[n] for n in small)
        runs = [("lexer", "lex", ["@source.wh"], [data["source.wh"]]), ("lexer", "lex", ["@broken.wh"], [data["broken.wh"]]),
                ("host", "check", ["@small", "@small", "@roots"], [data["small"], many, data["roots"]]),
                ("host", "typing", ["@small", "@small", "@roots"], [data["small"], many, data["roots"]]),
                ("host", "program", ["@small", "@small", "@roots"], [data["small"], many, data["roots"]])]
        for module, name, written_args, args in runs:
            done = amount.run([program, f"{module}.{name}", *written_args], cwd=base, stdout=subprocess.PIPE, check=True)
            failed, has, v = machine.call(module, name, args)
            if failed or not has or same_form(Shown(done.stdout.decode()[4:]).value()) != plain(v):
                sys.exit(f"wheel1's own steps give another value for {module}.{name}")
    return len(meaning["functions"]), len(runs)


# 適合例

def exit_of(machine, function, args):
    try:
        failed, has, v = machine.call(*function.split("."), args)
    except Stopped as s:
        return {"violation": s.args[0][0], "file": s.args[0][1][0], "byte": s.args[0][1][1]}
    return ("fail " if failed else "ret ") + (random_programs.show(v).replace("−", "-") if has else "none")


def run_cases(program):
    """本体を調べる適合例の、状態、残る検査、呼び出しの結果"""
    cases = {k: c for k, c in read_json(DIRECTORY / "cases.json").items() if c["inspect"] == "functions"}
    for name, case in cases.items():
        request, want = package(case), case["expect"]
        with tempfile.TemporaryDirectory(prefix="wheel1-") as folder:
            base = Path(folder)
            roots = request.get("roots", [])
            write(base, request["files"], roots)
            (base / "paths").write_text("\n".join(sorted(request["files"])))
            (base / "roots").write_text("\n".join(roots))
            status, detail, meaning = meant(program, base)
        got = {"status": "accept" if status == "accept" else "unsupported" if status == "unsupported" else "reject"}
        if status == "accept":
            got["checks"] = [dict(zip(("function", "kind", "type", "file", "byte"), x[1:])) for x in detail if x[0] == "check"]
            if "calls" in request:
                machine = Machine(meaning)
                got["exits"] = [exit_of(machine, f, args) for f, *args in request["calls"]]
        elif want.get("rule") == "membership":
            got["rule"] = status
        else:
            # ほかの拒否の理由と位置は check_types.py などが比べる。
            want = {"status": want["status"]}
        if canonical(got) != canonical(want):
            sys.exit(f"{name}\nexpected {want}\nwheel1:  {got}")
    return len(cases)


def main():
    if len(sys.argv) < 2:
        sys.exit(__doc__)
    every = inputs()
    compiler = Path(sys.argv[1]).resolve()
    with tempfile.TemporaryDirectory(prefix="wheel1-") as folder:
        program = module(sys.argv[1], sys.argv[2:])
        with ProcessPoolExecutor(CORES) as pool:
            results = list(pool.map(compare, [(compiler, program, folder, i, *x) for i, x in enumerate(every)], chunksize=4))
        different = [(x, r) for x, r in zip(every, results) if r[2]]
        for (way, files, roots, _), (_, _, problem, a) in different[:int(os.environ.get("SHOW", "5"))]:
            body = files[roots[0]].replace(SUPPLIED, "")
            spec = files.get(roots[0].replace(".wh", ".spec.wh"), "").replace(HEADER, "")
            print(f"--- {way}\n{spec if len(spec) < 3000 else ''}{body[:1500]}\nwheel1: {a}\n{problem}")
        if different:
            sys.exit(f"{len(different)} of {len(every)} inputs differ: {dict(Counter(x[0] for x, _ in different))}")
        own, cases = (0, 0) if QUICK else run_own(program), run_cases(program)
    for way in dict.fromkeys(r[0] for r in results):
        counts = Counter(r[1] for r in results if r[0] == way)
        print(f"{way}:", ", ".join(f"{k} {n}" for k, n in sorted(counts.items())))
    print(f"wheel1 meaning: {len(every)} inputs, wheel1 accepted, {own[0]} functions run as {own[1]} calls, "
          f"{cases} conformance cases")


if __name__ == "__main__":
    sys.setrecursionlimit(1000000)
    threading.stack_size(512 * 1024 * 1024)
    thread = threading.Thread(target=main)
    failed = []
    threading.excepthook = lambda x: failed.append(x.exc_value) or (x.exc_type is not SystemExit and sys.__excepthook__(*x[:3]))
    thread.start()
    thread.join()
    if failed:
        sys.exit(failed[0].code if isinstance(failed[0], SystemExit) else 1)
