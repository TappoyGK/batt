"""現行の fold、途中の ret 禁止、fold を使わない記述を同じ版の wheel1 で比較する。"""
import argparse
from collections import Counter
from itertools import product
import re
import subprocess
from pathlib import Path
from tempfile import TemporaryDirectory
from unittest.mock import patch

import check_fold_effects as feed
import check_fold_tx as ledger
from probe_control import invoke
from check_lexical import scan
from check_local_fn import Declaration, LocalReader, lift, run
from check_declarations import FileReader

HERE = Path(__file__).resolve().parent
REV = "5ab053749e09e03e21813c445c19f1f13fe91aac"


def git_file(name):
    return subprocess.check_output(["git", "show", REV + ":wheel/" + name], cwd=HERE)


def compiler(root):
    for name in ("wheel1.c", "runtime.c", "host.c", "app.c", "search.c"):
        (root / name).write_bytes(git_file("bootstrap/" + name))
    for name in ("allocator.c", "include/wheel.h", "include/platform.h", "include/transaction.h"):
        target = root / name
        target.parent.mkdir(exist_ok=True)
        target.write_bytes(git_file("wheel1/" + name))
    wheel = root / "wheel"
    subprocess.run(["clang", "-std=c23", "-O0", "-DWHEEL_HOST", "-include", root / "wheel1.c",
                    root / "host.c", "-o", wheel], check=True, timeout=180)
    return wheel


def sites():
    names = subprocess.check_output(["git", "ls-tree", "-r", "--name-only", "--full-tree", REV, "wheel/wheel1"],
                                    cwd=HERE, text=True).splitlines()
    for path in names:
        if not path.endswith(".wh"):
            continue
        raw = git_file(path.removeprefix("wheel/"))
        if b"fold" not in raw:
            continue
        tokens = list(scan(raw))
        words = [t.spelling for t in tokens]
        lines = raw.splitlines()
        stack, close = [], {}
        for i, w in enumerate(words):
            if w in ("{", "(", "["):
                stack.append(i)
            elif w in ("}", ")", "]"):
                close[stack.pop()] = i
        for i, word in enumerate(words):
            if word != "fold" or words[i + 1] != "(":
                continue
            header = close[i + 1] + 1
            left = close[header] + 1
            assert words[left] == "{"
            body = words[left + 1:close[left]]
            before = lines[tokens[i].line - 1].decode().split("fold (")[0]
            discard = re.search(r"let\s+_\s*:.*≔\s*$", before) is not None
            yield path, tokens[i].line, words[i + 2:header - 1], body, discard


def measure(details):
    counts = Counter()
    discard = 0
    for path, line, header, body, unused in sites():
        kind = "single" if header.count("≔") == 1 else "multiple"
        exit_kind = ("ret" if "ret" in body else "") + ("?" if "?" in body else "") or "normal"
        counts[kind, exit_kind] += 1
        discard += unused
        if details:
            print(f"{path}:{line}", kind, exit_kind, "discard" if unused else "")
    assert sum(counts.values()) == 660 and discard == 10
    for name, expected in (("single", [345, 109, 56, 30]), ("multiple", [27, 20, 42, 31])):
        row = [counts[name, label] for label in ("normal", "ret", "?", "ret?")]
        assert row == expected, row
        print(name, row)
    print("discard", discard)


def examples():
    doc = (HERE / "fold-choice.md").read_text(encoding="utf-8")
    test = dict(re.findall(r"^### \x60(\w+)\x60[^\n]*\n\n\x60{3}wheel\n(.*?)^\x60{3}$", doc, re.M | re.S))
    assert set(test) == {"localQuery", "position", "localBatch", "flagBatch", "reduce", "localUntil"}
    # 比較用。入力は三通りとも同じにする。
    test["originalQuery"] = """fn locate(xs: Seq[ℤ]): ℕ or none {
    let _: ℕ ≔ fold (n: ℕ ≔ 0) (i ∈ indices(xs)) {
        if xs[i] < 0 then n
        else if xs[i] = 1 then ret n
        else n + 1
    }
    none
}
"""
    test["flagQuery"] = """fn locate(xs: Seq[ℤ]): ℕ or none {
    let (index: ℕ, found: Bool) ≔ fold (n: ℕ ≔ 0, done: Bool ≔ false) (i ∈ indices(xs)) {
        if done ∨ xs[i] < 0 then (n, done)
        else if xs[i] = 1 then (n, true)
        else (n + 1, false)
    }
    if found then index else none
}
"""
    test["flagUntil"] = """impl fn until(src: port.Feed; keys: Seq[Text]): Seq[Text] or none !{src!next} {
    let (answer: Seq[Text], _: Bool) ≔ fold (out: Seq[Text] ≔ [], done: Bool ≔ false) (i ∈ indices(keys)) {
        if done then (out, true)
        else
            let value: Text ≔ src!next(keys[i])?
            if value = "end" then (out, true)
            else if value = "bad" then fail out
            else (out ++ [value], false)
    }
    answer
}
"""
    test["localGather"] = """impl fn gather(
    src: port.Feed;
    keys: Seq[Text],
    read: fn(f: port.Feed; key: Text): Text !{f!get}
        may fail
): Seq[Text] !{src!get} {
    fn walk(s: port.Feed; i: ℕ, out: Seq[Text]): Seq[Text] !{s!get} {
        if i ∉ indices(keys) then out
        else
            let value: Text ≔ read!(s; keys[i])
            walk!(s; i + 1, out ++ [value])
    }
    walk!(src; 0, [])
}
"""
    return test


