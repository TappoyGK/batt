"""仕様09。呼び出し側、実装、提供者との接続を個別に照合する。"""

from check_effects import Tx, reject
from check_names import EXAMPLES, provide, public, reject as reject_module, source_files
from check_notation import BLOCK
from check_review import document
from check_transactions import fail, normal
from effects import Effects
from evaluation import Evaluation
from names import Scope


def implementation(model, file, name):
    d, = (d for d in model.pkg.units[file].declarations if d.name == name)
    return model.body(file, d)


def examples():
    checked = 0
    for name in ("platform", "transfer", "database"):
        model = Effects(provide(source_files(EXAMPLES / name)))
        for file, unit in model.pkg.units.items():
            for d in unit.declarations:
                if d.kind == "impl fn":
                    assert model.body(file, d) == model.declarations[f"{file}:{d.line}"].allowed
                    checked += 1
    assert checked == 9
    print(f"bodies: {checked} implementations match their declared bounds")


def database():
    # 依存する fees.wh は渡さない。公開仕様と、呼び出し側自身の本体だけを読む。
    sources = source_files(EXAMPLES / "database", headers_only=True)
    sources["main.entry.wh"] = EXAMPLES / "database" / "main.entry.wh"
    files = {name: path.read_text() for name, path in sources.items()}
    assert "fees.wh" not in files
    header, = (code for code in BLOCK.findall(document("spec/09-effects")) if code.startswith("entry fn"))
    assert header in files["bank.platform.wh"]

    def client(files):
        model = Effects(public(files, "main.entry.wh"))
        needed = implementation(model, "main.entry.wh", "submit")
        return model, needed

    model, required = client(files)
    payment = Tx(frozenset({(0, "debit"), (0, "credit"), (1, "recordWithFee")}))
    refusal = Tx(frozenset({(1, "reject")}))
    assert required == {payment, refusal}
    entry, = model.pkg.pairs
    instances = ("bank", "log")
    participants = frozenset(zip(model.declarations[entry].effects, instances))
    model.connect(entry, instances, (participants,))
    reject("no joint commit", model.connect, entry, instances)
    # ヘッダーと実装の署名を同時に変え、宣言不一致の検査だけでは検出できない誤りを作る。
    joint = "tx(a!debit, a!credit, j!recordWithFee)"
    split = "tx(a!debit, a!credit), tx(j!recordWithFee)"
    reject("effect exceeds limit", client, {k: v.replace(joint, split) for k, v in files.items()})
    call = "fees.transfer!(a, j; t)"
    for replacement, reason in (
        (call, "tx required"),
        ("tx { tx { " + call + " } }", "nested tx"),
    ):
        changed = files["main.entry.wh"].replace("tx { " + call + " }", replacement)
        reject(reason, client, {**files, "main.entry.wh": changed})
    # 呼び出し先の上限だけが広がっても再検査する。拒否記録用の許可を流用できない。
    widened = files["fees.spec.wh"].replace("j!recordWithFee}", "j!recordWithFee, j!reject}")
    reject("effect exceeds limit", client, {**files, "fees.spec.wh": widened})
    print("database: two transactions, split limit, missing joint guarantee, context and changed callee checked")

    def wrapper(limit, args="src"):
        body = f"""on bank
fn charge(j: ledger.Journal, src: ledger.Accounts, dst: ledger.Accounts; t: ledger.Request): ledger.Reply
    !{{{limit}}}
{{
    j!recordWithFee({args}; t)
}}"""
        pkg = public({**files, "m.spec.wh": "on bank", "m.wh": body}, "m.wh")
        return implementation(Effects(pkg), "m.wh", "charge")

    # 元の fees.transfer には直接の出金もあるため、間接の出金だけを切り出して調べる。
    limit = "j!recordWithFee, src!debit"
    assert wrapper(limit) == {(0, "recordWithFee"), (1, "debit")}
    reject("effect exceeds limit", wrapper, "j!recordWithFee")
    reject("effect exceeds limit", wrapper, limit, "dst")
    reject("call arguments", wrapper, limit, "j")
    print("recordWithFee: operation and delegated debit checked against the actual account argument")


