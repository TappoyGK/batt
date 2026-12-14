"""Compare generated and hand-written C on identical input and runtime."""

import argparse
from pathlib import Path
import platform
from statistics import median
from subprocess import check_call, check_output
import tempfile
from time import perf_counter_ns

ROOT = Path(__file__).resolve().parents[1]


def benchmark(work, compiler):
    source = ROOT / "benchmarks"
    check_call([compiler, "emit-c", source / "main.bt", "-o", work / "bundle"])
    bundle = work / "bundle"
    for target, main in [("batt", "main.c"), ("hand", source / "reference.c")]:
        check_call(["cc", "-I.", "-std=c23", "-O2", main, "runtime.c", "cli.c",
                    "-o", target], cwd=bundle)
    data = work / "input"
    data.write_bytes(b"abc abcdefgh geh dbfa eabcdef f "*131072)
    print(platform.platform(), platform.machine(), check_output(["cc", "--version"],
                                                               text=True).splitlines()[0])
    print(data.stat().st_size, "bytes, -O2, 11 runs after warm-up")
    for mode in ["scan", "lookup", "build"]:
        times = {"batt": [], "hand": []}
        answer = None
        for trial in range(12):
            for target in (times if trial % 2 else reversed(times)):
                start = perf_counter_ns()
                output = check_output([bundle / target, mode, data])
                elapsed = (perf_counter_ns() - start) / 1e6
                if answer is not None and answer != output:
                    raise RuntimeError((mode, answer, output))
                answer = output
                if trial:
                    times[target].append(elapsed)
        for target, values in times.items():
            print(mode, target, answer.strip().decode(), "median/min/max ms",
                  *(round(t, 3) for t in (median(values), min(values), max(values))))


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("compiler", type=Path)
    with tempfile.TemporaryDirectory() as temp:
        benchmark(Path(temp), parser.parse_args().compiler.resolve())
