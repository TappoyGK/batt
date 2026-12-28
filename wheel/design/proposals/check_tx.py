"""公開した取引型だけからヘッダーを生成し、別々の C ファイルと照合する。"""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from tx import Effects, header, provide

HERE = Path(__file__).resolve().parent
BANK = HERE / "bank"
TX = BANK / "ledger.tx.wh"


def check_generated_names(output, flags):
    # 利用者が旧生成名を宣言した場合と、メソッド名が別の出口型に似る場合。
    raw = """type LedgerTx ≔ Local
type Outcome ≔ Committed | RolledBack | Unknown
type WheelNat ≔ Small
tx Ledger {
    fn debit(n: ℕ): LedgerTx
    fn debitExit(n: WheelNat): Outcome
}
tx LedgerTx2 {
    fn debit(): LedgerTx
}"""
    code = """typedef enum { Local } LedgerTx;
typedef enum { Committed, RolledBack, Unknown } Outcome;
typedef enum { Small } WheelNat;
typedef unsigned Wheel_Nat;
#include "collision.tx.h"
void useLedger(Ledger_Tx *s) {
    Ledger_Tx_debit_Exit a = Ledger_Tx_debit(s, 1);
    Ledger_Tx_debitExit_Exit b = Ledger_Tx_debitExit(s, Small);
    (void)a;
    (void)b;
}
"""
    (output / "collision.tx.h").write_text(header(TX, raw.encode()))
    subprocess.run([*flags, "-fsyntax-only", "-x", "c", "-"], input=code, text=True, check=True)
    print("generated names: user types, cases, methods and result types coexist")


def verify(output):
    raw = TX.read_bytes()
    public = (BANK / "bank.platform.wh").read_text()
    for text in (public, public.split("entry fn refund")[0]):
        pkg = provide({TX.name: raw.decode(), "bank.platform.wh": text})
        Effects(pkg)
    generated = header(TX)
    assert generated.count("Ledger_begin(") == 1
    assert generated.count("Ledger_Tx_reject(") == 1
    assert "Ledger_Tx_debit(Ledger_Tx *, Account, Wheel_Nat);" in header(
        HERE.parent / "examples/transfer/ledger.tx.wh")
    assert "bool defined;" in header(HERE.parent / "examples/turns/game.tx.wh")
    h = output / "ledger.tx.h"
    h.write_text(generated)
    flags = ["clang", "-std=c23", "-pthread", "-Wall", "-Wextra", "-Werror", "-I", output]
    check_generated_names(output, flags)
    for opt in ("-O0", "-O2"):
        exe = output / "bank"
        subprocess.run([*flags, opt, BANK / "bank.c", BANK / "client.c", "-o", exe], check=True)
        subprocess.run([exe], check=True)
    # 開始前の実体をメソッドに渡せない。引数を変更したら古い提供者も拒否する。
    for code, source, why in [
        (generated, (BANK / "client.c").read_text().replace("Ledger_Tx_debit(s,", "Ledger_Tx_debit(db,"),
         "incompatible pointer types"),
        (header(TX, raw.replace(b"debit(t: Request)", b"debit(t: Request, ok: Bool)")),
         (BANK / "bank.c").read_text(), "conflicting types")
    ]:
        h.write_text(code)
        run = subprocess.run([*flags, "-I", BANK, "-fsyntax-only", "-x", "c", "-"],
                             input=source, capture_output=True, text=True)
        assert run.returncode and why in run.stderr, run.stderr
    print("rejected: wrong receiver, stale provider signature")


if __name__ == "__main__":
    with TemporaryDirectory() as directory:
        verify(Path(directory))
