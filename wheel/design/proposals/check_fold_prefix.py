"""途中終了する trace の記法と、公開した fold から読める動作を照合する。"""
import argparse
from itertools import product
from pathlib import Path
import re
from tempfile import TemporaryDirectory

from check_fold_trace import (
    HERE, SEQ, TraceReader, Unproved, changed, client, compare, normal, fail,
    predict, predictions, provider, public, scan, rejects, require, sources,
)
from check_fold_effects import compile_app, compare_runs, lower
from check_premises import build, snapshot
from check_expressions import BINARY
from check_lexical import scan as tokens


class PrefixReader(TraceReader):
    """trace [ let ... ] as ... { ... } を、前案の fold の構文木に直す。"""
    def expr(self, *, element=False):
        if not (self.at() == "[" and self.at(1) == "let"
                and self.tokens[self.i - 1].spelling == "trace"):
            return super().expr(element=element)
        self.take("[")
        self.take("let")
        binding = self.binding()
        _, pattern, _ = binding
        require(pattern[0] == ":" and pattern[2] == "Text", "response type")
        reply = pattern[1]
        self.take("|")
        i = self.name()
        self.take("∈")
        domain = self.expr()
        self.take("]")
        self.take("as")
        prior = self.name()
        self.take("{")

        def alternatives(node):
            match node:
                case ("∨", a, b):
                    return alternatives(a) | alternatives(b)
                case ("=", name, str(s)) if name == reply and re.fullmatch(r'"[^"\\]*"', s):
                    return {s}
            raise Unproved("guard")

        append = ("++", prior, ("seq", reply))
        clauses = {}
        while self.at() != "}":
            guard = alternatives(self.operation(BINARY["⇒"][0] + 1))
            require(guard.isdisjoint(clauses), "overlap")
            self.take("⇒")
            kind = self.take() if self.at() in ("ret", "fail") else "tail"
            value = self.expr()
            require(value in (prior, append), "prefix")
            for token in guard:
                clauses[token] = ("body", (kind, value))
            if self.at() != "}":
                self.take("\n")
        self.take("}")
        # 条件の記述順に依存させない。条件に当たらない応答は末尾に加えて続行する。
        step = ("tail", append)
        for token in sorted(clauses):
            step = ("tail", ("if", ("=", reply, token), clauses[token], ("body", step)))
        return "fold", ((prior, SEQ, ("seq",)),), i, domain, ("body", binding, step)


def read(source, original):
    return public(source, original, reader=PrefixReader)


OTHER = object()
PRIOR = (object(),)


def transition(rule, value):
    # 比較する文字列以外はすべて同じ経路。値があるときに正常か異常かで差がないことも調べる。
    step = rule.step(PRIOR, normal(value))
    require(rule.step(PRIOR, fail(value)) == step, "depends on failed")
    tag, end = step
    if tag == "next":
        require(not end.failed, "failed update")
        action = "next"
    else:
        action = "fail" if end.failed else "ret"
    (items,) = end.values
    # 列を分解しない一段だけを対象に、既処理部分と今回の応答の並びを取り出す。
    require(all(x is PRIOR[0] or x == value for x in items), "unrecognized output")
    shape = tuple("prior" if x is PRIOR[0] else "reply" for x in items)
    return action, shape


def fits(rule, *, allow_skip=False):
    """途中の出口だけを列挙する案と、読み飛ばしも指定できる案を比べる。"""
    append = ("next", ("prior", "reply"))
    if transition(rule, OTHER) != append:
        return False
    for value in rule.literals:
        action, shape = transition(rule, value)
        if action == "next":
            if shape != append and not (allow_skip and shape == ("prior",)):
                return False
        elif shape not in (("prior",), ("prior", "reply")):
            return False
    return True


