"""wheel 言語仕様 03。ファイル全体を読み、宣言・契約・本体の境界を照合する。"""
import argparse
from collections import Counter
from dataclasses import dataclass, field
from pathlib import Path

from check_expressions import Reader, show
from check_lexical import Invalid, ROOT
from check_modules import SPECIAL


@dataclass(frozen=True)
class Declaration:
    line: int = field(compare=False)
    kind: str
    name: str
    signature: tuple
    contracts: tuple = ()
    body: tuple = ()


@dataclass(frozen=True)
class Unit:
    role: str
    platform: str
    imports: tuple
    shared: tuple
    declarations: tuple


def role_of(path):
    if not path.name.endswith(".wh"):
        raise ValueError("expected a .wh file")
    return next((suffix for suffix in SPECIAL if path.name.endswith(suffix)), ".wh")


class FileReader(Reader):
    def bracketed(self, read):
        self.take("[")
        items = self.series(read)
        self.take("]")
        return tuple(items)

    def generic(self):
        name = self.name()
        if not self.eat(":"):
            return name
        self.take("Eq")
        return (":", name, "Eq")

    def generics(self):
        return self.bracketed(self.generic) if self.at() == "[" else ()

    def actual(self):
        return self.limit(concrete=True) if self.at() == "!" else self.annotation()

    def unit(self, role):
        platform = ""
        if role == ".entry.wh" or (role in (".wh", ".spec.wh") and self.at() == "on"):
            self.take("on")
            platform = self.name()
            self.take("\n")
        imports = []
        while self.eat("use"):
            original = self.name()
            alias = self.name() if self.eat("as") else original
            imports.append((original, alias))
            self.take("\n")
        shared = ()
        if role == ".platform.wh" and self.at() == "entry" and self.at(1) == "[":
            self.take()
            shared = self.bracketed(self.generic)
            self.take("\n")
        if role == ".entry.wh" and self.at() == "impl" and self.at(1) == "[":
            self.take()
            shared = self.bracketed(self.actual)
            self.take("\n")
        declarations = []
        while self.at():
            if role == ".tx.wh" and self.at() == "tx":
                declarations.extend(self.transaction())
            else:
                declarations.append(self.declaration(role))
            self.take("\n")
        return Unit(role, platform, tuple(imports), shared, tuple(declarations))

    def declaration(self, role):
        line, word = self.token.line, self.at()
        if role in (".wh", ".spec.wh", ".effect.wh", ".tx.wh") and word in ("entity", "record", "type"):
            self.take()
            name = self.name()
            if word == "entity":
                return Declaration(line, word, name, ())
            generic = self.generics()
            if word == "record":
                shape = self.members(computed=True)
            else:
                self.take("≔")
                shape = self.definition()
            return Declaration(line, word, name, (generic, shape))
        if role == ".effect.wh":
            if self.eat("effect"):
                name = self.name()
                model = self.members(computed=False) if self.next_part({"{"}) else ()
                return Declaration(line, "effect", name, model)
            self.take("fn")
            name = self.name()
            self.take("!")
            return self.routine(line, "operation", name + "!" + self.name(), header=True)
        if role == ".tx.wh":
            self.error("transaction or data declaration")
        if role == ".platform.wh":
            self.take("entry")
            self.take("fn")
            return self.routine(line, "entry fn", self.name(), header=True)
        if role == ".entry.wh":
            self.take("impl")
            self.take("fn")
            return self.routine(line, "impl fn", self.name(), header=False, entry=True)
        impl = role == ".wh" and self.eat("impl")
        if self.at() not in ("fn", "proof"):
            self.error("declaration allowed in " + role)
        kind = self.take()
        if kind == "fn" and self.eat("("):
            if self.at() not in ("+", "−"):
                self.error("+ or −")
            name = "(" + self.take() + ")"
            self.take(")")
        else:
            name = self.name()
        return self.routine(line, ("impl " if impl else "") + kind, name, header=role == ".spec.wh")

    def transaction(self):
        line = self.token.line
        self.take("tx")
        name = self.name()
        self.eat("\n")
        self.take("{")
        fields, methods = [], []
        while self.at() != "}":
            if self.at() == "fn":
                pos = self.token.line
                self.take()
                method = self.name()
                params = self.parameters(values_only=True)
                signature = ((), params, self.returns(allow_limit=False))
                methods.append(Declaration(pos, "operation", name + "!" + method,
                                           signature, self.contracts()))
            elif not methods:
                if self.at() == "_":
                    self.error("state field")
                fields.append(self.typed())
            else:
                self.error("tx method")
            if self.at() != "}":
                self.take("\n")
        if not methods:
            self.error("tx method")
        self.take("}")
        return [Declaration(line, "tx", name, tuple(fields)), *methods]

    def definition(self):
        def variant():
            name = self.case_name()
            if not self.eat("("):
                return ("case", name)
            items = self.series(self.annotation)
            self.take(")")
            return ("case", name, *items)

        if self.at() == "{":
            return self.type_atom()
        if self.token.kind != "name":
            return self.resolution()
        cases = [variant()]
        while self.eat("|"):
            cases.append(variant())
        return ("variants", *cases)

    def members(self, *, computed):
        self.eat("\n")
        self.take("{")
        members = []
        while True:
            name = self.name()
            if computed and self.eat("≔"):
                members.append(("≔", name, self.expr()))
            else:
                self.take(":")
                members.append((":", name, self.annotation()))
            if not self.eat("\n") and not self.eat(","):
                break
        self.take("}")
        return tuple(members)

    def routine(self, line, kind, name, *, header, entry=False):
        proof = kind.endswith("proof")
        impl = kind.startswith("impl ")
        generic = () if entry or kind in ("entry fn", "operation") else self.generics()
        params = self.parameters(values_only=proof)
        returns = () if proof else self.returns()
        clauses = () if impl else self.contracts(proof=proof)
        if proof and not impl and not any(tag == "post" for tag, _ in clauses):
            self.error("proof conclusion")
        body = ()
        if not header:
            if proof:
                if clauses:
                    self.take("\n")
                else:
                    self.eat("\n")
                body = self.steps()
            else:
                body = self.function_body(clauses)
        return Declaration(line, kind, name, (generic, params, returns), clauses, body)

    def steps(self):
        self.take("{")
        if self.eat("auto"):
            self.take("}")
            # 本体あり、追加手順なし。実装の欠落を表す () とは区別する。
            return ("steps",)
        items = []
        while True:
            if self.eat("let"):
                items.append(self.binding(allow_propagation=False))
            elif self.eat("take"):
                items.append(self.quantified("take", [self.name()]))
            else:
                items.append(self.step())
            if not self.eat("\n"):
                break
        self.take("}")
        return ("steps", *items)

    def step(self):
        if self.eat("assert"):
            return ("assert", self.expr())
        if self.eat("show"):
            name = self.name()
            self.take("≔")
            return ("show", name, self.expr())
        if self.eat("if"):
            condition = self.expr()
            self.take("then")
            yes = self.step()
            self.take("else")
            return ("if", condition, yes, self.step())
        if self.eat("match"):
            subject = self.expr()
            self.take("{")
            arms = []
            while True:
                pattern = self.pattern()
                self.take("↦")
                arms.append(("↦", pattern, self.step()))
                if not self.eat("\n"):
                    break
            self.take("}")
            return ("match", subject, *arms)
        name = self.path()
        self.take("(")
        args = [] if self.at() == ")" else self.series(self.expr)
        self.take(")")
        return ("proof", name, *args)


