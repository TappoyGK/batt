"""wheel1 の構文解析器をビルドし、仕様 02 と 03 の照合モデルと同じ木か誤りを返すか調べる。

    python3 -B wheel/wheel1/check_parser.py <コンパイラの実行ファイル> [<clang の引数>...]

入力は、wheel/ 以下の全 .wh ファイル、モデル自身の検査が読む全入力、それらの字句を無作為に
消す、重ねる、入れ替える、置き換える変形。木に残る字句は、綴りと位置をソースとも比べる。
"""
import amount
from amount import CORES, QUICK, many, module
from concurrent.futures import ProcessPoolExecutor
import copyreg
import contextlib
from dataclasses import replace
from fractions import Fraction
import io
import os
from pathlib import Path
import random
import re
import subprocess
import sys
import tempfile

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent / "design"))
from check_expressions import Located  # noqa: E402
import check_declarations as declarations  # noqa: E402
import check_expressions as expressions  # noqa: E402
from check_lexical import Invalid, scan  # noqa: E402

ROLES = {".spec.wh": "Header", ".wh": "Implementation", ".entry.wh": "Entry", ".platform.wh": "Platform",
         ".effect.wh": "EffectFile", ".tx.wh": "TxFile"}
HEADS = {"Fn": "fn", "ImplFn": "impl fn", "Proof": "proof", "ImplProof": "impl proof", "EntryFn": "entry fn",
         "OperationFn": "operation"}
WORD = re.compile(r'\s*("(?:[^"\\]|\\.)*"|[^\W\d]\w*|\d+(?:\.\d+)?|[()\[\]{},≔÷↦])')
ESCAPES = {"n": "\n", "r": "\r", "t": "\t", "0": "\0"}
CHANGES = many(4000)


# 生成したプログラムが表示する値

class Shown:
    def __init__(self, text):
        self.words = WORD.findall(text)
        self.i = 0

    def take(self):
        self.i += 1
        return self.words[self.i - 1]

    def items(self, close, read):
        found = []
        while self.words[self.i] != close:
            found.append(read())
            if self.words[self.i] == ",":
                self.i += 1
        self.i += 1
        return found

    def field(self):
        name = self.take()
        assert self.take() == "≔"
        return name, self.value()

    # 集合の要素か、写像のキーと値の組
    def member(self):
        x = self.value()
        if self.words[self.i] != "↦":
            return x
        self.i += 1
        return x, self.value()

    def value(self):
        word = self.take()
        if word == "[":
            return self.items("]", self.value)
        if word == "{":
            return self.items("}", self.member)
        if word[0] == '"':
            return re.sub(r"\\(.)", lambda m: ESCAPES.get(m[1], m[1]), word[1:-1])
        if "." in word and word[0].isdigit():
            return Fraction(word)
        if word.isdigit():
            if self.words[self.i:self.i + 1] == ["÷"]:
                self.i += 2
                return Fraction(int(word), int(self.words[self.i - 1]))
            return int(word)
        if word in ("true", "false"):
            return word == "true"
        following = self.words[self.i] if self.i < len(self.words) else ""
        if following == "{":
            self.i += 1
            return dict(self.items("}", self.field))
        if following == "(":
            self.i += 1
            return (word, *self.items(")", self.value))
        return (word,)


# wheel1 の木からモデルの木へ

# 位置の付いた綴りを、働き手から受け取れるようにする。
copyreg.pickle(Located, lambda x: (Located, (str(x), x.byte)))

def spelling(token):
    return token["spelling"]


def many(nodes):
    return tuple(map(tree, nodes))


def step(node):
    match node:
        case ("Assert", x):
            return ("assert", tree(x))
        case ("Take", x):
            return tree(x)
        case ("Show", name, x):
            return ("show", spelling(name), tree(x))
        case ("If", _, c, yes, no):
            return ("if", tree(c), step(yes), step(no))
        case ("Match", _, x, arms):
            return ("match", tree(x), *(("↦", tree(p), step(y)) for _, p, y in arms))
        case ("Call", f, args):
            return ("proof", tree(f), *many(args))
        case ("Let", *_):
            return tree(node)
    raise AssertionError(node)


