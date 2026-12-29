"""提案の行分割を読み、任意の既処理部分に対する一段の等式を検査する。"""
from itertools import product
from pathlib import Path
import re
import sys

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent))

from check_declarations import FileReader
from check_transactions import Store, fail, normal
from evaluation import Evaluation, receive


class FoldReader(FileReader):
    # 既存の構文解析器に、この例で使う提案の式だけを足す。
    def expr(self, *, element=False):
        if not self.eat("fold"):
            return super().expr(element=element)

        def state():
            name = self.name()
            self.take(":")
            typ = self.annotation()
            self.take("≔")
            return name, typ, self.expr()

        self.take("(")
        bindings = self.series(state)
        self.take(")")
        self.take("(")
        index = self.name()
        self.take("∈")
        domain = self.expr()
        self.take(")")
        self.take("{")
        body = self.body()
        self.take("}")
        return "fold", tuple(bindings), index, domain, body


LF = "\n"
# 長さを決めない完成済みの行の列、改行なしの文字列、改行以外の一文字。
ROWS, TEXT, CHAR = object(), object(), object()
IS_LF = ("=", ("index", "src", "i"), ("index", '"\\n"', "0"))
EMPTY = ("=", "last", '""')


def value(expr, env):
    """文字列は文字の組、行の列は文字列の組。分岐は証明対象の二つの条件に限る。"""
    match expr:
        case '""':
            return ()
        case ("index", '"\\n"', "0"):
            return LF
        case ("index", "src", "i"):
            return env["char"]
        case str(name):
            return env[name]
        case ("body", ("tail", term)):
            return value(term, env)
        case ("seq" | "tuple", *items):
            return tuple(value(item, env) for item in items)
        case ("++", left, right):
            return value(left, env) + value(right, env)
        case ("if", ("=", a, b) as test, yes, no) if test in (IS_LF, EMPTY):
            return value(yes if value(a, env) == value(b, env) else no, env)
    raise ValueError(expr)


def read(source):
    decl, = FoldReader(source.encode()).unit(".wh").declarations
    _, binding, (exit_kind, finish) = decl.body
    assert exit_kind == "tail"
    kind, pattern, loop = binding
    assert kind == "let" and pattern == ("tuple", (":", "last", "Text"), (":", "done", ("apply", "Seq", "Text")))
    op, states, index, domain, body = loop
    assert (op, index, domain) == ("fold", "i", ("call", "indices", "src"))
    assert [(n, t) for n, t, _ in states] == [("line", "Text"), ("out", ("apply", "Seq", "Text"))]
    assert body[1][0] == "tail" and body[1][1][:2] == ("if", IS_LF)
    assert finish[:2] == ("if", EMPTY)
    initial = tuple(value(expr, {}) for _, _, expr in states)

    def step(state, ch):
        line, out = state
        return value(body, {"line": line, "out": out, "char": ch})

    def result(state):
        last, done = state
        return value(finish, {"last": last, "done": done})

    return initial, step, result


def render(state):
    line, out = state
    prefix = ()
    for row in out:
        if row is ROWS:
            prefix += (ROWS,)
        else:
            if LF in row:
                raise ValueError("embedded LF")
            prefix += row + (LF,)
    if LF in line:
        raise ValueError("embedded LF")
    return prefix + line


def prove(initial, step, result):
    # 自由な連結式を平坦化する。ROWS は行数が未知でも同じ列なら両辺から除ける。
    if initial != ((), ()):
        return "initial"
    for previous in ((), (TEXT,)):
        state = (previous, (ROWS,))
        for ch in (LF, CHAR):
            after = step(state, ch)
            line, out = after
            if len(out) != 1 + (ch == LF) or out.count(ROWS) != 1:
                return "count"
            if render(after) != render(state) + (ch,):
                return "content"
            if (line == ()) != (ch == LF):
                return "suffix"
    # 最後の行を足す条件で場合分け。空入力も最初の枝に含む。
    for line in ((), (TEXT,)):
        if result((line, (ROWS,))) != ((ROWS, line) if line else (ROWS,)):
            return "finish"
    return "proved"


def fold(initial, xs, step):
    state = initial
    for i in range(len(xs)):
        state = step(state, i)
    return state


def split(inputs, src):
    initial, step, result = inputs
    return ["".join(row) for row in result(fold(initial, src, lambda state, i: step(state, src[i])))]


def samples():
    for n in range(8):
        for items in product(("a", "字", LF), repeat=n):
            yield "".join(items)


def lines(source):
    inputs = read(source)
    assert prove(*inputs) == "proved"
    checked = 0
    for src in samples():
        expected = src.split(LF)
        if not expected[-1]:
            expected.pop()
        assert split(inputs, src) == expected
        checked += 1
    print(f"fold: induction OK, {checked} concrete inputs")
    for old, new, problem in [
        ('Seq[Text] ≔ []', 'Seq[Text] ≔ [""]', "initial"),
        ("out ++ [line]", "out", "count"),
        ("out ++ [line]", 'out ++ [""]', "content"),
        ("out ++ [line]", "[line] ++ out", "content"),
        ("line ++ [src[i]]", "[src[i]] ++ line", "content"),
        ("else done ++ [last]", "else done", "finish"),
    ]:
        assert source.count(old) == 1
        changed = read(source.replace(old, new))
        assert prove(*changed) == problem
        src = next(s for s in samples() if split(changed, s) != split(inputs, s))
        print(f"{problem}: {src!r} -> {split(changed, src)!r}, expected {split(inputs, src)!r}")


def exits():
    # 既存の式評価器に解決済みの本体を渡す。fold は Propagate を捕まえない。
    # let n: ℕ ≔ read(i)? の後、n=1 なら ret、n=2 なら fail、それ以外は継続。
    ref = ("value", "example", "read")
    n = ("local", 1)
    body = ("body", ("let?", (":", "n", "ℕ"), ("call", ref, ("local", 0))),
            ("tail", ("if", ("=", n, "1"), ("body", ("ret", n)),
                      ("body", ("tail", ("if", ("=", n, "2"), ("body", ("fail", n)),
                                         ("body", ("tail", n))))))))
    checked = 0
    for tx in (False, True):
        for size in range(4):
            for stream in product((normal(0), normal(1), normal(2), normal(), fail(), fail(0)), repeat=size):
                store = Store(())
                evaluator = Evaluation(store)
                trace = []

                def read_at(i):
                    trace.append(i)
                    if tx:
                        store.work += (i,)
                    return stream[i]

                evaluator.register(ref, read_at, optional=True)

                def run():
                    fold(0, stream, lambda state, i: receive(evaluator.body(body, (i,))))
                    return normal(3)

                got = store.tx(run) if tx else store.call(run, defined=None)
                expected, length = normal(3), size
                for i, end in enumerate(stream):
                    if not end.values or (tx and end.failed) or end.values[0] in (1, 2):
                        expected = fail(2) if end == normal(2) else end
                        length = i + 1
                        break
                assert got == expected and trace == list(range(length))
                assert store.publications == ([tuple(trace)] if tx and not got.failed else [])
                checked += 1
    print(f"fold: {checked} exit, prefix and transaction checks")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Run without -O.")
    text = (HERE / "control-checks.md").read_text(encoding="utf-8")
    program, = re.findall(r"^\x60{3}wheel\n(fn lines.*?)^\x60{3}$", text, re.M | re.S)
    lines(program)
    exits()
