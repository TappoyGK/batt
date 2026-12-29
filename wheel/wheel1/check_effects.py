"""外部の操作を、独立に計算した順序、回数、実体、値、出口と比べる。

    python3 -B wheel/wheel1/check_effects.py <wheel1 の実行ファイル>

- 設計側の四例: 生成したヘッダーとプログラムを、設計側の check.py に渡して照合する。
- 無作為な入口: 二つの実体と五つの操作を使う本体を作り、操作の列と出口を、このファイルの Run で計算した答えと比べる。
  操作の答えは乱数から決め、C の提供者と Run が同じ規則で作る。
- 手で決めた例: 位置による受理と拒否、有理数と刻みの受け渡し、ヘッダー、実体の入れ替わる繰り返し、契約違反と提供者の違反での停止、
  入れ子の呼び出し、複数のスレッド、メモリ。

どれも最適化の有無と、Clang の設定を変えて試す。環境変数 SEED で無作為な入口を変える。
"""
from amount import discarding, many, ways
from collections import Counter
from concurrent.futures import ThreadPoolExecutor
import os
from pathlib import Path
import random
import subprocess
import sys
import tempfile

HERE = Path(__file__).resolve().parent
DESIGN = HERE.parent / "design" / "proposals" / "effects"
CC = ["clang", "-std=c23", "-Wall", "-Wextra", "-Werror"]
SAFE = ["-O1", "-g", "-fsanitize=address,undefined", "-fno-sanitize-recover=all"]
WAYS = ways([([], ["-O2"]), (["--direct"], ["-O0"]), ([], SAFE)])
PACKAGES, ENTRIES, SCRIPTS = max(2, many(6)), 40, 12

IO = """effect Io
type Reply ≔ Done | Bad(Text) | Many(Seq[Text])
fn Io!get(p: Text): Text or none
    may fail
fn Io!put(p: Text, q: Text): Reply
    may fail
fn Io!copy(to: Io; p: Text): Text
    may fail
fn Io!list(ps: Seq[Text]): Seq[Text]
    may fail
fn Io!find(ps: Seq[Text]): Reply or none
    may fail
"""
OPS = ("get", "put", "copy", "list", "find")
ALL = ", ".join(f"{x}!{op}" for x in "ab" for op in OPS)
WORDS = ["", "x", "é", "輪\0", "🌐", "y\n\"\\"]


def write(folder, files):
    folder.mkdir(parents=True, exist_ok=True)
    for name, text in files.items():
        (folder / name).write_text(text)
    return folder


def asked(*args):
    done = subprocess.run([str(a) for a in args], capture_output=True, text=True)
    return done.returncode, done.stdout, done.stderr


def need(ok, *what):
    if not ok:
        raise SystemExit("\n".join(map(str, what)))


def compiled(wheel, folder, platform, out, options, flags):
    """ヘッダー、プログラム、アロケーター、C のプラットフォームから実行ファイルを作る。"""
    out.mkdir(parents=True)
    (out / "include").mkdir()
    for file in [*folder.glob("*.effect.wh"), *folder.glob("*.platform.wh")]:
        code, text, error = asked(wheel, "header", file.name, folder)
        need(code == 0, f"no header of {file}", error)
        (out / "include" / file.with_suffix(".h").name).write_text(text)
    code, text, error = asked(wheel, "app", *options, folder)
    need(code == 0, f"no program of {folder}", error)
    (out / "app.c").write_text(text)
    (out / "platform.c").write_text(platform)
    done = asked(*CC, *flags, "-I", out / "include", "-I", HERE / "include", "-o", out / "app",
                 out / "app.c", out / "platform.c", HERE / "allocator.c")
    need(done[0] == 0, f"{out}: clang", done[2])
    return out / "app"


# 乱数の列。C の提供者と同じ。

class Draws:
    def __init__(self, seed):
        self.state = seed

    def draw(self, n):
        self.state = (self.state * 1103515245 + 12345) % 2**31
        return self.state // 65536 % n

    def text(self, given):
        k = self.draw(len(WORDS) + 1)
        return given if k == len(WORDS) else WORDS[k]


