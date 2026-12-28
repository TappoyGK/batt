"""公開した取引型だけからヘッダーを生成し、別々の C ファイルと照合する。"""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from tx import Effects, header, provide

HERE = Path(__file__).resolve().parent
BANK = HERE / "bank"
TX = BANK / "ledger.tx.wh"


def verify(output):
    raw = TX.read_bytes()
    public = (BANK / "bank.platform.wh").read_text()
    for text in (public, public.split("entry fn refund")[0]):
        pkg = provide({TX.name: raw.decode(), "bank.platform.wh": text})
        Effects(pkg)
    generated = header(TX)
    assert generated.count("Ledger_begin(") == 1
    assert generated.count("LedgerTx_reject(") == 1
    assert "LedgerTx_debit(LedgerTx *, Account, WheelNat);" in header(
        HERE.parent / "examples/transfer/ledger.tx.wh")
    assert "bool defined;" in header(HERE.parent / "examples/turns/game.tx.wh")
    h = output / "ledger.tx.h"
    h.write_text(generated)
    flags = ["clang", "-std=c23", "-pthread", "-Wall", "-Wextra", "-Werror", "-I", output]
    for opt in ("-O0", "-O2"):
        exe = output / "bank"
        subprocess.run([*flags, opt, BANK / "bank.c", BANK / "client.c", "-o", exe], check=True)
        subprocess.run([exe], check=True)
    # 開始前の実体をメソッドに渡せない。引数を変更したら古い提供者も拒否する。
    for code, source, why in [
        (generated, (BANK / "client.c").read_text().replace("LedgerTx_debit(s,", "LedgerTx_debit(db,"),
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
