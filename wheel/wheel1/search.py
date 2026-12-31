"""関数の入力を順に調べる。途中で止めても、記録があれば続きから始める。

    python3 -B wheel/wheel1/search.py [--inputs <件数>] [--candidates <件数>] [--seconds <秒>] [--record <ファイル>] [--direct]
        <wheel1 の実行ファイル> <関数> <フォルダ> [<clang の引数>...]

wheel1 の search が出した C をビルドし、番号の範囲を区切って動かす。一行目に
<結果> new <今回完了した件数> reused <記録から引き継いだ件数> excluded <型や契約に合わない候補の数>
repeated <前と同じ経路になる番号の数> next <次の番号> を続けて書き、反例があれば、違反の行と、引数と操作の行を続ける。
関数の書き方と結果の意味は emit.spec.wh にある。結果が conditional なら、関数の引数が残りの引数にも許される答えを持つと仮定した違反で、
命題を否定できない。仮定は assumed の行に書く。

記録は、生成した C の全文、Clang の版、引数が同じときだけ使う。関数、契約、依存先、wheel1 のどれかが変われば C が変わり、
最初から調べ直す。証明の結果は保存しない。前に反例があれば、その番号を先に試す。
"""
import argparse
from hashlib import sha256
import json
import os
from pathlib import Path
import subprocess
import sys
import tempfile

CC = os.environ.get("CC", "clang")
BATCH = 50000
# 違反に至る入力を見つけた結果。conditional は、関数の引数が残りの引数にも許される答えを持つと仮定した違反
FOUND = ("counterexample", "conditional")


def fresh(key):
    return {"key": key, "next": 0, "checked": 0, "excluded": 0, "repeated": 0, "reach": 1, "failed": None}


def load(path, key):
    """今回の C に使える記録。読めないものと、別の C のものは使わない。"""
    try:
        old = json.loads(Path(path).read_text())
        numbers = [old[k] for k in ("next", "checked", "excluded", "repeated", "reach")]
        if not all(type(n) is int and n >= 0 for n in numbers) or numbers[0] != sum(numbers[1:4]) or numbers[4] == 0:
            return fresh(key), None
        failed = old["failed"] if type(old["failed"]) is int and old["failed"] >= 0 else None
    except (OSError, ValueError, KeyError, TypeError):
        return fresh(key), None
    return (old if old["key"] == key else fresh(key)), failed


def save(path, state):
    if path:
        part = Path(f"{path}.part")
        part.write_text(json.dumps(state))
        os.replace(part, path)


def step(program, first, inputs, candidates, seconds, reach=1):
    """終わらないか異常終了した範囲は None。どの入力かは分からないので、一件も完了に数えない。"""
    try:
        done = subprocess.run([program, str(first), str(inputs), str(candidates), str(reach)], stdout=subprocess.PIPE, timeout=seconds)
    except subprocess.TimeoutExpired:
        return None
    lines = done.stdout.decode().splitlines()
    if done.returncode == 0 and len(lines) == 1:
        status, *numbers = lines[0].split(" ")
        return status, *map(int, numbers), []
    if done.returncode == 1 and len(lines) >= 2 and lines[0].startswith("violation ") and lines[1].startswith("counterexample "):
        # 残りの引数にも許される答えがあると仮定しただけの応答では、違反を確定できない。
        status = "conditional" if any(line.startswith("assumed ") for line in lines) else "counterexample"
        return status, *map(int, lines[1].split(" ")[1:]), [lines[0], *lines[2:]]
    if done.returncode == 1 and lines and lines[0].startswith("unanswered "):
        return "unanswered", *map(int, lines[0].split(" ")[1:]), lines[1:]
    return None


def search(program, state, failed, inputs, candidates, seconds, record):
    new, tried, status, detail = 0, 0, "incomplete", []
    if failed is not None and failed >= state["next"]:
        again = step(program, failed, 1, 1, seconds)
        if again and again[0] in FOUND:
            state["failed"] = failed
            save(record, state)
            return again[0], 0, again[6]
    while True:
        got = step(program, state["next"], min(BATCH, inputs - new), min(BATCH, candidates - tried), seconds, state["reach"])
        if got is None:
            return "incomplete", new, ["stopped: an input from this number on did not finish"]
        status, state["next"], checked, excluded, repeated, state["reach"], detail = got
        new += checked
        tried += checked + excluded + repeated
        state["checked"] += checked
        state["excluded"] += excluded
        state["repeated"] += repeated
        state["failed"] = state["next"] if status in FOUND else None
        save(record, state)
        if status in (*FOUND, "unanswered", "exhaustive") or new >= inputs or tried >= candidates or checked + excluded + repeated == 0:
            return status, new, detail


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--inputs", type=int, default=100000)
    parser.add_argument("--candidates", type=int, default=10000000)
    parser.add_argument("--seconds", type=float, default=60)
    parser.add_argument("--record")
    parser.add_argument("--direct", action="store_true")
    parser.add_argument("compiler")
    parser.add_argument("target")
    parser.add_argument("folder")
    parser.add_argument("flags", nargs=argparse.REMAINDER)
    a = parser.parse_args()
    made = subprocess.run([a.compiler, "search", *(["--direct"] if a.direct else []), a.target, a.folder], stdout=subprocess.PIPE)
    if made.returncode:
        sys.stdout.buffer.write(made.stdout)
        sys.exit(made.returncode)
    flags = ["-std=c23", "-Wall", "-Wextra", "-Werror", *(a.flags or ["-O2"])]
    version = subprocess.run([CC, "--version"], stdout=subprocess.PIPE, check=True).stdout
    key = sha256(b"\0".join([made.stdout, version, *(f.encode() for f in flags)])).hexdigest()
    state, failed = load(a.record, key) if a.record else (fresh(key), None)
    reused = state["checked"]
    with tempfile.TemporaryDirectory(prefix="wheel-search-") as folder:
        Path(folder, "p.c").write_bytes(made.stdout)
        subprocess.run([CC, *flags, "-o", Path(folder, "p"), Path(folder, "p.c")], check=True)
        status, new, detail = search(Path(folder, "p"), state, failed, a.inputs, a.candidates, a.seconds, a.record)
    print(f"{status} new {new} reused {reused} excluded {state['excluded']} repeated {state['repeated']} next {state['failed'] if state['failed'] is not None else state['next']}")
    print("".join(f"{line}\n" for line in detail), end="")
    sys.exit(1 if status in (*FOUND, "unanswered") else 0)


if __name__ == "__main__":
    main()
