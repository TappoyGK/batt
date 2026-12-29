"""公開した trace と一段の呼び出し・出口を照合する。wheel1 には提案の契約を渡さない。"""
import argparse
from dataclasses import dataclass, replace
from pathlib import Path
import re
from tempfile import TemporaryDirectory

from check_fold_effects import FoldReader, HERE, changed, sources, cases, lower, compile_app, compare_runs
from check_premises import build, snapshot
from evaluation import Evaluation, Propagate, fail, normal, receive


class Unproved(Exception):
    pass


def require(ok, why):
    if not ok:
        raise Unproved(why)


class TraceReader(FoldReader):
    """例の末尾の二形式だけを追加する。旧形式と関数型は既存の構文解析器で読む。"""
    def contracts(self, *, in_type=False, proof=False):
        start = self.i
        if not in_type and not proof and self.eat("\n"):
            prefix = ()
            if self.eat("may"):
                self.take("fail")
                self.take("\n")
                prefix = (("may", "fail"),)
            if self.at() == "trace" and self.at(1) != "result":
                self.take()
                return prefix + (("trace", self.expr()),)
            self.i = start
        return super().contracts(in_type=in_type, proof=proof)


class Response(Evaluation):
    """既存の let、?、ret、fail の規則で、指定した一つの仮想応答を受ける。"""
    def expr(self, node, env):
        match node:
            case ("response",):
                return self.reply
            case ("text", s):
                return normal(s)
            case ("seq", *items):
                return normal(tuple(receive(self.expr(x, env)) for x in items))
            case ("++", a, b):
                return normal(receive(self.expr(a, env)) + receive(self.expr(b, env)))
        return super().expr(node, env)


SEQ = ("apply", "Seq", "Text")
REPLY = ("response",)
DIRECT = ("call!", ("!", "src", "get"), "key")


@dataclass(frozen=True)
class Rule:
    target: str
    body: tuple
    literals: frozenset = frozenset()

    def step(self, prefix, reply):
        ev = Response()
        ev.reply = reply
        try:
            end = ev.body(self.body, (prefix,))
            return ("exit" if self.target == "src!get" else "next"), end
        except Propagate as p:
            return "exit", p.args[0]


def direct(body):
    require(len(body) == 2, "number of calls")
    kind, call = body[1]
    require(call == DIRECT, "target or argument")
    return Rule("src!get", ("body", (kind, REPLY)))


def scan(expr):
    """正規化した呼び出しの後は、応答と既存の列だけを使える。"""
    require(expr[0] == "fold", "fold expected")
    _, states, i, domain, body = expr
    require(len(states) == 1 and states[0][1:] == (SEQ, ("seq",)), "initial state")
    out = states[0][0]
    require(domain == ("call", "indices", "keys"), "domain")
    require(len(body) == 3 and body[1][0] in ("let", "let?"), "number of calls")
    tag, pattern, call = body[1]
    require(pattern[0] == ":" and pattern[2] == "Text", "response type")
    v = pattern[1]
    require(len({out, i, v, "src", "keys", "read", "_"}) == 7, "binding")
    key = ("index", "keys", i)
    if call == ("call!", ("!", "src", "next"), key):
        target = "src!next"
        require(tag == "let?", "absence")
    elif call == ("call!", "read", ("effects", "src"), key):
        target = "read"
        require(tag == "let", "nonoptional")
    else:
        raise Unproved("target or argument")

    literals = set()

    def pure(node):
        # この範囲なら未知の文字列の分割は、両側の全リテラルと残り一種類で尽くせる。
        match node:
            case ("body", (("tail" | "ret" | "fail") as kind, term)):
                return "body", (kind, pure(term))
            case ("if", ("=", left, str(s)), yes, no) if left == v and re.fullmatch(r'"[^"\\]*"', s):
                literals.add(s[1:-1])
                return "if", ("=", ("local", 1), ("text", s[1:-1])), pure(yes), pure(no)
            case ("++", a, b):
                return "++", pure(a), pure(b)
            case ("seq", x) if x == v:
                return "seq", ("local", 1)
            case ("seq",):
                return node
            case _ if node == out:
                return "local", 0
        raise Unproved("unproved step")

    _, last = pure(("body", body[-1]))
    return Rule(target, ("body", (tag, pattern, REPLY), last), frozenset(literals))


def gather(expr):
    # 旧形式は全位置で read を一度呼んで列に追記する。仮引数の中には立ち入らない。
    match expr:
        case ("seq", ("call!", "read", ("effects", "src"), ("index", "keys", i)),
              ("|", ("∈", j, ("call", "indices", "keys")))) if i == j:
            return Rule("read", ("body", ("let", (":", "x", "Text"), REPLY),
                                 ("tail", ("++", ("local", 0), ("seq", ("local", 1))))))
    raise Unproved("gather contract")