def signature(node):
    _, generics, effects, values, gives = node
    before = (("effects", *many(effects)),) if effects else ()
    returns = ()
    if gives:
        (_, x, optional, limit), = gives
        returns = ("returns", ("or", tree(x), "none") if optional else tree(x), tree(limit))
    return many(generics), ("parameters", *before, *many(values)), returns


def clauses(nodes):
    return tuple((spelling(word), tree(x)) for _, word, x in nodes)


def tree(node):
    match node:
        case ("Leaf", t):
            return spelling(t)
        case ("Select", x, t):
            return (".", tree(x), spelling(t))
        case ("Operation", x, t):
            return ("!", tree(x), spelling(t))
        case ("Index", x, i):
            return ("index", tree(x), tree(i))
        case ("Call", f, args):
            return ("call", tree(f), *many(args))
        case ("EffectCall", f, effects, args):
            return ("call!", tree(f), *((("effects", *many(effects)),) if effects else ()), *many(args))
        case ("Convert", x, arms):
            return ("convert", tree(x), *many(arms))
        case ("By", x, y):
            return ("by", tree(x), tree(y))
        case ("With", x, fields):
            return ("with", tree(x), *many(fields))
        case ("Returned", x):
            return ("↓", tree(x))
        case ("Unary", t, x):
            return (spelling(t), tree(x))
        case ("Binary", t, x, y):
            return (spelling(t), tree(x), tree(y))
        case ("Aggregate", t, name, domain, condition, term):
            return (spelling(t), ("in", spelling(name), tree(domain), *many(condition)), tree(term))
        case ("Quantified", t, names, among, domain, condition):
            return (spelling(t), (spelling(among), *many(names), tree(domain)), tree(condition))
        case ("Lambda", names, b):
            return ("lambda", *many(names), tree(b))
        case ("If", _, c, yes, no):
            return ("if", tree(c), tree(yes), tree(no))
        case ("Match", _, x, arms):
            return ("match", tree(x), *many(arms))
        case ("Arm" | "Pair", x, y):
            return ("↦", tree(x), tree(y))
        case ("Transaction", _, x, y, b):
            return ("transaction", tree(x), tree(y), tree(b))
        case ("Active", x):
            return ("active", tree(x))
        case ("Created" | "Fresh", x):
            return (node[0].lower(), tree(x))
        case ("Tuple" | "Set" | "Map", xs):
            return (node[0].lower(), *many(xs))
        case ("List", _, xs):
            return ("seq", *many(xs))
        case ("Chosen", x, condition):
            return (*tree(x), ("|", tree(condition)))
        case ("Record", x, fields):
            return ("record", tree(x), *many(fields))
        case ("Field", x, y):
            return ("≔", tree(x), tree(y))
        case ("Body", lets, (_, _, (way,), x)):
            return ("body", *many(lets), (way.lower(), tree(x)))
        case ("Inner", xs):
            return ("functions", *map(inner, xs))
        case ("Let", _, x, y, passes):
            return ("let?" if passes else "let", tree(x), tree(y))
        case ("Case", x, xs):
            return ("case", tree(x), *many(xs))
        case ("Typed", x, y):
            return (":", tree(x), tree(y))
        case ("Apply", x, xs):
            return ("apply", tree(x), *many(xs))
        case ("Subset", name, base, condition):
            return ("subset", spelling(name), tree(base), tree(condition))
        case ("FunctionType", s, cs):
            return ("fn", *signature(s)[1:], clauses(cs))
        case ("Limit", xs):
            return ("limit", *many(xs))
        case ("LimitName", t):
            return ("variable", spelling(t))
        case ("Together", xs):
            return ("tx", *many(xs))
        case ("Variants", xs):
            return ("variants", *(tree(x) if x[0] == "Case" else ("case", tree(x)) for x in xs))
    raise AssertionError(node)


