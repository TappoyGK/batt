"""wheel 言語仕様 02 の式と本体を読み、宣言を検索せずに構文木を照合する。"""
import argparse
from itertools import product
import re

from check_lexical import Invalid, ROOT, check_positions, scan


SPEC = (ROOT / "spec" / "02-expressions.md").read_text(encoding="utf-8")
ROWS = re.findall(r"^\| (\d+) \| `([^`]+)` \| (左|右|単独) \|$", SPEC, re.M)
BINARY = {op: (int(level), side) for level, ops, side in ROWS for op in ops.split()}
AFTER = set("( [ { , ; | ≔ ↦ then else by ¬".split()) | BINARY.keys()
BEFORE = set(") ] } , ; | then else by".split()) | (BINARY.keys() - {"−"})
ATOMS = set("true false ∅ ℕ ℤ ℚ result before after failed defined".split())
CLOSE = {"(": ")", "[": "]", "{": "}"}


def layout(raw):
    tokens = scan(raw)
    check_positions(tokens)
    for i, t in enumerate(tokens):
        if t.kind == "NL":
            prev = tokens[i - 1]
            if prev.spelling in AFTER or prev.kind == "separator" or tokens[i + 1].spelling in BEFORE:
                continue
        yield t


def show(node):
    if isinstance(node, str):
        return node
    return "(" + " ".join(map(show, node)) + ")"


