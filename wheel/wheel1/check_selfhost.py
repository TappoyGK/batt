"""セルフホストの合格条件を確かめる。

    python3 -B wheel/wheel1/check_selfhost.py <コンパイラの実行ファイル>

- 三世代: 渡したコンパイラが作った C1 から S1、S1 が作った C2 から S2、S2 が作った C3 から S3 を作る。C2 と C3 が
  同じで、S1、S2、S3 が適合例の期待値を満たすこと。
- 復元: 種、ソース、Makefile だけを空のフォルダに写し、Clang のほかに処理系のない PATH で作り直す。
  できる C は C2 と同じで、種のソースから変わっていなければ種とも同じになること。
- 変更: 復元した写しの実装一箇所と公開宣言一つをそれぞれ変えて作り直し、変更が効き、また不動点に達すること。
  誤りのある変更では、位置を示して止まり、前のコンパイラが残ること。

検査に使う Python と渡したコンパイラは、世代 2 以降のコンパイルには関わらない。
"""
from concurrent.futures import ThreadPoolExecutor
import hashlib
import os
from pathlib import Path
import re
import shutil
import subprocess
import sys
import tempfile
import time

HERE = Path(__file__).resolve().parent
WHEEL = HERE.parent
sys.path[:0] = [str(WHEEL / "design"), str(HERE)]
from check_conformance import DIRECTORY, compare, package, read_json, run_adapter  # noqa: E402

CC = ["clang", "-std=c23", "-Wall", "-Wextra", "-Werror", "-O2"]
TOOLS = ("clang", "cmp", "mkdir")


def need(condition, message):
    if not condition:
        raise SystemExit(message)


def measured(command, **options):
    """終了コード、出力、秒、その子孫で最大のメモリ（MB）"""
    with tempfile.TemporaryFile() as out:
        start = time.monotonic()
        running = subprocess.Popen(command, stdout=out, stderr=subprocess.STDOUT, **options)
        _, status, usage = os.wait4(running.pid, 0)
        running.returncode = os.waitstatus_to_exitcode(status)
        seconds = time.monotonic() - start
        out.seek(0)
        memory = usage.ru_maxrss / (1 << 20 if sys.platform == "darwin" else 1 << 10)
        return running.returncode, out.read().decode(), seconds, memory


# 三世代

def built(source, target):
    subprocess.run([*CC, "-DWHEEL_HOST", "-include", source, "-o", target, HERE / "host.c"], check=True)
    return target


def emitted(compiler, target):
    with open(target, "wb") as out:
        subprocess.run([compiler, "emit", HERE], stdout=out, check=True)
    return target


def conforms(program):
    cases = {k: c for k, c in read_json(DIRECTORY / "cases.json").items() if c["inspect"] == "functions"}
    observed = run_adapter([sys.executable, "-B", HERE / "adapter.py", program, "-O2"],
                           {k: package(c) for k, c in cases.items()})
    problems = compare({k: c["expect"] for k, c in cases.items()}, observed)
    need(not problems, f"{program.name}: " + "\n".join(problems))
    return len(cases)


def generations(folder, given):
    s1 = built(emitted(given, folder / "c1.c"), folder / "s1")
    c2 = emitted(s1, folder / "c2.c")
    s2 = built(c2, folder / "s2")
    c3 = emitted(s2, folder / "c3.c")
    s3 = built(c3, folder / "s3")
    need(c2.read_bytes() == c3.read_bytes(), "C2 and C3 differ")
    count = [conforms(s) for s in (s1, s2, s3)]
    return c2.read_bytes(), f"three generations: C2 = C3, {len(c2.read_bytes())} bytes, {count[0]} conformance cases in each"


# 復元

