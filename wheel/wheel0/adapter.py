"""適合例の JSON と wheel コンパイラのコマンドを仲介する。

    python3 -B wheel/wheel0/adapter.py <コンパイラの実行ファイル> [<clang に足す引数>...]

標準入力の各ケースについて、ソースを一時フォルダに書き出し、コンパイラの check を起動し、
行単位の出力を JSON に詰め替える。calls があれば、emit が出した C を Clang でビルドし、呼び出し
ごとに起動して出口を読む。受理、拒否、検査、出口をここで決めない。ケース名は結果を返すキーに
だけ使い、コンパイラには渡さない。知らない入力や出力は補わずに失敗させる。

inspect が impact のケースは、個体名の付いた HP と弾の JSON を World などの引数の綴りに直し、返った World を
JSON に直す。個体の番号は現れた順に付け、結果の計算はしない。

inspect が proofs と effects のケースは、check が書く証明と外部の操作の行を並べる。enumerate のケースは、search が
出した C をビルドし、cases 件まで調べさせて最後の行を読む。環境変数 WHEEL_DIRECT があれば、最適化しない C を使う。
"""
import json
import os
import re
from pathlib import Path
import subprocess
import sys
import tempfile


# 適合例が位置まで照合するのは、字句と式の拒否だけ。
LOCATED = {"character", "expression"}
CC = os.environ.get("CC", "clang")
DIRECT = ["--direct"] if os.environ.get("WHEEL_DIRECT") else []


def run(*command):
    done = subprocess.run(command, stdout=subprocess.PIPE)
    return done.returncode, done.stdout.decode("utf-8")


def unexpected(code, output):
    raise ValueError(f"unexpected result, exit code {code}: {output!r}")


def checked(code, output, inspect):
    match code, [line.split(" ") for line in output.splitlines()]:
        case 0, [["accept"], *lines]:
            checks, verified, required = [], [], []
            for line in lines:
                match line:
                    case ["check", function, kind, typ, file, byte]:
                        checks.append({"function": function, "kind": kind, "type": typ, "file": file, "byte": int(byte)})
                    case ["contract", _, _, _, _]:
                        pass  # 適合例の checks は所属の検査だけを並べる
                    case ["proof", name, _, _]:
                        verified.append(name)
                    case ["effect", function, receiver, operation, _, _]:
                        required.append(f"{function}({receiver})!{operation}")
                    case _:
                        unexpected(code, output)
            result = {"proofs": {"verified": sorted(verified)}, "effects": {"required": sorted(required)}}
            return {"status": "accept"} | result.get(inspect, {"checks": checks})
        case 1, [["reject", rule, file, byte, line, column], *given] if all(x[0] == "given" for x in given):
            place = {"file": file, "byte": int(byte), "line": int(line), "column": int(column)}
            lengths = {"length": int(n) for _, _, what, n in given if what == "length"}
            return {"status": "reject", "rule": rule, **(place if rule in LOCATED else {}), **lengths}
    unexpected(code, output)


def ended(code, output):
    match code, output.splitlines():
        case 0, [line] if line.startswith(("ret ", "fail ")):
            return line
        case 1, [line] if line.startswith("violation "):
            _, what, file, byte = line.split(" ")
            return {"violation": what, "file": file, "byte": int(byte)}
    unexpected(code, output)


def argument(value):
    if isinstance(value, bool):
        return "true" if value else "false"
    if isinstance(value, int):
        return str(value)
    raise ValueError(f"unsupported argument: {value!r}")


def spelled_map(pairs):
    return "{" + ", ".join(f"{k} ↦ {v}" for k, v in pairs) + "}"


def impact_arguments(hp, target, power):
    """引数の綴りと、番号から個体名への対応"""
    players = {name: f"#{i}" for i, name in enumerate(hp)}
    bullets = {name: f"#{i}" for i, (name, _) in enumerate(target)}
    world = f"World {{ players ≔ {{{', '.join(players.values())}}}, hp ≔ {spelled_map((players[p], n) for p, n in hp.items())} }}"
    return [world, "{" + ", ".join(bullets.values()) + "}", spelled_map((bullets[b], players[p]) for b, p in target),
            spelled_map((bullets[b], n) for b, n in power)], {i: name for name, i in players.items()}


