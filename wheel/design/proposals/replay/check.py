"""得点とリプレイの接続案を読み、C の入口を生成して実行する。"""
import argparse
from pathlib import Path
import subprocess
import sys
from string import Template
from tempfile import TemporaryDirectory

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent))
from tx import header
from check_effects import Rejected
from check_names import provide, source_files
from effects import Effects
from names import Scope


def generate(source):
    files = source_files(HERE)
    file = "main.entry.wh"
    files[file] = source
    pkg = provide(files)
    impl, = pkg.units[file].declarations
    Effects(pkg).body(file, impl)
    scope = Scope(pkg, file)
    sig, env = scope.routine(impl)
    def game(name):
        return ("type", "game.tx.wh", name)

    if (sig.effects != (game("Game"),) or sig.values != ("ℕ", game("Move"))
            or sig.returns[0] != game("Reply")):
        raise Rejected("unsupported C signature")
    save, = (d for d in pkg.units["game.tx.wh"].declarations if d.name == "Game!save")
    if ("failed", "false") not in pkg.contracts[f"game.tx.wh:{save.line}"]:
        raise Rejected("save may fail")
    # 最初の操作が失敗したら契約違反。終了の確認が取れなければ先へ進まない。
    match scope.term(impl.body, env):
        case ("body", ("tail", ("transaction", ("local", 0), session, ("body",
                ("let", (":", "_", "ℕ"), ("call!", ("!", first, "save"), ("local", 1))),
                ("tail", ("call!", ("!", last, "append"), ("local", 2))))))) if first == last == session:
            calls = """if (Game_Tx_save(s, score).failed) {
        Wheel_Outcome end = Game_rollback(s);
        if (end == Wheel_Unknown) return Unconfirmed;
        return end == Wheel_RolledBack ? Violation : Conflict;
    }
    Game_Tx_append_Exit result = Game_Tx_append(s, move);"""
        case _:
            raise Rejected("unsupported turn body")
    signature = f"Status {impl.name}(Game *g, Wheel_Nat score, Move move, Game_Tx_append_Exit *out)"
    turn = '#pragma once\n#include "game.h"\n' + signature + ";\n"
    code = Template((HERE / "turn.c.in").read_text()).substitute(signature=signature, operations=calls)
    return turn, code


def verify(output):
    source = (HERE / "main.entry.wh").read_text()
    turn, code = generate(source)
    output.mkdir(parents=True, exist_ok=True)
    (output / "game.tx.h").write_text(header(HERE / "game.tx.wh"))
    (output / "turn.h").write_text(turn)
    (output / "turn.c").write_text(code)
    print(code, flush=True)
    for opt in ("-O0", "-O2"):
        exe = output / ("replay" + opt)
        subprocess.run(["clang", "-std=c23", "-pthread", "-Wall", "-Wextra", "-Werror", opt,
                        "-I", output, "-I", HERE, HERE / "arcade.c", output / "turn.c",
                        "-o", exe], check=True)
        subprocess.run([exe.resolve()], check=True)
    for change, reason in [("g!save(score)", "active tx required"),
                           ("tx g as t { t!save(score) }", "nested tx")]:
        try:
            generate(source.replace("s!save(score)", change))
        except Rejected as error:
            if reason != str(error):
                raise
            print("rejected", change, error)
        else:
            raise AssertionError(change)
    assert generate(source.replace("as s", "as other").replace("s!", "other!")) == (turn, code)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--out", type=Path, help="生成した C と実行ファイルを残すディレクトリ")
    args = parser.parse_args()
    if args.out:
        verify(args.out.resolve())
    else:
        with TemporaryDirectory() as directory:
            verify(Path(directory))
