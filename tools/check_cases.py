"""Run the same entry cases against any Batt compiler executable."""

import argparse
import json
from pathlib import Path
import re
import subprocess
import sys
from tempfile import TemporaryDirectory


def load_cases(root):
    cases = []
    for manifest in sorted(root.glob("*/expect.json")):
        directory = manifest.parent
        expected = json.loads(manifest.read_text(encoding="utf-8"))
        sources = {p.parent.name: p for p in directory.glob("*/main.bt")}
        if not isinstance(expected, dict) or not sources or sources.keys() != expected.keys():
            raise ValueError(f"{manifest}: case and expectation sets differ")
        for name, source in sorted(sources.items()):
            cases.append((source, expected[name]))
    if not cases:
        raise ValueError(f"{root}: no cases found")
    return cases


def matches(source, expected, result):
    if result.stdout:
        return False
    if expected == "ok" or expected.startswith("run "):
        warnings = expected.split()[2:]
        pattern = ""
        for item in warnings:
            code, position = item.split("@")
            pattern += re.escape(f"{source}:{position}: warning: ") + r"[^\n]+ \["
            pattern += re.escape(code) + r"\]\n +\|\n[0-9]+ \| [^\n]*\n +\| [ \t]*\^+\n"
        return result.returncode == 0 and re.fullmatch(pattern, result.stderr) is not None
    code, location = expected.split()
    if location.count(":") > 1:
        filename, line, column = location.rsplit(":", 2)
        source = Path(filename)
        location = f"{line}:{column}"
    prefix = f"{source}:{location}: "
    return result.returncode == 1 and re.fullmatch(
        re.escape(prefix) + r"[^\n]+ \[" + re.escape(code)
        + r"\]\n +\|\n[0-9]+ \| [^\n]*\n +\| [ \t]*\^+\n", result.stderr
    ) is not None


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("compiler", type=Path)
    args = parser.parse_args()
    compiler = args.compiler.resolve()
    root = Path(__file__).resolve().parents[1] / "cases"
    cases = load_cases(root)
    failed = 0
    for source, expected in cases:
        result = subprocess.run(
            [compiler, "check", source], capture_output=True, encoding="utf-8", timeout=10
        )
        if matches(source, expected, result) and expected.startswith("run "):
            with TemporaryDirectory() as tmp:
                program = Path(tmp) / "program"
                result = subprocess.run([compiler, "build", source, "-o", program],
                                        capture_output=True, encoding="utf-8", timeout=30)
                if result.returncode == 0:
                    result = subprocess.run([program], cwd=tmp, capture_output=True,
                                            encoding="utf-8", timeout=10)
                    if (result.returncode == int(expected.split()[1])
                            and not result.stdout and not result.stderr):
                        continue
        elif matches(source, expected, result):
            continue
        failed += 1
        print(f"{source.relative_to(root)} expected={expected} "
                  f"exit={result.returncode} stdout={result.stdout!r} stderr={result.stderr!r}",
                  file=sys.stderr)
    print(f"batt cases: {len(cases) - failed}/{len(cases)} passed")
    return int(failed != 0)


if __name__ == "__main__":
    try:
        sys.exit(main())
    except (OSError, ValueError, subprocess.TimeoutExpired) as error:
        sys.exit(str(error))
