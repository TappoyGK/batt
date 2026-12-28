"""仕様09。呼び出し側、実装、提供者との接続を個別に照合する。"""

from check_effects import Tx, parse_bound, reject
from check_names import EXAMPLES, provide, public, reject as reject_module, source_files
from check_notation import BLOCK
from check_review import document
from effects import Effects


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
    payment = Tx(frozenset({(0, "debit"), (0, "credit"), (0, "recordWithFee")}))
    refusal = Tx(frozenset({(0, "reject")}))
    assert required == {payment, refusal}
    entry, = model.pkg.pairs
    model.connect(entry, ("bank",))
    reject("effect arity", model.connect, entry, ("bank", "log"))
    joint = "tx(db!debit, db!credit, db!recordWithFee)"
    split = "tx(db!debit, db!credit), tx(db!recordWithFee)"
    reject("effect exceeds limit", client, {k: v.replace(joint, split) for k, v in files.items()})
    widened = files["fees.spec.wh"].replace("s!recordWithFee}", "s!recordWithFee, s!reject}")
    reject("effect exceeds limit", client, {**files, "fees.spec.wh": widened})
    print("database: two boundaries, split limit and changed public callee checked")


def ordinary():
    files = source_files(EXAMPLES / "platform", headers_only=True)
    def interface(text):
        return Effects(public({**files, "m.spec.wh": "on viewer\n" + text}))

    for text in ("fn test(xs: Seq[fs.Fs]): ℕ", "fn test(): fs.Fs or none",
                 "type Box ≔ Packed(fs.Fs)", "record Box { file: fs.Fs }"):
        reject("effect used as a value", interface, text)
    decl = "fn test(f: fs.Fs; p: fs.Path): fs.ReadResult !{f!readFile}"
    reject("effect in contract", interface, decl + "\n    pre f!readFile(p) = fs.NotFound")
    reject("effect in contract", interface, decl + "\n    post result = load!(f; p)\n"
           "fn load(d: fs.Fs; p: fs.Path): fs.ReadResult !{d!readFile}")
    interface(decl + "\n    post result = fs.NotFound ⇒ ¬failed")
    # 関数型には実体引数を宣言できる。実体を受け取るのはその関数を呼ぶとき。
    interface("fn test(k: (fn(d: fs.Fs; p: fs.Path): fs.ReadResult !{d!readFile})): ℕ")
    print("ordinary effects: no stored instances or direct/indirect operations in contracts")


def groups():
    def entry(limit, expr, owner="kv.Store"):
        sig = f"fn find(a: {owner}, b: kv.Store, d: fs.Disk; k: ℕ): ℕ !{{{limit}}}"
        files = {"kv.tx.wh": "tx Store { fn get(k: ℕ): ℕ }",
                 "fs.effect.wh": "effect Disk\nfn Disk!read(k: ℕ): ℕ",
                 "search.platform.wh": "use kv\nuse fs\nentry " + sig,
                 "main.entry.wh": "on search\nimpl " + sig + " { " + expr + " }"}
        model = Effects(provide(files))
        return implementation(model, "main.entry.wh", "find")

    separate = "tx(a!get), tx(b!get)"
    first = "tx a as r { r!get(k) }"
    second = "tx b as r { r!get(k) }"
    both = f"if true then {first} else {second}"
    assert entry(separate, both) == {Tx(frozenset({(i, "get")})) for i in (0, 1)}
    reject("multiple tx owners", entry, "tx(a!get, b!get)", first)
    reject("effect exceeds limit", entry, "tx(a!get)", both)
    reject("active tx required", entry, separate, "a!get(k)")
    reject("active tx required", entry, separate, "tx a as r { b!get(k) }")
    reject("cannot participate", entry, separate, "tx a as r { d!read(k) }")
    reject("expected tx owner", entry, "tx(d!read)", "d!read(k)")
    reject("effect used as a value", entry, separate, "tx a as r { r }")
    reject("effect used as a value", entry, separate, "a")
    reject("unexpected active tx", entry, "", "0", "tx kv.Store")
    reject("nested tx", entry, separate, f"tx a as r {{ {second} }}")
    # k は実体引数の直後にある普通の値。束縛された r と同じ位置にはならない。
    reject("expected effect argument", entry, separate, "tx a as r { r!get(k; k) }")
    reject_module("expected tx owner", entry, separate, "tx d as r { r!read(k) }")
    reject_module("unknown value r in main.entry.wh", entry, separate, f"let x: ℕ ≔ {first}\nr!get(x)")
    print("single owner, active parameter, escape, ordinary effects and skipped branch checked")


def boundaries():
    reject("invalid tx group", parse_bound, "tx()", lambda _: None)
    files = {
        "kv.tx.wh": "tx Store { fn get(): ℕ }",
        "demo.platform.wh": "use kv",
        "m.spec.wh": "on demo\nfn run(s: kv.Store;): ℕ !{tx(s!get)}",
    }
    impl = "impl fn run(s: kv.Store;): ℕ !{tx(s!get)} { tx s as r { r!get() } }"
    prefix = f"""on demo
entity Player
fn read(): ℕ {{ fail 3 }}
fn borrowed(r: tx kv.Store;): ℕ !{{r!get}} {{ r!get() }}
fn spawn(): Player !{{fresh Player}} {{ fresh Player }}
{impl}
"""

    def body(limit, expr):
        code = prefix + f"fn testCall(s: kv.Store;): ℕ {limit} {{ {expr} }}"
        model = Effects(provide({**files, "m.wh": code}))
        return implementation(model, "m.wh", "testCall")

    group = Tx(frozenset({(0, "get")}))
    limit = "!{tx(s!get)}"
    reject_module("signature mismatch run", provide, {**files, "m.wh": prefix.replace(limit, "!{}")})
    assert body(limit, "run!(s;)") == {group}
    assert body(limit, "tx s as r { borrowed!(r;) }") == {group}
    reject_module("no match borrowed", body, limit, "borrowed!(s;)")
    reject_module("no match run", body, limit, "tx s as r { run!(r;) }")
    reject("multiple active transactions", Effects, public({
        **files, "m.spec.wh": "on demo\nfn bad(x: tx kv.Store, y: tx kv.Store;): ℕ"
    }))
    reject("nested tx", Effects, public({
        **files, "m.spec.wh": "on demo\nfn bad(x: tx kv.Store, y: kv.Store;): ℕ !{tx(y!get)}"
    }))
    reject("effect exceeds limit", body, "", "run!(s;)")
    reject("nested tx", body, limit, "tx s as r { run!(s;) }")
    reject("missing !", body, "!{fresh Player}", "let _: Player ≔ spawn()\n1")
    # 宣言に使える許可が残っていても、個々の取引に外部操作が要る。
    for expr in ("tx s as r { 0 }", "tx s as r { read() }", "tx s as r { let _: Player ≔ spawn!()\n1 }", "tx s as r { let _: Player ≔ fresh Player\n    1 }",
                 "let _: ℕ ≔ tx s as r { r!get() }\ntx s as r { 0 }"):
        reject("invalid tx group", body, "!{tx(s!get), fresh Player}", expr)
    reject("invalid tx group", body, "", "tx s as r { read() }")
    generated = "tx s as r { let _: Player ≔ fresh Player\n    r!get() }"
    assert body("!{tx(s!get), fresh Player}", generated) == {group, (None, ("type", "m.spec.wh", "Player"))}
    reject("effect exceeds limit", body, limit, generated)
    print("transactions require an external operation in each group, fresh checked separately")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Run without -O so that assertions are checked.")
    examples()
    ordinary()
    database()
    groups()
    boundaries()
