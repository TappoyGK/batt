"""fold 内の取引を、仕様07の出口と C の台帳の双方から照合する。"""
import argparse
from itertools import product
from pathlib import Path
import re
import subprocess
from tempfile import TemporaryDirectory

from check_fold_proof import FoldReader, HERE, changed
from check_premises import build, snapshot
from evaluation import Evaluation, normal, fail, receive
from check_transactions import Store
from probe_control import invoke


REV = "d6f628772d3a5d551a4ccc222a52238bd15c55e8"


def examples():
    doc = (HERE / "fold-tx.md").read_text(encoding="utf-8")
    files = dict(re.findall(r"^### (\S+\.wh)\n\n```wheel\n(.*?)^```$", doc, re.M | re.S))
    assert set(files) == {"book.tx.wh", "host.platform.wh", "main.entry.wh", "scan.spec.wh", "scan.wh"}
    small, main, run = re.findall(r"^```wheel\n(on host\n\nimpl fn batch.*?)^```$", doc, re.M | re.S)
    assert files["scan.wh"] == main
    decl, = FoldReader(main.encode()).unit(".wh").declarations
    _, (tag, transaction) = decl.body
    assert tag == "tail"
    assert transaction[:3] == ("transaction", "db", "s")
    body = transaction[3]
    assert body[1][:2] == ("let", (":", "last", "Text"))
    assert body[1][2][:4] == ("fold", (("prev", "Text", '"empty"'),), "i", ("call", "indices", "keys"))
    assert body[2:] == (("let", (":", "_", "Text"), ("call!", ("!", "s", "seal"))), ("tail", "last"))
    # 本体の続行箇所だけが再帰する。第3節の展開と第2節の一段を突き合わせる。
    _, helper = FoldReader(run.encode()).unit(".wh").declarations
    branch = helper.body[1][1]
    assert branch[:2] == ("if", ("∉", "i", ("call", "indices", "keys")))
    assert branch[2] == ("body", body[2], ("tail", "prev"))
    call = 'run!(s; keys, i + 1, value)'
    _, reduced = FoldReader(changed(run, call, "value").encode()).unit(".wh").declarations
    assert reduced.body[1][1][3] == body[1][2][4]
    return files, small, run, body


class Batch(Evaluation):
    """第2節の反復。Store.call が失敗を、既存の束縛と body が ? と ret を伝播する。"""
    def __init__(self, replies, mode):
        super().__init__(Store(""))
        self.replies = replies
        self.mode = mode
        self.events = []

    def transaction(self, body):
        self.events.append("begin")
        end = self.store.tx(body)
        self.events.append("rollback" if end.failed else "commit")
        return end

    def record(self, key, end):
        def method():
            self.events.append(key)
            self.store.work += key
            return end

        def inside():
            return self.store.call(method, defined=None)

        return self.transaction(inside) if self.mode == "each" else inside()

    def walk(self, step):
        prev = "empty"
        for self.position in range(len(self.replies)):
            prev = receive(self.body(step, (prev,)))
        return normal(prev)

    def expr(self, node, env):
        match node:
            case ("fold", _, _, _, step):
                if self.mode == "helper":
                    # 意図的な誤変換。反復だけを別の関数にすると ret をここで受けてしまう。
                    return self.store.call(lambda: self.walk(step), defined=None)
                return self.walk(step)
            case ("call!", ("!", "s", "mark"), ("index", "keys", "i")):
                key = chr(65 + self.position)
                code = self.replies[self.position]
                send = fail if code.isupper() else normal
                value = {"b": "bad", "e": "end"}.get(code.lower(), key)
                return self.record(key, send() if code in "nN" else send(value))
            case ("call!", ("!", "s", "seal")):
                return self.record("#", normal("sealed"))
            case "prev" | "last":
                return normal(env[0])
            case "value":
                return normal(env[1])
            case '"end"' | '"bad"':
                return normal(node[1:-1])
            case _:
                return super().expr(node, env)

    def result(self, body):
        if self.mode == "helper":
            body = ("body", ("let?", *body[1][1:]), *body[2:])
        if self.mode == "each":
            end = self.store.call(lambda: self.body(body), defined=None)
        else:
            end = self.transaction(lambda: self.body(body))
        return " ".join([*self.events, "fail" if end.failed else "ret",
                         *(end.values or ("none",)), self.store.visible or "-"])