def groups():
    store = """tx effect Store
fn Store!get(k: ℕ): ℕ or none
    failed ⇔ false"""
    params = "a: kv.Store, b: kv.Store, c: kv.Store; k: ℕ"

    def entry(limit, expr, effect=store):
        sig = f"fn find({params}): ℕ or none !{{{limit}}}"
        files = {"kv.effect.wh": effect, "search.platform.wh": "use kv\nentry " + sig,
                 "main.entry.wh": "on search\nimpl " + sig + " { " + expr + " }"}
        model = Effects(provide(files))
        implementation(model, "main.entry.wh", "find")
        return model

    joint = "tx(a!get, b!get, c!get)"
    separate = "tx(a!get), tx(b!get), tx(c!get)"
    one = "tx { a!get(k) or b!get(k) or c!get(k) }"
    three = "tx { a!get(k) } or tx { b!get(k) } or tx { c!get(k) }"
    model = entry(joint, one)
    where, = model.pkg.pairs
    # 三組の二者間の保証を合併してはならない。同じ実体を再び渡せば一つと数える。
    keys = ("one", "two", "three")
    members = frozenset(zip(model.declarations[where].effects, keys))
    pairs = tuple(members - {item} for item in members)
    reject("no joint commit", model.connect, where, keys, pairs)
    model.connect(where, keys, (members,))
    model.connect(where, ("one", "two", "one"), pairs)
    model.connect(where, ("one",) * 3)
    entry(separate, three).connect(where, keys)
    reject("effect exceeds limit", entry, separate, one)
    reject("cannot participate", entry, joint, one, store.replace("tx effect", "final effect"))
    # 短絡や定数条件で呼ばれない操作も上限に必要。
    reject("effect exceeds limit", entry, "tx(a!get)",
           "tx { if true then a!get(k) else b!get(k) }")
    # 宣言が余分に許す組にも、接続時には実体すべての保証が必要。
    wider = entry(joint, three)
    reject("no joint commit", wider.connect, where, keys, pairs)
    print("stores: one or three transactions, aliasing, pairwise vs joint guarantee, final and skipped branch")


def final():
    files = source_files(EXAMPLES / "platform", headers_only=True)

    def caller(body):
        code = "on viewer\nuse source\nfn f(d: fs.Fs; p: fs.Path): fs.ReadResult !{tx()} { " + body + " }"
        pkg = public({**files, "m.spec.wh": "on viewer", "m.wh": code}, "m.wh")
        implementation(Effects(pkg), "m.wh", "f")

    reject("cannot participate", caller, "tx { source.load!(d; p) }")
    reject("effect used as a value", caller, "let _: fs.Fs ≔ d\nfs.NotFound")
    print("final: indirect file read in a transaction and storing an instance rejected")


def boundaries():
    example, = (code for code in BLOCK.findall(document("spec/09-effects")) if code.startswith("fn read("))
    pkg = provide({"m.spec.wh": "", "m.wh": example})
    model = Effects(pkg)
    scope = Scope(pkg, "m.wh")
    ev = Evaluation()
    for d in scope.unit.declarations:
        required = model.body("m.wh", d)
        assert required == ({Tx(frozenset())} if d.name == "run" else set())
        tree = scope.term(d.body, scope.routine(d)[1])
        ev.register(("value", scope.module, d.name), lambda tree=tree: ev.body(tree))
    for name, expected in (("plain", normal(4)), ("run", fail(3))):
        assert ev.expr(("call!" if name == "run" else "call", ("value", scope.module, name)), ()) == expected

    def body(limit, expr):
        source = f"""entity Player
{example}
fn testCall(): ℕ {limit} {{ {expr} }}"""
        model = Effects(provide({"m.spec.wh": "", "m.wh": source}))
        return implementation(model, "m.wh", "testCall")

    for public_limit, impl_limit in (("!{tx()}", "!{}"), ("!{}", "!{tx()}")):
        reject_module("signature mismatch run", provide, {
            "m.spec.wh": f"fn run(): ℕ {public_limit}",
            "m.wh": f"impl fn run(): ℕ {impl_limit} {{ 1 }}",
        })
    assert body("!{tx()}", "run!()") == {Tx(frozenset())}
    reject("effect exceeds limit", body, "!{}", "tx { read() }")
    reject("effect exceeds limit", body, "", "run!()")
    reject("nested tx", body, "!{tx()}", "tx { run!() }")
    reject("missing !", body, "!{tx()}", "run()")
    generated = "tx { let _: Player ≔ fresh Player\n    1 }"
    assert body("!{tx(), fresh Player}", generated) == {Tx(frozenset()), (None, ("type", "m.spec.wh", "Player"))}
    reject("effect exceeds limit", body, "!{tx()}", generated)
    print("empty group: plain returns 4, run fails with 3, signature mismatch, indirect nesting and fresh checked")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Run without -O so that assertions are checked.")
    examples()
    database()
    groups()
    final()
    boundaries()