class Reader:
    def __init__(self, raw):
        self.tokens = list(layout(raw))
        self.i = 0
        self.converting = False

    @property
    def token(self):
        return self.tokens[self.i]

    def at(self, ahead=0):
        t = self.tokens[min(self.i + ahead, len(self.tokens) - 1)]
        if t.kind in ("NL", "EOF"):
            return "\n" if t.kind == "NL" else ""
        return t.spelling

    def error(self, expected):
        t = self.token
        raise Invalid(f"expected {expected}, got {self.at() or 'EOF'!r}", t.start, t.line, t.column)

    def take(self, expected=None):
        word = self.at()
        if not word or (expected is not None and word != expected):
            self.error(repr(expected) if expected else "token")
        self.i += 1
        return word

    def eat(self, word):
        if self.at() != word:
            return False
        self.take()
        return True

    def name(self):
        if self.token.kind != "name":
            self.error("name")
        return self.take()

    def path(self):
        node = self.name()
        while self.token.kind == "select":
            self.take()
            node = (".", node, self.name())
        return node

    def series(self, read):
        items = [read()]
        while self.eat(","):
            items.append(read())
        return items

    def expr(self, *, element=False):
        if self.eat("if"):
            if self.eat("let"):
                condition = self.binding(conditional=True)
            else:
                condition = self.expr()
            self.take("then")
            yes = self.body()
            self.take("else")
            return ("if", condition, yes, self.body())
        if self.at() in ("∀", "∃"):
            quantifier = self.take()
            names = self.series(self.name)
            if self.at() not in ("∈", "⊆"):
                self.error("∈ or ⊆")
            domain = (self.take(), *names, self.expr())
            if self.token.kind != "separator":
                self.error("separator")
            self.take()
            return (quantifier, domain, self.expr())
        if not element and self.lambda_head():
            if self.eat("("):
                params = self.series(self.name)
                self.take(")")
            else:
                params = [self.name()]
            self.take("↦")
            return ("lambda", *params, self.local_body())
        return self.operation()

    def lambda_head(self):
        if self.token.kind == "name":
            return self.at(1) == "↦"
        if self.at() != "(":
            return False
        j = 1
        while self.tokens[self.i + j].kind == "name":
            if self.at(j + 1) != ",":
                return j > 1 and self.at(j + 1) == ")" and self.at(j + 2) == "↦"
            j += 2
        return False

    def operation(self, minimum=0):
        word = self.at()
        if word in ("¬", "−"):
            strength = 55 if word == "¬" else 110
            if strength < minimum:
                self.error("parenthesized operand")
            left = (self.take(), self.operation(strength))
        elif word in ("∑", "∏", "⋃", "⋂"):
            self.take()
            self.take("(")
            name = self.name()
            self.take("∈")
            domain = ("in", name, self.expr())
            if self.eat("|"):
                domain += (self.expr(),)
            self.take(")")
            self.eat("\n")
            left = (word, domain, self.operation(110))
        else:
            left = self.postfix()
        last = None
        while self.at() in BINARY:
            strength, side = BINARY[self.at()]
            if strength < minimum:
                break
            if side == "単独" and last == strength:
                self.error("parentheses between relations")
            op = self.take()
            right = self.operation(strength if side == "右" else strength + 1)
            left = (op, left, right)
            last = strength
        return left

    def postfix(self):
        node = self.atom()
        while True:
            if self.token.kind == "select":
                self.take()
                node = (".", node, self.name())
            elif self.eat("["):
                node = ("index", node, self.expr())
                self.take("]")
            elif self.at() in ("!", "("):
                node = self.call(node)
            elif self.eat("with"):
                node = ("with", node, *self.fields(update=True))
            elif self.eat("↓"):
                node = ("↓", node)
            else:
                return node

    def call(self, node):
        effect = self.eat("!")
        if effect and self.at() != "(":
            node = ("!", node, self.name())
        self.take("(")
        args = [] if self.at() == ")" else self.series(self.expr)
        if args and effect and self.eat(";"):
            values = [] if self.at() == ")" else self.series(self.expr)
            args = [("effects", *args), *values]
        self.take(")")
        node = ("call!" if effect else "call", node, *args)
        if self.at() == "fail":
            if self.converting:
                self.error("no further propagation in a failure conversion")
            self.take()
            self.converting = True
            node = ("convert", node, *self.arms(converting=True))
            self.converting = False
        if self.eat("by"):
            node = ("by", node, self.expr())
        return node

    def atom(self):
        if self.token.kind == "name":
            path = self.path()
            if self.at() == "{" and self.at(2) == "≔":
                return ("record", path, *self.fields(update=False))
            return path
        if self.token.kind in ("integer", "decimal", "step", "text") or self.at() in ATOMS:
            return self.take()
        if self.eat("created"):
            self.take("(")
            arg = self.expr()
            self.take(")")
            return ("created", arg)
        if self.eat("fresh"):
            return ("fresh", self.path())
        if self.eat("("):
            args = self.series(self.expr)
            self.take(")")
            return args[0] if len(args) == 1 else ("tuple", *args)
        if self.at() in ("[", "{"):
            return self.collection()
        if self.eat("match"):
            return ("match", self.expr(), *self.arms(converting=False))
        if self.eat("tx"):
            self.take("{")
            node = ("tx", self.local_body())
            self.take("}")
            return node
        self.error("expression")

    def fields(self, *, update):
        self.take("{")
        fields = []
        while True:
            target = self.name()
            if update and self.eat("["):
                target = ("index", target, self.expr())
                self.take("]")
            self.take("≔")
            fields.append(("≔", target, self.expr()))
            if not self.eat(",") and not self.eat("\n"):
                break
        self.take("}")
        return fields

    def collection(self):
        opener = self.take()
        if opener == "[" and self.eat("]"):
            return ("seq",)
        kind = None
        entries = []
        while True:
            item = self.expr(element=opener == "{")
            arrow = opener == "{" and self.at() == "↦"
            current = "map" if arrow else ("set" if opener == "{" else "seq")
            if kind and kind != current:
                self.error("uniform collection elements")
            kind = current
            if arrow:
                self.take()
                item = ("↦", item, self.expr())
            entries.append(item)
            if not self.eat(","):
                break
        if len(entries) == 1 and self.eat("|"):
            entries.append(("|", self.expr()))
        self.take(CLOSE[opener])
        return (kind, *entries)

    def pattern(self):
        if self.eat("_"):
            return "_"
        if self.eat("("):
            first = self.pattern()
            self.take(",")
            rest = self.series(self.pattern)
            self.take(")")
            return ("tuple", first, *rest)
        return self.case()

    def case(self):
        name = self.path()
        if not self.eat("("):
            return name
        args = self.series(self.pattern)
        self.take(")")
        return ("case", name, *args)

    def arms(self, *, converting):
        self.take("{")
        result = []
        while True:
            pat = "none" if converting and self.eat("none") else self.pattern()
            self.take("↦")
            if converting:
                value = "none" if self.eat("none") else self.expr()
            else:
                value = self.body()
            result.append(("↦", pat, value))
            if not self.eat("\n"):
                break
        self.take("}")
        return result

    def typed(self):
        name = "_" if self.eat("_") else self.name()
        self.take(":")
        # 型の文法はここでは扱わない。注釈内の ≔ やコンマを外の区切りと混同しない。
        stack, annotation = [], []
        while stack or self.at() not in ("≔", ",", ")", "\n", ""):
            if self.at() in CLOSE:
                stack.append(CLOSE[self.at()])
            elif self.at() in CLOSE.values():
                if not stack or stack.pop() != self.at():
                    self.error("matching type delimiter")
            annotation.append(self.take())
        if not annotation:
            self.error("type")
        return (":", name, "".join(annotation))

    def binding(self, *, conditional=False):
        if self.eat("("):
            first = self.typed()
            self.take(",")
            target = ("tuple", first, *self.series(self.typed))
            self.take(")")
        elif self.at(1) == ":":
            target = self.typed()
        else:
            target = self.case()
        self.take("≔")
        value = self.expr()
        propagate = not conditional and not self.converting and self.eat("?")
        return ("let?" if propagate else "let", target, value)

    def local_body(self):
        # 関数と tx は新たな出口を持つ。if と match は外の出口を共有する。
        outer = self.converting
        self.converting = False
        body = self.body()
        self.converting = outer
        return body

    def body(self):
        bindings = []
        while self.eat("let"):
            bindings.append(self.binding())
            self.take("\n")
        if self.converting and self.at() in ("ret", "fail"):
            self.error("no explicit exit in a failure conversion")
        tag = self.take() if self.at() in ("ret", "fail") else "tail"
        value = "none" if self.eat("none") else self.expr()
        return ("body", *bindings, (tag, value))


