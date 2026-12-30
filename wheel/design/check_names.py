"""仕様 04。公開宣言だけを読む場合と、提供側で実装を照合する場合を分けて検査する。"""
import argparse
from pathlib import Path

from check_expressions import parse
from check_lexical import ROOT
from check_modules import InvalidModule, SPECIAL
from names import GeneratedIdentifier, Package, Scope


EXAMPLES = ROOT / "examples"


def source_files(directory, *, headers_only=False):
    # パッケージ直下と、モジュールの実装ディレクトリ直下を調べる。
    sources = {}
    for path in directory.glob("*.wh"):
        if headers_only and not path.name.endswith((".spec.wh", ".effect.wh", ".tx.wh", ".platform.wh")):
            continue
        if path.is_file():
            sources[path.name] = path
        elif path.is_dir() and not path.name.endswith(SPECIAL):
            for child in path.glob("*.wh"):
                if child.is_file() and not child.name.endswith(SPECIAL):
                    sources[f"{path.name}/{child.name}"] = child
    if directory == EXAMPLES / "database":
        # database の例が指定している三つの依存ファイル。bank は DB 用のものを使う。
        for name in ("fees.spec.wh", "fees.wh", "ledger.tx.wh"):
            if not headers_only or name != "fees.wh":
                sources[name] = EXAMPLES / "transfer" / name
    return sources


def public(files, *roots):
    return Package(files, roots or ("m.spec.wh",)).check()


def provide(files):
    return Package(files).check()


def reject(prefix, function, *args):
    try:
        function(*args)
    except InvalidModule as error:
        assert str(error).startswith(prefix), (prefix, error)
        return str(error)
    raise AssertionError(f"accepted: {prefix}")


def check_visibility():
    header = "use world\nfn pick(who: world.Player): world.Player"
    body = "use world as w\nimpl fn pick(p: w.Player): w.Player { p }"
    files = {"world.spec.wh": "entity Player", "m.spec.wh": header, "m.wh": body,
             "client.spec.wh": "use m as c\nuse world\nfn f(x: world.Player): world.Player\npost result = c.pick(x)"}
    consumer = public({**files, "m.wh": "@"}, "client.spec.wh")
    assert set(consumer.units) == {"client.spec.wh", "m.spec.wh", "world.spec.wh"}
    assert provide({k: v for k, v in files.items() if k != "client.spec.wh"}).pairs == {"m.spec.wh:2": "m.wh:2"}
    reject("missing absent.spec.wh", public, {"m.spec.wh": "use absent", "absent.wh": body})
    reject("missing main.spec.wh", public, {"m.spec.wh": "use main", "main.entry.wh": "on stub"})
    reject("duplicate w", public, {**files, "m.spec.wh": "use world as w\nuse world as w"})
    reject("unknown value world", public, {**files, "m.spec.wh": header.replace("use world", "use world as w")})
    reject("unknown type Player", public, {**files, "m.spec.wh": "use world\nfn pick(p: Player): Player"})
    reject("unknown type Hidden", public, {"m.spec.wh": "fn f(): Hidden", "m.wh": "entity Hidden"})
    reject("unknown value hidden", public, {"m.spec.wh": "fn f(): ℕ\npost result = hidden()",
                                            "m.wh": "fn hidden(): ℕ ≔ 1"})
    reject("missing impl", provide, {"m.spec.wh": "fn f(): ℕ"})
    bad = {"m.spec.wh": "fn f(): ℕ", "m.wh": "impl fn f(): ℤ ≔ missing()"}
    reject("signature mismatch f", provide, bad)
    reject("unknown value missing", provide, {**bad, "m.wh": "impl fn f(): ℕ ≔ missing()"})
    reject("missing impl marker", provide, {"m.spec.wh": "fn f(): ℕ", "m.wh": "fn f(): ℕ ≔ 1"})
    reject("undeclared impl", provide, {"m.spec.wh": "", "m.wh": "impl fn f(): ℕ ≔ 1"})
    reject("missing impl", provide, {"m.spec.wh": "proof p()\npost true", "m.wh": "impl fn p(): ℕ ≔ 1"})
    # 同じ名前でも宣言元が違う。仮引数側を変えると候補がなく、戻り型側だけなら照合で不一致。
    other = {**files, "other.spec.wh": "entity Player"}
    other.pop("client.spec.wh")
    reject("missing impl pick", provide, {**other, "m.wh": body.replace("use world", "use other")})
    replaced = "use other as q\n" + body.replace("): w.Player", "): q.Player")
    reject("signature mismatch pick", provide, {**other, "m.wh": replaced})
    print("visibility: public closure, missing headers, aliases, private names and declaration origins OK")


