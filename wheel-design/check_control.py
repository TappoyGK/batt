"""wheel 草案 05 の字句と式。小さな ASCII 文法を二通りの方法で読み比べる。"""

from dataclasses import dataclass
from itertools import product
import re
import string


@dataclass(frozen=True)
class Next:
    state: object


@dataclass(frozen=True)
class Done:
    result: object


@dataclass(frozen=True)
class Error:
    pos: int
    expected: str


def drive(state, step):
    while True:
        action = step(state)
        if isinstance(action, Done):
            return action.result
        assert isinstance(action, Next)
        state = action.state


# 文字列の末尾は len(src)。トークンの末尾は位置情報を持つ EOF。
def span(src, i, pred):
    j = i
    while j < len(src) and pred(src[j]):
        j += 1
    return src[i:j], j


LETTERS = string.ascii_letters + "_"
DIGITS = string.digits
SPACE = " \t"
SYMBOLS = "+-*()"


def lex(src, *, symbols=SYMBOLS):
    # 追加だけを行うローカルの出力バッファで、草案の列の連結を実現する。
    tokens = []

    def step(i):
        if i == len(src):
            tokens.append(("EOF", "", i))
            return Done(tokens)
        ch = src[i]
        if ch in SPACE:
            return Next(span(src, i, lambda c: c in SPACE)[1])
        if ch in LETTERS:
            word, j = span(src, i, lambda c: c in LETTERS or c in DIGITS)
            kind = "Name"
        elif ch in DIGITS:
            word, j = span(src, i, lambda c: c in DIGITS)
            kind = "Num"
        elif ch in symbols:
            kind, word, j = ch, ch, i + 1
        else:
            return Done(Error(i, "character"))
        assert j > i
        tokens.append((kind, word, i))
        return Next(j)

    return drive(0, step)


def parse(tokens):
    def atom(i):
        kind, text, pos = tokens[i]
        if kind in ("Name", "Num"):
            return (kind, text), i + 1
        if kind == "(":
            inside = expr(i + 1)
            if isinstance(inside, Error):
                return inside
            tree, j = inside
            if tokens[j][0] != ")":
                return Error(tokens[j][2], ")")
            return tree, j + 1
        return Error(pos, "operand")

    def chain(i, item, ops):
        first = item(i)
        if isinstance(first, Error):
            return first

        def step(pair):
            left, j = pair
            op = tokens[j][0]
            if op not in ops:
                return Done(pair)
            parsed = item(j + 1)
            if isinstance(parsed, Error):
                return Done(parsed)
            right, k = parsed
            assert k > j + 1
            return Next(((op, left, right), k))

        return drive(first, step)

    def term(i):
        return chain(i, atom, {"*"})

    def expr(i):
        return chain(i, term, {"+", "-"})

    result = expr(0)
    if isinstance(result, Error):
        return result
    node, pos = result
    return node if tokens[pos][0] == "EOF" else Error(tokens[pos][2], "EOF")


# 比較対象。正規表現の字句解析と演算子スタックによる構文解析を使う。
TOKEN = re.compile(r"(?P<Name>[A-Za-z_][A-Za-z_0-9]*)|(?P<Num>[0-9]+)|(?P<Space>[ \t]+)|(?P<Op>[-+*()])")


def lex_reference(src):
    i, out = 0, []
    while i < len(src):
        m = TOKEN.match(src, i)
        if m is None:
            return Error(i, "character")
        if m.lastgroup != "Space":
            kind = m[0] if m.lastgroup == "Op" else m.lastgroup
            out.append((kind, m[0], i))
        i = m.end()
    return out + [("EOF", "", i)]


