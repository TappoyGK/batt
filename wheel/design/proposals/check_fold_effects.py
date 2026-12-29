"""作用を伴う二つの fold を既存の再帰に展開し、静的な契約と実行時の呼び出しを照合する。"""
import argparse
from itertools import product
import os
from pathlib import Path
import re
import select
import subprocess
from tempfile import TemporaryDirectory

from check_fold_proof import FoldReader, HERE, changed
from check_premises import REVISION, build, snapshot
from probe_control import invoke
from evaluation import Evaluation, Propagate, fail, normal, receive


def sources():
    doc = (HERE / "fold-effects.md").read_text(encoding="utf-8")
    pattern = r"^### (\S+\.wh)\n\n`{3}wheel\n(.*?)^`{3}$"
    files = dict(re.findall(pattern, doc, re.M | re.S))
    assert set(files) == {"port.effect.wh", "host.platform.wh", "main.entry.wh",
                          "scan.spec.wh", "scan.wh"}
    return files


def steps(files):
    _, gather, until = FoldReader(files["scan.wh"].encode()).unit(".wh").declarations
    for decl in (gather, until):
        _, (kind, loop) = decl.body
        assert kind == "tail"
        assert loop[:4] == ("fold", (("out", ("apply", "Seq", "Text"), ("seq",)),),
                            "i", ("call", "indices", "keys"))
    return gather.body[1][1][-1], until.body[1][1][-1]


# 長さを固定しない、それまでの全結果。要素の参照や分解はこの試作では扱わない。
PRIOR = (object(),)
KEY = object()
OTHER = object()


class Step(Evaluation):
    """この例で使う名前と文字列、連結を追加し、出口は既存の評価器に任せる。"""
    def expr(self, node, env):
        match node:
            case ("call!", ("!", "src", "next"), ("index", "keys", "i")):
                self.calls.append(KEY)
                return self.reply
            case "out":
                return normal(PRIOR)
            case "value":
                return normal(env[0])
            case '"end"' | '"bad"':
                return normal(node)
            case ("seq", x):
                return normal((receive(self.expr(x, env)),))
            case ("++", a, b):
                return normal(receive(self.expr(a, env)) + receive(self.expr(b, env)))
            case _:
                return super().expr(node, env)

    def outcome(self, body, reply):
        self.calls, self.reply = [], reply
        try:
            result = "continue", self.body(body)
        except Propagate as end:
            result = "leave", end.args[0]
        return self.calls, result


def verify(body):
    # 比較を二つの文字列との一致に限定する。値のある応答は三種類で尽くせる。
    for binding in body[1:-1]:
        assert binding[0] == "let?" and binding[1] in ((":", "value", "Text"), (":", "_", "Text"))
    check = Step()
    for send in (normal, fail):
        for reply, expected in [
            (send(), ("leave", send())),
            (send('"end"'), ("leave", normal(PRIOR))),
            (send('"bad"'), ("leave", fail(PRIOR))),
            (send(OTHER), ("continue", normal(PRIOR + (OTHER,)))),
        ]:
            if check.outcome(body, reply) != ([KEY], expected):
                return False
    return True


def ending(body, indent=8):
    """終端の式だけを再帰に置き換える。ret と fail はそのまま関数を抜ける。"""
    _, (kind, expr) = body
    pad = " " * indent
    if kind in ("ret", "fail") and expr == "out":
        return pad + kind + " out"
    if kind in ("ret", "fail") and expr == ("++", "out", ("seq", "value")):
        return pad + kind + " out ++ [value]"
    assert kind == "tail"
    match expr:
        case ("if", ("=", "value", token), yes, no) if token in ('"end"', '"bad"'):
            return (pad + f"if value = {token} then\n" + ending(yes, indent + 4)
                    + "\n" + pad + "else\n" + ending(no, indent + 4))
        case ("++", "out", ("seq", "value")):
            return pad + "walk!(src; keys, i + 1, out ++ [value])"
        case "out":
            return pad + "walk!(src; keys, i + 1, out)"
    raise ValueError(body)