def check_overloads():
    files = source_files(EXAMPLES / "overload")
    name = "health.spec.wh"
    view = public(files, name)
    assert set(view.units) == {name}
    full = provide(files)
    for second, part in (("Damage", "damage"), ("Recovery", "recovery")):
        here = view.select(name, "apply", (("type", name, "Health"), ("type", name, second)))
        assert full.pairs[here] == f"health.wh/{part}.wh:1"
    reject("no match apply", view.select, name, "apply", (("type", name, "Health"), "ℕ"))
    reject("ambiguous apply", view.select, name, "apply", (("type", name, "Health"), None))
    reject("no match points", view.select, name, "points", (("type", name, "Health"),))
    bad = "use health as c\nfn private(): ℕ ≔ c.points(c.Hp(1))"
    reject("unknown value points", provide, {**files, "client.spec.wh": "", "client.wh": bad})
    parts = {"health.wh/a.wh": files["health.wh/damage.wh"], "health.wh/b.wh": files["health.wh/recovery.wh"]}
    moved = {p: v for p, v in files.items() if p not in ("health.wh/damage.wh", "health.wh/recovery.wh")}
    assert provide({**moved, **parts}).declared == full.declared
    message = reject("duplicate apply", provide, {**files, "health.wh/copy.wh": parts["health.wh/a.wh"]})
    assert "copy.wh:1" in message and "damage.wh:1" in message
    generic = public({"m.spec.wh": "fn label[T](x: T): Text\nfn label(n: ℕ): Text"})
    reject("ambiguous label", generic.select, "m.spec.wh", "label", ("ℤ",))
    assert generic.select("m.spec.wh", "label", ("Text",)) == "m.spec.wh:1"
    pair = public({"m.spec.wh": "fn same[T: Eq](a: T, b: T): Bool"})
    reject("no match same", pair.select, "m.spec.wh", "same", ("Text", "ℕ"))
    print("selection: overloads, split implementations, private helper, generic ambiguity and repeated type OK")


def check_generic_subtypes():
    seqs = ("type Full[A] ≔ { xs ∈ Seq[A] | 0 ∈ indices(xs) }\n"
            "type Flipped[A, B] ≔ { xs ∈ Full[(B, A)] | true }")
    header = ("use seqs\nentity Candidate\n"
              "fn first(xs: seqs.Full[Candidate]): Candidate\n"
              "fn nested[T](n: ℕ, xs: seqs.Full[seqs.Full[T]], x: T): T\n"
              "fn flip(xs: seqs.Flipped[ℕ, Bool]): Bool")
    files = {"seqs.spec.wh": seqs, "m.spec.wh": header}
    view = public(files)

    def seq(t):
        return ("apply", "Seq", t)

    candidate = ("type", "m.spec.wh", "Candidate")
    assert view.select("m.spec.wh", "first", (seq(candidate),)) == "m.spec.wh:3"
    assert view.select("m.spec.wh", "nested", ("ℤ", seq(seq("Bool")), "Bool")) == "m.spec.wh:4"
    reject("no match nested", view.select, "m.spec.wh", "nested", ("ℤ", seq(seq("Bool")), "ℤ"))
    assert view.select("m.spec.wh", "flip", (seq(("tuple", "Bool", "ℤ")),)) == "m.spec.wh:5"
    # 候補の形が同じでも公開宣言と実装で所属条件を省くことはできない。
    reject("signature mismatch first", provide, {
        "seqs.spec.wh": seqs, "m.spec.wh": header.split("fn nested")[0],
        "m.wh": "impl fn first(xs: Seq[Candidate]): Candidate { xs[0] }"})
    print("generic subtypes: qualified, nested and permuted arguments, signature mismatch OK")