def parse(source, *, body=False):
    reader = Reader(source.encode())
    tree = reader.body() if body else reader.expr()
    reader.eat("\n")
    if reader.at():
        reader.error("end of input")
    return tree


def reject(source, *, body=False):
    try:
        parse(source, body=body)
    except Invalid:
        return
    raise AssertionError(f"unexpectedly accepted {source!r}")


def check_precedence():
    cases = re.findall(r"^\| `([^`]+)` \| `(\([^`]+\))` \|$", SPEC, re.M)
    assert len(cases) >= 10
    for source, expected in cases:
        actual = show(parse(source))
        assert actual == expected, (source, expected, actual)
    # 二つの演算を並べた木と、結合を明示した木の形を比較する。
    assert set(BINARY) == set("× ÷ + − ++ ∩ ∪ ∖ △ = ≠ < ≤ > ≥ ∈ ∉ ⊆ ∧ ∨ ⇒ ⇔ or".split())
    refused = 0
    for a, b in product(BINARY, repeat=2):
        first, side = BINARY[a]
        second, _ = BINARY[b]
        source = f"x {a} y {b} z"
        left = parse(f"(x {a} y) {b} z")
        right = parse(f"x {a} (y {b} z)")
        assert left != right
        if first == second and side == "単独":
            reject(source)
            refused += 1
        else:
            left_first = first > second or (first == second and side == "左")
            assert parse(source) == (left if left_first else right), source
    print(f"trees: {len(cases)} spec examples, {len(BINARY)**2} operator pairs ({refused} require parentheses)")


def check_boundaries():
    def body(source):
        return parse(source, body=True)

    for nl in ("\n", "\r\n"):
        for gap in (nl, " // 続き" + nl + nl + "  "):
            assert body("let x: ℤ ≔ a" + gap + "−b")[-1] == ("tail", ("−", "b"))
            assert body("let x: ℤ ≔ a −" + gap + "b\nx") == body("let x: ℤ ≔ a − b\nx")
            assert body("let x: T ≔ f" + gap + "(a, b)")[-1] == ("tail", ("tuple", "a", "b"))
            assert body("let x: T ≔ a" + gap + "[i]")[-1] == ("tail", ("seq", "i"))
            assert parse("x ∈ s" + gap + "∧ p(x)") == parse("x ∈ s ∧ p(x)")
            assert parse("f(" + gap + "a," + gap + "b" + gap + ")") == parse("f(a, b)")
            assert parse("∑(i ∈ s)" + gap + "x[i]") == parse("∑(i ∈ s) x[i]")
    assert body("f()")[-1] == ("tail", ("call", "f"))
    assert body("let x: T ≔ f()\nx")[-1] == ("tail", "x")
    assert body("ret none")[-1] == ("ret", "none")
    assert body("fail none")[-1] == ("fail", "none")
    assert body("let x: T ≔ f() or g()?\nx")[1] == (
        "let?", (":", "x", "T"), ("or", ("call", "f"), ("call", "g")))
    assert body("let _: T ≔ f() fail { E ↦ F }\nret Ok")[1][2][0] == "convert"
    assert body("let _: T ≔ f()\nfail { E ↦ F }")[-1] == ("fail", ("map", ("↦", "E", "F")))
    assert parse("f() fail { E ↦ if p then A else B }")[0] == "convert"
    assert parse("f() fail { E ↦ map(xs, x ↦ ret x) }")[0] == "convert"
    assert parse("f(x)\nby (s, a, b) ↦ swap(s, a, b)")[0] == "by"
    assert parse("if let x: T ≔ first(xs) then onValue(x) else onEmpty()")[1][0] == "let"
    assert parse("f((x, y) ↦ let a: T ≔ x\na + y)")[2][0] == "lambda"
    assert parse("p ∧ q ∧ r ∨ s or t") == parse("(((p ∧ q) ∧ r) ∨ s) or t")
    assert parse("∑(i ∈ s) x[i] × y") == parse("(∑(i ∈ s) x[i]) × y")
    assert parse("match x { A ↦ a }")[1] == "x"
    assert parse("match C { v ≔ x } { A ↦ a }")[1][0] == "record"
    assert parse("{ x ↦ x }")[0] == "map" and parse("{ (x ↦ x) }")[0] == "set"
    assert parse("tx { a!read(k) or b!read(k) }")[0] == "tx"
    assert parse("tx { a!read(k) } or tx { b!read(k) }")[0] == "or"
    assert parse("∀x ∈ s. p(x) ⇒ q") != parse("(∀x ∈ s. p(x)) ⇒ q")
    assert parse("max(0, w.hp[p] − ∑(b ∈ hits | target[b] = p) power[b])")[3][2][1][-1][0] == "="
    for expr in ("f\n(a)", "f\n[i]", "a\n− b", "x = ¬p", "a +", "if p then a",
                 "∀x ∈ r.items.x.ok", "x ↦", "f(g()?)", "x?", "f() fail { E ↦ ret Ok }",
                 "if let x: T ≔ f()? then x else 0", "f() fail { E ↦ fail F }",
                 "f() fail { E ↦ if p then ret Ok else Bad }",
                 "f() fail { E ↦ match x { A ↦ fail Bad } }",
                 "f() fail { E ↦ if p then let a: T ≔ g()?\na else B }",
                 "f() fail { E ↦ g() fail { C ↦ D } }",
                 "record(x)", "use(x)", "none = x", "[none]", "{a, b ↦ c}", "(x,)",
                 "match x { A ↦ a B ↦ b }", "tx { let x: T ≔ 1 }", "tx { }", "f(_)"):
        reject(expr)
    for source in ("let x: T ≔ f()", "let x: T ≔ f()? or g()\nx", "let x: T ≔ f()??\nx",
                   "let x: T ≔ f()\n?\nx", "let x: T ≔ a x", "g()\nf()", "ret\nx",
                   "fail\nErr(e)", "ret x\ny", "let x: T ≔ none\nx", "ret _"):
        reject(source, body=True)
    print("boundaries: newlines, tails, branches, binding, propagation and conversion OK")


