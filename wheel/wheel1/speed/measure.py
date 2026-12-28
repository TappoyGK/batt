"""命中処理の 8 条件で、手書き版 hand.c と wheel1 の生成版を比べ、時間とピークメモリを判定する。

    python3 -B wheel/wheel1/speed/measure.py <wheel1 の実行ファイル> <結果を書くファイル>

手順と判定の規則は wheel/wheel0/optimization.md の「実用性能の測定手順」に従う。
- 測る前に、両方の版の答えを drive.c が独立の計算と照合する。
- 予備実行で、両方の版が FLOOR 以上かかる反復数を条件ごとに決める。以後は変えない。
- 一回の試行は一つの新しいプロセス。手書き版と生成版を一対とし、先に動かす側を交互に入れ替えて PAIRS 対。
  開始順を逆にしてもう一組。時間とピークメモリは別の試行で測る。
- 値と実行順は、除かずに全部を結果のファイルに書く。

結果のファイルを渡して --judge を付けると、測らずに同じ値から判定だけをやり直す。
ほかの重い処理を止めてから動かすこと。3 分ほどかかる。
"""
import hashlib
import platform
import subprocess
import sys
import tempfile
from datetime import datetime, timedelta, timezone
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
FLAGS = ["-std=c23", "-O3"]
PAIRS, FLOOR, PEAK_TIMES, COUNT_TIMES = 31, 110_000_000, 100, 9
RANKS = 10, 16, 22
CASES = [(call, players, to) for players in (64, 4096) for to in ("even", "one") for call in ("advance", "replay")]
PAGE = int(subprocess.run(["sysctl", "-n", "hw.pagesize"], capture_output=True, text=True, check=True).stdout)


def said(*command):
    return subprocess.run([str(x) for x in command], capture_output=True, text=True, check=True).stdout.strip()


def build(compiler, folder):
    made = folder / "made.gen.c"
    made.write_text(said(compiler, "emit", ROOT / "wheel/design/fixtures/impact") + "\n")
    count = ["-Dmalloc=count_malloc", "-Dcalloc=count_calloc", "-Dfree=count_free"]
    sides = {"hand": [HERE / "hand.c"], "made": ["-DWHEEL_HOST", "-include", made, HERE / "made.c"]}
    for name, source in sides.items():
        said("clang", *FLAGS, "-c", *source, "-o", folder / f"{name}.o")
        said("clang", *FLAGS, "-o", folder / name, HERE / "drive.c", folder / f"{name}.o")
        said("clang", *FLAGS, *count, "-c", *source, "-o", folder / f"{name}.count.o")
        said("clang", *FLAGS, "-o", folder / f"{name}.count", HERE / "drive.c", HERE / "count.c", folder / f"{name}.count.o")
    return made


def trial(folder, name, kind, case, times):
    """測った値と、消費した結果の和"""
    value, total = said(folder / name, kind, *case, times).split()
    return int(value), total


def environment(compiler, made):
    def digest(path):
        return hashlib.sha256(Path(path).read_bytes()).hexdigest()[:16]
    changed = said("git", "-C", ROOT, "status", "--porcelain", "--", "wheel")
    return [("日時", datetime.now(timezone(timedelta(hours=9))).strftime("%Y-%m-%d %H:%M JST")),
            ("チップ", said("sysctl", "-n", "machdep.cpu.brand_string") + f"、{said('sysctl', '-n', 'hw.ncpu')} コア、"
             f"{int(said('sysctl', '-n', 'hw.memsize')) >> 30} GB、ページ {PAGE} バイト"),
            ("OS", f"macOS {platform.mac_ver()[0]}、Darwin {platform.release()}"), ("Clang", said("clang", "--version").splitlines()[0]),
            ("設定", " ".join(FLAGS)), ("コミット", said("git", "-C", ROOT, "rev-parse", "--short", "HEAD") + ("、wheel に未コミットの変更あり" if changed else "")),
            *[(f"{p.name} の SHA-256", digest(p)) for p in (HERE / "hand.c", HERE / "drive.c", HERE / "made.c", HERE / "impact.h", HERE.parent / "runtime.c", made)],
            ("試行", "<版> <time か peak> <呼び出し> <人数> <行き先> <反復>")]