WORLD = re.compile(r"World \{ players ≔ \{([^{}]*)\}, hp ≔ \{([^{}]*)\}, alive ≔ \{([^{}]*)\} \}")


def items(text):
    return text.split(", ") if text else []


def impact_exit(line, names):
    word, _, value = line.partition(" ")
    worlds = []
    for players, hp, alive in WORLD.findall(value):
        pairs = [pair.split(" ↦ ") for pair in items(hp)]
        if sorted(items(players)) != sorted(p for p, _ in pairs):
            raise ValueError(f"hp is not defined on the players: {line}")
        worlds.append({"hp": {names[p]: int(n) for p, n in pairs}, "alive": sorted(names[p] for p in items(alive))})
    form = WORLD.sub("W", value)
    if word != "ret" or form not in ("W", "(W, W)"):
        raise ValueError(f"unexpected result: {line}")
    return worlds[0] if form == "W" else worlds


def impact_call(program, name, *args):
    spelled, names = impact_arguments(*args)
    line = ended(*run(program, name, *spelled))
    return impact_exit(line, names) if isinstance(line, str) else line


def build(folder, source, flags):
    c_file, program = Path(folder, "program.c"), Path(folder, "program")
    c_file.write_text(source, encoding="utf-8")
    subprocess.run([CC, "-std=c23", "-Wall", "-Wextra", "-Werror", *flags, "-o", program, c_file], check=True)
    return program


def enumerated(compiler, flags, folder, package, target, cases):
    code, source = run(compiler, "search", *DIRECT, target, package)
    if code:
        unexpected(code, source)
    # 除外する候補が続いても終わるように、試す候補の数も限る。
    code, output = run(build(folder, source, flags), "0", str(cases), str(1000 + 100 * cases))
    match code, [line.split(" ") for line in output.splitlines()]:
        case 0, [[status, _, done, _]]:
            return {"status": status, "checked": int(done)}
        case 1, [["violation", *_], ["counterexample", _, done, _], *_]:
            return {"status": "counterexample", "checked": int(done)}
    unexpected(code, output)


KEYS = {"functions": {"roots", "calls"}, "impact": {"roots", "calls"}, "proofs": {"roots"}, "effects": {"roots"}, "enumerate": {"target", "cases"}}


def observe(compiler, flags, case):
    if not {"files", "inspect"} <= set(case) or not set(case) - {"files", "inspect"} <= KEYS.get(case["inspect"], set()):
        raise ValueError(f"unsupported request: {sorted(case)}, inspect {case['inspect']!r}")
    with tempfile.TemporaryDirectory(prefix="wheel-case-") as folder:
        package = Path(folder, "package")
        package.mkdir()
        for name, source in case["files"].items():
            path = package / name
            if not path.resolve().is_relative_to(package.resolve()):
                raise ValueError(f"file outside the package: {name}")
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_bytes(source.encode("utf-8"))
        roots = [word for root in case.get("roots", []) for word in ("--root", root)]
        if case["inspect"] == "enumerate":
            return enumerated(compiler, flags, folder, package, case["target"], case["cases"])
        result = checked(*run(compiler, "check", *roots, package), case["inspect"])
        if "calls" not in case or result["status"] == "reject":
            return result
        code, source = run(compiler, "emit", *DIRECT, package)
        if code:
            unexpected(code, source)
        program = build(folder, source, flags)
        if case["inspect"] == "impact":
            return {"status": result["status"], "exits": [impact_call(program, *call) for call in case["calls"]]}
        return result | {"exits": [ended(*run(program, name, *map(argument, args))) for name, *args in case["calls"]]}


def main():
    if len(sys.argv) < 2:
        sys.exit(__doc__)
    cases = json.loads(sys.stdin.buffer.read().decode("utf-8"))
    results = {name: observe(sys.argv[1], sys.argv[2:], case) for name, case in cases.items()}
    sys.stdout.buffer.write(json.dumps(results, ensure_ascii=False).encode("utf-8") + b"\n")


if __name__ == "__main__":
    main()