def check_signatures():
    # 絞り込んだ集合と元の集合では、候補選択に使う型が一致しても所属条件は違う。
    prefix = ("entity Player\nrecord World { alive ≔ { p ∈ players | hp[p] > 0 }, "
              "hp: players → ℕ, players: Set[Player] }\n")
    narrowed = "fn pick(w: World, p: w.alive): ℕ"
    wide = "fn pick(w: World, p: w.players): ℕ"
    reject("duplicate pick", public, {"m.spec.wh": prefix + narrowed + "\n" + wide})
    reject("signature mismatch pick", provide, {"m.spec.wh": prefix + narrowed,
                                                "m.wh": "impl " + wide + " ≔ 0"})
    cyclic = "record World { alive ≔ { p ∈ alive | true } }\n"
    reject("cyclic domain", public, {"m.spec.wh": cyclic + narrowed})
    for left, right in (
        ("(n: ℕ): ℕ", "(x: ℤ): Text"),
        ("(x: Seq[Positive]): ℕ", "(y: Seq[ℤ]): ℕ"),
        ("(x: Position): ℕ", "(x: Velocity): ℕ"),
        ("(s: Text, i: indices(s)): ℕ", "(s: Text, i: ℤ): ℕ"),
        ("(w: World, p: w.players): ℕ", "(w: World, p: w.alive): ℕ"),
        ("(w: World, m: w.players → ℕ): ℕ", "(w: World, m: w.alive ⇀ Positive): ℕ"),
        ("[T](x: T): T", "[U: Eq](y: U): U"),
        ("(f: fn(x: ℕ): ℕ failed ⇔ false): ℕ", "(g: fn(ℤ): ℕ): ℕ"),
        ("(f: fn(ℕ): ℕ): ℕ", "(g: fn(ℕ): ℕ may fail): ℕ"),
    ):
        prefix = ("type Positive ≔ { n ∈ ℕ | n > 0 }\ntype Position ≔ 10⁻² × ℤ\n"
                  "type Velocity ≔ 2⁻¹⁶ × ℤ\nentity Player\n"
                  "record World { players: Set[Player], alive: Set[players] }\n")
        reject("duplicate f", public, {"m.spec.wh": prefix + "fn f" + left + "\nfn f" + right})
        reject("signature mismatch f", provide, {"m.spec.wh": prefix + "fn f" + left,
                                                "m.wh": "impl fn f" + right + " ≔ 0"})
    for left, right in (
        ("(a: Text, b: Text, i: indices(a)): Char", "(x: Text, y: Text, i: indices(y)): Char"),
        ("(x: T): T or none", "(x: T): T"),
        ("(f: fn(n: ℕ): ℕ post result = n): ℕ", "(g: fn(m: ℕ): ℕ post result = m + 1): ℕ"),
    ):
        reject("signature mismatch f", provide, {"m.spec.wh": "entity T\nfn f" + left,
                                                "m.wh": "impl fn f" + right + " ≔ 0"})
    header = "fn f[A: Eq](s: Set[A], g: fn(x: s): A post result = x): A"
    body = "impl fn f[B: Eq](a: Set[B], h: fn(y: a): B post result = y): B { f(a, h) }"
    assert provide({"m.spec.wh": header, "m.wh": body}).pairs
    explicit = body.replace("post result = y", "post result = y\nfailed ⇔ false")
    assert provide({"m.spec.wh": header, "m.wh": explicit}).pairs
    reject("duplicate f", public, {"m.spec.wh": "fn f(): ℕ\nfn f(): ℕ\n    may fail"})
    reject("unknown type later", public, {"m.spec.wh": "fn bad(i: later, later: Set[ℕ]): ℕ"})
    print("signatures: membership, maps, resolution, alpha-renaming, or none and callback contracts OK")



