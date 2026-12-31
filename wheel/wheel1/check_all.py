"""wheel1 の検査を、まとめて並列に流す。

    python3 -B wheel/wheel1/check_all.py [--quick] <wheel1 の実行ファイル> [名前の一部]...

名前の一部を渡すと、それを含む検査だけを流す。一つの検査も中で並列に動くので、同時に流す数はコア数の半分にする。
--quick は日常の変更用。自動で作る入力を 1/20 にし、C が前と同じなら前の実行ファイルを使い、サニタイザなど設定違いの繰り返しを省く。
自己ビルドは 40 秒ほどかかるので --quick には入れない。make -C wheel selfhost で単独に流す。
ソースや種を変えた後は、先に make -C wheel で組み立てておく。
長いものから始め、終わった順に所要時間と最後の一行を出す。一つでも失敗すれば、その出力の終わりを示して 1 で終わる。
設計側の検査は wheel/design を使う。
"""
from concurrent.futures import ThreadPoolExecutor, as_completed
import os
from pathlib import Path
import shutil
import signal
import subprocess
import sys
import time

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
SAFE = ["-O1", "-fsanitize=address,undefined"]
CASES = [x for name in ("integerHeader", "naturalHeader", "fourExits", "arithmetic", "signature", "privateName", "optionalRet",
                        "negativeConstant", "nameCharacter", "ordinaryAssert", "transactionBounds", "transaction") for x in ("--case", name)]


def python(file, *args, seed=None):
    return [sys.executable, "-B", str(file), *map(str, args)], seed


def checks(wheel):
    """長いものから並べる。"""
    one = lambda name, *args, seed=None: python(HERE / f"check_{name}.py", *args, seed=seed)
    out = {
        "collections": one("collections", wheel),
        "features": one("features", wheel),
        "exits": one("exits", wheel, "-O1", seed=1), "exits -O2": one("exits", wheel, "-O2", seed=2),
        "emit": one("emit", wheel, seed=1), "emit -O0": one("emit", wheel, "-O0", seed=1),
        "emit -O2": one("emit", wheel, "-O2", seed=2), "emit safe": one("emit", wheel, *SAFE, seed=3),
        "meaning safe": one("meaning", wheel, *SAFE, seed=1), "meaning -O0": one("meaning", wheel, "-O0", seed=1),
        "meaning -O2": one("meaning", wheel, "-O2", seed=2), "meaning -O1": one("meaning", wheel, "-O1", seed=3),
        "optimize": one("optimize", wheel), "ranges": one("ranges", wheel, seed=1), "ranges 7": one("ranges", wheel, seed=7),
    }
    if wheel == ROOT / "tmp" / "wheel" / "wheel":
        out["selfhost"] = ["make", "-C", "wheel", "selfhost"], None
    for name in ("types", "pairing", "parser", "lexer"):
        out[f"{name} safe"] = one(name, wheel, *SAFE)
        out[f"{name} -O0"] = one(name, wheel, "-O0")
    for name in ("arguments", "search", "descent", "game", "proofs", "bodies", "endings", "effects", "transactions", "folds", "repetition", "writes", "inner", "universals", "witnesses", "reasons", "rows", "totals", "renewal", "parts", "inclusions", "differences", "captures", "fields", "matches", "polynomials", "linear", "cases", "border", "births", "rationals", "memory"):
        out[name] = one(name, wheel)
    # 呼び出しのたびにメモリを片付け、返した所を塗りつぶす
    for name in ("meaning", "types", "pairing", "parser", "lexer"):
        out[f"{name} stress"] = one(name, wheel, "-O1", "-DWH_STRESS", "-DWH_PIECES=4096")
    adapter = [sys.executable, "-B", "wheel/wheel1/adapter.py", wheel]
    for flags in (["-O0"], ["-O2"], SAFE):
        out[f"conformance {flags[0]}"] = python("wheel/design/check_conformance.py", *CASES, "--adapter", *adapter, *flags)
    for file in sorted((ROOT / "wheel" / "design").glob("check_*.py")):
        if file.stem != "check_conformance":
            out[f"design {file.stem[6:]}"] = python(file)
    # 設計側が期待値を決め、処理系の答えと比べるもの
    for name in ("spec", "c_interface", "termination", "monotonicity", "public_proofs", "proof_rules"):
        out[f"compared {name}"] = python(ROOT / "wheel" / "design" / f"check_{name}.py", "--compiler", wheel)
    # least の提案。proposals の検査は --wheel で処理系を受け取る。
    for name in ("premises", "least"):
        out[f"proposed {name}"] = python(ROOT / "wheel" / "design" / "proposals" / f"check_{name}.py", "--wheel", wheel)
    return out