def parse_file(path, raw=None):
    role = role_of(path)
    return FileReader(path.read_bytes() if raw is None else raw).unit(role)


def example(role, text):
    return parse_file(Path("example" + role), text.encode())


def reject(role, text, *, line=None):
    try:
        example(role, text)
    except Invalid as error:
        if line is not None:
            assert error.line == line, (text, error)
        return
    raise AssertionError((role, text))


def check_roles():
    spec, impl, entry = ".spec.wh", ".wh", ".entry.wh"
    platform, effect, tx = ".platform.wh", ".effect.wh", ".tx.wh"
    samples = (
        ("entity Player", {spec, impl, effect, tx}),
        ("record Stats { hp: ℕ, alive ≔ hp > 0 }", {spec, impl, effect, tx}),
        ("type Coin ≔ Yen(ℕ) | Dollar(ℕ)", {spec, impl, effect, tx}),
        ("fn f(x: T): T", {spec}),
        ("fn (+)(x: T, y: T): T", {spec}),
        ("fn f(x: T): T ≔ x", {impl}),
        ("impl fn f(x: T): T { x }", {impl, entry}),
        ("impl fn (+)(x: T, y: T): T ≔ x", {impl}),
        ("proof p(x: ℕ)\npost x ≥ 0", {spec}),
        ("proof p(x: ℕ)\npost x ≥ 0\n{ assert x ≥ 0 }", {impl}),
        ("impl proof p(x: ℕ) { q(x) }", {impl}),
        ("proof p(x: ℕ)\npost x ≥ 0\n{ auto }", {impl}),
        ("impl proof p(n: ℕ) { take k ∈ ℕ. n = k + k\nshow j ≔ k + 1 }", {impl}),
        ("impl proof p(u: Set[ℕ]) { take s ⊆ u. s = u\nif true then show t ≔ s else show t ≔ u }", {impl}),
        ("impl proof p(x: ℕ) {\n// 手順なし\nauto\n}", {impl}),
        ("entry fn start(): State", {platform}),
        ("tx Store { fn get(): ℕ }", {tx}),
        ("effect Audio", {effect}),
        ("final effect Audio", set()),
        ("tx effect Store", set()),
        ("fn Store!get(k: K): V or none", {effect}),
        ('test "value" { assert f(1) = 1 }', set()),
        ('smoke "load" { let _: T ≔ load() }', set()),
        ('trap "input", pre check { let _: T ≔ check(0) }', set()),
    )
    for text, accepted in samples:
        for role in (impl, *SPECIAL):
            source = ("on viewer\n" if role == entry else "") + text
            if role in accepted:
                item = example(role, source).declarations[0]
                assert item.name
            else:
                reject(role, source)
    print(f"roles: {len(samples)} declarations × {1 + len(SPECIAL)} file roles")