def check_platforms():
    files = {
        "fs.effect.wh": "effect Fs\nfn Fs!read(): Text\nfn Fs!write(): Text",
        "viewer.platform.wh": "use fs as io\nentry fn start(): Text",
        "m.spec.wh": "on viewer\nfn copy(a: io.Fs, b: io.Fs;): Text !{a!read, b!write}",
        "m.wh": "on viewer\nimpl fn copy(x: io.Fs, y: io.Fs;): Text !{y!write, x!read} ≔ x!read()",
    }
    assert provide(files).pairs
    for permission, expected in (("", (("failed", "false"),)), ("\n    may fail", ())):
        platform = "viewer.platform.wh"
        pkg = public({**files, platform: files[platform] + permission}, platform)
        assert pkg.contracts[platform + ":2"] == expected
    reject("signature mismatch copy", provide, {**files, "m.wh": files["m.wh"].replace("x!read}", "y!read}")})
    reject("unknown operation erase", provide, {**files, "m.wh": files["m.wh"].replace("x!read}", "x!erase}")})
    reject("platform mismatch", provide, {**files, "m.spec.wh": "fn copy(): Text"})
    reject("platform mismatch", public, {**files, "caller.spec.wh": "use m"}, "caller.spec.wh")
    reject("ambiguous use fs", public, {**files, "fs.spec.wh": "type X ≔ A"})
    reject("ambiguous use fs", public, {**files, "fs.tx.wh": "tx Disk { fn get(): ℕ }"})
    reject("unknown type Slot", public, {"m.spec.wh": "fn f(x: tx Slot;): ℕ"})
    reject("expected tx type", public, {**files, "m.spec.wh": "on viewer\nfn load(d: tx io.Fs;): Text"})
    reject("duplicate io", public, {**files, "m.spec.wh": "on viewer\nuse help as io",
                                    "help.spec.wh": "entity Player"})
    split = {**files, "m.wh/read.wh": files["m.wh"], "m.wh/extra.wh": "fn helper(): io.Fs ≔ 0"}
    del split["m.wh"]
    reject("unknown value io", provide, split)
    bank = source_files(EXAMPLES / "transfer")
    app = bank["main.entry.wh"].read_text()
    changed = app.replace("tx(db!debit, db!credit, db!accept)", "tx(db!debit, db!credit), tx(db!accept)")
    reject("signature mismatch submit", provide, {**bank, "main.entry.wh": changed})
    game = source_files(EXAMPLES / "game")
    app = game["main.entry.wh"].read_text()
    head, rest = app.split("impl fn update")
    split = {**game, "main.entry.wh": head,
             "other.entry.wh": "on arcade\nuse duel\nuse port\nimpl fn update" + rest}
    assert len(provide(split).pairs) == 9
    reject("duplicate impl[...]", provide, {**split, "also.entry.wh": head})
    reject("entry arguments", provide, {**game, "main.entry.wh": app.replace(", ℕ, !{", ", !{")})
    reject("type used as effect", provide, {**game, "main.entry.wh": app.replace("!{fresh duel.Player},", "ℕ,")})
    reject("signature mismatch init", provide,
           {**game, "main.entry.wh": app.replace("impl[duel.State,", "impl[duel.Fighter,")})
    print("platforms: file scopes, effect subject and grouping, shared types and split entries OK")