PROVIDER = r"""
#include "host.platform.h"
#include "platform.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct Wheel_io_Io { char name; };
static unsigned state;
static unsigned draw(unsigned n) { return (state = (unsigned)((state * 1103515245ull + 12345) % 2147483648u)) / 65536 % n; }
static const struct { size_t bytes; const char *data; } words[] = { WORDS };
enum { COUNT = sizeof words / sizeof *words };
static void show(Wheel_Text t) {
    printf("'");
    for (size_t i = 0; i < t.bytes; i++) printf("%02x", t.data[i]);
}
[[maybe_unused]] static void showAll(Wheel_Texts ts) {
    printf("[");
    for (size_t i = 0; i < ts.len; i++) show(ts.items[i]);
    printf("]");
}
static Wheel_Text text(Wheel_Allocator *a, Wheel_Text given) {
    unsigned k = draw(COUNT + 1);
    return Wheel_Allocator__copyText(a, k == COUNT ? given : (Wheel_Text){ words[k].bytes, (const unsigned char *)words[k].data });
}
static Wheel_Texts texts(Wheel_Allocator *a, Wheel_Text given) {
    size_t n = draw(3);
    Wheel_Text *items = Wheel_Allocator__alloc(a, n, sizeof *items);
    for (size_t i = 0; i < n; i++) items[i] = text(a, given);
    return (Wheel_Texts){ n, items };
}
static Wheel_io_Reply reply(Wheel_Allocator *a, Wheel_Text given) {
    switch (draw(3)) {
        case 0: return (Wheel_io_Reply){ .tag = Wheel_io_Reply__Case_Done };
        case 1: return (Wheel_io_Reply){ .tag = Wheel_io_Reply__Case_Bad, .as_Bad = text(a, given) };
        default: return (Wheel_io_Reply){ .tag = Wheel_io_Reply__Case_Many, .as_Many = texts(a, given) };
    }
}
[[maybe_unused]] static void showReply(Wheel_io_Reply r) {
    if (r.tag == Wheel_io_Reply__Case_Done) printf("Done");
    else if (r.tag == Wheel_io_Reply__Case_Bad) printf("Bad"), show(r.as_Bad);
    else printf("Many"), showAll(r.as_Many);
}
static Wheel_Text first(Wheel_Texts ts) { return ts.len > 0 ? ts.items[0] : (Wheel_Text){}; }

Wheel_Text__Exit Wheel_io_Io_get(Wheel_Allocator *allocator, Wheel_io_Io *self, Wheel_Text v0) {
    printf("%c get ", self->name), show(v0), printf("; ");
    bool failed = draw(2), defined = draw(2);
    return (Wheel_Text__Exit){ failed, defined, defined ? text(allocator, v0) : (Wheel_Text){ 9, nullptr } };
}
Wheel_io_Reply__Exit Wheel_io_Io_put(Wheel_Allocator *allocator, Wheel_io_Io *self, Wheel_Text v0, Wheel_Text v1) {
    printf("%c put ", self->name), show(v0), show(v1), printf("; ");
    bool failed = draw(2);
    return (Wheel_io_Reply__Exit){ failed, true, reply(allocator, v1) };
}
Wheel_Text__Exit Wheel_io_Io_copy(Wheel_Allocator *allocator, Wheel_io_Io *self, Wheel_io_Io *e0, Wheel_Text v0) {
    printf("%c copy %c ", self->name, e0->name), show(v0), printf("; ");
    bool failed = draw(2);
    return (Wheel_Text__Exit){ failed, true, text(allocator, v0) };
}
Wheel_Texts__Exit Wheel_io_Io_list(Wheel_Allocator *allocator, Wheel_io_Io *self, Wheel_Texts v0) {
    printf("%c list ", self->name), showAll(v0), printf("; ");
    bool failed = draw(2);
    return (Wheel_Texts__Exit){ failed, true, texts(allocator, first(v0)) };
}
Wheel_io_Reply__Exit Wheel_io_Io_find(Wheel_Allocator *allocator, Wheel_io_Io *self, Wheel_Texts v0) {
    printf("%c find ", self->name), showAll(v0), printf("; ");
    bool failed = draw(2), defined = draw(2);
    return (Wheel_io_Reply__Exit){ failed, defined, defined ? reply(allocator, first(v0)) : (Wheel_io_Reply){ .tag = 77 } };
}
"""
TYPES = {"Text": "Text", "Reply": "io.Reply", "Texts": "Seq[Text]"}
SHOWN = {"Text": "show", "Reply": "showReply", "Texts": "showAll"}
RESULT = {"get": ("Text", True), "put": ("Reply", False), "copy": ("Text", False), "list": ("Texts", False), "find": ("Reply", True)}


def provider():
    items = ", ".join("{ %d, \"%s\" }" % (len(w.encode()), "".join(f"\\x{b:02x}" for b in w.encode())) for w in WORDS)
    return PROVIDER.replace("WORDS }", items + " }")


# 無作為な本体。式は値を直接使う位置に置けるもの、Call は外部の操作か、それを呼ぶ関数。

class Maker:
    def __init__(self, rng, returns, optional, helpers):
        self.rng, self.returns, self.optional, self.helpers, self.names = rng, returns, optional, helpers, 0

    def fresh(self):
        self.names += 1
        return f"v{self.names}"

    def expr(self, ty, env, depth=2):
        rng, known = self.rng, [n for n, t in env if t == ty]
        if known and rng.random() < (0.4 if ty == "Texts" else 0.6) or depth == 0 and known:
            return ("name", rng.choice(known))
        if ty == "Text":
            if depth and rng.random() < 0.4:
                return ("join", self.expr(ty, env, depth - 1), self.expr(ty, env, depth - 1))
            return ("text", rng.choice(WORDS))
        if ty == "Texts":
            if known and depth and rng.random() < 0.5:
                return ("each", self.fresh(), rng.choice(known), rng.choice(WORDS))
            return ("list", [self.expr("Text", env, 0) for _ in range(rng.randrange(3))])
        case = rng.choice(["Done", "Bad", "Many"])
        return ("case", case, None if case == "Done" else self.expr("Text" if case == "Bad" else "Texts", env, 1))

    def test(self, env):
        return (self.rng.choice("=≠"), self.expr("Text", env, 1), self.expr("Text", env, 1))

    def call(self, env, ty=None, optional=None):
        """結果の型と、値がないことの有無を選んで呼び出す。"""
        def fits(result):
            return (ty is None or result[0] == ty) and (optional is None or result[1] == optional)
        choices = [op for op in OPS if fits(RESULT[op])] + [h for h in self.helpers if fits(h["result"])] * 2
        if not choices:
            return None
        op = self.rng.choice(choices)
        a, b = self.rng.choice("ab"), self.rng.choice("ab")
        if isinstance(op, dict):
            return ("helper", op, (a, b), [self.expr("Text", env, 1) for _ in range(2)])
        args = ["Texts"] if op in ("list", "find") else ["Text", "Text"] if op == "put" else ["Text"]
        return ("op", op, (a, b) if op == "copy" else (a,), [self.expr(t, env, 1) for t in args])

    def received(self, ty, env, depth):
        """必ず値を渡す、出口を受け取る位置の式"""
        kind = self.rng.random()
        if depth and kind < 0.2:
            return ("if", self.test(env), self.received(ty, env, depth - 1), self.received(ty, env, depth - 1))
        if depth and kind < 0.3:
            return ("match", self.call(env, "Reply", False), *self.arms(env, lambda e: self.received(ty, e, depth - 1)))
        return (self.call(env, ty, False) if kind < 0.8 else None) or self.expr(ty, env)

    def arms(self, env, inner):
        t, ts = self.fresh(), self.fresh()
        return inner(env), (t, inner([*env, (t, "Text")])), (ts, inner([*env, (ts, "Texts")]))

    def body(self, env, depth):
        rng, lets = self.rng, []
        for _ in range(rng.randrange(3)):
            kind, name = rng.random(), self.fresh()
            if kind < 0.2 and self.optional:
                ty = rng.choice(["Text", "Reply"])
                lets.append(("let?", name, ty, self.call(env, ty, True)))
            elif kind < 0.35 and self.returns == "Reply":
                ty = "Text"
                lets.append(("case?", name, self.call(env, "Reply", False)))
            else:
                ty = rng.choice(list(TYPES))
                lets.append(("let", "_" if kind > 0.8 else name, ty, self.received(ty, env, 1)))
                if kind > 0.8:
                    continue
            env = [*env, (name, ty)]
        return lets, self.end(env, depth)

    def end(self, env, depth):
        rng, kind = self.rng, self.rng.random()
        if depth and kind < 0.25:
            return ("if", self.test(env), self.body(env, depth - 1), self.body(env, depth - 1))
        if depth and kind < 0.4:
            ty, name = rng.choice(["Text", "Reply"]), self.fresh()
            return ("if let", name, ty, self.call(env, ty, True), self.body([*env, (name, ty)], depth - 1), self.body(env, depth - 1))
        if depth and kind < 0.55:
            return ("match", self.call(env, "Reply", False), *self.arms(env, lambda e: self.body(e, depth - 1)))
        if kind < 0.75:
            call = self.call(env, self.returns, None if self.optional else False)
            return ("tail", call or self.expr(self.returns, env))
        if self.optional and kind < 0.83:
            return (rng.choice(["ret", "fail"]), None)
        return (rng.choice(["ret", "fail", "tail"]), self.received(self.returns, env, 1) if kind < 0.95 else self.expr(self.returns, env))