def lower(files, forward=False):
    """第1節の二関数専用。二通りの gather で trace の検査能力を比較する。"""
    full, early = steps(files)
    assert full == ("body",
                    ("let", (":", "value", "Text"),
                     ("call!", "read", ("effects", "src"), ("index", "keys", "i"))),
                    ("tail", ("++", "out", ("seq", "value"))))
    src = files["scan.wh"]
    before, between, _ = src.split("    fold (")
    until = between[between.index("impl fn until"):]
    if forward:
        gather = """    each!(src; keys, read, 0, [])
}

fn each(src: port.Feed; keys: Seq[Text], read: fn(f: port.Feed; key: Text): Text !{f!get}
        may fail, i: ℕ, out: Seq[Text]): Seq[Text] !{src!get} {
    if i ∉ indices(keys) then out
    else
        let value: Text ≔ read!(src; keys[i])
        each!(src; keys, read, i + 1, out ++ [value])
}

"""
    else:
        gather = """    if 0 ∉ indices(keys) then []
    else
        let value: Text ≔ read!(src; keys[0])
        let rest: Seq[Text] ≔ gather!(src; [keys[i] | i ∈ indices(keys) ∧ i > 0], read)
        [value] ++ rest
}

"""
    walk = """    walk!(src; keys, 0, [])
}

fn walk(src: port.Feed; keys: Seq[Text], i: ℕ, out: Seq[Text]): Seq[Text] or none !{src!next}
    may fail
{
    if i ∉ indices(keys) then out
    else
"""
    names = []
    for kind, (_, name, ty), call in early[1:-1]:
        assert kind == "let?" and ty == "Text" and name in ("_", "value")
        assert call == ("call!", ("!", "src", "next"), ("index", "keys", "i"))
        names.append(name)
        walk += f"        let {name}: Text ≔ src!next(keys[i])?\n"
    assert names.count("value") == 1
    walk += ending(("body", early[-1])) + "\n}\n"
    return {**files, "scan.wh": before + gather + until + walk}


def support(path):
    tree = REVISION + ":wheel/wheel1/"
    for f in ("allocator.c", "include/wheel.h", "include/platform.h"):
        code = subprocess.check_output(["git", "show", tree + f], cwd=HERE)
        (path / Path(f).name).write_bytes(code)


def compile_app(wheel, files, dest, direct=False):
    repo = dest / "source"
    repo.mkdir(parents=True)
    for name, data in files.items():
        (repo / name).write_text(data, encoding="utf-8")
    for name in ("host.platform.wh", "port.effect.wh"):
        output = subprocess.run([wheel, "header", name, repo], check=True, stdout=subprocess.PIPE, timeout=30)
        (dest / Path(name).with_suffix(".h")).write_bytes(output.stdout)
    opts = ["--direct"] if direct else []
    app = subprocess.run([wheel, "app", *opts, repo], check=True, stdout=subprocess.PIPE, timeout=30)
    (dest / "app.c").write_bytes(app.stdout)
    support(dest)
    binary = dest / "app"
    subprocess.run(["clang", "-std=c23", "-O0", "-I", dest, "-o", binary,
                    dest / "app.c", HERE / "fold-feed.c", dest / "allocator.c"],
                   check=True, timeout=60)
    return binary


def reference(mode, keys, replies):
    """次の応答が区切りになる最初の位置を求め、そこまでの呼び出しと出口を別々に作る。"""
    stop = next((i for i, r in enumerate(replies) if mode == "u" and r not in "vV"), len(keys))
    op = "g" if mode == "a" else "n"
    calls = "".join(op + key + " " for key in keys[:stop + 1])
    marker = replies[stop:stop + 1]
    exit_kind = "fail" if marker in ("b", "B", "N") else "ret"
    values = [{"e": "end", "b": "bad"}.get(c.lower(), f"r{i}") for i, c in enumerate(replies[:stop])]
    result = "none" if marker in ("n", "N") else "[" + ",".join(values) + "]"
    return f"{calls}{exit_kind} {result}"


def cases(mode):
    alphabet = "vVeEbB" if mode == "a" else "vVeEbBnN"
    for length in range(5):
        keys = "BAAC"[:length]  # キーをソートしたり、重複を消したりすると違いが出る。
        for row in product(alphabet, repeat=length):
            replies = "".join(row)
            yield f"{mode} {keys or '-'} {replies or '-'}", reference(mode, keys, replies)


def compare_runs(binary, examples):
    rows = list(examples)
    data = "".join(row + "\n" for row, _ in rows)
    result = subprocess.run([binary], input=data, capture_output=True, text=True, timeout=30)
    assert result.returncode == 0, result.stderr
    for (row, expected), actual in zip(rows, result.stdout.splitlines(), strict=True):
        assert actual == expected, (row, expected, actual)
    return len(rows)


def withheld(binary, mode, reply, suffix):
    # 一件目の呼び出しを観測してから応答を渡す。二件目に進むかは応答次第。
    with subprocess.Popen([binary], stdin=subprocess.PIPE, stdout=subprocess.PIPE) as app:
        try:
            app.stdin.write(f"{mode} AB wv\n".encode())
            app.stdin.flush()
            assert select.select([app.stdout], [], [], 5)[0], "first request missing"
            first = os.read(app.stdout.fileno(), 64)
            assert first == (b"gA " if mode == "a" else b"nA "), first
            rest, _ = app.communicate((reply + "\n").encode(), timeout=5)
            assert app.returncode == 0 and rest == (suffix + "\n").encode(), rest
        finally:
            if app.poll() is None:
                app.kill()


