"""取引宣言一枚から、二つの C の例で使う型と操作を出力する。"""
import argparse
from pathlib import Path
import sys

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from check_declarations import parse_file
from check_effects import Rejected
from check_names import provide
from effects import Effects


def header(path, raw=None):
    source = path.read_bytes() if raw is None else raw
    unit = parse_file(path, source)
    if unit.role != ".tx.wh" or unit.imports:
        raise Rejected("expected standalone .tx.wh")
    # アプリやプラットフォームの宣言は渡さない。
    Effects(provide({path.name: source.decode()}))
    values = {d.name for d in unit.declarations if d.kind in ("entity", "record", "type")}

    def ctype(t):
        if t == "ℕ":
            return "WheelNat"
        if t == "Bool":
            return "bool"
        if isinstance(t, str) and t in values:
            return t
        raise Rejected(f"unsupported C type {t}")

    lines = ["#pragma once", "#ifndef WHEEL_TX_OUTCOME", "#define WHEEL_TX_OUTCOME",
             "typedef enum { Committed, RolledBack, Unknown } Outcome;", "#endif"]
    owners = [d.name for d in unit.declarations if d.kind == "tx"]
    if not owners:
        raise Rejected("missing transaction")
    names = set(values)
    for owner in owners:
        tx = owner + "Tx"
        if owner in names or tx in names:
            raise Rejected("C name collision")
        names.update((owner, tx))
        lines.extend([f"typedef struct {owner} {owner};", f"typedef struct {tx} {tx};",
                      f"{tx} *{owner}_begin({owner} *);", f"Outcome {owner}_commit({tx} *);",
                      f"Outcome {owner}_rollback({tx} *);"])
    for d in unit.declarations:
        if d.kind != "operation":
            continue
        owner, method = d.name.split("!")
        _, params, (_, result, _) = d.signature
        optional = result[0] == "or"
        value = ctype(result[1] if optional else result)
        symbol = f"{owner}Tx_{method}"
        # 終了の仕方と値の有無を独立に渡す。値がないとき value は読まない。
        fields = "bool failed; " + ("bool defined; " if optional else "") + value + " value;"
        lines.append(f"typedef struct {{ {fields} }} {symbol}Exit;")
        args = [owner + "Tx *", *(ctype(t) for _, _, t in params[1:])]
        lines.append(f"{symbol}Exit {symbol}({', '.join(args)});")
    return "\n".join(lines) + "\n"


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("declaration", type=Path)
    args = parser.parse_args()
    print(header(args.declaration), end="")