class Copy:
    def __init__(self, folder):
        self.wheel = folder / "wheel"
        self.out = folder / "tmp" / "wheel"
        tools = folder / "bin"
        tools.mkdir(parents=True)
        for name in TOOLS:
            (tools / name).symlink_to(shutil.which(name))
        self.make_path = shutil.which("make")
        self.environment = {"PATH": str(tools), "TMPDIR": str(folder)}
        (self.wheel / "wheel1").mkdir(parents=True)
        shutil.copytree(WHEEL / "bootstrap", self.wheel / "bootstrap")
        shutil.copy(WHEEL / "Makefile", self.wheel)
        for path in [*amount.sources(), HERE / "host.c", HERE / "runtime.c", HERE / "search.c", HERE / "app.c"]:
            to = self.wheel / "wheel1" / path.relative_to(HERE)
            to.parent.mkdir(exist_ok=True)
            shutil.copy(path, to)

    def make(self, *targets):
        return measured([self.make_path, *targets], cwd=self.wheel, env=self.environment)

    def made(self, *targets):
        code, text, seconds, memory = self.make(*targets)
        need(code == 0, f"make {' '.join(targets)} failed:\n{text}")
        return f"{seconds:.1f} s, {memory:.0f} MB"

    def edit(self, pattern, new, files="*.wh"):
        count = 0
        for path in sorted(p for p in (self.wheel / "wheel1").rglob(files) if p.is_file()):
            text, n = re.subn(pattern, new, path.read_text())
            if n:
                path.write_text(text)
                count += n
        need(count, f"nothing to change: {pattern}")
        return count

    def said(self, source):
        folder = self.out / "example"
        folder.mkdir(exist_ok=True)
        (folder / "m.spec.wh").write_text("")
        (folder / "m.wh").write_text(source)
        done = subprocess.run([self.out / "wheel", "check", folder], stdout=subprocess.PIPE, stderr=subprocess.PIPE)
        return done.stderr.decode()


def is_current():
    """種が今のソースから作られたか"""
    known = dict(reversed(line.split()) for line in (WHEEL / "bootstrap" / "sources.txt").read_text().splitlines())
    now = {f"wheel1/{p.relative_to(HERE).as_posix()}": hashlib.sha256(p.read_bytes()).hexdigest()
           for p in [*amount.sources(), HERE / "host.c", HERE / "runtime.c", HERE / "search.c", HERE / "app.c"]}
    return known == now


def restored(folder):
    copy = Copy(folder)
    cost = copy.made("selfhost")
    made = (copy.out / "wheel.c").read_bytes()
    if is_current():
        need(made == (WHEEL / "bootstrap" / "wheel1.c").read_bytes(), "the seed is not what its sources give")
    return made, f"restored from the seed{'' if is_current() else ' (made of older sources)'}: {cost}"


UNSUPPORTED = "fn f(q: ℚ): Bool ≔ q = 1.5\n"


def implementation(folder):
    copy = Copy(folder)
    copy.made()
    before = copy.said(UNSUPPORTED)
    copy.edit("wheel1 does not support ", "wheel cannot read ", "report.wh")
    cost = copy.made()
    after = copy.said(UNSUPPORTED)
    need("wheel1 does not support" in before and after == before.replace("wheel1 does not support", "wheel cannot read"),
         f"the change has no effect: {before!r} {after!r}")
    copy.made("selfhost")

    kept = (copy.out / "wheel").read_bytes()
    copy.edit(r"wheel cannot read \"", 'wheel cannot read " ++ 1 ++ "', "report.wh")
    code, text, *_ = copy.make()
    need(code != 0 and re.search(r"report\.wh:\d+:\d+: ", text), f"a wrong change is not reported:\n{text}")
    need((copy.out / "wheel").read_bytes() == kept and not (copy.out / "first.c").exists(), "a wrong change leaves its output")
    return None, f"one implementation changed: {cost}; a wrong change stops with its place"


def declaration(folder):
    copy = Copy(folder)
    copy.made()
    count = copy.edit(r"\bdecimal(?=\(n: ℕ\)|\()", "numeral")
    cost = copy.made()
    text = (copy.out / "wheel.c").read_text()
    need("// spelling.numeral" in text and "// spelling.decimal" not in text, "the renamed function is not in the C")
    copy.made("selfhost")
    return None, f"one public declaration and its {count - 2} uses changed: {cost}"


def main():
    if len(sys.argv) != 2:
        sys.exit(__doc__)
    given = Path(sys.argv[1]).resolve()
    with tempfile.TemporaryDirectory(prefix="wheel-") as folder, ThreadPoolExecutor(4) as pool:
        parts = [pool.submit(work, Path(folder, work.__name__), *more)
                 for work, *more in ((restored,), (implementation,), (declaration,))]
        Path(folder, "generations").mkdir()
        c2, line = generations(Path(folder, "generations"), given)
        results = [p.result() for p in parts]
        need(results[0][0] == c2, "the C made from the seed differs from C2")
        print(line, *(text for _, text in results), sep="\n")
    print("SELF-HOST OK")


if __name__ == "__main__":
    main()
