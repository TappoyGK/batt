"""第10章の let の注釈、組の分解、同じ断片を読むときの文字数を照合する。"""
from collections import Counter
import re

from check_errors import first, impossible
from check_inference import Conflict, NeedAnnotation, check
from check_notation import BLOCK, LITERAL, ROOT, examples
from check_review import document


def fields(pattern):
    """草案にある一段の組を分ける。型の中のコンマは区切りにしない。"""
    start = depth = 0
    for i, char in enumerate(pattern):
        if char in "([{":
            depth += 1
        elif char in ")]}":
            depth -= 1
        elif char == "," and not depth:
            yield pattern[start:i].strip()
            start = i + 1
    yield pattern[start:].strip()


def annotations(pattern):
    # 第1章の文字と、第6章・第18章の例で使っているケースの形だけを扱う。
    if re.fullmatch(r"ledger\.(?:Ok|Yen\(\w+\))|(?:Code|Ok)\(\w+\)|Parsed\(\w+, \w+\)", pattern):
        return "case", ()
    pair = pattern.startswith("(") and pattern.endswith(")")
    slots = list(fields(pattern[1:-1])) if pair else [pattern]
    types = []
    for slot in slots:
        name, colon, typ = slot.partition(":")
        if not (re.fullmatch(r"\w+", name.strip()) and colon and typ.strip()):
            raise NeedAnnotation(slot.strip())
        types.append(typ.strip())
    return ("tuple" if pair else "single"), tuple(types)


def declarations():
    counts = Counter()
    for path, start, block in examples():
        for line, source in enumerate(block.splitlines(), start):
            code = LITERAL.sub("", source)
            if match := re.search(r"\blet\s+(.+?)\s*≔", code):
                try:
                    kind, _ = annotations(match[1])
                except NeedAnnotation as exc:
                    raise AssertionError((path, line, source)) from exc
                counts[kind] += 1
    assert annotations("Code(n)") == ("case", ())
    for missing in ("x", "_", "(i, total: ℕ)", "(i: ℕ, total)", "(_: Text, rest)"):
        try:
            annotations(missing)
        except NeedAnnotation:
            continue
        raise AssertionError(missing)
    assert annotations("(xs: Seq[T], f: fn(T, T): T)")[1] == ("Seq[T]", "fn(T, T): T")
    assert all(counts[kind] for kind in ("single", "tuple", "case"))
    print("let occurrences:", dict(counts), "5 omissions rejected")


def tuple_order():
    pattern, = re.findall(r"let (\(.*?\)) ≔ span\(c, isNamePart\)", document("05-control"))
    _, expected = annotations(pattern)
    assert expected == ("Text", "Chars")
    for actual in (expected, expected[::-1]):
        try:
            check(actual, expected)
        except Conflict:
            assert actual == ("Chars", "Text")
        else:
            assert actual == ("Text", "Chars")
    # 同じ型どうしの取り違えは型で判定できない。
    _, same = annotations("(a: Text, b: Text)")
    check(same[::-1], same)
    print("span: reversed types rejected, same types indistinguishable")


def if_let():
    # 値がある枝に入ってからの所属違反が、不在側へ回らないことを確認する。
    def positive(x):
        return "bound" if x > 0 else "violation"

    assert first([], impossible, lambda: "absent") == "absent"
    assert first([0], positive, impossible) == "violation"
    assert first([1], positive, impossible) == "bound"
    print("if let: absent, violation and positive value distinguished")


def reading():
    def measure(module, name, annotation, count, expected):
        root = ROOT / "examples" / module
        test = (root / "tests" / (name + ".test.wh")).read_text(encoding="utf-8")
        spec = (root / (name + ".spec.wh")).read_text(encoding="utf-8")
        lines = [s.strip() for s in test.splitlines() if s.strip().startswith("let ")][:count]
        assert len(lines) == count and all(annotation in s for s in lines)
        if name == "health":
            block, = (b for b in BLOCK.findall(document("10-inference")) if b.startswith("let start:"))
            assert block.splitlines() == lines
        decls = [s.strip() for s in spec.splitlines() if s.startswith(("type ", "fn "))]
        plain = [s.replace(annotation, "", 1) for s in lines]
        sizes = tuple(len("\n".join(group)) for group in (lines, plain, plain + decls))
        assert sizes == expected, (name, sizes)
        print(name, "characters (explicit, inferred, inferred with declarations):", sizes)

    measure("overload", "health", ": c.Health", 3, (126, 96, 243))
    measure("platform", "players", ": p.Player", 2, (57, 37, 72))


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Run without -O so that assertions are checked.")
    declarations()
    tuple_order()
    if_let()
    reading()