def check_scopes():
    files = {"m.spec.wh": "fn f(x: ℕ): ℕ", "m.wh": "impl fn f(n: ℕ): ℕ { let a: ℕ ≔ n\na }"}
    provide(files)
    for expr in ("let a: ℕ ≔ a\na", "if let a: ℕ ≔ n then n else a",
                 "let _: ℕ ≔ ∑(a ∈ {n}) a\na", "match n { X(a) ↦ a\nY ↦ a }"):
        data = "type R ≔ X(ℕ) | Y\n" if expr.startswith("match") else ""
        reject("unknown value a", provide, {**files, "m.wh": data + "impl fn f(n: ℕ): ℕ { " + expr + " }"})
    reject("duplicate binding", provide,
           {**files, "m.wh": "impl fn f(n: ℕ): ℕ { let (a: ℕ, a: ℕ) ≔ (n, n)\na }"})
    # 局所値の項目をモジュール関数に置換しない。
    source = {"m.spec.wh": "use other as c\nfn f(c: Counter): ℕ\npost result = c.read()\n"
                           "record Counter { read: fn(): ℕ }", "other.spec.wh": "fn read(): ℕ"}
    scope = Scope(public(source), "m.spec.wh")
    assert scope.term((".", "c", "read"), {"c": ("local", 0)}) == (".", ("local", 0), "read")
    assert scope.term((".", "c", "read"), {}) == ("value", "other.spec.wh", "read")
    print("scopes: fresh bindings, if let, match, aggregate and lexical shadowing OK")


def check_local_functions():
    def check(body):
        return provide({"m.spec.wh": "", "m.wh": "fn f(n: ℕ): ℕ {\n" + body + "\n}"})

    functions = "fn a(): ℕ ≔ b()\nfn b(): ℕ ≔ n\n"
    pkg = check(functions + "let n: ℕ ≔ 0\na()")
    scope = Scope(pkg, "m.wh")
    outer, = scope.unit.declarations
    _, env = scope.routine(outer)
    _, (_, a, b), _, tail = scope.term(outer.body, env)
    assert a[-1][-1] == ("tail", ("call", b[0]))
    assert b[-1][-1] == ("tail", ("local", 0))
    assert tail == ("tail", ("call", a[0]))
    check("fn a(): ℕ ≔ b()\nfn b(): ℕ ≔ a()\na()")
    reject("duplicate local function", check, functions + "fn a(k: ℕ): ℕ ≔ k\na()")
    reject("unknown value b", check, "fn a(): ℕ ≔ b()\nlet k: ℕ ≔ 1\nfn b(): ℕ ≔ k\na()")
    reject("local function used as value", check, functions + "a")
    reject("unknown value a", check, "let k: ℕ ≔ a()\n" + functions + "k")
    print("local functions: capture, group scope, mutual calls and direct use OK")


def check_patterns():
    header = """type Door ≔ Open | Closed | Locked(ℕ)
type Event ≔ Changed(Door) | Same
fn Other(): Door
"""
    scope = Scope(public({"m.spec.wh": "use building\n" + header, "building.spec.wh": header}), "m.spec.wh")

    def resolve(source):
        return scope.term(parse(source, body=True), {"x": ("local", 0), None: 1})

    opened = ("value", "m.spec.wh", "Open")
    changed = ("value", "m.spec.wh", "Changed")
    other = ("value", "building.spec.wh", "Open")
    match = resolve("match x { (Changed(Open), building.Open) ↦ true\npair ↦ pair = x }")[1][1]
    assert match[2][1] == ("tuple", ("case", changed, opened), other)
    assert match[3][1] == ("bind", 0)
    assert match[3][2] == ("body", ("tail", ("=", ("local", 1), ("local", 0))))
    resolve("let Changed(x) ≔ x?\nx")
    resolve("let (X: Door, y: Door) ≔ x\nX")
    resolve("match x { Locked(k) ↦ let _: { n ∈ ℕ | n ≤ k } ≔ 0\ntrue }")
    resolve("match x { Locked(_) ↦ true }")
    reject("unknown value Opne", resolve, "match x { (Opne, _) ↦ true }")
    reject("expected case", resolve, "match x { Other ↦ true }")
    reject("duplicate binding", resolve, "match x { (a, a) ↦ a }")
    for source in ("match x { (open, _) ↦ true }", "match x { Locked(open) ↦ x.open }",
                   "match x { Locked(open) ↦ let open: ℕ ≔ 0\nopen }",
                   "match x { Locked(open) ↦ 0\nopen ↦ open }",
                   "let Changed(open) ≔ x?\nx", "if let Changed(open) ≔ x then x else x",
                   "Other() fail { Changed(open) ↦ Closed }"):
        reject(f"unused pattern variable open at byte {source.encode().index(b'open')}", resolve, source)
    print("patterns: nested cases, qualified references, bindings, shadowing and unused variables OK")


