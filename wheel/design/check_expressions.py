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


class Located(str):
    """式の比較には綴りだけを使い、検査位置の照合には元のバイト位置を使う。"""
    def __new__(cls, spelling, byte):
        tag = super().__new__(cls, spelling)
        tag.byte = byte
        return tag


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


def trace_shape(node):
    match node:
        case ("++", left, right):
            return trace_shape(left) and trace_shape(right)
        case ("seq",):
            return True
        case ("seq", ("call" | "call!", str(), *_)):
            return True
        case ("seq", ("call" | "call!", str(), *_), ("|", ("∈", str(), ("call", "indices", _)))):
            return True
        case _:
            return False


class Reader:
    def __init__(self, raw):
        self.tokens = list(layout(raw))
        self.i = 0
        self.converting = False
        self.allow_local = False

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

    def case_name(self, *, qualified=False):
        name = self.path() if qualified else self.name()
        # 修飾名の末尾だけを調べる。区切りの点は修飾名を続けない。
        last = self.tokens[self.i - 1]
        if not last.spelling[0].isupper():
            raise Invalid("expected case name", last.start, last.line, last.column)
        return name

    def series(self, read):
        items = [read()]
        while self.eat(","):
            items.append(read())
        return items

    def quantified(self, quantifier, names):
        if self.at() not in ("∈", "⊆"):
            self.error("∈ or ⊆")
        domain = (self.take(), *names, self.expr())
        if self.token.kind != "separator":
            self.error("separator")
        self.take()
        return (quantifier, domain, self.expr())

    def expr(self, *, element=False):
        if self.eat("if"):
            if self.eat("let"):
                condition = self.binding(allow_propagation=False)
            else:
                condition = self.expr()
            self.take("then")
            yes = self.body()
            self.take("else")
            return ("if", condition, yes, self.body())
        if self.at() in ("∀", "∃"):
            return self.quantified(self.take(), self.series(self.name))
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
            owner = self.name()
            self.take("as")
            session = self.name()
            self.take("{")
            node = ("transaction", owner, session, self.local_body())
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

    def pattern_variable(self):
        return self.token.kind == "name" and self.at()[0].islower() and self.at(1) != "."

    def pattern(self):
        if self.eat("_"):
            return "_"
        if self.eat("("):
            first = self.pattern()
            self.take(",")
            rest = self.series(self.pattern)
            self.take(")")
            return ("tuple", first, *rest)
        if self.pattern_variable():
            start = self.token.start
            return Located(self.name(), start)
        return self.case()

    def case(self):
        name = self.case_name(qualified=True)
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

    def next_part(self, starters):
        """指定された続きがある場合だけ、その直前の NL を越える。"""
        if self.at() == "\n" and self.at(1) in starters:
            self.take()
        return self.at() in starters

    def typed(self):
        name = "_" if self.eat("_") else self.name()
        self.take(":")
        return (":", name, self.annotation())

    def annotation(self, *, result=False):
        # 戻り型の fn は括弧で閉じ、内外の契約と作用を区別する。
        if not result and self.eat("fn"):
            params = self.parameters(anonymous=True)
            returns = self.returns()
            return ("fn", params, returns, self.contracts(in_type=True))
        left = self.type_atom()
        if self.at() in ("→", "⇀"):
            return (self.take(), left, self.type_atom())
        return left

    def resolution(self):
        def number(kinds):
            negative = self.eat("−")
            if self.token.kind not in kinds:
                self.error("number")
            n = self.take()
            return ("−", n) if negative else n

        if self.eat("("):
            numerator = number({"integer"})
            self.take("÷")
            step = ("÷", numerator, number({"integer"}))
            self.take(")")
        elif self.token.kind == "step":
            step = self.take()
        else:
            step = number({"integer", "decimal"})
        self.take("×")
        self.take("ℤ")
        return ("×", step, "ℤ")

    def type_atom(self):
        if self.token.kind in ("step", "decimal", "integer") or self.at() == "−":
            return self.resolution()
        if self.at() == "(" and self.at(3 if self.at(1) == "−" else 2) == "÷":
            return self.resolution()
        if self.eat("("):
            items = self.series(self.annotation)
            self.take(")")
            return items[0] if len(items) == 1 else ("tuple", *items)
        if self.eat("{"):
            name = self.name()
            self.take("∈")
            base = self.annotation()
            self.take("|")
            condition = self.expr()
            self.take("}")
            return ("subset", name, base, condition)
        if self.at() in ("ℕ", "ℤ", "ℚ"):
            return self.take()
        name = self.path()
        if self.eat("["):
            items = self.series(self.annotation)
            self.take("]")
            return ("apply", name, *items)
        if self.eat("("):
            args = self.series(self.expr)
            self.take(")")
            return ("call", name, *args)
        return name

    def parameters(self, *, anonymous=False, values_only=False):
        def argument_type():
            if self.eat("tx"):
                return ("active", self.path())
            return self.annotation()

        def parameter():
            if anonymous and self.at(1) != ":":
                return argument_type()
            name = self.name()
            self.take(":")
            return (":", name, argument_type())

        self.take("(")
        if self.eat(")"):
            return ("parameters",)
        args = self.series(parameter)
        if not values_only and self.eat(";"):
            values = [] if self.at() == ")" else self.series(parameter)
            args = [("effects", *args), *values]
        else:
            values = args
        for item in values:
            typ = item[2] if item[0] == ":" else item
            if typ[0] == "active":
                self.error("tx parameter before ;")
        self.take(")")
        return ("parameters", *args)

    def limit(self, *, concrete=False):
        def operation():
            subject = self.name()
            self.take("!")
            return ("!", subject, self.name())

        def item():
            if self.eat("fresh"):
                return ("fresh", self.path())
            if self.eat("tx"):
                self.take("(")
                ops = self.series(operation)
                self.take(")")
                return ("tx", *ops)
            return operation()

        self.take("!")
        if not concrete and self.token.kind == "name":
            return ("variable", self.name())
        self.take("{")
        items = [] if self.at() == "}" else self.series(item)
        self.take("}")
        return ("limit", *items)

    def returns(self, *, allow_limit=True):
        self.take(":")
        typ = self.annotation(result=True)
        if self.eat("or"):
            self.take("none")
            typ = ("or", typ, "none")
        limit = self.limit() if allow_limit and self.next_part({"!"}) else ("limit",)
        return ("returns", typ, limit)

    def contracts(self, *, in_type=False, proof=False):
        allowed = {"pre", "post"} if proof else {"pre", "post", "defined", "failed", "may", "trace"}
        clauses = []
        failure = None
        while self.next_part(allowed):
            if not (in_type and not clauses) and self.tokens[self.i - 1].kind != "NL":
                self.error("new line before contract")
            if self.at() in ("may", "failed"):
                if failure == "may" or (failure == "failed" and self.at() == "may"):
                    self.error("either one may fail or failed ⇔ conditions")
                failure = self.at()
            kind = self.take()
            if kind == "may":
                self.take("fail")
                clauses.append(("may", "fail"))
                continue
            if kind in ("defined", "failed"):
                self.take("⇔")
            if kind == "trace":
                if any(key == "trace" for key, _ in clauses):
                    self.error("at most one trace clause")
                self.take("result")
                self.take("=")
            outer = self.allow_local
            self.allow_local = False
            value = self.expr()
            self.allow_local = outer
            if kind == "trace" and not trace_shape(value):
                self.error("sequence of calls in trace")
            clauses.append((kind, value))
        return tuple(clauses)

    def binding(self, *, allow_propagation=True):
        start = self.tokens[self.i - 1].start  # 読み終えた let
        if self.eat("("):
            first = self.typed()
            self.take(",")
            target = ("tuple", first, *self.series(self.typed))
            self.take(")")
        elif self.at(1) == ":" or self.pattern_variable():
            target = self.typed()
        else:
            target = self.case()
        self.take("≔")
        value = self.expr()
        propagate = allow_propagation and not self.converting and self.eat("?")
        return (Located("let?" if propagate else "let", start), target, value)

    def local_body(self):
        # 関数と tx は新たな出口を持つ。if と match は外の出口を共有する。
        outer = self.converting
        self.converting = False
        body = self.body()
        self.converting = outer
        return body

    def function_body(self, clauses):
        if clauses:
            self.take("\n")
        else:
            self.eat("\n")
        braced = not self.eat("≔")
        if braced:
            self.take("{")
        outer = self.allow_local
        self.allow_local = True
        body = self.local_body()
        self.allow_local = outer
        if braced:
            self.take("}")
        return body

    def local_group(self):
        functions = []
        while self.eat("fn"):
            name = self.name()
            params = self.parameters()
            returns = self.returns()
            clauses = self.contracts()
            functions.append((name, params, returns, clauses, self.function_body(clauses)))
            self.take("\n")
        return ("functions", *functions)

    def body(self):
        bindings = []
        while self.at() in ("let", "fn"):
            if self.eat("let"):
                bindings.append(self.binding())
                self.take("\n")
            elif self.allow_local:
                bindings.append(self.local_group())
            else:
                self.error("local function in an implementation body")
        if self.converting and self.at() in ("ret", "fail"):
            self.error("no explicit exit in a failure conversion")
        tag = self.take() if self.at() in ("ret", "fail") else "tail"
        value = "none" if self.eat("none") else self.expr()
        return ("body", *bindings, (tag, value))