def measured(compiler, folder):
    made = build(compiler, folder)
    lines = [f"# {k}: {v}" for k, v in environment(compiler, made)]
    for name in ("hand", "made"):
        lines.append(f"# 照合 {name}: {said(folder / name, 'check')}")
    for case in CASES:
        times = 1000
        while (fast := min(trial(folder, name, "time", case, times)[0] for name in ("hand", "made") for _ in range(3))) < FLOOR:
            times = max(times + 1, int(times * min(20, 1.15 * FLOOR / fast)))
        for name in ("hand", "made"):
            done = subprocess.run([folder / f"{name}.count", "peak", *map(str, case), str(COUNT_TIMES)], capture_output=True, text=True, check=True).stderr.split()
            # ホストは測る前に一度呼ぶ。
            lines.append("\t".join(["count", *map(str, case), name, str(COUNT_TIMES + 1), *done]))
        for kind, n in ("time", times), ("peak", PEAK_TIMES):
            order = 0
            for group in (1, 2):
                for pair in range(PAIRS):
                    names = ("hand", "made") if (pair + group) % 2 else ("made", "hand")
                    got = {}
                    for name in names:
                        order += 1
                        value, got[name] = trial(folder, name, kind, case, n)
                        lines.append("\t".join(map(str, (kind, *case, n, group, pair + 1, order, name, value))))
                    if got["hand"] != got["made"]:
                        sys.exit(f"{case}: the two consume different results")
        print("測定", *case, file=sys.stderr, flush=True)
    return lines


def verdict(kind, groups):
    low, _, high = zip(*groups)
    near = 1 if kind == "time" else PAGE
    if all(x > 0 for x in low):
        return "再現する劣化"
    if all(x <= 0 for x in high):
        return "同等以上"
    if all(a <= 0 <= b and -near <= a and b <= near for a, b in zip(low, high)):
        return "この精度で同等"
    return "未確認"


def judged(lines):
    values, counts = {}, {}
    for line in lines:
        kind, *rest = line.split("\t")
        if kind in ("time", "peak"):
            call, players, to, times, group, pair, _, name, value = rest
            values.setdefault((kind, call, players, to, times), {}).setdefault(int(group), {}).setdefault(int(pair), {})[name] = int(value)
        elif kind == "count":
            call, players, to, name, runs, *got = rest
            counts[call, players, to, name] = int(got[0]) / int(runs), int(got[2])
    out = ["| 呼び出し、人数、行き先 | 指標、反復 | 手書き版の中央値 | 生成版の中央値 | 差の 10、16、22 番目（一組目） | （二組目） | 判定 |", "| --- | --- | --- | --- | --- | --- | --- |"]
    for (kind, call, players, to, times), groups in sorted(values.items(), key=lambda x: (x[0][0] != "time", CASES.index((x[0][1], int(x[0][2]), x[0][3])))):
        rows, every = [], [p for g in groups.values() for p in g.values()]
        for _, pairs in sorted(groups.items()):
            some = sorted(100 * (p["made"] - p["hand"]) / p["hand"] if kind == "time" else p["made"] - p["hand"] for p in pairs.values())
            rows.append([some[r - 1] for r in RANKS])
        half = {name: sorted(p[name] for p in every)[len(every) // 2] for name in ("hand", "made")}
        shown = (lambda v: f"{v / int(times):,.1f} ns") if kind == "time" else (lambda v: f"{v:,}")
        steps = ["、".join(f"{x:+.2f}%" if kind == "time" else f"{x:+,}" for x in row) for row in rows]
        out.append(f"| `{call}`、{int(players):,}、{'均等' if to == 'even' else '先頭'} | {'時間' if kind == 'time' else 'メモリ'}、{int(times):,} | {shown(half['hand'])} | {shown(half['made'])} | "
                   f"{' | '.join(steps)} | {verdict(kind, rows)} |")
    out += ["", "| 呼び出し、人数、行き先 | 一回の確保（手書き版、生成版） | 最大生存量のバイト数（手書き版、生成版） |", "| --- | --- | --- |"]
    for call, players, to in CASES:
        h, m = (counts[call, str(players), to, name] for name in ("hand", "made"))
        out.append(f"| `{call}`、{players:,}、{'均等' if to == 'even' else '先頭'} | {h[0]:.1f} 回、{m[0]:.1f} 回 | {h[1]:,}、{m[1]:,} |")
    return "\n".join(out)


def main():
    if len(sys.argv) != 3:
        sys.exit(__doc__)
    if sys.argv[1] != "--judge":
        with tempfile.TemporaryDirectory(prefix="wheel1-speed-") as folder:
            lines = measured(Path(sys.argv[1]).resolve(), Path(folder))
        Path(sys.argv[2]).write_text("\n".join(lines) + "\n")
    print(judged(Path(sys.argv[2]).read_text().splitlines()))


if __name__ == "__main__":
    main()
