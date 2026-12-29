"""手書き版と wheel1 の生成版を比べ、時間とピークメモリを判定する。

    python3 -B wheel/wheel1/speed/measure.py <wheel1 の実行ファイル> <結果を書くファイル>

結果のファイルの名前で対象を選ぶ。impact.tsv は命中処理の 8 条件、game.tsv は対戦ゲームの 1 条件。
ranged.tsv は、同じ対戦ゲームの整数に範囲を付けたもの（ranged.py）。

手順と判定の規則は wheel/wheel0/optimization.md の「実用性能の測定手順」に従う。
- 測る前に、両方の版の答えを独立の計算と照合する。命中は drive.c、ゲームは設計側の Python モデルで行う。
- 予備実行で、両方の版が FLOOR 以上かかる反復数を条件ごとに決める。以後は変えない。
- 一回の試行は一つの新しいプロセス。手書き版と生成版を一対とし、先に動かす側を交互に入れ替えて PAIRS 対。
  開始順を逆にしてもう一組。時間とピークメモリは別の試行で測る。
- 値と実行順は、除かずに全部を結果のファイルに書く。

結果のファイルを渡して --judge を付けると、測らずに同じ値から判定だけをやり直す。
ほかの重い処理を止めてから動かすこと。命中は 3 分、ゲームはどちらも 1 分ほどかかる。
"""
import hashlib
import platform
import random
import subprocess
import sys
import tempfile
from datetime import datetime, timedelta, timezone
from pathlib import Path

import ranged

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
FLAGS = ["-std=c23", "-O3"]
PAIRS, FLOOR, PEAK_TIMES, COUNT_TIMES, PARTS = 31, 110_000_000, 100, 9, 5
RANKS = 10, 16, 22
PAGE = int(subprocess.run(["sysctl", "-n", "hw.pagesize"], capture_output=True, text=True, check=True).stdout)


def said(*command):
    return subprocess.run([str(x) for x in command], capture_output=True, text=True, check=True, cwd=HERE).stdout.strip()


class Impact:
    title = "呼び出し、人数、行き先"
    cases = [(call, players, to) for players in (64, 4096) for to in ("even", "one") for call in ("advance", "replay")]
    drive, files = "drive.c", ["hand.c", "drive.c", "made.c", "impact.h"]

    @staticmethod
    def shown(call, players, to):
        return f"`{call}`、{int(players):,}、{'均等' if to == 'even' else '先頭'}"

    @staticmethod
    def sides(compiler, made):
        made.write_text(said(compiler, "emit", ROOT / "wheel/design/fixtures/impact") + "\n")
        return {"hand": [["hand.c"]], "made": [["-DWHEEL_HOST", "-include", made, "made.c"]]}

    @staticmethod
    def check(program):
        return said(program, "check")


class Game:
    title = "入力"
    cases = [("AA",)]
    drive, files = "game.drive.c", ["game.hand.c", "game.drive.c", "game.made.c", "game.h", "../allocator.c"]
    parts = {"update": 2_000_000, "mix": 30_000, "draw": 200_000}

    @staticmethod
    def shown(pair):
        return "`(A, A)` 240 回"

    flags, size = [], 2**31

    @staticmethod
    def source(home):
        return ROOT / "wheel/design/examples/game"

    @classmethod
    def sides(cls, compiler, made):
        folder = cls.source(made.parent)
        for name in ("port.spec", "arcade.platform"):
            (made.parent / f"{name}.h").write_text(said(compiler, "header", f"{name}.wh", folder) + "\n")
        made.write_text(said(compiler, "app", folder) + "\n")
        include = ["-I", made.parent, "-I", "../include"]
        return {"hand": [["game.hand.c"]], "made": [[*include, x] for x in ("game.made.c", made, "../allocator.c")]}

    @classmethod
    def check(cls, program):
        sys.path.insert(0, str(HERE.parent))
        import check_game as game
        if list(map(int, said(program, "pulse").split())) != list(game.play.PULSE):
            sys.exit(f"{program}: another pulse")
        scripts = [*game.schedules(), *game.delayed(), *game.random_scripts(random.Random(0), cls.size)]
        for s in scripts:
            done = subprocess.run([str(program), "play"], input=s.text(), capture_output=True, text=True)
            if done.returncode != 0 or done.stdout.splitlines() != s.answers:
                sys.exit(f"{program}: a play differs from the model\n{s.text()}")
        return f"matched {len(scripts)}"


