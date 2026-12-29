"""wheel1 の例が拾わなかった診断と、設計側の判定根拠の対応を検査する。"""
from collections import Counter
from pathlib import Path
import re


HERE = Path(__file__).resolve().parent


def check(features, coverage):
    expected = re.findall(r"^- `([^`]+)`$", features, re.M)
    counts = re.findall(r"例が触れていない未対応の理由は (\d+) 種類", features)
    if not counts or int(counts[0]) != len(expected):
        raise ValueError("features.md の語句の数と一覧が一致しない")
    classified = []
    for line in coverage.splitlines():
        if not line.startswith("| `"):
            continue
        names, kind, rule, decision = line.strip("|").split(" | ")
        if not re.fullmatch(r"`[^`]+`(?:<br>`[^`]+`)*", names.strip()):
            raise ValueError(line)
        if kind not in {"既定", "明文化", "追補", "範囲外", "追補・範囲外"} or not rule or not decision.strip():
            raise ValueError(line)
        classified.extend(re.findall(r"`([^`]+)`", names))
    duplicates = [s for s, n in Counter(classified).items() if n != 1]
    missing = sorted(set(expected) - set(classified))
    if duplicates or missing:
        raise ValueError(f"重複 {duplicates!r}  未分類 {missing!r}")
    return len(expected), len(classified)


if __name__ == "__main__":
    cases, rules = check((HERE.parent / "wheel1/features.md").read_text(), (HERE / "coverage.md").read_text())
    print(f"coverage: {cases} reasons mapped, {rules} documented including earlier versions")