def parse(source, *, body=False):
    reader = Reader(source.encode())
    reader.allow_local = body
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
    reject("assert n > 0\nn", body=True)
    reject("p ↦ assert n < w.hp[p]\nn")
    reject("tx db as s { assert ok()\nx }")
    reject("if ok() then assert ready()\nx else y")
    reject("match x { A ↦ assert ok()\nx }")
    examples = (ROOT / "03-higher-order.md").read_text(encoding="utf-8")
    damage, = (code for code in re.findall(r"^```wheel\n(.*?)\n```", examples, re.M | re.S)
               if code.startswith("damage(w, targets, p ↦\n"))
    bound = ("subset", "x", "ℕ", ("<", "x", ("index", (".", "w", "hp"), "p")))
    binding = ("let", (":", "n", bound), ("call", "candidate", "p"))
    assert parse(damage) == ("call", "damage", "w", "targets",
                             ("lambda", "p", ("body", binding, ("tail", "n"))))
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
    assert parse("match x { pair ↦ pair }")[2][1] == "pair"
    assert parse("match x { (building.Open, Locked(k)) ↦ k }")[2][1] == (
        "tuple", (".", "building", "Open"), ("case", "Locked", "k"))
    assert body("let building.Locked(k) ≔ x?\nk")[1][1] == ("case", (".", "building", "Locked"), "k")
    assert body("let Upper: T ≔ x\nUpper")[1][1] == (":", "Upper", "T")
    for source, at in (("match x { building.open ↦ 0 }", "open"),
                       ("match x { building. ↦ 0 }", "building"),
                       ("let v≔ facts.Valued ≔ x\nv", "≔")):
        try:
            body(source)
        except Invalid as error:
            assert error.offset == source.encode().index(at.encode()), (source, error)
        else:
            raise AssertionError(source)
    assert parse("match C { v ≔ x } { A ↦ a }")[1][0] == "record"
    assert parse("{ x ↦ x }")[0] == "map" and parse("{ (x ↦ x) }")[0] == "set"
    assert parse("tx db as s { s!read(k) or s!fallback(k) }")[0] == "transaction"
    assert parse("tx a as s { s!read(k) } or tx b as s { s!read(k) }")[0] == "or"
    assert parse("∀x ∈ s. p(x) ⇒ q") != parse("(∀x ∈ s. p(x)) ⇒ q")
    assert parse("max(0, w.hp[p] − ∑(b ∈ hits | target[b] = p) power[b])")[3][2][1][-1][0] == "="
    for expr in ("match x { locked(k) ↦ k }", "match x { Changed(locked(k)) ↦ k }",
                 "match x { building.open ↦ true }", "f() fail { err.bad(_) ↦ Bad }",
                 "f\n(a)", "f\n[i]", "a\n− b", "x = ¬p", "a +", "if p then a",
                 "∀x ∈ r.items.x.ok", "x ↦", "f(g()?)", "x?", "f() fail { E ↦ ret Ok }",
                 "if let x: T ≔ f()? then x else 0", "f() fail { E ↦ fail F }",
                 "f() fail { E ↦ if p then ret Ok else Bad }",
                 "f() fail { E ↦ match x { A ↦ fail Bad } }",
                 "f() fail { E ↦ if p then let a: T ≔ g()?\na else B }",
                 "f() fail { E ↦ g() fail { C ↦ D } }",
                 "record(x)", "use(x)", "none = x", "[none]", "{a, b ↦ c}", "(x,)",
                 "match x { A ↦ a B ↦ b }", "tx db as s { let x: T ≔ 1 }", "tx db as s { }", "tx { 0 }", "f(_)"):
        reject(expr)
    for source in ("let v ≔ x\nv", "let locked(k) ≔ x\nk", "let building.open ≔ x\nx",
                   "let x: T ≔ f()", "let x: T ≔ f()? or g()\nx", "let x: T ≔ f()??\nx",
                   "let x: T ≔ f()\n?\nx", "let x: T ≔ a x", "g()\nf()", "ret\nx",
                   "fail\nErr(e)", "ret x\ny", "let x: T ≔ none\nx", "ret _", "assert x", "let a: Seq[] ≔ xs\na"):
        reject(source, body=True)
    print("boundaries: newlines, tails, branches, binding, propagation and conversion OK")


if __name__ == "__main__":
    cli = argparse.ArgumentParser(description=__doc__)
    group = cli.add_mutually_exclusive_group()
    group.add_argument("--expr", help="式の構文木を表示する")
    group.add_argument("--body", help="束縛と出口の構文木を表示する")
    args = cli.parse_args()
    if args.expr is None and args.body is None:
        check_precedence()
        check_boundaries()
    else:
        try:
            print(show(parse(args.expr if args.body is None else args.body, body=args.body is not None)))
        except Invalid as error:
            cli.exit(1, f"{error}\n")