def query(wheel, test):
    rows = []
    for n in range(7):
        for xs in product((-1, 0, 1), repeat=n):
            fields = [x for x in xs if x >= 0]
            index = fields.index(1) if 1 in fields else -1
            rows.append((xs, f"ret {index}"))
    for kind in ("original", "flag", "local"):
        code = """impl fn visit(xs: Seq[ℤ]): ℤ {
    if let i: ℕ ≔ locate(xs) then i else −1
}

""" + test[kind + "Query"]
        if kind == "local":
            code += "\n" + test["position"]
        files = {"pair.spec.wh": "fn visit(xs: Seq[ℤ]): ℤ\n", "pair.wh": code}
        r = invoke(wheel, files)
        assert r.returncode == 0, (r.stdout, r.stderr)
        for direct in (False, True):
            run(wheel, files, rows, direct)
        print("query", kind, len(rows), "× 2", r.stdout.strip())


def variant(kind, test, trace=True):
    files = feed.sources()
    original = files["scan.wh"]
    start = original.index("impl fn gather(")
    end = original.index("impl fn until(")
    if kind != "original":
        gather = test.get(kind + "Gather", original[start:end])
        until = test[kind + "Until"]
        files["scan.wh"] = original[:start] + gather + "\n" + until
    if not trace:
        files["scan.spec.wh"], n = re.subn(r"    trace .*\n", "", files["scan.spec.wh"])
        assert n == 1
    return files


def recursion(test, trace=True):
    files = variant("original", test, trace)
    src = feed.lower(files, True)["scan.wh"]
    files["scan.wh"] = src[:src.index("impl fn until(")] + test["localUntil"]
    return files


def canonical(files):
    """gather → each の一形だけを認識する。引数と本体の名前はこの実験のものに固定。"""
    prefix, tail = files["scan.wh"].split("impl fn until(")
    _, entry, step = FileReader(prefix.encode()).unit(".wh").declarations
    if (entry.name, step.name) != ("gather", "each") or step.contracts:
        return None
    types, params, returns = entry.signature
    if step.signature != (types, (*params, (":", "i", "ℕ"), (":", "out", returns[1])), returns):
        return None
    call = ("call!", "each", ("effects", "src"), "keys", "read")
    if entry.body != ("body", ("tail", (*call, "0", ("seq",)))):
        return None
    match step.body:
        case ("body", ("tail", ("if", ("∉", "i", ("call", "indices", "keys")),
              ("body", ("tail", "out")),
              ("body", ("let", (":", "value", "Text"), expr), ("tail", again))))):
            if again != (*call, ("+", "i", "1"), ("++", "out", ("seq", "value"))):
                return None
        case _:
            return None
    if expr not in (("call!", "read", ("effects", "src"), ("index", "keys", "i")),
                    ("call!", "read", ("effects", "src"), '"x"'),
                    ("call!", ("!", "src", "get"), ("index", "keys", "i"))):
        return None
    # 式は元のものを残す。trace が期待する操作やキーをここで埋めてはならない。
    read, = re.findall(r"^        let value: Text ≔ (.+)$", prefix, re.M)
    head = prefix.split("    each!(", 1)[0]
    code = head + """    fold (out: Seq[Text] ≔ []) (i ∈ indices(keys)) {
        let value: Text ≔ """ + read + """
        out ++ [value]
    }
}

impl fn until(""" + tail
    return {**files, "scan.wh": code}


def verify(wheel, test):
    def expect(files, diagnostic):
        r = invoke(wheel, files)
        assert r.returncode == 1 and diagnostic in r.stderr, (r.stdout, r.stderr)

    book = ledger.examples()[0]
    expect({**book, "scan.wh": test["localBatch"]}, "effect: tx")
    expect(variant("local", test, False), ": type")
    raw = recursion(test)
    expect(raw, "contract: trace")
    assert invoke(wheel, canonical(raw)).returncode == 0
    for old, new in (("keys[i]", '"x"'), ("read!(src; keys[i])", "src!get(keys[i])")):
        bad = {**raw, "scan.wh": raw["scan.wh"].replace(old, new, 1)}
        expect(canonical(bad), "contract: trace")
    for old, new in (("i + 1", "i + 2"), ("out ++ [value]", "[value] ++ out"),
                     ("read, 0, []", "read, 1, []"),
                     ("let value:", "let _: Text ≔ read!(src; keys[i])\n        let value:")):
        assert canonical({**raw, "scan.wh": raw["scan.wh"].replace(old, new, 1)}) is None
    print("trace: original recursion rejected, recovered accepted; six mutations excluded")