def quoted(s):
    return '"' + "".join({"\0": "\\0", "\n": "\\n", '"': '\\"', "\\": "\\\\"}.get(c, c) for c in s) + '"'


def spelled(x):
    match x:
        case ("name", n):
            return n
        case ("text", s):
            return quoted(s)
        case ("join", a, b):
            return f"({spelled(a)} ++ {spelled(b)})"
        case ("list", xs):
            return "[" + ", ".join(map(spelled, xs)) + "]"
        case ("each", name, xs, word):
            return f"[{xs}[{name}] ++ {quoted(word)} | {name} ∈ indices({xs})]"
        case ("case", name, None):
            return f"io.{name}"
        case ("case", name, a):
            return f"io.{name}({spelled(a)})"
        case ("op", op, who, args):
            return f"{who[0]}!{op}({who[1] + '; ' if len(who) > 1 else ''}{', '.join(map(spelled, args))})"
        case ("helper", h, who, args):
            return f"help.{h['name']}!({', '.join(who)}; {', '.join(map(spelled, args))})"
        case ("if", (op, a, b), yes, no) if not isinstance(yes[0], list):
            return f"(if {spelled(a)} {op} {spelled(b)} then {spelled(yes)} else {spelled(no)})"
        case ("match", call, done, (t, bad), (ts, many)) if not isinstance(done[0], list):
            return f"match {spelled(call)} {{\nio.Done ↦ {spelled(done)}\nio.Bad({t}) ↦ {spelled(bad)}\nio.Many({ts}) ↦ {spelled(many)}\n}}"
    raise ValueError(x)


def lines(body, depth=1):
    pad, (lets, end) = "    " * depth, body
    for x in lets:
        match x:
            case ("let", name, ty, e):
                yield f"{pad}let {name}: {TYPES[ty]} ≔ {spelled(e)}"
            case ("let?", name, ty, e):
                yield f"{pad}let {name}: {TYPES[ty]} ≔ {spelled(e)}?"
            case ("case?", name, e):
                yield f"{pad}let io.Bad({name}) ≔ {spelled(e)}?"
    match end:
        case ("if", (op, a, b), yes, no):
            yield f"{pad}if {spelled(a)} {op} {spelled(b)} then"
            yield from lines(yes, depth + 1)
            yield f"{pad}else"
            yield from lines(no, depth + 1)
        case ("if let", name, ty, call, yes, no):
            yield f"{pad}if let {name}: {TYPES[ty]} ≔ {spelled(call)} then"
            yield from lines(yes, depth + 1)
            yield f"{pad}else"
            yield from lines(no, depth + 1)
        case ("match", call, done, (t, bad), (ts, many)):
            yield f"{pad}match {spelled(call)} {{"
            for head, inner in (("io.Done", done), (f"io.Bad({t})", bad), (f"io.Many({ts})", many)):
                yield f"{pad}    {head} ↦"
                yield from lines(inner, depth + 2)
            yield f"{pad}}}"
        case ("tail", e):
            yield pad + spelled(e)
        case (way, e):
            yield f"{pad}{way} {'none' if e is None else spelled(e)}"


# 仕様 07 の順に計算する。出口は (failed, 値か None)。

class Leave(Exception):
    pass


class Run:
    def __init__(self, seed):
        self.draws, self.log = Draws(seed), []

    def value(self, x, env):
        match x:
            case ("name", n):
                return env[n]
            case ("text", s):
                return s
            case ("join", a, b):
                return self.value(a, env) + self.value(b, env)
            case ("list", xs):
                return [self.value(a, env) for a in xs]
            case ("each", _, xs, word):
                return [t + word for t in env[xs]]
            case ("case", name, a):
                return (name, None if a is None else self.value(a, env))
        raise ValueError(x)

    def test(self, x, env):
        op, a, b = x
        return (self.value(a, env) == self.value(b, env)) == (op == "=")

    def reply(self, given):
        k = self.draws.draw(3)
        return ("Done", None) if k == 0 else ("Bad", self.draws.text(given)) if k == 1 else ("Many", self.texts(given))

    def texts(self, given):
        return [self.draws.text(given) for _ in range(self.draws.draw(3))]

    def call(self, x, env, who):
        match x:
            case ("helper", h, names, args):
                return self.function(h["body"], [self.value(a, env) for a in args], tuple(who[n] for n in names))
            case ("op", op, names, args):
                xs = [self.value(a, env) for a in args]
                self.log.append(" ".join([who[names[0]], op, *(who[n] for n in names[1:]), "".join(map(shown, xs))]))
                failed = self.draws.draw(2) == 1
                if RESULT[op][1] and self.draws.draw(2) == 0:
                    return failed, None
                given = xs[-1] if op in ("get", "put", "copy") else (xs[0] or [""])[0]
                return failed, {"get": self.draws.text, "copy": self.draws.text, "put": self.reply, "find": self.reply, "list": self.texts}[op](given)
        return False, self.value(x, env)

    def exit(self, x, env, who):
        """出口を受け取る位置の式"""
        match x:
            case ("if", test, yes, no):
                return self.exit(yes if self.test(test, env) else no, env, who)
            case ("match", call, done, bad, many):
                return self.chosen(self.exit(call, env, who)[1], done, bad, many, env, lambda e, inner: self.exit(e, inner, who))
        return self.call(x, env, who)

    def chosen(self, reply, done, bad, many, env, then):
        if reply[0] == "Done":
            return then(done, env)
        name, inner = bad if reply[0] == "Bad" else many
        return then(inner, {**env, name: reply[1]})

    def body(self, body, env, who):
        lets, end = body
        for x in lets:
            match x:
                case ("let", name, _, e):
                    env = {**env, name: self.exit(e, env, who)[1]}
                case ("let?", name, _, e):
                    failed, v = self.exit(e, env, who)
                    if v is None:
                        raise Leave(failed, None)
                    env = {**env, name: v}
                case ("case?", name, e):
                    failed, v = self.exit(e, env, who)
                    if v[0] != "Bad":
                        raise Leave(failed, v)
                    env = {**env, name: v[1]}
        match end:
            case ("if", test, yes, no):
                return self.body(yes if self.test(test, env) else no, env, who)
            case ("if let", name, _, call, yes, no):
                v = self.exit(call, env, who)[1]
                return self.body(no, env, who) if v is None else self.body(yes, {**env, name: v}, who)
            case ("match", call, done, bad, many):
                return self.chosen(self.exit(call, env, who)[1], done, bad, many, env, lambda b, inner: self.body(b, inner, who))
            case ("tail", e):
                return self.exit(e, env, who)
            case (way, e):
                return way == "fail", None if e is None else self.exit(e, env, who)[1]

    def function(self, body, xs, who):
        try:
            return self.body(body, dict(zip("xy", xs)), dict(zip("ab", who)))
        except Leave as e:
            return e.args


