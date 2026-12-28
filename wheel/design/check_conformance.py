"""wheel の適合例を照合する。別の処理系には入力だけを渡し、結果を独立に比較できる。"""
import argparse
import json
from pathlib import Path
import subprocess


DIRECTORY = Path(__file__).resolve().parent / "conformance"


def unique(pairs):
    data = {}
    for key, value in pairs:
        if key in data:
            raise ValueError(f"duplicate key {key}")
        data[key] = value
    return data


def read_json(path):
    return json.loads(path.read_text(encoding="utf-8"), object_pairs_hook=unique)


def package(case):
    """実装には論理ファイル名と原文を渡す。ディレクトリ名と期待値は渡さない。"""
    files = {}
    for relative in case["files"]:
        path = DIRECTORY / relative
        if path.name in files:
            raise ValueError(f"duplicate source {path.name}")
        # CR LF も含め、字句解析に渡す入力を保存する。
        files[path.name] = path.read_bytes().decode("utf-8")
    return {**{k: v for k, v in case.items() if k not in ("files", "expect")}, "files": files}


def render(value):
    return json.dumps(value, ensure_ascii=False, sort_keys=True)


def run_adapter(command, requests):
    completed = subprocess.run(command, input=render(requests).encode("utf-8"), stdout=subprocess.PIPE)
    if completed.returncode:
        raise ValueError(f"adapter exited with {completed.returncode}")
    return json.loads(completed.stdout.decode("utf-8"), object_pairs_hook=unique)


def canonical(value):
    """列挙順に意味のない項目だけを整列する。重複、呼び出し順、履歴の順は保つ。"""
    if isinstance(value, dict):
        result = {}
        for key, child in value.items():
            child = canonical(child)
            if key in ("checks", "verified", "required", "outcomes", "balances") and isinstance(child, list):
                child.sort(key=render)
            result[key] = child
        return result
    if isinstance(value, list):
        return [canonical(child) for child in value]
    return value


def compare(expected, observed):
    if not isinstance(observed, dict):
        raise ValueError("expected an object keyed by case name")
    differences = []
    for key in sorted(set(expected) | set(observed)):
        if key not in expected:
            differences.append(f"{key}: unexpected case")
        elif key not in observed:
            differences.append(f"{key}: missing case")
        elif render(canonical(expected[key])) != render(canonical(observed[key])):
            differences.append(f"{key}\n  expected {render(expected[key])}\n  observed {render(observed[key])}")
    return differences


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    cases = read_json(DIRECTORY / "cases.json")
    parser.add_argument("--case", action="append", choices=cases, help="対象を選ぶ。複数指定可")
    modes = parser.add_mutually_exclusive_group()
    modes.add_argument("--requests", action="store_true", help="期待結果を含めず、入力一式を JSON で表示する")
    modes.add_argument("--results", action="store_true", help="照合モデルが得た結果を JSON で表示する")
    modes.add_argument("--compare", type=Path, help="他の処理系の結果 JSON を照合する")
    modes.add_argument("--adapter", nargs=argparse.REMAINDER, help="以降のコマンドに入力 JSON を渡し、標準出力を照合する")
    args = parser.parse_args()
    if args.adapter == []:
        parser.error("--adapter requires a command")
    if args.case:
        cases = {key: cases[key] for key in args.case}
    expected = {key: case["expect"] for key, case in cases.items()}
    if args.compare:
        observed = read_json(args.compare)
    else:
        requests = {key: package(case) for key, case in cases.items()}
        if args.requests:
            print(render(requests))
            return
        if args.adapter:
            observed = run_adapter(args.adapter, requests)
        else:
            from case_model import observe
            observed = {key: observe(request) for key, request in requests.items()}
    if args.results:
        print(render(observed))
        return
    errors = compare(expected, observed)
    if errors:
        parser.exit(1, "\n".join(errors) + "\n")
    print(f"{len(cases)} cases matched")


if __name__ == "__main__":
    try:
        main()
    except (OSError, ValueError) as exc:
        raise SystemExit(str(exc)) from exc