def looped(path, name):
    c = (path / "app.c").read_text(encoding="utf-8")
    decl, = (s for s in c.splitlines() if s.endswith(" // scan." + name))
    header = decl.split(");")[0] + ")"
    body = c.split(header + " {\n", 1)[1].split("\n}", 1)[0]
    assert "for (;;) {" in body and "continue;" in body


def bounded_reduce(code):
    """i を一つ進める局所再帰をこの例の型と構文木に限って認識する。"""
    fn, = LocalReader(code).unit(".wh").declarations
    match fn.body:
        case ("body", Declaration() as step, ("tail", ("call", name, "0", "start"))):
            pass
        case _:
            return None
    if name != "walk" or step.name != name or step.contracts or step.signature != (
            (), ("parameters", (":", "i", "ℕ"), (":", "out", "B")), ("returns", "B", ("limit",))):
        return None
    next_value = ("call", "f", "out", ("index", "xs", "i"))
    if step.body != ("body", ("tail", ("if", ("∈", "i", ("call", "indices", "xs")),
                                      ("body", ("tail", ("call", name, ("+", "i", "1"), next_value))),
                                      ("body", ("tail", "out"))))):
        return None
    return code.split("    fn walk(")[0] + "    fold (out: B ≔ start) (i ∈ indices(xs)) { f(out, xs[i]) }\n}\n"


def stops(wheel, code):
    def probe(expression, extra="", expect="accept"):
        source = f"""impl fn visit(xs: Seq[ℤ]): ℤ {{
    {expression}
}}

proof stops(xs: Seq[ℤ])
    post visit(xs)↓
{{
    assert true
}}

{extra}
"""
        package = {"pair.spec.wh": "fn visit(xs: Seq[ℤ]): ℤ\n", "pair.wh": source}
        r = invoke(wheel, package)
        assert r.stdout.startswith(expect), (r.stdout, r.stderr)
        if expect == "accept":
            assert "proof pair.stops " in r.stdout
        return r

    probe("∑(i ∈ indices(xs)) xs[i]")
    probe("fold (n: ℤ ≔ 0) (i ∈ indices(xs)) { n + xs[i] }")
    probe("""fn walk(i: ℕ, n: ℤ): ℤ {
        if i ∈ indices(xs) then walk(i + 1, n + xs[i]) else n
    }
    walk(0, 0)""")
    expr = "reduce(xs, 0, (n, x) ↦ n + x)"
    raw = probe(expr, code, "reject unproven")
    assert "recursive call ends" in raw.stderr
    transformed = bounded_reduce(code)
    probe(expr, transformed)
    assert bounded_reduce(code.replace("i + 1", "i + 2")) is None
    assert bounded_reduce(code.replace("walk(0, start)", "walk(1, start)")) is None
    negative = probe(expr.replace("n + x", "spin(n + x)"),
                     transformed + "\nfn spin(x: ℤ): ℤ { spin(x) }\n", "reject contract")
    assert "contract: ↓" in negative.stderr
    print("termination: direct sum, fold, concrete recursion, recovered reduce OK; raw reduce unproven")


def run_io(root, wheel, test):
    def support(dest):
        for f in ("allocator.c", "include/wheel.h", "include/platform.h"):
            (dest / Path(f).name).write_bytes((root / f).read_bytes())
    book, _, helper, body = ledger.examples()
    wanted = ledger.expected(body, "batch")
    variants = [
        ("original", variant("original", test), book["scan.wh"]),
        ("flag", variant("flag", test), test["flagBatch"]),
        ("recursive", recursion(test, False), helper),
        ("recovered", canonical(recursion(test)), lift(test["localBatch"])[0]),
    ]
    for kind, files, scan in variants:
        for direct in (False, True):
            path = root / ("run" + kind + str(direct))
            with patch.object(feed, "support", support):
                binary = feed.compile_app(wheel, files, path / "feed", direct)
            results = [feed.compare_runs(binary, feed.cases(mode)) for mode in "au"]
            binary = ledger.compile_app(wheel, {**book, "scan.wh": scan}, path / "book", root, direct)
            data = "".join(k + "\n" for k in wanted)
            out = subprocess.check_output([binary], input=data, text=True, timeout=30)
            for (k, want), got in zip(wanted.items(), out.splitlines(), strict=True):
                assert want == got, (kind, k, want, got)
            if kind == "recursive":
                looped(path / "feed", "walk")
                looped(path / "feed", "each")
                looped(path / "book", "run")
            print(kind, direct, *results, len(wanted))


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--sites", action="store_true", help="固定版の全箇所をファイル名と行番号付きで表示する")
    args = parser.parse_args()
    measure(args.sites)
    test = examples()
    with TemporaryDirectory() as folder:
        root = Path(folder)
        wheel = compiler(root)
        verify(wheel, test)
        stops(wheel, test["reduce"])
        query(wheel, test)
        run_io(root, wheel, test)
