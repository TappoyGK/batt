"""反復 fold を提案の書き方のまま処理系に渡し、作用と取引の出口を設計側の期待値と比べる。

    python3 -B wheel/wheel1/check_fold.py <wheel1 の実行ファイル>

例と期待値は design/proposals の fold-effects.md と fold-tx.md、同じ場所の実験スクリプトから読む。
取引の中で呼んだ純粋な関数の失敗と、trace に反する実装の拒否も調べる。
"""
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import re
import subprocess
import sys
from tempfile import TemporaryDirectory

HERE = Path(__file__).resolve().parent
sys.path[:0] = [str(HERE.parent / "design" / "proposals"), str(HERE.parent / "design")]
import check_fold_effects as effects  # noqa: E402
import check_fold_tx as transactions  # noqa: E402

SPLIT = '\nfn split(k: Text): Text\n    may fail\n≔ if k = "A" then fail k else k\n'
CATCH = '\nfn catch(k: Text): Text\n    may fail\n{\n    let x: Text ≔ split(k)\n    x ++ "!"\n}\n' + SPLIT
HEAD = "on host\n\nimpl fn batch(db: book.Book; keys: Seq[Text]): Text or none !{tx(db!mark, db!seal)} {\n"


def within(tail, more):
    """完了印を付けた後に tail を計算する取引"""
    return HEAD + "    tx db as s {\n        let _: Text ≔ s!seal()\n        " + tail + "\n    }\n}\n" + more


# 答えが None なら、失敗を渡す先の型がないので拒否する。
PURE = {
    "内側の let": (within('catch("A")', CATCH), "begin # rollback fail A -"),
    "二段の内側": (within('outer("A")', "\nfn outer(k: Text): Text\n    may fail\n{\n    let y: Text ≔ catch(k)\n    y\n}\n" + CATCH), "begin # rollback fail A -"),
    "失敗しない": (within('catch("B")', CATCH), "begin # commit ret B! #"),
    "取引の外": (HEAD + '    let z: Text ≔ catch("A")\n    tx db as s {\n        let _: Text ≔ s!seal()\n        z\n    }\n}\n' + CATCH, "begin # commit ret A! #"),
    "反復の中": (within('catch(["B", "A", "C"])', '\nfn catch(ks: Seq[Text]): Text\n    may fail\n{\n    fold (out: Text ≔ "") (i ∈ indices(ks)) {\n'
                 "        let x: Text ≔ split(ks[i])\n        out ++ x\n    }\n}\n" + SPLIT), "begin # rollback fail A -"),
    "型が違う": (within('let n: ℕ ≔ size("A") fail { _ ↦ "bad" }\n        if n = 0 then "z" else "B"',
                 '\nfn size(k: Text): ℕ\n    may fail\n{\n    let x: Text ≔ split(k)\n    if x = "" then 0 else 1\n}\n' + SPLIT), None),
}
WRONG = [("out ++ [value]", "[value] ++ out"), ("out ++ [value]", "out"), ("read!(src; keys[i])", 'read!(src; "x")'),
         ("read!(src; keys[i])", "src!get(keys[i])"), ("out ++ [value]", 'if value = "x" then ret out else out ++ [value]'),
         ("let value: Text ≔ read!", "let _: Text ≔ read!(src; keys[i])\n        let value: Text ≔ read!")]


def support(dest):
    for path in ("allocator.c", "include/wheel.h", "include/platform.h"):
        (dest / Path(path).name).write_bytes((HERE / path).read_bytes())


def feed(wheel, files, folder, direct):
    binary = effects.compile_app(wheel, files, folder, direct)
    return sum(effects.compare_runs(binary, effects.cases(mode)) for mode in "au")


def ledger(wheel, files, source, folder, direct, wanted):
    binary = transactions.compile_app(wheel, {**files, "scan.wh": source}, folder, HERE, direct)
    run = subprocess.run([binary], input="".join(k + "\n" for k in wanted), text=True, capture_output=True, check=True, timeout=30)
    for (k, want), got in zip(wanted.items(), run.stdout.splitlines(), strict=True):
        assert got == want, (k, want, got)
    return len(wanted)


def rejected(wheel, files, folder, what):
    folder.mkdir()
    for name, text in files.items():
        (folder / name).write_text(text, encoding="utf-8")
    run = subprocess.run([wheel, "check", folder], capture_output=True, text=True, timeout=30)
    assert run.returncode == 1 and what in run.stderr, (what, run.stdout[:200], run.stderr)
    return 1


def main():
    wheel = Path(sys.argv[1]).resolve()
    effects.support = support
    text = (effects.HERE / "fold-effects.md").read_text(encoding="utf-8")
    source = dict(re.findall(r"^### (\S+\.wh)\n\n```wheel\n(.*?)^```$", text, re.M | re.S))
    files, small, _, body = transactions.examples()
    first = {"V": "begin A rollback fail A -", "v": "begin A # commit ret sealed A#", "n": "begin A commit ret none A", "N": "begin A rollback fail none -"}
    with TemporaryDirectory() as folder, ThreadPoolExecutor(4) as pool:
        root = Path(folder)
        jobs = []
        for direct in (False, True):
            jobs.append(pool.submit(feed, wheel, source, root / f"feed{direct}", direct))
            jobs.append(pool.submit(ledger, wheel, files, small, root / f"small{direct}", direct, first))
            jobs.append(pool.submit(ledger, wheel, files, files["scan.wh"], root / f"batch{direct}", direct, transactions.expected(body, "batch")))
        for i, (code, want) in enumerate(PURE.values()):
            if want is None:
                jobs.append(pool.submit(rejected, wheel, {**files, "scan.wh": code}, root / f"pure{i}", ": type"))
            else:
                jobs.append(pool.submit(ledger, wheel, files, code, root / f"pure{i}", False, {"v": want}))
        for i, (old, new) in enumerate(WRONG):
            assert old in source["scan.wh"]
            jobs.append(pool.submit(rejected, wheel, {**source, "scan.wh": source["scan.wh"].replace(old, new, 1)}, root / f"trace{i}", "contract: trace"))
        print(f"fold: {sum(x.result() for x in jobs)} outcomes agree")


if __name__ == "__main__":
    main()