def check_contracts():
    from check_notation import BLOCK

    def block(file, start):
        doc = (ROOT / file).read_text(encoding="utf-8")
        code, = [part for part in BLOCK.findall(doc) if part.startswith(start)]
        return code

    # 外側の公開契約はヘッダーだけ、引数の関数型にある契約は両側で照合する。
    for file, name in (("03-higher-order.md", "tabulate"), ("16-effects.md", "traverse")):
        header = block(file, f"fn {name}[")
        source = block(file, f"impl fn {name}[")
        public, = example(".spec.wh", header).declarations
        impl, = example(".wh", source).declarations
        assert public.signature == impl.signature
        assert public.contracts and not public.body and not impl.contracts and impl.body
        changed = source.replace("        failed ⇔ false\n", "        may fail\n", 1)
        other, = example(".wh", changed).declarations
        assert other.signature != public.signature
        assert example(".spec.wh", header) == example(".spec.wh", "\r\n".join(
            "\t" + s.lstrip() + " // 節" for s in header.splitlines()))
    spec = "spec/03-declarations.md"
    for role, start in ((".spec.wh", "fn tabulate["), (".wh", "impl fn tabulate[")):
        item, = example(role, block(spec, start)).declarations
        assert item.name == "tabulate"
    outer, = example(".spec.wh", block(spec, "fn make(")).declarations
    assert outer.signature[2][1][1][-1] == (("failed", "false"),)
    assert outer.contracts == (("defined", "ready"), ("post", ("↓", ("call", "result", "1"))),
                               ("post", ("=", ("call", "result", "1"), "2")))
    for kind, clause in (("fn f(): T", "pre p"), ("fn f(): T", "post result = t"),
                         ("fn f(): T", "may fail"),
                         ("fn f(): T or none", "defined ⇔ p"), ("fn f(): T", "failed ⇔ false"),
                         ("fn f(): T", "trace result = []"), ("proof p()", "post q()")):
        reject(".wh", f"impl {kind}\n    {clause}\n{{ f() }}", line=2)
    print("contracts: callback types, returned function, outer clauses, indentation and CR LF OK")