def check_generated_identifiers():
    ledger = """record LedgerState { label: Text }
tx Ledger {
    balance: ℕ
    fn read(): ℕ
        post result = before.balance
}"""
    files = {"ledger.tx.wh": ledger, "other.tx.wh": ledger,
             "bank.platform.wh": "use ledger as db\nuse other",
             "m.spec.wh": "on bank\nfn label(x: db.LedgerState): Text"}
    pkg = public(files)
    declared = ("type", "ledger.tx.wh", "LedgerState")
    state = GeneratedIdentifier(("type", "ledger.tx.wh", "Ledger"), "State")
    other = GeneratedIdentifier(("type", "other.tx.wh", "Ledger"), "State")
    assert str(state) == "$ledger.Ledger.State"
    assert state != other and pkg.data[state] == pkg.data[other] == {"balance": "ℕ"}
    assert set(pkg.data[declared]) == {"label"}
    assert pkg.signatures["m.spec.wh:2"].values == (declared,)
    assert state not in pkg.exports and state not in pkg.private
    # 利用者の宣言を消しても、同じ名前の型を処理系が補うことはない。
    reject("unknown type LedgerState", public, {**files, "ledger.tx.wh": ledger.split("\n", 1)[1]})
    print("generated state: user type, distinct modules and import alias OK")


def check_examples():
    paths = set()
    total = 0
    for directory in sorted(EXAMPLES.iterdir()):
        if not directory.is_dir():
            continue
        sources = source_files(directory)
        if sources:
            package = provide(sources)
            total += len(package.pairs)
            paths.update(sources.values())
            print(directory.name, len(sources), "files,", len(package.pairs), "pairs")
    assert paths == {p for p in EXAMPLES.rglob("*.wh") if p.is_file()}
    print(f"{len(paths)} distinct files, {total} pairs across the example packages")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("package", type=Path, nargs="?", help="例のパッケージディレクトリ")
    parser.add_argument("--header", help="この公開仕様とその依存先の宣言だけを読む")
    args = parser.parse_args()
    if args.package is None:
        if args.header:
            parser.error("specify a package directory")
        check_visibility()
        check_overloads()
        check_generic_subtypes()
        check_signatures()
        check_platforms()
        check_scopes()
        check_local_functions()
        check_patterns()
        check_generated_identifiers()
        check_examples()
    else:
        if not args.package.is_dir():
            parser.error("expected a package directory")
        sources = source_files(args.package.resolve(), headers_only=bool(args.header))
        if not sources:
            parser.error("no wheel sources")
        if args.header and not args.header.endswith(".spec.wh"):
            parser.error("--header expects a .spec.wh name")
        try:
            package = public(sources, args.header) if args.header else provide(sources)
        except (InvalidModule, ValueError, OSError) as error:
            parser.exit(1, f"{error}\n")
        for file in sorted(package.units):
            print("read", file)
        for (_, _, name, _), where in package.declared.items():
            print(where, name, *([package.pairs[where]] if where in package.pairs else []))
