"""通常の effect の C 接続案。例に使う型と末尾転送だけを生成する。"""
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parents[1]))
from check_names import EXAMPLES, public, source_files
from effects import Effects
from names import Scope, owner
from type_rules import Check, Value


def stem(file):
    return file.split(".")[0]


def ctype(t):
    match t:
        case ("apply", "Seq", "Char"):
            return "Wheel_Text"
        case ("apply", "Seq", ("apply", "Seq", "Char")):
            return "Wheel_Texts"
        case ("type", file, name) if file.endswith(".effect.wh"):
            return f"Wheel_{stem(file)}_{name}"
    raise NotImplementedError(t)


def variant(scope, decl):
    name = ctype(("type", scope.file, decl.name))
    generic, desc = decl.signature
    if generic or desc[0] != "variants":
        raise NotImplementedError(desc)
    tags, fields = [], []
    for _, case, *payload in desc[1:]:
        tags.append(f"{name}__Case_{case}")
        if payload:
            (typ,) = scope.pkg.payloads[("type", scope.file, decl.name), case]
            if ctype(typ) not in ("Wheel_Text", "Wheel_Texts"):
                raise NotImplementedError(typ)
            fields.append(f"{ctype(typ)} as_{case};")
    data = " union { " + " ".join(fields) + " };" if fields else ""
    return [
        f"typedef enum {{ {', '.join(tags)} }} {name}__Tag;",
        f"typedef struct {{ {name}__Tag tag;{data} }} {name};",
        f"typedef struct {{ bool failed, defined; {name} value; }} {name}__Exit;",
    ]


def symbol(file, decl):
    role = {"entry fn": "Entry", "fn": "Fn"}.get(decl.kind)
    suffix = f"__{role}_{decl.name}" if role else "_" + decl.name.replace("!", "_")
    return f"Wheel_{stem(file)}{suffix}"


def prototype(file, decl, sig):
    if sig.requirements or any(c not in (("may", "fail"), ("failed", "false")) for c in decl.contracts):
        raise NotImplementedError(decl)
    result = sig.returns[0]
    if result[0] == "or":
        result = result[1]
    args = ["Wheel_Allocator *allocator"]
    if decl.kind == "operation":
        receiver, _ = decl.name.split("!")
        args.append(f"Wheel_{stem(file)}_{receiver} *self")
    args.extend(f"{ctype(t)} *e{i}" for i, t in enumerate(sig.effects))
    args.extend(f"{ctype(t)} v{i}" for i, t in enumerate(sig.values))
    return f"{ctype(result)}__Exit {symbol(file, decl)}({', '.join(args)})"


def forward(pkg, effects, file, decl, declarations):
    """実体を仮引数から選び、値引数を同じ順で一度だけ末尾転送する例に限る。"""
    effects.body(file, decl)
    scope = Scope(pkg, file)
    sig, env = scope.routine(decl)
    body = scope.term(decl.body, env)
    match body:
        case ("body", ("tail", ("call!", ("!", ("local", i), op), *args))) if len(sig.effects) == 1:
            passed = [i]
            target = pkg.operations[sig.effects[i], op]
        case ("body", ("tail", ("call!", ("value", module, name), ("effects", *actual), *args))):
            passed = [effects.position(ref, sig.effects) for ref in actual]
            target = pkg.select(module, name, sig.values, tuple(sig.effects[i] for i in passed))
        case _:
            raise NotImplementedError(body)
    other = pkg.signatures[target]
    check = Check(scope)
    values = {("local", i): Value(check.shape(t), declared=t)
              for i, t in enumerate(sig.values, start=len(sig.effects))}
    for i, (arg, typ) in enumerate(zip(args, other.values, strict=True), start=1):
        check.accept(check.expr(arg, values), typ, f"{declarations[target].name} argument {i}")
    check.finish()
    if check.residual:
        raise NotImplementedError("argument checks")
    if (args != [("local", len(sig.effects) + i) for i in range(len(sig.values))]
            or sig.values != other.values or sig.returns[0] != other.returns[0]):
        raise NotImplementedError("not a type-preserving forward")
    actuals = ["allocator", *(f"e{i}" for i in passed), *(f"v{i}" for i in range(len(args)))]
    unused = [f"    (void)e{i};" for i in range(len(sig.effects)) if i not in passed]
    head = owner(file, pkg.units[file])
    public_key = next(k for k, v in pkg.pairs.items() if v == f"{file}:{decl.line}")
    public_decl = declarations[public_key]
    if ("failed", "false") in pkg.contracts[public_key] and ("failed", "false") not in pkg.contracts[target]:
        raise NotImplementedError("failure check required")
    call = symbol(target.split(":")[0], declarations[target])
    return [prototype(head, public_decl, sig) + " {", *unused, f"    return {call}({', '.join(actuals)});", "}"]


def generate(files, file):
    pkg = public(files, file)
    effects = Effects(pkg)
    unit = pkg.units[file]
    header = unit.role in (".effect.wh", ".platform.wh", ".spec.wh")
    if not header and unit.role not in (".entry.wh", ".wh"):
        raise NotImplementedError(file)
    lines = ["#pragma once", '#include "wheel.h"'] if header else []
    for dep in sorted(pkg.units):
        if dep != file and dep.endswith((".spec.wh", ".effect.wh", ".platform.wh")):
            lines.append(f'#include "{Path(dep).with_suffix(".h")}"')
    decls = {f"{f}:{d.line}": d for f, u in pkg.units.items() for d in u.declarations}
    for d in unit.declarations:
        lines.append("")
        if d.kind == "effect" and not d.signature:
            name = ctype(("type", file, d.name))
            lines.append(f"typedef struct {name} {name};")
        elif d.kind == "type":
            lines.extend(variant(Scope(pkg, file), d))
        elif d.kind in ("entry fn", "fn", "operation"):
            lines.append(prototype(file, d, pkg.signatures[f"{file}:{d.line}"]) + ";")
        elif d.kind == "impl fn":
            lines.extend(forward(pkg, effects, file, d, decls))
        else:
            raise NotImplementedError(d)
    return "\n".join(lines) + "\n"


INTERFACES = ("fs.effect.wh", "viewer.platform.wh")
APPLICATION = ("source.spec.wh", "source.wh", "main.entry.wh")
FILES = INTERFACES + APPLICATION


def emit(directory, files, units=FILES):
    directory.mkdir(parents=True, exist_ok=True)
    for name in units:
        extension = ".c" if name in ("main.entry.wh", "source.wh") else ".h"
        (directory / Path(name).with_suffix(extension)).write_text(generate(files, name))


def emit_headers(directory, files):
    """提供者とプラットフォーム向け。アプリの宣言も本体も入力に含めない。"""
    emit(directory, {n: files[n] for n in INTERFACES}, INTERFACES)


if __name__ == "__main__":
    import argparse
    parser = argparse.ArgumentParser(description=__doc__)
    mode = parser.add_mutually_exclusive_group(required=True)
    mode.add_argument("--headers", type=Path, help="ファイル表示の例の C 接続用ヘッダー二枚を出力")
    mode.add_argument("--out", type=Path, help="試作の検査用に中間ファイルも含めて出力")
    mode.add_argument("--unit", type=Path, help="この一ファイルの生成結果を表示")
    args = parser.parse_args()
    if args.unit:
        print(generate(source_files(args.unit.parent), args.unit.name), end="")
    elif args.headers:
        emit_headers(args.headers, {n: EXAMPLES / "platform" / n for n in INTERFACES})
    else:
        emit(args.out, source_files(EXAMPLES / "platform"))
