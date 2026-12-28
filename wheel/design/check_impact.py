"""命中処理の二つの呼び出し元を同じ入力で照合する。実行手順は別に検収する。"""
import argparse
from pathlib import Path

from check_conformance import compare, read_json, render, run_adapter
from check_examples import impact
from check_lexical import ROOT
from check_names import provide, source_files


# 入力 HP、弾ごとの (相手, 威力)、期待する HP。個体名は入出力の対応だけに使う。
TOP = 2**64 - 1
SAMPLES = (
    ({}, [], {}),
    ({"p": 10, "q": 0}, [], {"p": 10, "q": 0}),
    ({"p": 10}, [("p", 3), ("p", 3)], {"p": 4}),
    ({"p": 6, "q": 3, "r": 4}, [("q", 3), ("p", 7), ("q", 0), ("p", 1)],
     {"p": 0, "q": 0, "r": 4}),
    ({"p": TOP}, [("p", TOP), ("p", 1)], {"p": 0}),
    ({"p": TOP + 8, "q": 10}, [("p", 3), ("q", TOP + 1)], {"p": TOP + 5, "q": 0}),
)
SIGNED = (({"p": 10}, [("p", 14), ("p", -7)], {"p": 3}),)


def world(hp):
    return dict(hp=hp, alive=sorted(p for p, value in hp.items() if value > 0))


def programs():
    files = {name: path.read_bytes().decode("utf-8")
             for name, path in source_files(ROOT / "fixtures/impact").items()}
    renamed = {name: text.replace("image", "targetsOf").replace("max", "higher")
                         .replace("impact", "applyHits").replace("advance", "step").replace("replay", "both")
               for name, text in files.items()}
    signed = {name: text.replace("power: hits → ℕ", "power: hits → ℤ") for name, text in files.items()}
    return files, renamed, signed


def suite():
    files, renamed, signed = programs()
    requests, expected = {}, {}
    for key, sources, names, samples in (
        ("original", files, ("advance", "replay"), SAMPLES),
        ("renamed", renamed, ("step", "both"), SAMPLES),
        ("signed", signed, ("advance", "replay"), SIGNED),
    ):
        provide(sources)
        calls, exits = [], []
        for hp, shots, answer in samples:
            # 二つの写像の列挙順を変える。対応は弾の同一性から決まる。
            target = [[f"b{i}", p] for i, (p, _) in enumerate(shots)]
            power = [[f"b{i}", n] for i, (_, n) in enumerate(shots)][::-1]
            if key == "signed":
                # この変種だけは負の威力も許す。各項で下限を適用してはならない。
                actual = {p: max(0, h - sum(n for q, n in shots if q == p)) for p, h in hp.items()}
            else:
                actual = impact(hp, set(dict(target)), dict(target), dict(power))
            if actual != answer:
                raise ValueError(f"incorrect fixture: {shots}")
            for name in names:
                calls.append(["scene." + name, hp, target, power])
            exits.extend([world(answer), [world(hp), world(answer)]])
        requests[key] = dict(inspect="impact", files=sources, calls=calls)
        expected[key] = dict(status="accept", exits=exits)
    return requests, expected


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    modes = parser.add_mutually_exclusive_group()
    modes.add_argument("--requests", action="store_true", help="期待値を含めず入力を表示する")
    modes.add_argument("--compare", type=Path, help="処理系の結果 JSON を照合する")
    modes.add_argument("--adapter", nargs=argparse.REMAINDER, help="以降のコマンドに入力を渡して照合する")
    args = parser.parse_args()
    if args.adapter == []:
        parser.error("--adapter requires a command")
    requests, expected = suite()
    if args.requests:
        print(render(requests))
    elif args.compare or args.adapter:
        observed = read_json(args.compare) if args.compare else run_adapter(args.adapter, requests)
        errors = compare(expected, observed)
        if errors:
            parser.exit(1, "\n".join(errors) + "\n")
        print(f"{sum(len(r['calls']) for r in requests.values())} impact calls matched")
    else:
        print("3 packages resolved and examples checked; no compiler invoked")


if __name__ == "__main__":
    try:
        main()
    except (OSError, ValueError) as exc:
        raise SystemExit(str(exc)) from exc