class Ranged(Game):
    files = [*Game.files, "ranged.py"]
    flags, size = ["-DRANGED"], 2**15

    @staticmethod
    def shown(pair):
        return "範囲付き、`(A, A)` 240 回"

    @staticmethod
    def source(home):
        return ranged.write(home / "ranged")


TARGETS = {"impact": Impact, "game": Game, "ranged": Ranged}


def build(target, compiler, folder):
    made = folder / "made.gen.c"
    own = getattr(target, "flags", [])
    count = ["-Dmalloc=count_malloc", "-Dcalloc=count_calloc", "-Dfree=count_free"]
    for name, sources in target.sides(compiler, made).items():
        for kind, flags, more in (name, [], []), (f"{name}.count", count, ["count.c"]):
            objects = [folder / f"{kind}.{i}.o" for i in range(len(sources))]
            for source, out in zip(sources, objects):
                said("clang", *FLAGS, *own, *flags, "-c", *source, "-o", out)
            said("clang", *FLAGS, *own, "-o", folder / kind, target.drive, *more, *objects)
    return made


def trial(folder, name, kind, case, times):
    """測った値と、消費した結果の和"""
    value, total = said(folder / name, kind, *case, times).split()
    return int(value), total


def environment(target, made):
    def digest(path):
        return hashlib.sha256(Path(path).read_bytes()).hexdigest()[:16]
    changed = said("git", "-C", ROOT, "status", "--porcelain", "--", "wheel")
    return [("日時", datetime.now(timezone(timedelta(hours=9))).strftime("%Y-%m-%d %H:%M JST")),
            ("チップ", said("sysctl", "-n", "machdep.cpu.brand_string") + f"、{said('sysctl', '-n', 'hw.ncpu')} コア、"
             f"{int(said('sysctl', '-n', 'hw.memsize')) >> 30} GB、ページ {PAGE} バイト"),
            ("OS", f"macOS {platform.mac_ver()[0]}、Darwin {platform.release()}"), ("Clang", said("clang", "--version").splitlines()[0]),
            ("設定", " ".join(FLAGS)), ("コミット", said("git", "-C", ROOT, "rev-parse", "--short", "HEAD") + ("、wheel に未コミットの変更あり" if changed else "")),
            *[(f"{p.name} の SHA-256", digest(p)) for p in (*(HERE / f for f in target.files), HERE.parent / "runtime.c", made)],
            ("試行", "<版> <time か peak> <条件> <反復>")]


def measured(target, compiler, folder):
    made = build(target, compiler, folder)
    lines = [f"# {k}: {v}" for k, v in environment(target, made)]
    for name in ("hand", "made"):
        lines.append(f"# 照合 {name}: {target.check(folder / name)}")
    for part, times in getattr(target, "parts", {}).items():
        for i in range(PARTS):
            for name in ("hand", "made"):
                lines.append("\t".join(map(str, ("part", part, times, i + 1, name, trial(folder, name, "part", (part,), times)[0]))))
    for case in target.cases:
        times = 10
        while (fast := min(trial(folder, name, "time", case, times)[0] for name in ("hand", "made") for _ in range(3))) < FLOOR:
            times = max(times + 1, int(times * min(20, 1.15 * FLOOR / fast)))
        for name in ("hand", "made"):
            done = subprocess.run([folder / f"{name}.count", "peak", *map(str, case), str(COUNT_TIMES)], capture_output=True, text=True, check=True).stderr.split()
            # ホストは測る前に一度呼ぶ。
            if done:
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


