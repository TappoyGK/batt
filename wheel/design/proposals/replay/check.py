"""得点とリプレイの接続案を読み、C の入口を生成して実行する。"""
import argparse
from pathlib import Path
import subprocess
import sys
from string import Template
from tempfile import TemporaryDirectory

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent))
from tx import analyze, header, title
from check_effects import Rejected
from check_names import provide, source_files
from effects import Effects
from names import Scope


def operations(body, binding):
    views = {slot: f"tx->arg{i}" for i, slot in enumerate(binding.slots, 1)}
    # この例の C 型で表せる捨て位置への save と、末尾の append に限る。
    match body:
        case ("body", ("tail", ("tx", ("body", *steps)))):
            pass
        case _:
            raise Rejected("expected a tail tx")
    lines = []
    for i, step in enumerate(steps):
        match step:
            case ("let", (":", "_", "ℕ"), ("call!", ("!", ("local", 0), "save"), ("local", 2))):
                lines.append(f"(void)save({views[0]}, score);")
            case ("tail", ("call!", ("!", ("local", 1), "append"), ("local", 3))) if i == len(steps) - 1:
                lines.append(f"Exit result = append({views[1]}, move);")
            case _:
                raise Rejected(f"unsupported statement: {step}")
    if not steps or steps[-1][0] != "tail":
        raise Rejected("missing result")
    return "\n    ".join(lines)


def generate(raw):
    plan = analyze(HERE / "arcade.platform.wh", raw)
    routes, = plan.routes.values()
    binding, = routes.values()
    files = source_files(HERE)
    files["arcade.platform.wh"] = plan.public
    pkg = provide(files)
    effects = Effects(pkg)
    entry, = pkg.units["arcade.platform.wh"].declarations
    file = "main.entry.wh"
    impl, = pkg.units[file].declarations
    effects.body(file, impl)
    scope = Scope(pkg, file)
    sig, env = scope.routine(impl)
    def game(name):
        return ("type", "game.effect.wh", name)

    if (sig.effects != (game("Progress"), game("Replay"))
            or sig.values != ("ℕ", game("Move")) or sig.returns[0] != game("Reply")):
        raise Rejected("unsupported C signature")
    save, = (d for d in pkg.units["game.effect.wh"].declarations if d.name == "Progress!save")
    if ("failed", "false") not in save.contracts:
        raise Rejected("save may fail")
    calls = operations(scope.term(impl.body, env), binding)
    signature = (f"Status {entry.name}(const Arcade *arcade, Progress *p, Replay *r, "
                 "unsigned score, Move move, Exit *out)")
    turn = '#pragma once\n#include "game.h"\n' + signature + ";\n"
    args = ", ".join(("p", "r")[i] for i in binding.slots)
    code = Template((HERE / "turn.c.in").read_text()).substitute(
        signature=signature, provider=binding.name, args=args, handle=title(binding.name),
        operations=calls)
    return header(plan), turn, code


def verify(output):
    raw = (HERE / "arcade.platform.wh").read_bytes()
    arcade, turn, code = generate(raw)
    output.mkdir(parents=True, exist_ok=True)
    (output / "arcade.h").write_text(arcade)
    (output / "turn.h").write_text(turn)
    (output / "turn.c").write_text(code)
    print(code, flush=True)
    for opt in ("-O0", "-O2"):
        exe = output / ("replay" + opt)
        subprocess.run(["clang", "-std=c23", "-pthread", "-Wall", "-Wextra", "-Werror", opt,
                        "-I", output, "-I", HERE, HERE / "arcade.c", output / "turn.c",
                        "-o", exe], check=True)
        subprocess.run([exe.resolve()], check=True)
    clause = b"tx(p, r) by saveTurn"
    for change, reason in [(b"", "got 0"), (b"tx(p) by first\n    tx(r) by second", "got 0"),
                           (b"tx(p, score) by wrong", "invalid participants"),
                           (clause + b"\n    tx(r, p) by other", "got 2")]:
        try:
            generate(raw.replace(clause, change))
        except Rejected as error:
            if reason not in str(error):
                raise
            print("rejected", change, error)
        else:
            raise AssertionError(change)
    renamed, turn, call = generate(raw.replace(b"saveTurn", b"recordTurn"))
    assert "RecordTurnBindings recordTurn;" in renamed and "arcade->recordTurn," in call
    with TemporaryDirectory() as other:
        Path(other, "arcade.h").write_text(renamed)
        Path(other, "turn.h").write_text(turn)
        mismatch = subprocess.run(["clang", "-std=c23", "-I", other, "-I", HERE, "-fsyntax-only",
                                   HERE / "arcade.c"], text=True, capture_output=True)
        if mismatch.returncode == 0 or "saveTurn" not in mismatch.stderr:
            raise AssertionError(mismatch.stderr)
        print("renamed provider rejected by old C implementation:", mismatch.stderr.splitlines()[0])


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--out", type=Path, help="生成した C と実行ファイルを残すディレクトリ")
    args = parser.parse_args()
    if args.out:
        verify(args.out.resolve())
    else:
        with TemporaryDirectory() as directory:
            verify(Path(directory))