def expected(body, mode):
    return {"".join(row) or "-": Batch(row, mode).result(body)
            for length in range(5) for row in product("vVeEbBnN", repeat=length)}


def variants(run):
    # 失敗の出口を明示し、暗黙の伝播の不具合と、ret の行き先の誤りを切り分ける。
    explicit = changed(run, "s!mark(keys[i])?", "s!mark(keys[i]) fail { x ↦ x }?")
    helper = changed(explicit, 'tx db as s { run!(s; keys, 0, "empty") }', '''tx db as s {
        let last: Text ≔ run!(s; keys, 0, "empty") fail { v ↦ v }?
        let _: Text ≔ s!seal()
        last
    }''')
    helper = changed(helper, "!{s!mark, s!seal}", "!{s!mark}")
    helper = changed(helper, "then\n        let _: Text ≔ s!seal()\n        prev", "then prev")
    each = changed(run, 'tx db as s { run!(s; keys, 0, "empty") }', 'run!(db; keys, 0, "empty")')
    each = changed(each, "s: tx book.Book;", "db: book.Book;")
    each = changed(each, "!{s!mark, s!seal}", "!{tx(db!mark, db!seal)}")
    each = changed(each, "run!(s; keys", "run!(db; keys")
    for call in ("s!seal()", "s!mark(keys[i])"):
        each = changed(each, call, "tx db as s { " + call + " }")
    return {"batch": run, "explicit": explicit, "helper": helper, "each": each}


def compile_app(wheel, files, dest, support, direct):
    package = dest / "source"
    package.mkdir(parents=True)
    for name, source in files.items():
        (package / name).write_text(source, encoding="utf-8")
    for name in ("book.tx.wh", "host.platform.wh"):
        data = subprocess.check_output([wheel, "header", name, package], timeout=30)
        (dest / Path(name).with_suffix(".h")).write_bytes(data)
    opts = ["--direct"] if direct else []
    app = subprocess.check_output([wheel, "app", *opts, package], timeout=30)
    (dest / "app.c").write_bytes(app)
    binary = dest / "app"
    subprocess.run(["clang", "-std=c23", "-O0", "-I", dest, "-I", support / "include", "-o", binary, dest / "app.c",
                    HERE / "fold-book.c", support / "allocator.c"], check=True, timeout=60)
    return binary


def transfer(wheel):
    """元の提案の部分式に二通りの囲みを与える。fees.wh を開かずに確認する。"""
    base = HERE.parent / "examples" / "transfer"
    deps = {n: (base / n).read_text(encoding="utf-8") for n in ("ledger.tx.wh", "fees.spec.wh")}
    clause = "fees.transfer!(s; requests[i])"
    ok = "let ledger.Ok ≔ " + clause + "?"
    drop = "let _: ledger.Reply ≔ " + clause
    repack = drop + " fail { ledger.Err(_) ↦ i }"
    rejected = []
    for ty, step, expected_accept in [
        ("ledger.Reply", ok, True), ("ℕ", ok, False), ("ℕ", repack, True), ("ℕ", drop, False)
    ]:
        sig = (f"fn batch(db: ledger.Ledger; requests: Seq[ledger.Request]): {ty} "
               "!{tx(db!debit, db!credit, db!recordWithFee)}")
        done = "ledger.Ok" if ty == "ledger.Reply" else "done"
        implementation = f"""on bank
use fees

impl {sig} {{
    tx db as s {{ run!(s; requests, 0, 0) }}
}}

fn run(s: tx ledger.Ledger; requests: Seq[ledger.Request], i: ℕ, done: ℕ): {ty}
    !{{s!debit, s!credit, s!recordWithFee}}
    may fail
{{
    if i ∉ indices(requests) then {done}
    else
        {step}
        run!(s; requests, i + 1, done + 1)
}}
"""
        result = invoke(wheel, {
            **deps, "bank.platform.wh": "use ledger\n\nentry " + sig + "\n    may fail\n",
            "many.spec.wh": "on bank\n\n" + sig + "\n    may fail\n", "many.wh": implementation,
        }, root="many.wh")
        if result.returncode == 1:
            assert result.stdout.startswith("reject ") and " many.wh " in result.stdout, result
            assert result.stdout.split()[1] not in {"syntax", "name", "unused"}, result
        else:
            assert result.returncode == 0 and result.stdout.startswith("accept\n"), result
        if (result.returncode == 0) != expected_accept:
            rejected.append(f"transfer {ty} {step}: {result.stdout.splitlines()[0]}")
    return rejected