def check_boundaries():
    invalid = {
        ".spec.wh": (
            "use target\non viewer", "use f.g", "use m as entry", "on a\non b",
            "type Door ≔ open | Closed", "type Door ≔ Open | locked(ℕ)",
            "type Arg ≔ One(T) |\nfn f(): T", "fn f(): T { x }", "fn f(): T\n≔ x",
            "fn f(): T\nuse other", "fn f(): T fn g(): T", "fn f(): T\npost result =",
            "fn may(): T", "fn f(): T may fail", "fn f(): T\nmay", "fn f(): T\nmay\nfail",
            "fn f(): T\nmay fail\nmay fail", "fn f(): T\nmay fail\nfailed ⇔ true",
            "fn f(): T\nfailed ⇔ false\nmay fail", "proof p()\nmay fail\npost true",
            "fn f(g: fn(): T may fail\nfailed ⇔ false): T",
            "fn f(): fn(x: ℕ): ℕ\nfailed ⇔ false", "fn (+)(x, y: T): T", "fn (=)(x: T, y: T): Bool",
            "proof p(x: T): Bool\npost ok(x)", "proof p(x: T)\npre x > 0", "proof p() !E\npost q()",
            "fn f[T: Other](x: T): T", "fn f(x: Seq[]): T", "fn f(): ℕ !{tx()}", "fn f(): ℕ !{tx(,)}",
            "fn f(): Seq[T]\ntrace result = []\ntrace result = []",
            "fn f(): Seq[T]\ntrace result = [f!(x), f!(y)]",
            "fn f(): Seq[T]\ntrace result = [f!(x) | x ∈ s]",
            "fn f(): T !{a!read,}", "fn f(): T\npost x\nnotADeclaration",
        ),
        ".wh": (
            "impl fn f(): T", "fn f(): T\npost ok() { x }", "impl proof p(x: T): T { x }",
            "impl proof p()", "proof p() { auto }", "impl fn f(): ℕ { auto }",
            "impl proof p() {}", "impl proof p() { // TODO\n}", "proof p()\npost true\n{}",
            "impl proof p() { auto\nassert true }", "impl proof p() { assert true\nauto }",
            "impl proof p() { if true then auto else assert true }",
            "impl proof p() { take k ∈ ℕ }", "impl proof p() { take k, l ∈ ℕ. k = l }",
            "impl proof p() { show j = 0 }", "impl proof p() { show _ ≔ 0 }",
            "impl proof p() { if true then take x ∈ ℕ. true else assert true }",
            "fn f(): ℕ { take x ∈ ℕ. true\nx }", "fn f(): ℕ { show x ≔ 1 }",
            "impl proof p(x: ℕ) { match x { _ ↦ auto } }", "impl proof p() { auto() }",
            "fn f(x: ℕ): ℕ ≔ assert x ≥ 0\nx", "impl fn f(x: ℕ): ℕ {\n    assert x ≥ 0\n    x\n}",
            "fn f(): T ≔ x\npost x > 0", "impl fn f(): T { x }\nnotADeclaration",
        ),
        ".entry.wh": (
            "impl fn f(): T { x }", "use p\non viewer", "on viewer\nimpl[]",
            "on viewer\nimpl fn f(): T { assert ok()\nx }",
            "on viewer\nimpl[T]\nimpl[U]", "on viewer\nimpl fn f(): T { x }\nimpl[T]",
            "on viewer\nimpl fn f[T](): T { x }", "on viewer\nimpl[T]\nuse other",
        ),
        ".platform.wh": (
            "on viewer", "entry[]", "entry[T]\nentry[U]", "entry fn f(): T\nentry[T]",
            "entry fn f[T](): T", "entry fn f(): T { x }",
        ),
        ".tx.wh": (
            "on viewer", "effect Store", "tx Store {}", "tx Store { items: ℕ }",
            "fn Store!get(): ℕ", "tx Store { fn read(): ℕ { 1 } }",
            "tx Store { fn read(): ℕ\nitems: ℕ }", "tx Store { fn get(): ℕ !{} }",
            "tx Store { fn get(d: Disk;): ℕ }", "tx Store { fn get(): tx Store }",
        ),
        ".effect.wh": (
            "on viewer", "tx Store { fn get(): ℕ }", "effect Store { state ≔ 0 }",
            "fn Store!get(k: K): V { x }", "fn Store!get(): T\npost result = t\n{ t }",
        ),
    }
    for role, sources in invalid.items():
        for text in sources:
            reject(role, text)
    for literal in ("2", "2⁻⁷", "0.0078125", "(1 ÷ 128)", "(−1 ÷ −2)"):
        item, = example(".spec.wh", f"type Grid ≔ {literal} × ℤ").declarations
        assert item.signature[1][0] == "×"
    origin, = example(".wh", "fn origin(): Point\npost result = Point { x ≔ 0 }\n"
                              "{ Point { x ≔ 0 } }").declarations
    assert origin.contracts[0][1][2] == origin.body[-1][1]
    example(".wh", "type Position ≔ 2⁻¹⁶ × ℤ\nfn f(x: Position): Position\n"
                   "pre x ≥ 0\n≔\n    x")
    example(".wh", "fn test(smoke: ℕ): ℕ { smoke }")
    reject(".wh", "fn f(x: ℕ): ℕ {\n    assert x ≥ 0\n    x\n}", line=2)
    example(".spec.wh", "fn final(s: tx Store;): ℕ !{s!read}")
    for old in ("fn leak(): tx Store", "fn leak(t: tx Store): ℕ", "fn leak(d: Disk; t: tx Store): ℕ",
                "record Leak { key: tx Store }", "fn f(): Seq[tx Store]"):
        reject(".spec.wh", old)
    example(".spec.wh", "fn twice(f: fn(ℕ): ℕ): Seq[ℕ]\ntrace result = [f(1)] ++ [f(2)]")
    example(".spec.wh", "on viewer\nuse domain as d\nfn pick[T: Eq](s: Set[T], x: s): d.Item")
    example(".wh", "impl proof valid(x: X) { match x { A ↦ checkA()\nB(y) ↦ assert ok(y) } }")
    print(f"boundaries: {sum(map(len, invalid.values()))} invalid files rejected")


