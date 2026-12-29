"""wheel1 の検査を、まとめて並列に流す。

    python3 -B wheel/wheel1/check_all.py <wheel1 の実行ファイル> [名前の一部]...

名前の一部を渡すと、それを含む検査だけを流す。一つの検査も中で並列に動くので、同時に流す数はコア数の半分にする。
長いものから始め、終わった順に所要時間と最後の一行を出す。一つでも失敗すれば、その出力の終わりを示して 1 で終わる。
wheel0 で作る版の検査は tmp/wheel0、設計側の検査は wheel/design を使う。
"""
from concurrent.futures import ThreadPoolExecutor, as_completed
import os
from pathlib import Path
import subprocess
import sys
import time

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
SAFE = ["-O1", "-fsanitize=address,undefined"]
OLD = str(ROOT / "tmp" / "wheel0")
CASES = [x for name in ("integerHeader", "naturalHeader", "fourExits", "arithmetic", "signature", "privateName", "optionalRet",
                        "negativeConstant", "nameCharacter", "ordinaryAssert") for x in ("--case", name)]


def python(file, *args, seed=None):
    return [sys.executable, "-B", str(file), *map(str, args)], seed


def checks(wheel):
    """長いものから並べる。"""
    one = lambda name, *args, seed=None: python(HERE / f"check_{name}.py", *args, seed=seed)
    out = {
        "collections": one("collections", wheel),
        "emit": one("emit", wheel, seed=1), "emit wheel0 -O0": one("emit", OLD, "-O0", seed=1),
        "emit wheel0 -O2": one("emit", OLD, "-O2", seed=2), "emit wheel0 safe": one("emit", OLD, *SAFE, seed=3),
        "meaning wheel0 safe": one("meaning", OLD, *SAFE, seed=1), "meaning wheel0 -O0": one("meaning", OLD, "-O0", seed=1),
        "meaning wheel0 -O2": one("meaning", OLD, "-O2", seed=2), "meaning wheel0 -O1": one("meaning", OLD, "-O1", seed=3),
        "optimize": one("optimize", wheel), "ranges": one("ranges", wheel, seed=1), "ranges 7": one("ranges", wheel, seed=7),
        "units": ([str(ROOT / "tmp" / "batt"), "test", "wheel/wheel0"], None),
    }
    for name in ("types", "pairing", "parser", "lexer"):
        out[f"{name} wheel0 safe"] = one(name, OLD, *SAFE)
        out[f"{name} wheel0 -O0"] = one(name, OLD, "-O0")
    for name in ("search", "game", "proofs", "effects", "births"):
        out[name] = one(name, wheel)
    adapter = [sys.executable, "-B", "wheel/wheel0/adapter.py", OLD]
    for flags in (["-O0"], ["-O2"], SAFE):
        out[f"conformance {flags[0]}"] = python("wheel/design/check_conformance.py", *CASES, "--adapter", *adapter, *flags)
    for file in sorted((ROOT / "wheel" / "design").glob("check_*.py")):
        if file.stem != "check_conformance":
            out[f"design {file.stem[6:]}"] = python(file)
    return out


def main():
    if len(sys.argv) < 2:
        sys.exit(__doc__)
    wheel, wanted = Path(sys.argv[1]).resolve(), sys.argv[2:]
    chosen = {name: job for name, job in checks(wheel).items() if not wanted or any(w in name for w in wanted)}

    def run(name):
        command, seed = chosen[name]
        start = time.monotonic()
        done = subprocess.run(command, cwd=ROOT, text=True, stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                              env=os.environ | ({} if seed is None else {"SEED": str(seed)}))
        return name, done.returncode, time.monotonic() - start, done.stdout

    begun, failed = time.monotonic(), []
    with ThreadPoolExecutor(max(2, os.cpu_count() // 2)) as pool:
        for job in as_completed([pool.submit(run, name) for name in chosen]):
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