def execute(wheel, root, support, minimal):
    files, small, run, body = examples()
    # 期待値を処理系の実行前に計算する。最小例は設計モデルからも独立。
    targets = {"minimal": {"V": "begin A rollback fail A -", "v": "begin A # commit ret sealed A#",
                           "n": "begin A commit ret none A", "N": "begin A rollback fail none -"}}
    programs = {"minimal": small}
    failures = []
    if not minimal:
        failures.extend(transfer(wheel))
        programs.update(variants(run))
        for mode in ("batch", "helper", "each"):
            targets[mode] = expected(body, mode)
        targets["explicit"] = targets["batch"]
        assert targets["batch"]["vVv"] == "begin A B rollback fail B -"
        assert targets["batch"]["vev"] == "begin A B commit ret A AB"
        assert targets["helper"]["vev"] == "begin A B # commit ret A AB#"
        assert targets["each"]["vVv"] == "begin A commit begin B rollback begin C commit begin # commit ret C AC#"
    for direct in (False, True):
        for name, program in programs.items():
            label = name + (" --direct" if direct else "")
            rows = targets[name]
            binary = compile_app(wheel, {**files, "scan.wh": program}, root / label, support, direct)
            result = subprocess.run([binary], input="".join(k + "\n" for k in rows), text=True,
                                    capture_output=True, check=True, timeout=30)
            observed = dict(zip(rows, result.stdout.splitlines(), strict=True))
            bad = [k for k in rows if observed[k] != rows[k]]
            commits = sum("commit" in observed[k] and "commit" not in rows[k] for k in bad)
            print(f"{label}: {len(bad)}/{len(rows)} mismatches, {commits} unexpected commits")
            if bad:
                k = bad[0]
                failures.append(f"{label} {k}: expected {rows[k]!r}, got {observed[k]!r}")
            if name in ("helper", "each"):
                different = sum(observed[k] != targets["batch"][k] for k in rows)
                print(f"  compared to the single transaction: {different} different")
    if failures:
        raise SystemExit("\n".join(failures))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--wheel", type=Path, required=True, help="検査する処理系。--snapshot ではビルドの種")
    parser.add_argument("--snapshot", action="store_true", help="Git の d6f6287 を取り出してビルドする")
    parser.add_argument("--minimal", action="store_true", help="fold と再帰がない最小例だけを実行")
    args = parser.parse_args()
    with TemporaryDirectory() as folder:
        root = Path(folder)
        wheel = args.wheel.resolve()
        support = HERE.parents[1] / "wheel1"
        if args.snapshot:
            support = snapshot(root, REV)
            header = support / "include"
            header.mkdir()
            for path in ("wheel.h", "platform.h", "numbers.h", "transaction.h"):
                (header / path).write_bytes(subprocess.check_output(
                    ["git", "show", REV + ":wheel/wheel1/include/" + path], cwd=HERE))
            build(wheel, support, root / "trial")
            wheel = root / "trial"
        execute(wheel, root, support, args.minimal)


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Run without -O so that assertions are checked.")
    main()