def inner(node):
    """本体の中で宣言した関数。名前、仮引数、戻り値、契約、本体の順に並べる。"""
    _, name, (_, values, returned), contract, body = declaration(node)
    return (name, values, returned, contract, body)


def declaration(node):
    match node:
        case ("Entity", name):
            return ("entity", spelling(name), (), (), ())
        case ("RecordType", name, generics, members):
            return ("record", spelling(name), (many(generics), many(members)), (), ())
        case ("DataType", name, generics, x):
            return ("type", spelling(name), (many(generics), tree(x)), (), ())
        case ("Lasting", name, states):
            return ("tx", spelling(name), many(states), (), ())
        case ("Effect", name, states):
            return ("effect", spelling(name), many(states), (), ())
        case ("Routine", (head,), name, s, cs, bodies):
            shown = tree(name)
            if shown in ("+", "−"):
                shown = f"({shown})"
            elif shown[0] == "!":
                shown = shown[1] + "!" + shown[2]
            body = ()
            for b in bodies:
                body = ("steps", *map(step, b[1])) if b[0] == "Steps" else tree(b)
            return (HEADS[head], shown, signature(s), clauses(cs), body)
    raise AssertionError(node)


def tokens_in(value):
    if isinstance(value, dict):
        if "spelling" in value:
            yield value
        else:
            for x in value.values():
                yield from tokens_in(x)
    elif isinstance(value, (tuple, list)):
        for x in value:
            yield from tokens_in(x)


def got(text, raw):
    assert text.startswith("ret "), text
    value = Shown(text[4:]).value()
    if value[0] == "Unreadable":
        return ("error", value[2]["byte"])
    if value[0] == "Unexpected":
        return ("error", value[2]["start"]["byte"])
    unit = value[1]
    lines = raw.decode()
    for t in tokens_in(unit):
        at, before = t["start"], raw[:t["start"]["byte"]].decode()
        assert raw[at["byte"]:t["end"]].decode() == t["spelling"], t
        assert (at["line"], at["column"]) == (before.count("\n") + 1, len(before) - before.rfind("\n")), (t, lines[:80])
    return ("file", "".join(map(spelling, unit["platform"])),
            tuple((spelling(x["module"]), spelling(x["alias"])) for x in unit["imports"]),
            many(unit["shared"]), tuple(map(declaration, unit["declarations"])))


# 誤りの位置は仕様にない。モデルは予約語の位置を構文より先に調べ、次の三つは並びや式を読み終えた位置で報告する。
LATE = ("uniform collection", "sequence of calls", "at most one trace")


def same_error(role, raw, at):
    """モデルの二つの違いを除いて、同じ位置の誤りか。"""
    check = expressions.check_positions

    def dots_only(tokens):
        # 予約語と _ を名前とみなすと、点の接続だけが残る。
        check([replace(t, kind="name") if t.kind in ("keyword", "discard") else t for t in tokens])

    expressions.check_positions = dots_only
    try:
        declarations.FileReader(raw).unit(role)
    except Invalid as error:
        return error.offset == at or any(word in error.reason for word in LATE)
    finally:
        expressions.check_positions = check
    return False


def expected(role, raw):
    try:
        unit = declarations.FileReader(raw).unit(role)
    except Invalid as error:
        return ("error", error.offset)
    return ("file", unit.platform, unit.imports, unit.shared,
            tuple((d.kind, d.name, d.signature, d.contracts, d.body) for d in unit.declarations))


# 入力

def collected():
    """モデル自身の検査が読む入力。式と本体は関数の本体に置く。"""
    found = []
    parse_file, parse = declarations.parse_file, expressions.parse

    def file(path, raw=None):
        found.append((declarations.role_of(path), path.read_bytes() if raw is None else raw))
        return parse_file(path, raw)

    def phrase(source, *, body=False):
        found.append((".wh", b"fn f(): T \xe2\x89\x94 " + source.encode()))
        return parse(source, body=body)

    declarations.parse_file, expressions.parse = file, phrase
    try:
        with contextlib.redirect_stdout(io.StringIO()):
            for module in (declarations, expressions):
                for name, check in list(vars(module).items()):
                    if name.startswith("check_") and name != "check_positions" and callable(check):
                        check()
    finally:
        declarations.parse_file, expressions.parse = parse_file, parse
    return found


