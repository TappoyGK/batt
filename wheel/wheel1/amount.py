"""検査の量と、使い回すビルド。

環境変数 QUICK があれば、自動で作る入力を 1/20 にし、C の設定違いの繰り返しを -O0 だけにする。
手で書いた例の数は変えない。
"""
import fcntl
import hashlib
import os
import re
import multiprocessing
from pathlib import Path
import struct
import subprocess
import threading

HERE = Path(__file__).resolve().parent
QUICK = "QUICK" in os.environ
CORES = 5 if QUICK else os.cpu_count()  # 短い版は、ほかの検査と同時に流れる。
# 働き手ごとにモジュールを読み直さない。どの検査も、スレッドを作る前に働き手を作る。
multiprocessing.set_start_method("fork", force=True)


def many(n):
    return max(1, n // 20) if QUICK else n


def ways(full):
    return [([], ["-O0"]), (["--direct"], ["-O0"])] if QUICK else full


def sources():
    """wheel1 のソース。フォルダに分けた実装も含む。"""
    return sorted(p for p in [*HERE.glob("*.wh"), *HERE.glob("*.wh/*.wh")] if p.is_file())


def texts():
    """パッケージの中のパスと中身"""
    return {p.relative_to(HERE).as_posix(): p.read_text() for p in sources()}


def compiled(text, program, flags=("-std=c23", "-O0")):
    """標準のヘッダーだけを読む一枚の C を program にし、エラーを返す。短い版では、同じ C から前に作ったものを使う。

    quick/clang も同じことをするが、一度に八つほどプロセスを起こす。小さいプログラムを数百個作る検査では、それが時間の大半になる。
    """
    source = Path(f"{program}.c")
    source.write_text(text)
    if not QUICK or "WH_BUILT" not in os.environ:
        return subprocess.run(["clang", *flags, "-o", program, source], capture_output=True, text=True).stderr
    key = hashlib.sha256("\0".join([os.environ["WH_VERSION"], *flags, text]).encode()).hexdigest()[:40]
    made = Path(os.environ["WH_BUILT"], f"{key}.text")
    Path(program).unlink(missing_ok=True)
    if made.exists():
        os.utime(made)
    else:
        done = subprocess.run([os.environ["WH_CLANG"], *flags, "-o", program, source], capture_output=True, text=True)
        if done.returncode:
            return done.stderr
        try:
            os.link(program, made)
        except FileExistsError:
            pass
        return ""
    os.link(made, program)
    return ""


def ready(compiler):
    """短い版で make が作った処理系を調べるときは、make が今のソースから作った C を使う。

    その処理系も同じ C を出すことは、同じ回に流れる selfhost が確かめる。
    """
    made = HERE.parents[1] / "tmp" / "wheel"
    if not QUICK or Path(compiler).resolve() != made / "wheel":
        return None
    newest = max(p.stat().st_mtime for p in sources())
    return (made / "wheel.c").read_bytes() if (made / "wheel.c").stat().st_mtime > newest else None


def module(compiler, flags):
    """wheel1 の公開関数を一つずつ呼べるプログラム。同じコンパイラ、ソース、設定なら前のものを使う。"""
    flags = ["-O0"] if QUICK else list(flags)
    key = hashlib.sha256(" ".join(flags).encode() + Path(compiler).read_bytes())
    for path in [*sources(), HERE / "runtime.c"]:
        key.update(path.relative_to(HERE).as_posix().encode() + path.read_bytes())
    folder = HERE.parents[1] / "tmp" / "wheel" / "checks"
    folder.mkdir(parents=True, exist_ok=True)
    program = folder / key.hexdigest()[:24]
    with open(folder / "lock", "w") as lock:
        fcntl.flock(lock, fcntl.LOCK_EX)
        if not program.exists():
            for old in sorted(folder.glob("?" * 24), key=lambda p: p.stat().st_mtime)[:-6]:
                old.unlink()
            source, made = folder / "wheel1.c", folder / "made"
            source.write_bytes(ready(compiler) or subprocess.run([compiler, "emit", HERE], stdout=subprocess.PIPE, check=True).stdout)
            subprocess.run([os.environ.get("CC", "clang"), "-std=c23", "-Wall", "-Wextra", "-Werror", *flags, "-o", made, source,
                            "-Wl,-stack_size,0x10000000"], check=True)  # link.mk と同じ大きさのスタック
            made.rename(program)
    return program


def discarding(function):
    """一つの関数の原文で、使わないパターン変数を _ にする。変数は v1、v2 と、関数の中で一度だけ束縛する名前。"""
    def one(m):
        return m[1] + re.sub(r"\bv\d+\b", lambda v: "_" if len(re.findall(rf"\b{v[0]}\b", function)) == 1 else v[0], m[2]) + m[3]
    return re.sub(r"(?m)^(\s*(?:let )?)([^:\n↦≔]*)( ↦| ≔)", one, function)


# 短い版では、起動したプログラムを続けて使う（quick/serve.c）。プロセスとスレッドごとに一つずつ持つ。
SERVED = {}


def served(program):
    key = os.getpid(), threading.get_ident(), str(program)
    if key not in SERVED:
        SERVED[key] = subprocess.Popen([program], stdin=subprocess.PIPE, stdout=subprocess.PIPE,
                                       env=os.environ | {"WH_SERVE": "1", "DYLD_INSERT_LIBRARIES": os.environ["WH_SERVER"]})
    return SERVED[key]


def run(command, cwd=None, stdout=None, stderr=None, capture_output=False, text=False, check=False):
    """subprocess.run と同じ。短い版では、同じプログラムを起動し直さない。"""
    if "WH_SERVER" not in os.environ:
        return subprocess.run(command, cwd=cwd, stdout=stdout, stderr=stderr, capture_output=capture_output, text=text, check=check)
    server = served(command[0])
    request = b"\0".join(os.fsencode(x) for x in (cwd or os.getcwd(), *command)) + b"\0"
    server.stdin.write(struct.pack("=I", len(request)) + request)
    server.stdin.flush()
    code, *sizes = struct.unpack("=3i", server.stdout.read(12))
    out, err = (server.stdout.read(n) for n in sizes)
    if text:
        out, err = out.decode(), err.decode()
    done = subprocess.CompletedProcess(command, code, out, err)
    if check:
        done.check_returncode()
    return done