def review(rule):
    """実装に依存せず、前案の trace fold から一段の動作を表示する。"""
    require(rule.target == "src!next", "unsupported operation")
    lines = ["keys の先頭から各位置 i で src!next(keys[i]) を一度呼ぶ。",
             "応答待ちの間は次を呼ばない。空列で始め、完走時は集めた列を正常に返す。",
             "文字列は正常・異常のどちらで届いても同じ扱い。"]
    for value in sorted(rule.literals) + [OTHER]:
        label = "その他の文字列" if value is OTHER else f'"{value}"'
        action, shape = transition(rule, value)
        column = " ++ ".join("これまでの列" if x == "prior" else "[今回の応答]" for x in shape) or "[]"
        if action == "next" and shape in (("prior",), ("prior", "reply")):
            detail = "加えずに次へ" if len(shape) == 1 else "列の末尾に加えて次へ"
        else:
            verb = {"next": "で次へ進む", "ret": "を返して正常終了", "fail": "を返して異常終了"}[action]
            detail = column + verb
        lines.append(f"  {label} → {detail}")
    for exit_name, send in (("ret", normal), ("fail", fail)):
        require(rule.step(PRIOR, send()) == ("exit", send()), "absence")
        lines.append(f"  {exit_name} none → {exit_name} none")
    return "\n".join(lines)


def exhaustive(header, short, original):
    # 二つの文字列について、続行・正常・異常 × 今回の応答を含めるかの全組合せ。
    # 前案、短い案、規則の逆順で同じ結果になることと、異なる契約を区別できることを照合する。
    old_start = header.split('        if reply = "bad"')[0]
    new_start = short.split('        reply = "end"')[0]
    options = [None, "skip", "ret", "fail", "ret +", "fail +"]
    variants = []
    for pair in product(options, repeat=2):
        cond, guards = "", []
        for s, option in zip(("bad", "end"), pair, strict=True):
            if option is None:
                continue
            add = " ++ [reply]" if option.endswith("+") else ""
            kind = "" if option == "skip" else option.split()[0] + " "
            cond += f'if reply = "{s}" then {kind}accepted{add}\n        else '
            guards.append(f'        reply = "{s}" ⇒ {kind}prior{add}\n')
        old = old_start + "        " + cond + "accepted ++ [reply]\n    }\n"
        rule = public(old, original)["until"]
        assert fits(rule) == ("skip" not in pair)
        assert fits(rule, allow_skip=True)
        for order in (guards, reversed(guards)):
            candidate = new_start + "".join(order) + "    }\n"
            compare(rule, read(candidate, original)["until"])
        for other in variants:
            try:
                compare(rule, other)
            except Unproved:
                continue
            raise AssertionError(pair)
        variants.append(rule)
    assert len(variants) == 36 and sum(map(fits, variants)) == 25
    assert len({review(rule) for rule in variants}) == 36
    print("25 exit-only, 36 with skip; both orders matched and all 630 pairs distinguished")


def verify(header, short, files):
    original, body, entry = (files[k] for k in ("scan.spec.wh", "scan.wh", "main.entry.wh"))
    old = public(header, original)["until"]
    rules = read(short, original)
    compare(old, rules["until"])
    provider(rules, original, body)
    assert fits(old)
    exhaustive(header, short, original)
    replies = list(predictions(client(rules, entry), "u"))
    print(f"prefix: {len(replies)} predictions matched")
    # 二つの条件が交われば、行順による優先順位を設けず拒否する。
    for guard in ('reply = "bad"', 'reply = "end" ∨ reply = "bad"'):
        rejects("overlap", read, changed(short, 'reply = "end"', guard), original)
    rejects("absence", read, changed(short, "keys[i])?", "keys[i])"), original)
    rejects("prefix", read, changed(short, "ret prior", "ret [reply]"), original)
    rejects("continue or exit", provider, rules, original, changed(body, "then ret out", "then out"))
    # 区切りまで結果に含める。呼び出し回数も終了の仕方も変わらない。
    include = read(changed(short, "ret prior", "ret prior ++ [reply]"), original)
    rejects("returned value", provider, include, original, body)
    updated = {**files, "scan.wh": changed(body, "then ret out", "then ret out ++ [value]")}
    provider(include, original, updated["scan.wh"])
    rows = list(predictions(client(include, entry), "u", check_previous=False))
    count = 0
    for (key, before), (k, after) in zip(replies, rows, strict=True):
        assert key == k and before.rsplit(" ", 1)[0] == after.rsplit(" ", 1)[0]
        count += before != after
    assert count == 1550
    print(f"include delimiter: {count} results changed, calls and exit kinds unchanged")
    return updated, rows