def compare(expected, actual):
    require(expected.target == actual.target, "target or argument")
    prior = (object(),)  # 任意の既処理列を一つの記号で置く。分解する式は受理しない。
    replies = [normal(v) for v in sorted(expected.literals | actual.literals) + [object()]]
    if expected.target == "src!next":
        replies.append(normal())
    for response in replies + [fail(*x.values) for x in replies]:
        tag, result = expected.step(prior, response)
        other_tag, other = actual.step(prior, response)
        require(tag == other_tag, "continue or exit")
        require(result.failed == other.failed, "ret or fail")
        require(result.values == other.values, "returned value")


def public(source, original, *, reader=TraceReader):
    """この例の型・上限・既存契約を固定する。候補の追加は二つの trace だけ。"""
    original_unit = FoldReader(original.encode()).unit(".spec.wh")
    unit = reader(source.encode()).unit(".spec.wh")
    stripped = tuple(d if d.name == "gather" else replace(d, contracts=tuple(
        c for c in d.contracts if c[0] != "trace")) for d in unit.declarations)
    require(replace(unit, declarations=stripped) == original_unit, "changed interface")
    rules = {}
    for decl in unit.declarations:
        for kind, expr in decl.contracts:
            if kind == "trace":
                match decl.name:
                    case "fetch":
                        rules["fetch"] = direct(("body", ("tail", expr)))
                    case "until":
                        rules["until"] = scan(expr)
                        require(rules["until"].target == "src!next", "target or argument")
                    case "gather":
                        rules["gather"] = gather(expr)
    return rules


def provider(rules, original, implementation):
    specs = FoldReader(original.encode()).unit(".spec.wh").declarations
    impls = FoldReader(implementation.encode()).unit(".wh").declarations
    for spec, impl in zip(specs, impls, strict=True):
        require((spec.name, spec.signature) == (impl.name, impl.signature), "signature")
        if spec.name not in rules:
            continue  # trace の約束がない関数には、この照合を要求しない。
        if spec.name == "fetch":
            actual = direct(impl.body)
        else:
            require(len(impl.body) == 2 and impl.body[1][0] == "tail", "whole body")
            actual = scan(impl.body[1][1])
        compare(rules[spec.name], actual)


def client(rules, entry):
    """入口での呼び出しに代入。scan.wh を受け取らない。"""
    operations = {}
    for decl in FoldReader(entry.encode()).unit(".entry.wh").declarations:
        match decl.body:
            case ("body", ("tail", ("call!", (".", "scan", "gather"), ("effects", "src"),
                                    "keys", (".", "scan", "fetch")))):
                # read の実引数 fetch が応答をそのまま渡す一件の get と示せる場合だけ展開。
                if "fetch" in rules:
                    operations[decl.name] = rules["fetch"].target, rules["gather"]
            case ("body", ("tail", ("call!", (".", "scan", "until"), ("effects", "src"), "keys"))):
                if "until" in rules:
                    operations[decl.name] = rules["until"].target, rules["until"]
            case _:
                raise Unproved("unsupported entry")
    return operations


def predict(plan, keys, answers):
    # 応答を入力として契約から予測する。呼び出しを記録してから次の応答を要求する。
    op, rule = plan
    out = ()
    calls = []
    answers = iter(answers)
    for key in keys:
        calls.append((op, key))
        reply = next(answers, None)
        if reply is None:  # 検証器が応答を保留中。wheel の不在は normal() または fail()。
            return calls, None
        tag, end = rule.step(out, reply)
        if tag == "exit":
            return calls, end
        out = receive(end)
    return calls, normal(out)


def predictions(plans, mode, *, check_previous=True):
    # 既存の C 側の試験用入力を再利用。答えは trace から毎回計算する。
    for row, previous in cases(mode):
        _, keys, replies = row.split()
        replies = replies.strip("-")
        answers = []
        for i, code in enumerate(replies):
            send = fail if code.isupper() else normal
            c = code.lower()
            token = {"e": "end", "b": "bad"}.get(c, f"r{i}")
            answers.append(send() if c == "n" else send(token))
        calls, end = predict(plans["all" if mode == "a" else "until"], keys.strip("-"), answers)
        prefix = "".join({"src!get": "g", "src!next": "n"}[op] + k + " " for op, k in calls)
        result = "none" if not end.values else "[" + ",".join(receive(end)) + "]"
        expected = prefix + ("fail " if end.failed else "ret ") + result
        if check_previous:
            assert previous == expected, (row, previous, expected)
        yield row, expected


def rejects(reason, function, *args):
    try:
        function(*args)
    except Unproved as exc:
        assert str(exc) == reason, (reason, str(exc))
        return
    raise AssertionError(reason)