def parse_reference(tokens):
    precedence = {"+": 1, "-": 1, "*": 2}
    ops, values = [], []
    need_value = True
    depth = 0

    def reduce_once():
        right = values.pop()
        left = values.pop()
        values.append((ops.pop(), left, right))

    for kind, text, pos in tokens:
        if need_value:
            if kind == "(":
                ops.append(kind)
                depth += 1
            elif kind in ("Num", "Name"):
                values.append((kind, text))
                need_value = False
            else:
                return Error(pos, "operand")
        elif kind in precedence:
            while ops and ops[-1] != "(" and precedence[ops[-1]] >= precedence[kind]:
                reduce_once()
            ops.append(kind)
            need_value = True
        elif depth and kind == ")":
            while ops[-1] != "(":
                reduce_once()
            ops.pop()
            depth -= 1
        elif not depth and kind == "EOF":
            while ops:
                reduce_once()
            assert len(values) == 1
            return values[0]
        else:
            return Error(pos, ")" if depth else "EOF")
    raise AssertionError("missing EOF token")


def compare(src):
    tokens = lex(src)
    reference = lex_reference(src)
    assert tokens == reference, (src, tokens, reference)
    if isinstance(tokens, Error):
        return tokens
    result = parse(tokens)
    expected = parse_reference(reference)
    assert result == expected, (src, result, expected)
    return result


def check_short_inputs():
    alphabet = "a1+-*() @"
    counts = {"ok": 0, "character": 0, "operand": 0, ")": 0, "EOF": 0}
    for size in range(6):
        for letters in product(alphabet, repeat=size):
            out = compare("".join(letters))
            counts[out.expected if isinstance(out, Error) else "ok"] += 1
    assert sum(counts.values()) == 66430
    print("short inputs:", sum(counts.values()), counts)


def check_examples():
    one, two, three, eight = (("Num", str(n)) for n in (1, 2, 3, 8))
    cases = {
        "x12+34": ("+", ("Name", "x12"), ("Num", "34")),
        "8-3-1": ("-", ("-", eight, three), one),
        "1+2*3": ("+", one, ("*", two, three)),
        "(1+2)*3": ("*", ("+", one, two), three),
        "\t_A0 + ( 2 ) ": ("+", ("Name", "_A0"), two),
        "1+": Error(2, "operand"),
        "1+  ": Error(4, "operand"),
        "1+*2": Error(2, "operand"),
        "(1+2": Error(4, ")"),
        "1 2": Error(2, "EOF"),
        "1)": Error(1, "EOF"),
        "()": Error(1, "operand"),
        "1+)?": Error(3, "character"),
    }
    for src, expected in cases.items():
        assert compare(src) == expected, src
    assert span("+34", 0, str.isalnum) == ("", 0)
    assert span("x12+34", 0, str.isalnum) == ("x12", 3)
    print("explicit expressions:", len(cases), "prefix boundaries OK")


def check_control():
    # 最初の負数で読み取りを打ち切り、それ以前の正数だけを足す。
    cases = 0
    for size in range(7):
        for xs in product((-1, 0, 1, 2), repeat=size):
            reads = []

            def step(state):
                i, total = state
                if i == len(xs):
                    return Done((i, total))
                reads.append(i)
                x = xs[i]
                if x < 0:
                    return Done((i, total))
                if x == 0:
                    return Next((i + 1, total))
                return Next((i + 1, total + x))

            stop = xs.index(-1) if -1 in xs else size
            ys, rest = span(xs, 0, lambda x: x >= 0)
            assert drive((0, 0), step) == (len(ys), sum(ys)) == (stop, sum(xs[:stop]))
            assert rest == stop
            assert reads == list(range(min(size, stop + 1)))
            cases += 1
    assert cases == 5461
    print("early exit and ordered reads:", cases, "sequences")


def check_long_chain():
    # 結果の照合自体も左の枝を一段ずつたどる。
    n = 20000
    result = parse(lex("a" + "-1" * n))
    for _ in range(n):
        op, result, right = result
        assert op == "-" and right == ("Num", "1")
    assert result == ("Name", "a")
    print("left-associated subtractions:", n)


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Run without -O so that assertions are checked.")
    check_short_inputs()
    check_examples()
    check_control()
    check_long_chain()