def main():
    quick = "--quick" in sys.argv
    if quick:
        sys.argv.remove("--quick")
        os.environ["QUICK"] = "1"
        # 名前が .noindex で終わるフォルダは、macOS の検索の索引に入らない。作るたびに索引を作られると、検査が遅くなる。
        built = ROOT / "tmp" / "wheel" / "built.noindex"
        built.mkdir(parents=True, exist_ok=True)
        for old in sorted(built.iterdir(), key=lambda p: p.stat().st_mtime)[:-5000]:
            old.unlink()
        if sys.platform == "darwin":
            server = built.parent / "serve.dylib"
            subprocess.run(["clang", "-std=c23", "-Wall", "-Wextra", "-Werror", "-O1", "-dynamiclib", "-o", server, HERE / "quick" / "serve.c"], check=True)
            os.environ["WH_SERVER"] = str(server)
        clang = shutil.which("clang")
        if clang == "/usr/bin/clang" and sys.platform == "darwin":
            # これは本物を探して起動し直すだけのものなので、先に一度だけ探しておく。
            find = lambda *args: subprocess.run(["xcrun", *args], capture_output=True, text=True, check=True).stdout.strip()
            clang = find("-f", "clang")
            os.environ.setdefault("SDKROOT", find("--show-sdk-path"))
        version = subprocess.run([clang, "--version"], capture_output=True, text=True, check=True).stdout
        os.environ |= {"WH_CLANG": clang, "WH_VERSION": version, "WH_BUILT": str(built), "PATH": f"{HERE / 'quick'}:{os.environ['PATH']}"}
    if len(sys.argv) < 2:
        sys.exit(__doc__)
    wheel, wanted = Path(sys.argv[1]).resolve(), sys.argv[2:]
    chosen = {name: job for name, job in checks(wheel).items() if (not wanted or any(w in name for w in wanted))
              and not (quick and name.endswith((" safe", "-O1", "-O2", " 7", "emit -O0", "selfhost")))}

    def run(name):
        command, seed = chosen[name]
        start = time.monotonic()
        done = subprocess.Popen(command, cwd=ROOT, text=True, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, start_new_session=True,
                                env=os.environ | ({} if seed is None else {"SEED": str(seed)}))
        try:
            text, _ = done.communicate(timeout=20 if quick else None)
        except subprocess.TimeoutExpired:
            os.killpg(done.pid, signal.SIGKILL)
            text = done.communicate()[0] + "\nstopped after 20 s"
        return name, done.returncode, time.monotonic() - start, text

    begun, failed = time.monotonic(), []
    with ThreadPoolExecutor(os.cpu_count() if quick else max(2, os.cpu_count() // 2)) as pool:
        for job in as_completed([pool.submit(run, name) for name in sorted(chosen, key=lambda n: not n.startswith(("game", "optimize", "search", "parser", "pairing", "effects")))]):
            name, code, took, text = job.result()
            last = text.strip().splitlines()[-1][:150] if text.strip() else ""
            print(f"{'ok  ' if code == 0 else 'FAIL'} {took:5.1f}s  {name}: {last}", flush=True)
            if code != 0:
                failed.append((name, text))
    for name, text in failed:
        print(f"\n== {name}\n{text[-3000:]}")
    print(f"\n{len(chosen) - len(failed)} of {len(chosen)} passed in {time.monotonic() - begun:.0f}s")
    sys.exit(1 if failed else 0)


if __name__ == "__main__":
    main()
