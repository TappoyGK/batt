"""適合例の JSON と wheel コンパイラのコマンドを仲介する。

    python3 -B wheel/wheel0/adapter.py <コンパイラの実行ファイル> [<clang に足す引数>...]

標準入力の各ケースについて、ソースを一時フォルダに書き出し、コンパイラの check を起動し、
行単位の出力を JSON に詰め替える。calls があれば、emit が出した C を Clang でビルドし、呼び出し
ごとに起動して出口を読む。受理、拒否、検査、出口をここで決めない。ケース名は結果を返すキーに
だけ使い、コンパイラには渡さない。知らない入力や出力は補わずに失敗させる。
"""
import json
import os
from pathlib import Path
import subprocess
import sys
import tempfile


# 適合例が位置まで照合するのは、字句と式の拒否だけ。
LOCATED = {"character", "expression"}
CC = os.environ.get("CC", "clang")


def run(*command):
    done = subprocess.run(command, stdout=subprocess.PIPE)
    return done.returncode, done.stdout.decode("utf-8")


def unexpected(code, output):
    raise ValueError(f"unexpected result, exit code {code}: {output!r}")


def checked(code, output):
    match code, [line.split(" ") for line in output.splitlines()]:
        case 0, [["accept"], *lines]:
            checks = []
            for line in lines:
                match line:
                    case ["check", function, kind, typ, file, byte]:
                        checks.append({"function": function, "kind": kind, "type": typ, "file": file, "byte": int(byte)})
                    case ["contract", _, _, _, _]:
                        pass  # 適合例の checks は所属の検査だけを並べる
                    case _:
                        unexpected(code, output)
            return {"status": "accept", "checks": checks}
        case 1, [["reject", rule, file, byte, line, column]]:
            place = {"file": file, "byte": int(byte), "line": int(line), "column": int(column)}
            return {"status": "reject", "rule": rule, **(place if rule in LOCATED else {})}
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


def observe(compiler, flags, case):
    if not {"files", "inspect"} <= set(case) <= {"files", "inspect", "roots", "calls"} or case["inspect"] != "functions":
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
        result = checked(*run(compiler, "check", *roots, package))
        if "calls" not in case or result["status"] == "reject":
            return result
        code, source = run(compiler, "emit", package)
        if code:
            unexpected(code, source)
        c_file, program = Path(folder, "program.c"), Path(folder, "program")
        c_file.write_text(source, encoding="utf-8")
        subprocess.run([CC, "-std=c23", "-Wall", "-Wextra", "-Werror", *flags, "-o", program, c_file], check=True)
        return result | {"exits": [ended(*run(program, name, *map(argument, args))) for name, *args in case["calls"]]}


def main():
    if len(sys.argv) < 2:
        sys.exit(__doc__)
    cases = json.loads(sys.stdin.buffer.read().decode("utf-8"))
    results = {name: observe(sys.argv[1], sys.argv[2:], case) for name, case in cases.items()}
    sys.stdout.buffer.write(json.dumps(results, ensure_ascii=False).encode("utf-8") + b"\n")


if __name__ == "__main__":
    main()
