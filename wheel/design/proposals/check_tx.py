"""取引の提供宣言の集約、既存の振込例との接続、生成した C の相互運用を調べる。"""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from tx import analyze, header
from check_effects import Rejected
from check_names import EXAMPLES, source_files

HERE = Path(__file__).resolve().parent
BANK = HERE / "bank"
SOURCE = BANK / "bank.platform.wh"
CLANG = ["clang", "-std=c23", "-Wall", "-Wextra", "-Werror", "-pedantic"]


def reject(reason, path, text):
    try:
        header(analyze(path, text.encode()))
    except Rejected as error:
        assert reason in str(error), error
        return str(error)
    raise AssertionError(text)


def declarations():
    text = SOURCE.read_text()
    original = header(analyze(SOURCE))
    assert original.count("BankingTx *banking_begin(") == 1
    assert original.count("Outcome banking_end(") == 1
    assert original.count("LoggingTx *logging_begin(") == 1
    assert original.count("Outcome logging_end(") == 1
    use, send, refund, record = text.strip().split("\n\n")

    def generate(*entries):
        return header(analyze(SOURCE, "\n".join([use, *entries]).encode()))

    assert generate(record, refund, send) == generate(send, record) == original
    rename = refund.replace("a:", "x:").replace("a!", "x!").replace("tx(a,", "tx(x,")
    assert generate(send, rename, record) == original
    reversed_params = refund.replace("a: ledger.Accounts, j: ledger.Journal",
                                     "j: ledger.Journal, a: ledger.Accounts")
    reordered = analyze(SOURCE, (use + "\n" + reversed_params).encode())
    routes, = reordered.routes.values()
    provider, = routes.values()
    assert provider.slots == (1, 0)
    assert generate(send, reversed_params, record) == original
    alias = text.replace("use ledger", "use ledger as l").replace("ledger.", "l.")
    assert header(analyze(SOURCE, alias.encode())) == original
    assert "ExternalTx *external_begin(" in generate(send, refund.replace("banking", "external"))
    assert "logging" not in generate(send, refund)
    conflict = reject("conflicting provider banking", SOURCE, text.replace("by logging", "by banking"))
    assert "bank.platform.wh:5" in conflict and "bank.platform.wh:13" in conflict
    reject("conflicting provider banking", SOURCE, text.replace("tx(a, j)", "tx(j, a)", 1))
    reject("invalid participants", SOURCE, text.replace("tx(a, j)", "tx(j, j)", 1))
    reject("invalid participants", SOURCE, text.replace("tx(a, j)", "tx(a, t)", 1))
    reject("got 0", SOURCE, text.replace("tx(a, j) by banking", "tx(a) by one\n    tx(j) by two"))
    reject("got 2", SOURCE, text + "\n    tx(j) by other\n")
    assert header(analyze(EXAMPLES / "game/arcade.platform.wh")) == "#pragma once\n"
    print("declarations: deduplication, stable ABI, name and type collisions, no tx OK")
    return original


def multiple(directory):
    # 実際の銀行受付のヘッダーに提供宣言だけを足す。依存先の .wh は渡さない。
    files = source_files(EXAMPLES / "database", headers_only=True)
    path = directory / "bank.platform.wh"
    (directory / "ledger.effect.wh").write_bytes(files["ledger.effect.wh"].read_bytes())
    base = files[path.name].read_text()
    both = "    tx(a, j) by banking\n"
    single = "    tx(j) by logging\n"

    def resolve(clauses):
        plan = analyze(path, (base + "\n" + clauses).encode())
        routes, = plan.routes.values()
        return {tuple(sorted(op for _, op in group.operations)): binding.name
                for group, binding in routes.items()}

    expected = {("credit", "debit", "recordWithFee"): "banking", ("reject",): "logging"}
    assert resolve(both + single) == resolve(single + both) == expected
    assert resolve(both) == {key: "banking" for key in expected}
    reject("got 0", path, base + "\n" + single)
    print("submit: exact provider for rejection, unique covering provider as fallback OK")


def aliasing(directory):
    # 二つの仮引数に同じ実体を渡す。行は二列のまま、作業用実体は一つだけにする。
    source = """use ledger
entry fn move(a: ledger.Accounts, b: ledger.Accounts; t: ledger.Request): ledger.Reply
    !{tx(a!debit, b!credit)}
    tx(a, b) by pair
"""
    path = directory / "double.platform.wh"
    plan = analyze(path, source.encode())
    (directory / "double.h").write_text(header(plan))
    code = """#include "double.h"
struct Accounts { int n; };
struct AccountsTx { int n; };
int main(void) {
    Accounts live = {12}, other = {13};
    const PairRow rows[] = {{&live, &live}, {&live, &live}};
    if (!pair_connected((PairBindings){rows, 1}, &live, &live)) return 1;
    if (pair_connected((PairBindings){rows, 1}, &live, &other)) return 2;
    if (pair_connected((PairBindings){rows, 2}, &live, &live)) return 3;
    AccountsTx work = {live.n};
    PairTx tx = {&work, &work, nullptr};
    --tx.arg1->n;
    if (tx.arg2->n != 11 || live.n != 12) return 4;
    return 0;
}
"""
    exe = directory / "aliasing"
    subprocess.run([*CLANG, "-I", directory, "-x", "c", "-", "-o", exe],
                   text=True, input=code, check=True)
    subprocess.run([exe], check=True)
    print("aliasing: repeated type, shared work, duplicate rows OK")


def compile_host(directory, expected):
    # 見えるのは二つの公開ファイルだけ。壊れたアプリを置いても同じヘッダーになる。
    path = directory / SOURCE.name
    path.write_bytes(SOURCE.read_bytes())
    ledger = directory / "ledger.effect.wh"
    ledger.write_bytes((BANK / ledger.name).read_bytes())
    assert header(analyze(path)) == expected
    (directory / "main.entry.wh").write_text("@")
    assert header(analyze(path)) == expected
    (directory / "bank.h").write_text(expected)
    for opt in ("-O0", "-O2"):
        obj = directory / "bank.o"
        exe = directory / "client"
        args = [*CLANG, opt, "-I", directory]
        subprocess.run([*args, "-c", BANK / "bank.c", "-o", obj], check=True)
        subprocess.run([*args, BANK / "client.c", obj, "-o", exe], check=True)
        subprocess.run([exe], check=True)
    invalid = '#include "ledger.h"\nvoid f(BankingTx *t) { credit(t->arg2, Send); }'
    wrong = subprocess.run([*CLANG, "-I", directory, "-I", BANK, "-fsyntax-only", "-x", "c", "-"],
                           input=invalid, text=True, capture_output=True)
    assert wrong.returncode and "JournalTx" in wrong.stderr and "AccountsTx" in wrong.stderr
    print("C: isolated host build, invalid view rejected OK")


if __name__ == "__main__":
    with TemporaryDirectory() as temp:
        multiple(Path(temp))
        compile_host(Path(temp), declarations())
        aliasing(Path(temp))