def check(wheel, files, *, trace_error=False):
    result = invoke(wheel, files)
    if trace_error:
        assert result.returncode == 1 and result.stdout.startswith("reject contract scan.wh "), result
        assert result.stderr.strip().endswith("contract: trace"), result
    else:
        assert result.returncode == 0 and result.stdout.startswith("accept\n"), result


def edit(files, old, new, name="scan.wh"):
    return {**files, name: changed(files[name], old, new)}


def check_trace(wheel, full):
    check(wheel, full)
    value = "        let value: Text ≔ read!(src; keys[0])"
    rest = "        let rest: Seq[Text] ≔ gather!(src; [keys[i] | i ∈ indices(keys) ∧ i > 0], read)"
    mutations = [
        ("[value] ++ rest", "rest ++ [value]"),
        ("[value] ++ rest", "rest"),
        ("[value] ++ rest", "[value] ++ [value] ++ rest"),
        ("if 0 ∉ indices(keys)", "if 1 ∉ indices(keys)"),
        (value, value.replace("value", "_") + "\n" + value),
        (value + "\n" + rest, rest + "\n" + value),
        (value, value.replace("keys[0]", '"fixed"')),
        (rest, rest.replace("keys[i]", "keys[0]")),
        (value, value.replace("read!(src; keys[0])", "src!get(keys[0])")),
        (value, "        let _: Text ≔ src!get(keys[0])\n" + value),
    ]
    for old, new in mutations:
        check(wheel, edit(full, old, new), trace_error=True)
    return len(mutations)


def counterexamples(wheel, files, root):
    # 同じ公開宣言で、渡した関数の中と反復の中で一回ずつ操作を増やす。
    get = "    src!get(key)"
    read = "        let value: Text ≔ src!next(keys[i])?"
    twice = edit(files, get, "    let _: Text ≔ src!get(key)\n" + get)
    twice = edit(twice, read, read.replace("value", "_") + "\n" + read)
    for name, variant, rows in [
        ("repeat", twice, [("a AB vvvv", "gA gA gB gB ret [r1,r3]"),
                           ("u AB vvvv", "nA nA nB nB ret [r1,r3]")]),
        ("ignore", edit(files, "then ret out", "then out"),
         [("u AB ev", "nA nB ret [r1]"), ("u AB ee", "nA nB ret []")]),
        ("success", edit(files, "then fail out", "then ret out"), [("u AB bv", "nA ret []")]),
    ]:
        app = lower(variant)
        check(wheel, app)
        assert not verify(steps(variant)[1]), name
        compare_runs(compile_app(wheel, app, root / name), rows)


def compare(wheel, root):
    files = sources()
    full = lower(files)
    rejected = check_trace(wheel, full)
    assert verify(steps(files)[1])
    print(f"trace: accepted gather, rejected {rejected} mutations; until: 8 step outcomes matched")
    forward = lower(files, forward=True)
    check(wheel, forward, trace_error=True)
    clause = "    trace result = [ read!(src; keys[i]) | i ∈ indices(keys) ]\n"
    no_trace = edit(forward, clause, "", "scan.spec.wh")
    check(wheel, no_trace)
    print("forward recursion: rejected trace, accepted without trace")
    for label, app in [("head", full), ("forward without trace", no_trace)]:
        for direct in (False, True):
            name = label + (" direct" if direct else " default")
            binary = compile_app(wheel, app, root / name, direct)
            all_rows = compare_runs(binary, cases("a"))
            early_rows = compare_runs(binary, cases("u"))
            controls = compare_runs(binary, [
                ("a AB vvvv", "gA gB ret [r0,r1]"), ("u AB vvvv", "nA nB ret [r0,r1]"),
                ("u AB ev", "nA ret []"), ("u AB ee", "nA ret []"), ("u AB bv", "nA fail []"),
            ])
            withheld(binary, "a", "v", "gB ret [r0,r1]")
            withheld(binary, "u", "v", "nB ret [r0,r1]")
            withheld(binary, "u", "e", "ret []")
            print(f"{name}: all {all_rows}, until {early_rows}, {controls} controls, 3 delayed replies")
    counterexamples(wheel, files, root)
    print("4 counterexamples accepted and observed; all 3 changes to until failed the step check")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--wheel", type=Path, default=HERE.parents[2] / "tmp/wheel/wheel",
                        help="固定した wheel1 をビルドする処理系")
    args = parser.parse_args()
    with TemporaryDirectory() as folder:
        root = Path(folder)
        trial = root / "trial"
        build(args.wheel.resolve(), snapshot(root), trial)
        compare(trial, root)


if __name__ == "__main__":
    main()