def test(header, files):
    original, body, entry = (files[k] for k in ("scan.spec.wh", "scan.wh", "main.entry.wh"))
    rules = public(header, original)
    plans = client(rules, entry)
    # 一方の宣言がない場合、それに依存しない側だけは数えられる。
    before = public(original, original)
    without_get = public(changed(header, "    trace src!get(key)\n", ""), original)
    without_next = public(header.split("    trace fold")[0], original)
    assert not client(before, entry)
    assert set(client(without_get, entry)) == {"until"}
    assert set(client(without_next, entry)) == {"all"}
    plan = plans["until"]
    a = [("src!next", "A")]
    ab = a + [("src!next", "B")]
    assert predict(plan, "AB", []) == (a, None)
    assert predict(plan, "AB", [normal("x")]) == (ab, None)
    assert predict(plan, "AB", [normal("end")]) == (a, normal(()))
    assert predict(plan, "AB", [fail()]) == (a, fail())
    assert predict(plan, "AB", [normal()]) == (a, normal())
    print("client: partial headers, two pending prefixes and three exits OK")

    provider(rules, original, body)
    get = "    src!get(key)"
    item = "        let value: Text ≔ src!next(keys[i])?"
    mutations = [
        (get, "    let _: Text ≔ src!get(key)\n" + get, "number of calls"),
        (get, "    ret src!get(key)", "ret or fail"),
        (item, item.replace("value", "_") + "\n" + item, "number of calls"),
        (item, item.replace("keys[i]", '"A"'), "target or argument"),
        (item, item[:-1], "absence"),
        ("then ret out", "then out", "continue or exit"),
        ("then fail out", "then ret out", "ret or fail"),
        ('"end"', '"other"', "continue or exit"),
        ("else out ++ [value]", "else [value] ++ out", "returned value"),
        ("then ret out", "then ret []", "returned value"),
        ("then ret out", "then ret out ++ [value]", "returned value"),
        ("read!(src; keys[i])", "src!get(keys[i])", "target or argument"),
    ]
    for old, new, reason in mutations:
        rejects(reason, provider, rules, original, changed(body, old, new))
    # 約束を外した関数の変更だけが trace の照合から外れる。
    extra_get = changed(body, get, "    let _: Text ≔ src!get(key)\n" + get)
    overread = changed(body, "then ret out", "then out")
    provider(without_get, original, extra_get)
    provider(without_next, original, overread)
    rejects("number of calls", provider, without_next, original, extra_get)
    rejects("continue or exit", provider, without_get, original, overread)
    print(f"provider: three functions matched, {len(mutations)} mutations rejected")

    moved = public(changed(header, '"end"', '"done"'), original)
    rejects("continue or exit", provider, moved, original, body)
    provider(moved, original, changed(body, '"end"', '"done"'))
    new_plan = client(moved, entry)["until"]
    assert predict(new_plan, "AB", [normal("end"), normal("done")]) == (ab, normal(("end",)))
    print("changed delimiter: old provider rejected, matching provider and client OK")
    return plans


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--wheel", type=Path, help="指定時は固定版の wheel1 で C との照合も行う")
    args = parser.parse_args()
    doc = (HERE / "fold-trace.md").read_text(encoding="utf-8")
    header, = re.findall(r"^### scan\.spec\.wh\n\n```wheel\n(.*?)^```$", doc, re.M | re.S)
    files = sources()
    plans = test(header, files)
    rows = [row for mode in ("a", "u") for row in predictions(plans, mode)]
    print(f"public predictions vs independent expectations: {len(rows)} OK")
    # 先の反例の一つを、今度は意図的に公開仕様とする。旧挙動に固定した検査器では通らない。
    revised = public(changed(header, "then fail accepted", "then ret accepted"), files["scan.spec.wh"])
    revised_files = {**files, "scan.wh": changed(files["scan.wh"], "then fail out", "then ret out")}
    provider(revised, files["scan.spec.wh"], revised_files["scan.wh"])
    updated = list(predictions(client(revised, files["main.entry.wh"]), "u", check_previous=False))
    differences = sum(a != b for a, b in zip(updated, cases("u"), strict=True))
    assert differences == 1550
    print(f"revised contract: {differences} different exits")
    if args.wheel:
        with TemporaryDirectory() as folder:
            root = Path(folder)
            wheel = root / "trial"
            build(args.wheel.resolve(), snapshot(root), wheel)
            # 固定版が読める元のヘッダーと、照合済みの本体を再帰に展開して実行する。
            for direct_mode in (False, True):
                binary = compile_app(wheel, lower(files), root / str(direct_mode), direct_mode)
                print(f"public predictions vs C (direct={direct_mode}): {compare_runs(binary, rows)} OK")
            binary = compile_app(wheel, lower(revised_files), root / "revised")
            print(f"revised contract vs C: {compare_runs(binary, updated)} OK")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Run without -O so that assertions are checked.")
    main()