def judged(target, lines):
    values, counts, parts = {}, {}, {}
    order = [tuple(map(str, c)) for c in target.cases]
    width = len(order[0])
    for line in lines:
        kind, *rest = line.split("\t")
        if kind in ("time", "peak"):
            case, (times, group, pair, _, name, value) = tuple(rest[:width]), rest[width:]
            values.setdefault((kind, case, times), {}).setdefault(int(group), {}).setdefault(int(pair), {})[name] = int(value)
        elif kind == "count":
            case, (name, runs, *got) = tuple(rest[:width]), rest[width:]
            counts[case, name] = int(got[0]) / int(runs), int(got[2])
        elif kind == "part":
            part, times, _, name, value = rest
            parts.setdefault(part, {}).setdefault(name, []).append(int(value) / int(times))
    out = [f"| {target.title} | 指標、反復 | 手書き版の中央値 | 生成版の中央値 | 差の 10、16、22 番目（一組目） | （二組目） | 判定 |", "| --- | --- | --- | --- | --- | --- | --- |"]
    for (kind, case, times), groups in sorted(values.items(), key=lambda x: (x[0][0] != "time", order.index(x[0][1]))):
        rows, every = [], [p for g in groups.values() for p in g.values()]
        for _, pairs in sorted(groups.items()):
            some = sorted(100 * (p["made"] - p["hand"]) / p["hand"] if kind == "time" else p["made"] - p["hand"] for p in pairs.values())
            rows.append([some[r - 1] for r in RANKS])
        half = {name: sorted(p[name] for p in every)[len(every) // 2] for name in ("hand", "made")}
        shown = (lambda v: f"{v / int(times):,.1f} ns") if kind == "time" else (lambda v: f"{v:,}")
        steps = ["、".join(f"{x:+.2f}%" if kind == "time" else f"{x:+,}" for x in row) for row in rows]
        out.append(f"| {target.shown(*case)} | {'時間' if kind == 'time' else 'メモリ'}、{int(times):,} | {shown(half['hand'])} | {shown(half['made'])} | "
                   f"{' | '.join(steps)} | {verdict(kind, rows)} |")
    out += ["", f"| {target.title} | 一回の確保（手書き版、生成版） | 最大生存量のバイト数（手書き版、生成版） |", "| --- | --- | --- |"]
    for case in order:
        # 確保しない版は、計数を一行も出さない。
        h, m = (counts.get((case, name), (0, 0)) for name in ("hand", "made"))
        out.append(f"| {target.shown(*case)} | {h[0]:.1f} 回、{m[0]:.1f} 回 | {h[1]:,}、{m[1]:,} |")
    if parts:
        out += ["", "| 操作（内訳。判定には使わない） | 手書き版の中央値 | 生成版の中央値 |", "| --- | --- | --- |"]
        out += [f"| `{part}` | {' | '.join(f'{sorted(v[n])[len(v[n]) // 2]:,.1f} ns' for n in ('hand', 'made'))} |" for part, v in parts.items()]
    return "\n".join(out)


def main():
    if len(sys.argv) != 3:
        sys.exit(__doc__)
    target = TARGETS.get(Path(sys.argv[2]).stem)
    if target is None:
        sys.exit(f"the result is named one of {', '.join(f'{t}.tsv' for t in TARGETS)}")
    if sys.argv[1] != "--judge":
        with tempfile.TemporaryDirectory(prefix="wheel1-speed-") as folder:
            lines = measured(target, Path(sys.argv[1]).resolve(), Path(folder))
        Path(sys.argv[2]).write_text("\n".join(lines) + "\n")
    print(judged(target, Path(sys.argv[2]).read_text().splitlines()))


if __name__ == "__main__":
    main()