def check_sources():
    # 既存の .wh の宣言位置だけを取り出す。宣言を受理するための文法ではない。
    functions = {}
    clauses = {}
    for path in sorted((ROOT / "examples").rglob("*.wh")):
        if not path.is_file():
            continue
        source = path.read_text(encoding="utf-8")
        file = str(path.relative_to(ROOT / "examples"))
        if not file.endswith((".spec.wh", ".platform.wh", ".effect.wh")):
            for fn in re.finditer(r"^(?:impl )?fn (\w+).*?\{\n(.*?)^\}$", source, re.S | re.M):
                try:
                    functions[file, fn[1]] = parse(fn[2], body=True)
                except Invalid as error:
                    raise AssertionError((file, fn[1], str(error))) from error
            assert len(re.findall(r"^(?:impl )?fn ", source, re.M)) == sum(f == file for f, _ in functions), file
        for clause in re.finditer(
                r"^    (?:(?:pre|post) |(?=(?:defined|failed) ⇔ ))(\S[^\n]*(?:\n    (?!pre |post |(?:defined|failed) ⇔ )[^\n]*)*)",
                source, re.M):
            try:
                clauses.setdefault(file, []).append(parse(clause[1]))
            except Invalid as error:
                raise AssertionError((file, clause[1], str(error))) from error

    fee = clauses["transfer/fees.spec.wh"][-1]
    assert fee[0] == "⇒" and fee[2][0] == "="
    _, lhs, rhs = fee[2]
    assert lhs[0] == "+" and lhs[1][0] == rhs[0] == "∑" and lhs[2] == "1"
    assert functions["transfer/fees.wh", "transfer"][-1] == (
        "tail", ("call!", ("!", "j", "recordWithFee"), ("effects", "a"), "t"))
    assert functions["transfer/checkout.wh", "settle"][1][2][0] == "convert"
    assert functions["game/main.entry.wh", "draw"][-1][1][0] == "++"
    assert functions["compiler/compiler.wh", "grow"][-1][1][0] == "if"
    print(f"sources: {len(functions)} function bodies, {sum(map(len, clauses.values()))} contract clauses")


if __name__ == "__main__":
    cli = argparse.ArgumentParser(description=__doc__)
    group = cli.add_mutually_exclusive_group()
    group.add_argument("--expr", help="式の構文木を表示する")
    group.add_argument("--body", help="束縛と出口の構文木を表示する")
    args = cli.parse_args()
    if args.expr is None and args.body is None:
        check_precedence()
        check_boundaries()
        check_sources()
    else:
        try:
            print(show(parse(args.expr if args.body is None else args.body, body=args.body is not None)))
        except Invalid as error:
            cli.exit(1, f"{error}\n")