def check_local_functions():
    from check_notation import BLOCK

    spec = (ROOT / "spec/03-declarations.md").read_text(encoding="utf-8")
    source, = (code for code in BLOCK.findall(spec) if code.startswith("fn positionAfter("))
    outer, = example(".wh", source).declarations
    _, (tag, (name, _, _, clauses, _)), exit = outer.body
    assert (tag, name, clauses[0][0], exit) == ("functions", "walk", "post", ("tail", ("call", "walk", "0")))
    branch = "if true then\nfn here(): Bool ≔ true\nhere() else false"
    example(".wh", "fn f(): Bool ≔ " + branch)
    reject(".wh", "fn f(): Bool\npost " + branch + "\n{ true }")
    reject(".wh", "impl proof p() { assert " + branch + " }")
    reject(".wh", "impl proof p() { fn here(): Bool ≔ true\nassert here() }")
    reject(".wh", source.replace("fn walk(", "fn walk[T]("))
    reject(".wh", source.replace("    walk(0)", ""))
    reject(".wh", source.replace("post i ≤ result", "post " + branch))
    print("local functions: bodies, branches, own contract and excluded contexts OK")


def check_sources():
    roles, declarations = Counter(), Counter()
    units = {}
    for path in sorted((ROOT / "examples").rglob("*.wh")):
        if not path.is_file():
            continue
        try:
            unit = parse_file(path)
        except Invalid as error:
            raise AssertionError(f"{path}: {error}") from error
        units[path.relative_to(ROOT / "examples").as_posix()] = unit
        roles[unit.role] += 1
        declarations.update(item.kind for item in unit.declarations)

    def find(file, name):
        decl, = (d for d in units[file].declarations if d.name == name)
        return decl

    # 仕様 02 の実例も、ファイルから取った木をそのまま検査する。
    fee = find("transfer/fees.spec.wh", "transfer").contracts[-1][1]
    assert fee[0] == "⇒" and fee[2][0] == "="
    _, lhs, rhs = fee[2]
    assert lhs[0] == "+" and lhs[1][0] == rhs[0] == "∑" and lhs[2] == "1"
    assert find("transfer/fees.wh", "transfer").body[-1] == (
        "tail", ("call!", ("!", "s", "recordWithFee"), "t"))
    assert find("transfer/checkout.wh", "settle").body[1][2][0] == "convert"
    assert find("game/main.entry.wh", "draw").body[-1][1][0] == "++"
    assert find("compiler/compiler.wh", "grow").body[-1][1][0] == "if"
    assert units["game/arcade.platform.wh"].shared == ("S", "E", "I", "U")
    assert units["game/main.entry.wh"].shared == (
        (".", "duel", "State"), "ℕ", ("limit", ("fresh", (".", "duel", "Player"))),
        ("limit", ("fresh", (".", "duel", "Bullet"))))
    assert units["overload/health.wh/damage.wh"].role == ".wh"
    assert find("compiler/compiler.spec.wh", "Report").signature[1][1][0] == "≔"
    assert len([d for d in units["overload/health.spec.wh"].declarations if d.name == "apply"]) == 2
    assert set(roles) == {".wh", *SPECIAL}
    items = [d for unit in units.values() for d in unit.declarations]
    bodies = sum(bool(d.body) for d in items if d.kind in ("fn", "impl fn"))
    clauses = sum(len(d.contracts) for d in items)
    print(f"sources: {len(units)} files, {len(items)} declarations, {bodies} function bodies, {clauses} clauses")
    print(dict(roles), dict(declarations))


if __name__ == "__main__":
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument("file", type=Path, nargs="?", help="このファイルの宣言と契約を表示する")
    args = cli.parse_args()
    if args.file is None:
        check_roles()
        check_contracts()
        check_boundaries()
        check_local_functions()
        check_sources()
    else:
        try:
            unit = parse_file(args.file)
        except (ValueError, OSError) as error:
            cli.exit(1, f"{args.file}: {error}\n")
        print(unit.role, "on", unit.platform or "—", "use", show(unit.imports), "shared", show(unit.shared))
        for decl in unit.declarations:
            print(decl.line, decl.kind, decl.name, show(decl.signature), show(decl.contracts),
                  "body" if decl.body else "")