def shown(v):
    if isinstance(v, str):
        return "'" + v.encode().hex()
    if isinstance(v, list):
        return "[" + "".join(map(shown, v)) + "]"
    return v[0] + ("" if v[1] is None else shown(v[1]))


def entries(rng, count):
    helpers, out = [], []
    for i in range(count):
        returns, optional = rng.choice(list(TYPES)), rng.random() < 0.5
        maker = Maker(rng, returns, optional, helpers[:])
        f = {"name": f"f{i}", "result": (returns, optional), "body": maker.body([("x", "Text"), ("y", "Text")], 2)}
        (helpers if i < count // 4 else out).append(f)
    return helpers, out


def signature(f):
    ty, optional = f["result"]
    return f"fn {f['name']}(a: io.Io, b: io.Io; x: Text, y: Text): {TYPES[ty]}{' or none' if optional else ''} !{{{ALL}}}"


def package(helpers, functions):
    def impl(f):
        return discarding(f"impl {signature(f)} {{\n" + "\n".join(lines(f["body"])) + "\n}\n")
    return {
        "io.effect.wh": IO,
        "host.platform.wh": "use io\n" + "".join(f"\nentry {signature(f)}\n    may fail\n" for f in functions),
        "help.spec.wh": "on host\n" + "".join(f"\n{signature(f)}\n    may fail\n" for f in helpers),
        "help.wh": "on host\nuse help\n\n" + "\n".join(map(impl, helpers)),
        "main.entry.wh": "on host\nuse help\n\n" + "\n".join(map(impl, functions)),
    }


ARGUMENTS = [("", ""), ("x", "x"), ("é", "🌐\0")]


def platform(functions):
    out = [provider(), "int main(void) {", "    Wheel_io_Io a = { 'a' }, b = { 'b' };", f"    for (unsigned s = 0; s < {SCRIPTS}; s++) {{"]
    given = ", ".join("{ { %d, (const unsigned char *)\"%s\" }, { %d, (const unsigned char *)\"%s\" } }" % (
        len(x.encode()), "".join(f"\\x{c:02x}" for c in x.encode()), len(y.encode()), "".join(f"\\x{c:02x}" for c in y.encode())) for x, y in ARGUMENTS)
    out.append(f"        const Wheel_Text (*g)[2] = &((const Wheel_Text[][2]){{ {given} }})[s % {len(ARGUMENTS)}];")
    for k, f in enumerate(functions):
        ty, _ = f["result"]
        name = {"Text": "Wheel_Text", "Texts": "Wheel_Texts", "Reply": "Wheel_io_Reply"}[ty]
        out += ["        {", "            Wheel_Allocator *m = Wheel_Allocator__create();", f"            state = {k} * 1000 + s;",
                f"            {name}__Exit e = Wheel_host__Entry_{f['name']}(m, s % 2 ? &b : &a, s % 5 ? &b : &a, (*g)[0], (*g)[1]);",
                '            printf(e.failed ? "fail " : "ret ");', f'            if (e.defined) {SHOWN[ty]}(e.value); else printf("none");',
                '            printf("\\n");', "            Wheel_Allocator__destroy(m);", "        }"]
    return "\n".join([*out, "    }", "}"]) + "\n"


def expected(functions):
    for s in range(SCRIPTS):
        for k, f in enumerate(functions):
            run = Run(k * 1000 + s)
            failed, v = run.function(f["body"], ARGUMENTS[s % len(ARGUMENTS)], ("b" if s % 2 else "a", "b" if s % 5 else "a"))
            yield "".join(x + "; " for x in run.log) + ("fail " if failed else "ret ") + ("none" if v is None else shown(v))


def at_random(wheel, base, k, seed):
    rng = random.Random(f"{seed} {k}")
    helpers, functions = entries(rng, ENTRIES)
    folder = write(base / f"r{k}", package(helpers, functions))
    want = list(expected(functions))
    for n, (options, flags) in enumerate(WAYS):
        program = compiled(wheel, folder, platform(functions), base / f"r{k}.{n}", options, flags)
        code, out, error = asked(program)
        got = out.splitlines()
        need(code == 0 and len(got) == len(want), f"{folder} {options} {flags}: exit {code}", error[:2000], len(got), len(want))
        for i, (x, y) in enumerate(zip(got, want)):
            f = functions[i % len(functions)]
            need(x == y, f"{folder} {f['name']} script {i // len(functions)} {options} {flags}", *lines(f["body"]), f"wheel1 {x}", f"wanted {y}")
    return Counter(entries=len(functions), calls=len(want) * len(WAYS), operations=sum(w.count("; ") for w in want) * len(WAYS))


# 設計側の四例

def design(wheel, base, k):
    options, flags = WAYS[k]
    inputs, out = base / "design", base / f"design{k}"
    for name in ("read", "second", "write", "exits"):
        o = out / name
        (o / "include").mkdir(parents=True)
        for file in ("fs.effect.wh", "viewer.platform.wh"):
            code, text, error = asked(wheel, "header", file, inputs / name)
            need(code == 0, name, error)
            (o / "include" / file).with_suffix(".h").write_text(text)
        code, text, error = asked(wheel, "app", *options, inputs / name)
        need(code == 0, name, error)
        (o / "app.c").write_text(text)
        for source in (o / "app.c", HERE / "allocator.c"):
            done = asked(*CC, *flags, "-I", o / "include", "-I", HERE / "include", "-c", source, "-o", o / (source.stem + ".o"))
            need(done[0] == 0, name, done[2])
    done = asked(sys.executable, "-B", DESIGN / "check.py", "--compiled", out, *(["--sanitize"] if flags is SAFE else []))
    need(done[0] == 0 and done[1].count("OK: ") == 4, f"the cases of the design, {options} {flags}", done[1], done[2])
    return Counter(design=4)


# 手で決めた例。本体、戻り型、check の答え

PLACES = [
    ("let v: Text ≔ if x = y then a!copy(b; x) else y\nv", "Text", 0),
    ("let v: Text ≔ match a!put(x, y) {\nio.Bad(t) ↦ t\n_ ↦ y\n}\nv", "Text", 0),
    ("ret if x = y then a!copy(b; x) else y", "Text", 0),
    ("let io.Bad(t) ≔ (if x = y then a!put(x, y) else io.Done)?\nio.Bad(t)", "io.Reply", 0),
    ("a!copy(b; a!copy(b; x))", "Text", "effect"),
    ("a!copy(b; x) ++ y", "Text", "effect"),
    ("a!copy(b; if x = y then a!copy(b; x) else y)", "Text", "effect"),
    ("if a!copy(b; x) = y then x else y", "Text", "effect"),
    ("io.Bad(a!copy(b; x))", "io.Reply", "effect"),
    ("let v: Text ≔ a!get(x)\nv", "Text or none", "valueRequired"),
    ("a!get(x)", "Text", "valueRequired"),
    ("a!get(x) or b!get(y)", "Text or none", 0),
    ("a!get(x) or y", "Text", 0),
    ("a!copy(b; a!get(x) or y)", "Text", "effect"),
    ("let v: Text ≔ a!get(x) fail { none ↦ y } or x\nv", "Text", 0),
    ("let v: Text ≔ a!get(x) fail { none ↦ a!copy(b; x) } or x\nv", "Text", "effect"),
]


def placed(body, returns, limit=ALL):
    f = f"fn go(a: io.Io, b: io.Io; x: Text, y: Text): {returns} !{{{limit}}}"
    return {"io.effect.wh": IO, "host.platform.wh": f"use io\n\nentry {f}\n    may fail\n", "main.entry.wh": f"on host\n\nimpl {f} {{\n{body}\n}}\n"}


def places(wheel, base):
    cases = [*[(placed(b, r), want, b) for b, r, want in PLACES],
             (placed("a!copy(b; x)", "Text", "b!copy"), "permission", "the other entity"),
             (placed("let v: Text ≔ if x = y then a!copy(b; x) else y\nv", "Text", "a!get"), "permission", "inside a value")]
    for i, (files, want, name) in enumerate(cases):
        code, out, _ = asked(wheel, "check", write(base / f"place{i}", files))
        got = out.split()[1] if code == 1 else code
        need(got == want, f"{name}: {got}, wanted {want}")
    return Counter(places=len(cases))


def headers(wheel, base):
    """公開宣言だけから作れること、付属の名前と重ならないこと、決めていない型を断ること。"""
    count = 0
    for module, name in (("Text", "Exit"), ("Texts", "Exit"), ("Allocator", "alloc"), ("Allocator", "create")):
        source = f"type {name} ≔ A | B(Text)\neffect Fs\nfn Fs!get(p: Text): {name}\nfn Fs!put(p: Seq[Text]): Text\n"
        folder = write(base / f"header{count}", {f"{module}.effect.wh": source})
        code, text, error = asked(wheel, "header", f"{module}.effect.wh", folder)
        need(code == 0, module, error)
        (folder / "x.c").write_text('#include "platform.h"\n' + text.replace("#pragma once\n", ""))
        done = asked(*CC, "-fsyntax-only", "-I", HERE / "include", folder / "x.c")
        need(done[0] == 0, f"{module}.{name}", done[2])
        count += 1
    refused = [("ℤ", "effect Fs\nfn Fs!get(p: ℤ): Text\n", 0),
               ("a case with a set", "type T ≔ A(Set[ℤ])\neffect Fs\nfn Fs!get(p: Text): T\n", 0),
               ("a type with itself", "type T ≔ A | B(Seq[T])\neffect Fs\nfn Fs!get(p: Text): T\n", 0),
               ("positions of an argument", "effect Fs\nfn Fs!get(p: Seq[ℤ]): (indices(p) → ℤ)\n", 0),
               ("a condition on what C is given", "type T ≔ { t ∈ Text | t ≠ \"\" }\neffect Fs\nfn Fs!get(p: T): Text\n", 0),
               ("a condition on what C gives", "type T ≔ { t ∈ Text | t ≠ \"\" }\neffect Fs\nfn Fs!get(p: Text): T\n", 0),
               ("two parts", "type T ≔ A(Text, Text)\neffect Fs\nfn Fs!get(p: Text): T\n", 0), ("a type that no function uses", "type Odd ≔ A(ℤ)\neffect Fs\nfn Fs!get(p: Text): Text\n", 0),
               ("a type that is not there", "effect Fs\nfn Fs!get(p: T): Text\n", 1)]
    for name, source, want in refused:
        folder = write(base / f"header{count}", {"fs.effect.wh": source})
        code, text, error = asked(wheel, "header", "fs.effect.wh", folder)
        need(code == want, f"{name}: {code}", text, error)
        count += 1
    for name in ("wheel.h", "platform.h"):
        def plain(path):
            text = "\n".join(line.split("//")[0] for line in path.read_text().splitlines())
            return "".join(text.split())
        need(plain(HERE / "include" / name) == plain(DESIGN / name), f"{name} is not that of the design")
    return Counter(headers=count + 2)


SWAP = {
    "io.effect.wh": "effect Io\nfn Io!get(p: Text): Text\n    failed ⇔ false\n    post result ≠ \"\"\nfn Io!find(p: Text): Text or none\n    may fail\n",
    "host.platform.wh": """use io

entry fn turns(a: io.Io, b: io.Io; xs: Seq[Text]): Seq[Text] !{a!get, b!get}
entry fn full(a: io.Io; x: Text): Text !{a!get}
    post result ≠ ""
entry fn strict(a: io.Io; x: Text): Text !{a!find}
    post result ≠ "bad"
entry fn echo(x: Text): Text
    failed ⇔ false
""",
    "turn.spec.wh": "on host\n\nfn from(a: io.Io, b: io.Io; xs: Seq[Text], i: ℕ, out: Seq[Text]): Seq[Text] !{a!get, b!get}\n",
    "turn.wh": """on host

impl fn from(a: io.Io, b: io.Io; xs: Seq[Text], i: ℕ, out: Seq[Text]): Seq[Text] !{a!get, b!get} {
    if i ∉ indices(xs) then out
    else
        let x: Text ≔ a!get(xs[i])
        from!(b, a; xs, i + 1, out ++ [x])
}
""",
    "main.entry.wh": """on host
use turn

impl fn turns(a: io.Io, b: io.Io; xs: Seq[Text]): Seq[Text] !{a!get, b!get} { turn.from!(a, b; xs, 0, []) }

impl fn full(a: io.Io; x: Text): Text !{a!get} { a!get(x) }

impl fn strict(a: io.Io; x: Text): Text !{a!find} {
    if let v: Text ≔ a!find(x) then v else "nothing"
}

impl fn echo(x: Text): Text { x }
""",
}
LIFE = r"""
#include "host.platform.h"
#include "platform.h"
#include <assert.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct Wheel_io_Io { int which, calls; };
static size_t live, most;
static Wheel_Text text(const char *s) { return (Wheel_Text){ strlen(s), (const unsigned char *)s }; }
static bool same(Wheel_Text a, const char *s) { return a.bytes == strlen(s) && memcmp(a.data, s, a.bytes) == 0; }
Wheel_Text__Exit Wheel_io_Io_get(Wheel_Allocator *allocator, Wheel_io_Io *self, Wheel_Text v0) {
    self->calls++;
    if (same(v0, "none")) return (Wheel_Text__Exit){ .defined = false };
    if (same(v0, "wrong")) return (Wheel_Text__Exit){ false, true, Wheel_Allocator__copyText(allocator, (Wheel_Text){ 2, (const unsigned char *)"\xC0\x80" }) };
    // 操作の途中で、別の入口を呼ぶ。
    Wheel_Text__Exit inner = Wheel_host__Entry_echo(allocator, v0);
    assert(inner.defined && !inner.failed && inner.value.bytes == v0.bytes && (v0.bytes == 0 || inner.value.data != v0.data));
    unsigned char *data = Wheel_Allocator__alloc(allocator, v0.bytes + 1, 1);
    data[0] = (unsigned char)('0' + self->which);
    if (v0.bytes > 0) memcpy(data + 1, inner.value.data, v0.bytes);
    return (Wheel_Text__Exit){ false, true, { v0.bytes + 1, data } };
}
Wheel_Text__Exit Wheel_io_Io_find(Wheel_Allocator *allocator, Wheel_io_Io *self, Wheel_Text v0) {
    self->calls++;
    if (same(v0, "none")) return (Wheel_Text__Exit){ .failed = true };
    return (Wheel_Text__Exit){ false, true, Wheel_Allocator__copyText(allocator, v0) };
}
static void turns(int times) {
    Wheel_io_Io a = { 1, 0 }, b = { 2, 0 };
    Wheel_Text xs[] = { text("p"), text("q"), text("r"), text("") };
    const char *want[] = { "1p", "2q", "1r", "2" };
    Wheel_Allocator *keep = Wheel_Allocator__create();
    Wheel_Texts__Exit first = Wheel_host__Entry_turns(keep, &a, &b, (Wheel_Texts){ 4, xs });
    for (int i = 0; i < times; i++) {
        Wheel_Allocator *m = Wheel_Allocator__create();
        Wheel_Texts__Exit e = Wheel_host__Entry_turns(m, &a, &b, (Wheel_Texts){ 4, xs });
        assert(!e.failed && e.defined && e.value.len == 4);
        for (int k = 0; k < 4; k++) assert(same(e.value.items[k], want[k]));
        Wheel_Allocator__destroy(m);
    }
    assert(a.calls == 2 * times + 2 && b.calls == 2 * times + 2);
    for (int k = 0; k < 4; k++) assert(same(first.value.items[k], want[k]));
    Wheel_Allocator__destroy(keep);
}
static void *thread(void *p) { return turns(2000), p; }
int main(int argc, char **argv) {
    Wheel_io_Io a = { 1, 0 };
    Wheel_Allocator *m = Wheel_Allocator__create();
    if (argc == 3) {
        bool strict = strcmp(argv[1], "strict") == 0;
        Wheel_Text__Exit e = (strict ? Wheel_host__Entry_strict : Wheel_host__Entry_full)(m, &a, text(argv[2]));
        printf("%d %d %.*s\n", e.failed, e.defined, (int)e.value.bytes, (const char *)e.value.data);
        Wheel_Allocator__destroy(m);
        return 0;
    }
    pthread_t all[4];
    for (int i = 0; i < 4; i++) assert(pthread_create(&all[i], nullptr, thread, nullptr) == 0);
    for (int i = 0; i < 4; i++) assert(pthread_join(all[i], nullptr) == 0);
    // 大きい本文と、増え続けないメモリ
    size_t n = 1 << 20;
    unsigned char *big = malloc(n);
    memset(big, 'x', n);
    for (int i = 0; i < 60; i++) {
        Wheel_Allocator *one = Wheel_Allocator__create();
        Wheel_Text__Exit e = Wheel_host__Entry_full(one, &a, (Wheel_Text){ n, big });
        assert(e.defined && e.value.bytes == n + 1 && memcmp(e.value.data + 1, big, n) == 0);
        Wheel_Allocator__destroy(one);
    }
    free(big);
    Wheel_Allocator__destroy(m);
    (void)live, (void)most;
    printf("alive\n");
}
"""


FRACTIONS = {
    "io.effect.wh": """effect Io
type Part ≔ 2⁻³ × ℤ
type Even ≔ 2 × ℤ
type Low ≔ { x ∈ Part | x < 1.0 }
type Pair ≔ Two(ℚ, Seq[ℚ]) | Zero
fn Io!get(p: ℚ): ℚ or none
    failed ⇔ false
fn Io!part(p: Part): Part
    failed ⇔ false
fn Io!pair(p: Pair): Pair
    failed ⇔ false
fn Io!even(p: Seq[Even]): Seq[Even]
    failed ⇔ false
type Name ≔ { t ∈ Text | t ≠ "" }
fn Io!names(p: ℤ): Seq[Name] or none
    failed ⇔ false
""",
    "host.platform.wh": """use io

entry fn get(a: io.Io; x: ℚ): ℚ or none !{a!get}
    failed ⇔ false
entry fn part(a: io.Io; x: io.Part): io.Part !{a!part}
    failed ⇔ false
entry fn pair(a: io.Io; p: io.Pair): io.Pair !{a!pair}
    failed ⇔ false
entry fn even(a: io.Io; xs: Seq[io.Even]): Seq[io.Even] !{a!even}
    failed ⇔ false
entry fn names(a: io.Io; x: ℤ): Seq[io.Name] or none !{a!names}
    failed ⇔ false
entry fn low(x: io.Low): io.Low
    failed ⇔ false
entry fn square(x: ℚ): ℚ
    failed ⇔ false
entry fn whole(n: ℤ): ℚ
    failed ⇔ false
""",
    "main.entry.wh": """on host

impl fn get(a: io.Io; x: ℚ): ℚ or none !{a!get} {
    if let y: ℚ ≔ a!get(x) then y + 1 else none
}
impl fn part(a: io.Io; x: io.Part): io.Part !{a!part} { a!part(x) }
impl fn pair(a: io.Io; p: io.Pair): io.Pair !{a!pair} { a!pair(p) }
impl fn even(a: io.Io; xs: Seq[io.Even]): Seq[io.Even] !{a!even} { a!even(xs) }
impl fn names(a: io.Io; x: ℤ): Seq[io.Name] or none !{a!names} { a!names(x) }
impl fn low(x: io.Low): io.Low ≔ x
impl fn square(x: ℚ): ℚ ≔ x × x
impl fn whole(n: ℤ): ℚ ≔ n ÷ 1
""",
}
RATIONALS = r"""
#include "host.platform.h"
#include "platform.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
struct Wheel_io_Io { Wheel_Rational next; bool absent; Wheel_Int even; };
static Wheel_Rational q(int64_t a, int64_t b) { return (Wheel_Rational){ { .small = a }, { .small = b } }; }
static bool same(Wheel_Rational a, int64_t top, int64_t bottom) {
    return a.numerator.large == nullptr && a.denominator.large == nullptr && a.numerator.small == top && a.denominator.small == bottom;
}
Wheel_Rational__Exit Wheel_io_Io_get(Wheel_Allocator *allocator, Wheel_io_Io *self, Wheel_Rational v0) {
    (void)allocator, (void)v0;
    // 値のないときの value は分母が 0 のまま
    return self->absent ? (Wheel_Rational__Exit){} : (Wheel_Rational__Exit){ false, true, self->next };
}
Wheel_Rational__Exit Wheel_io_Io_part(Wheel_Allocator *allocator, Wheel_io_Io *self, Wheel_Rational v0) {
    (void)allocator, (void)v0;
    return (Wheel_Rational__Exit){ false, true, self->next };
}
Wheel_io_Pair__Exit Wheel_io_Io_pair(Wheel_Allocator *allocator, Wheel_io_Io *self, Wheel_io_Pair v0) {
    (void)self;
    if (v0.tag == Wheel_io_Pair__Case_Zero) return (Wheel_io_Pair__Exit){ false, true, v0 };
    assert(same(v0.as_Two.p0, -1, 3) && v0.as_Two.p1.len == 2 && same(v0.as_Two.p1.items[0], 0, 1) && same(v0.as_Two.p1.items[1], 7, 1));
    Wheel_Rational *items = Wheel_Allocator__alloc(allocator, 1, sizeof *items);
    items[0] = q(-4, -6);
    return (Wheel_io_Pair__Exit){ false, true, { Wheel_io_Pair__Case_Two, { { q(5, -10), { 1, items } } } } };
}
Wheel__Seq__Int__Exit Wheel_io_Io_even(Wheel_Allocator *allocator, Wheel_io_Io *self, Wheel__Seq__Int v0) {
    Wheel_Int *items = Wheel_Allocator__alloc(allocator, v0.len, sizeof *items);
    for (size_t i = 0; i < v0.len; i++) items[i] = self->even;
    return (Wheel__Seq__Int__Exit){ false, true, { v0.len, items } };
}
Wheel_Texts__Exit Wheel_io_Io_names(Wheel_Allocator *allocator, Wheel_io_Io *self, Wheel_Int v0) {
    if (self->absent) return (Wheel_Texts__Exit){};
    Wheel_Text *items = Wheel_Allocator__alloc(allocator, 2, sizeof *items);
    items[0] = (Wheel_Text){ 1, (const unsigned char *)"a" }, items[1] = (Wheel_Text){ (size_t)v0.small, (const unsigned char *)"b" };
    return (Wheel_Texts__Exit){ false, true, { 2, items } };
}
int main(int argc, char **argv) {
    Wheel_Allocator *m = Wheel_Allocator__create();
    Wheel_io_Io a = { .next = q(6, 16) };
    if (argc == 2) {
        switch (atoi(argv[1])) {
            case 0: Wheel_host__Entry_square(m, q(1, 0)); break;
            case 1: a.next = q(0, 0), Wheel_host__Entry_get(m, &a, q(1, 1)); break;
            case 2: Wheel_host__Entry_part(m, &a, q(1, 3)); break;
            case 3: a.next = q(1, 3), Wheel_host__Entry_part(m, &a, q(1, 8)); break;
            case 4: Wheel_host__Entry_low(m, q(9, 8)); break;
            case 5: a.even.small = 3, Wheel_host__Entry_even(m, &a, (Wheel__Seq__Int){ 1, &(Wheel_Int){ .small = 2 } }); break;
            case 6: Wheel_host__Entry_even(m, &a, (Wheel__Seq__Int){ 1, &(Wheel_Int){ .small = 1 } }); break;
            case 7: Wheel_host__Entry_names(m, &a, (Wheel_Int){ .small = 0 }); break;
        }
        return 0;
    }
    assert(same(Wheel_host__Entry_get(m, &a, q(1, 2)).value, 11, 8));
    assert(Wheel_host__Entry_names(m, &a, (Wheel_Int){ .small = 1 }).value.len == 2);
    a.absent = true;
    assert(!Wheel_host__Entry_names(m, &a, (Wheel_Int){ .small = 0 }).defined);
    Wheel_Rational__Exit none = Wheel_host__Entry_get(m, &a, q(1, 2));
    assert(!none.failed && !none.defined);
    assert(same(Wheel_host__Entry_part(m, &a, q(-6, -16)).value, 3, 8));
    assert(same(Wheel_host__Entry_low(m, q(6, -16)).value, -3, 8));
    assert(same(Wheel_host__Entry_whole(m, (Wheel_Int){ .small = -9 }).value, -9, 1));
    assert(same(Wheel_host__Entry_square(m, q(0, -5)).value, 0, 1) && same(Wheel_host__Entry_square(m, q(6, -18)).value, 1, 9));
    assert(same(Wheel_host__Entry_square(m, q(INT64_MIN, INT64_MIN)).value, 1, 1));
    Wheel_io_Pair__Exit two = Wheel_host__Entry_pair(m, &a, (Wheel_io_Pair){ Wheel_io_Pair__Case_Two, { { q(6, -18), { 2, (Wheel_Rational[]){ q(0, 9), q(14, 2) } } } } });
    assert(same(two.value.as_Two.p0, -1, 2) && two.value.as_Two.p1.len == 1 && same(two.value.as_Two.p1.items[0], 2, 3));
    assert(Wheel_host__Entry_pair(m, &a, (Wheel_io_Pair){ .tag = Wheel_io_Pair__Case_Zero }).value.tag == Wheel_io_Pair__Case_Zero);
    a.even.small = 8;
    assert(Wheel_host__Entry_even(m, &a, (Wheel__Seq__Int){ 1, &(Wheel_Int){ .small = 2 } }).value.items[0].small == 8);
    // 10^18/7 の二乗。引数を壊し、ほかの呼び出しをした後も使える。
    uint32_t digits[] = { 0, 0, 1 };
    Wheel_Digits large = { false, 3, digits };
    Wheel_Rational big = Wheel_host__Entry_square(m, (Wheel_Rational){ { .large = &large }, { .small = 7 } }).value;
    memset(digits, 0, sizeof digits);
    for (int i = 0; i < 1000; i++) Wheel_host__Entry_square(m, q(i, 7));
    const Wheel_Digits *d = big.numerator.large;
    assert(d != nullptr && !d->negative && d->len == 5 && d->digits[4] == 1 && big.denominator.small == 49);
    for (int i = 0; i < 4; i++) assert(d->digits[i] == 0);
    Wheel_Allocator__destroy(m);
}
"""


def rationals(wheel, base, k):
    """有理数と刻み: 約分と符号、分母 0 と刻みの外での停止、値のない出口、多倍長の結果の寿命。"""
    options, flags = WAYS[k]
    program = compiled(wheel, write(base / f"rationals{k}", FRACTIONS), RATIONALS, base / f"rationals{k}.out", options, flags)
    done = asked(program)
    need(done[0] == 0, "rationals", *done)
    for i, why in enumerate(["denominator of zero"] * 2 + ["", "multiple of the step", "", "", "", "not of its declared type"]):
        code, _, error = asked(program, i)
        need(code not in (0, 1) and why in error and "runtime error" not in error, f"rationals {i}", code, error)
    return Counter(rationals=9)


def life(wheel, base, k):
    options, flags = WAYS[k]
    folder = write(base / f"life{k}", SWAP)
    program = compiled(wheel, folder, LIFE, base / f"life{k}.out", options, flags)
    done = asked("/usr/bin/time", "-l", program)
    need(done[0] == 0 and done[1] == "alive\n", "threads and memory", options, flags, done[1], done[2][:3000])
    most = next(int(line.split()[0]) for line in done[2].splitlines() if "maximum resident" in line)
    # 一回に使うのは本文の約 20 倍。60 回分なら 1 GB を超える。
    need(flags is SAFE or most < 200 << 20, f"{most} bytes in use")
    for args, status, out, error in (
            (("full", "a"), 0, "0 1 1a\n", ""), (("strict", "good"), 0, "0 1 good\n", ""), (("strict", "none"), 0, "0 1 nothing\n", ""),
            (("strict", "bad"), None, "", "violation post host.platform.wh"), (("full", "none"), None, "", "gave no value"),
            (("full", "wrong"), None, "", "not UTF-8")):
        got = asked(program, *args)
        need((got[0] == 0) == (status == 0) and got[1] == out and error in got[2], args, options, flags, got)
    return Counter(life=7)


def refused(wheel, base):
    """emit は外部の操作を含むプログラムを作らない。入口のないパッケージは app で作れない。"""
    folder = write(base / "refused", SWAP)
    got = asked(wheel, "emit", folder)
    need(got[0] == 3, "emit with effects", *got)
    need(asked(wheel, "app", write(base / "plain", {"m.spec.wh": "fn f(n: ℤ): ℤ\n", "m.wh": "impl fn f(n: ℤ): ℤ ≔ n\n"}))[0] == 2, "app without an entry")
    return Counter(refused=2)


def main():
    wheel, seed = Path(sys.argv[1]).resolve(), os.environ.get("SEED", "0")
    with tempfile.TemporaryDirectory(delete=not os.environ.get("KEEP")) as folder, ThreadPoolExecutor(6) as pool:
        base = Path(folder)
        done = asked(sys.executable, "-B", DESIGN / "check.py", "--prepare", base / "design")
        need(done[0] == 0, done[2])
        jobs = [pool.submit(places, wheel, base), pool.submit(headers, wheel, base), pool.submit(refused, wheel, base),
                *[pool.submit(design, wheel, base, k) for k in range(len(WAYS))], *[pool.submit(life, wheel, base, k) for k in range(len(WAYS))],
                *[pool.submit(rationals, wheel, base, k) for k in range(len(WAYS))],
                *[pool.submit(at_random, wheel, base, k, seed) for k in range(PACKAGES)]]
        total = Counter()
        for job in jobs:
            total += job.result()
    print("wheel1 effects:", dict(total))


if __name__ == "__main__":
    main()
