"""Compare unoptimized field reads and integer loops with hand-written C."""

import argparse
from pathlib import Path
from statistics import median
import subprocess
import tempfile
import time

FIELDS = """struct Big { a: u64, b: u64, c: u64, d: u64, e: u64, f: u64, g: u64, h: u64 }
fn get(x: ref Big) -> u64 { return x.*.a }
fn Big.geta() -> u64 { return self.a }

fn main(io: mut Cli, args: ref [text]) -> u8 or CliError {
    fix x: ref Big = new Big { a: 3, b: 2, c: 1, d: 4, e: 5, f: 6, g: 7, h: 8 }
    var sum: u64 = 0
    for i in 0..<200000000 {
        sum += get(x) + x.*.geta()
    }
    io.*#stdout("${sum}") or fail
    return 0
}
"""
MIX = """fn mix(h: i64, i: i64) -> i64 { return h * 31 + (i ^ -5) - 3 }

fn main(io: mut Cli, args: ref [text]) -> u8 or CliError {
    var h: i64 = 1
    for i in 0..<300000000 { h = mix(h, i) }
    io.*#stdout("${h}") or fail
    return 0
}
"""
C_FIELDS = """typedef struct { uint64_t a,b,c,d,e,f,g,h; } Big;
static uint64_t get(const Big *x) { return x->a; }
static uint64_t geta(const Big *x) { return x->a; }
int main(void) {
    Big x = {3,2,1,4,5,6,7,8};
    uint64_t sum = 0;
    for (int64_t i = 0; i != 200000000; ++i) sum += get(&x) + geta(&x);
    printf("%" PRIu64, sum);
    return 0;
}
"""
C_MIX = """static int64_t mix(int64_t h, int64_t i) {
    return (int64_t)((uint64_t)h * 31 + ((uint64_t)i ^ (uint64_t)-5) - 3);
}
int main(void) {
    int64_t h = 1;
    for (int64_t i = 0; i != 300000000; ++i) h = mix(h, i);
    printf("%" PRId64, h);
    return 0;
}
"""


def measure(before, after, source, reference):
    with tempfile.TemporaryDirectory() as tmp:
        work = Path(tmp)
        src = work / "main.bt"
        src.write_text("platform std:cli\n" + source)
        programs = [work / name for name in ("before", "after", "reference")]
        for compiler, exe in zip((before, after), programs):
            subprocess.run([compiler, "build", src, "-O0", "-o", exe], check=True)
        c = work / "reference.c"
        c.write_text("#include <inttypes.h>\n#include <stdio.h>\n" + reference)
        subprocess.run(["cc", "-std=c23", "-O0", c, "-o", programs[-1]], check=True)
        times = {exe: [] for exe in programs}
        expected = subprocess.check_output([programs[-1]], timeout=60)
        for iteration in range(6):
            for exe in programs:
                start = time.perf_counter()
                result = subprocess.check_output([exe], timeout=60)
                elapsed = time.perf_counter() - start
                if result != expected:
                    raise RuntimeError((exe.name, expected, result))
                if iteration:
                    times[exe].append(elapsed)
            programs.append(programs.pop(0))
        print("result", expected.decode())
        for exe, values in times.items():
            print(f"{exe.name}: {median(values):.3f} s ({min(values):.3f}-{max(values):.3f})")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("before", type=Path)
    parser.add_argument("after", type=Path)
    args = parser.parse_args()
    measure(args.before, args.after, FIELDS, C_FIELDS)
    measure(args.before, args.after, MIX, C_MIX)
