"""Compile emitted bundles independently and exercise numeric and lifetime boundaries."""

import argparse
from pathlib import Path
import subprocess
import tempfile
from check_cases import load_cases

ROOT = Path(__file__).resolve().parents[1]


def invoke(argv, cwd, expected=0, quiet=False):
    result = subprocess.run(argv, cwd=cwd, capture_output=True, timeout=60)
    if (result.returncode != expected or result.stdout or (quiet and result.stderr)):
        raise RuntimeError((argv, result.returncode, result.stdout, result.stderr))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("compiler", type=Path)
    parser.add_argument("--sanitize", action="store_true")
    args = parser.parse_args()
    compiler = args.compiler.resolve()
    cases = [(s, int(e.split()[1])) for s, e in load_cases(ROOT / "cases")
             if e.startswith("run ")]
    translator = ROOT / "examples/translate/main.bt"
    cases.append((translator, 0))
    flags = ["-fsanitize=address,undefined", "-fno-sanitize-recover=all",
             "-fno-omit-frame-pointer"] if args.sanitize else []
    for source, code in cases:
        with tempfile.TemporaryDirectory() as tmp:
            output = Path(tmp) / "bundle"
            invoke([compiler, "emit-c", source, "-o", output], tmp)
            for opt in ("-O0", "-O2"):
                try:
                    invoke(["cc", "-I.", "-std=c23", "-Wall", "-Wextra", "-Werror",
                            opt, *flags, "main.c",
                            "runtime.c", "cli.c", "-o", "program"], output)
                    if source == translator:
                        invoke(["./program", translator.with_name("input.expr"), "out"],
                               output, quiet=True)
                        invoke(["./out"], output, 42, quiet=True)
                    else:
                        invoke(["./program"], output, code, quiet=True)
                except RuntimeError as exc:
                    raise RuntimeError((source, opt)) from exc
    print(f"{len(cases)} bundles passed at -O0 and -O2 (sanitizers={args.sanitize})")


if __name__ == "__main__":
    main()