def skipping(header, short, skip, files):
    original = files["scan.spec.wh"]
    old = public(header, original)
    rules = public(skip, original)
    updated = changed(files["scan.wh"], "else out ++ [value]",
                      'else if value = "" then out\n        else out ++ [value]')
    provider(rules, original, updated)
    rejects("returned value", provider, old, original, updated)
    assert not fits(rules["until"]) and fits(rules["until"], allow_skip=True)
    extra = changed(short, '        reply = "end"', '        reply = "" ⇒ prior\n        reply = "end"')
    compact = read(extra, original)
    compare(rules["until"], compact["until"])
    provider(compact, original, updated)
    assert review(compact["until"]) == review(rules["until"])
    assert '"" → 加えずに次へ' in review(rules["until"])
    for contract, values in [(old, ("a", "", "b")), (rules, ("a", "b")), (compact, ("a", "b"))]:
        plan = client(contract, files["main.entry.wh"])["until"]
        calls, end = predict(plan, "ABCDE", map(normal, ("a", "", "b", "end", "c")))
        assert calls == [("src!next", k) for k in "ABCD"] and end == normal(values)
    print("skip empty: same four calls, different result, matched by the extra rule")
    # 既定で加えずに進む場合は、空行を特別扱いできても全体を表せない。
    keep = header.split('        if reply = "bad"')[0] + (
        '        if reply = "ok" then accepted ++ [reply] else accepted\n    }\n')
    only = public(keep, original)
    assert not fits(only["until"], allow_skip=True)
    plan = client(only, files["main.entry.wh"])["until"]
    calls, end = predict(plan, "ABC", map(normal, ("x", "ok", "end")))
    assert calls == [("src!next", k) for k in "ABC"] and end == normal(("ok",))
    assert 'その他の文字列 → 加えずに次へ' in review(only["until"])
    print("keep only ok: default skip cannot be expressed with finite literal guards")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--show", action="store_true", help="二つの公開契約から応答ごとの動作を表示する")
    parser.add_argument("--wheel", type=Path, help="区切りを含める例を固定版の wheel1 で実行する")
    args = parser.parse_args()
    doc = (HERE / "fold-trace.md").read_text(encoding="utf-8")
    header, = re.findall(r"^### scan\.spec\.wh\n\n```wheel\n(.*?)^```$", doc, re.M | re.S)
    prefix = header[:header.index("fn until(")]
    short, skip = [prefix + block for block in re.findall(r"^```wheel\n(fn until\(.*?)^```$", doc, re.M | re.S)]
    if args.show:
        # 第1節の宣言と空行を飛ばす変形だけを読む。提供側と C の入力は使わない。
        for title, example in (("第1節", header), ("空行を飛ばす場合", skip)):
            decl = TraceReader(example.encode()).unit(".spec.wh").declarations[-1]
            print(title)
            print(review(scan(dict(decl.contracts)["trace"])))
        if not args.wheel:
            return
    files = sources()
    for source in (header, short):
        clause = source[source.rindex("    trace"):]
        words = [t for t in tokens(clause.encode()) if t.kind not in ("NL", "EOF")]
        print(f"{len(clause.splitlines())} lines, {len(words)} tokens")
    updated, rows = verify(header, short, files)
    skipping(header, short, skip, files)
    if args.wheel:
        with TemporaryDirectory() as folder:
            root = Path(folder)
            wheel = root / "trial"
            build(args.wheel.resolve(), snapshot(root), wheel)
            for direct in (False, True):
                binary = compile_app(wheel, lower(updated), root / str(direct), direct)
                print(f"include delimiter vs C (direct={direct}): {compare_runs(binary, rows)} OK")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Run without -O so that assertions are checked.")
    main()