def changed(sources):
    """宣言一つほどの長さの部分を変える。"""
    choose = random.Random(1)
    pieces = []
    for role, raw in sources:
        try:
            tokens = scan(raw)
            declarations.FileReader(raw).unit(role)
        except Invalid:
            continue
        starts = [t.start for t in tokens if t.column == 1 and t.kind == "keyword"] + [len(raw)]
        pieces += [(role, raw[a:b]) for a, b in zip(starts, starts[1:]) if b - a < 3000]
    pieces = sorted(set(pieces))
    words = sorted({t.spelling for _, raw in pieces for t in scan(raw) if t.kind not in ("name", "text", "NL", "EOF")}
                   | {"x", "\n", "_", "1", "0.5", '"a"'})
    for _ in range(CHANGES):
        role, raw = choose.choice(pieces)
        tokens = [raw[t.start:t.end] for t in scan(raw) if t.kind != "EOF"]
        gaps, at = [], 0
        for t in scan(raw):
            gaps.append(raw[at:t.start])
            at = t.end
        for _ in range(choose.choice((1, 1, 2))):
            i, j = choose.randrange(len(tokens)), choose.randrange(len(tokens))
            way = choose.randrange(5)
            if way == 0:
                tokens[i] = b""
            elif way == 1:
                tokens[i] = tokens[i] + b" " + tokens[i]
            elif way == 2:
                tokens[i], tokens[j] = tokens[j], tokens[i]
            elif way == 3:
                tokens[i] = choose.choice(words).encode()
            else:
                tokens[i] = tokens[i] + b" " + choose.choice(words).encode()
        text = b"".join(g + t for g, t in zip(gaps, tokens + [b""]))
        yield role, (b"on viewer\n" if role == ".entry.wh" and not text.startswith(b"on ") else b"") + text


def compare(item):
    program, folder, index, role, raw = item
    sys.setrecursionlimit(20000)
    path = Path(folder, f"{index}.wh")
    path.write_bytes(raw)
    done = amount.run([program, "parser.parse", ROLES[role], f"@{path}"], stdout=subprocess.PIPE)
    return got(done.stdout.decode(), raw), expected(role, raw)


def main():
    if len(sys.argv) < 2:
        sys.exit(__doc__)
    sys.setrecursionlimit(20000)
    sources = [(declarations.role_of(p), p.read_bytes()) for p in sorted(HERE.parent.rglob("*.wh"))
               if p.is_file() and not (QUICK and HERE in p.parents)]  # 短い版では、自分のソースは自己ビルドで読む。
    sources += collected()
    sources = [x for x in dict.fromkeys(sources) if x[0] in ROLES]
    inputs = list(dict.fromkeys(sources + list(changed(sources))))
    with tempfile.TemporaryDirectory(prefix="wheel1-") as folder:
        program = module(sys.argv[1], sys.argv[2:])

        with ProcessPoolExecutor(CORES) as pool:
            results = list(pool.map(compare, [(program, folder, i, *x) for i, x in enumerate(inputs)], chunksize=8))
    different = [(i, a, b) for i, (a, b) in zip(inputs, results) if a != b]
    moved = [x for x in different if x[1][0] == x[2][0] == "error" and same_error(*x[0], x[1][1])]
    different = [x for x in different if x not in moved]
    for (role, raw), a, b in different[:5]:
        print(f"--- {role}\n{raw.decode(errors='replace')[:600]}\nwheel1: {str(a)[:600]}\nmodel:  {str(b)[:600]}")
    if different:
        sys.exit(f"{len(different)} of {len(inputs)} inputs differ")
    accepted = sum(a[0] == "file" for a, _ in results)
    print(f"wheel1 parser: {len(inputs)} inputs matched, {accepted} without an error, "
          f"{len(moved)} errors at another place that the model chooses")


if __name__ == "__main__":
    main()
