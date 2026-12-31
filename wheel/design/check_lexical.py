"""wheel 言語仕様 01 の照合。引数を渡すと、そのファイルの字句と位置を表示する。"""
import argparse
from dataclasses import dataclass
from pathlib import Path
import re

from check_modules import SUPERSCRIPTS
from check_notation import ROOT, examples
from check_operators import Spot, reference


SPEC = (ROOT / "spec" / "01-lexical.md").read_text(encoding="utf-8")
WORDS, SIGNS, CASES = re.findall(r"^```text\n(.*?)^```$", SPEC, re.M | re.S)
KEYWORDS = frozenset(WORDS.split())
SYMBOLS = frozenset(SIGNS.split())
ESCAPES = dict(re.findall(r"^\| `\\(.)` \| U\+([A-F0-9]+) \|$", SPEC, re.M))
SYMBOL = "|".join(map(re.escape, sorted(SYMBOLS, key=len, reverse=True)))
TOKEN = re.compile(
    r"(?P<name>[A-Za-z][A-Za-z0-9]*)"
    rf"|(?P<step>[0-9]+⁻[{SUPERSCRIPTS}]+)"
    r"|(?P<decimal>[0-9]+\.[0-9]+)"
    r"|(?P<integer>[0-9]+)"
    r"|(?P<discard>(?<![A-Za-z0-9_])_(?![A-Za-z0-9_]))"
    rf"|(?P<symbol>{SYMBOL})"
)


@dataclass(frozen=True)
class Token:
    kind: str
    spelling: str
    start: int
    end: int
    line: int
    column: int


class Invalid(ValueError):
    def __init__(self, reason, offset, line=None, column=None):
        self.reason, self.offset = reason, offset
        self.line, self.column = line, column
        here = f"{line}:{column} " if line is not None else ""
        super().__init__(f"{here}byte {offset} {reason}")


def text_value(spelling):
    """字句検査済みの文字列の値。"""
    return re.sub(r"\\(.)", lambda m: chr(int(ESCAPES[m[1]], 16)), spelling[1:-1])


def quoted(line, start, error):
    i = start + 1
    while i < len(line):
        if line[i] == '"':
            return i + 1
        if line[i] == "\\":
            if i + 1 >= len(line) or line[i + 1] not in ESCAPES:
                raise error("escape", i)
            i += 2
        else:
            i += 1
    raise error("unterminated", start)


def scan(raw):
    try:
        source = raw.decode("utf-8")
    except UnicodeDecodeError as exc:
        prefix = raw[:exc.start].decode("utf-8")
        raise Invalid("UTF-8", exc.start, prefix.count("\n") + 1,
                      len(prefix.rpartition("\n")[2]) + 1) from None

    tokens = []
    base = 0
    # splitlines は LF と CR LF 以外の文字でも行を分けるため使わない。
    for row, part in enumerate(re.finditer(r"([^\r\n]*)(\r\n|\r|\n|$)", source), 1):
        line, newline = part.groups()
        offsets = [base]
        for c in line:
            offsets.append(offsets[-1] + len(c.encode("utf-8")))

        def error(reason, index):
            return Invalid(reason, offsets[index], row, index + 1)

        i = 0
        first = len(tokens)
        while i < len(line):
            if line[i] in " \t":
                i += 1
                continue
            if line.startswith("//", i):
                break
            if line[i] == '"':
                kind, j = "text", quoted(line, i, error)
            else:
                item = TOKEN.match(line, i)
                if item is None:
                    raise error("character", i)
                kind, j = item.lastgroup, item.end()
                if item[0] in KEYWORDS:
                    kind = "keyword"
                elif item[0] == ".":
                    kind = "select" if re.match(r"[A-Za-z]", line[j:j+1]) else "separator"
            tokens.append(Token(kind, line[i:j], offsets[i], offsets[j], row, i + 1))
            i = j
        if newline == "\r":
            raise error("CR", len(line))
        base = offsets[-1] + len(newline)
        if len(tokens) != first:
            tokens.append(Token("NL", newline, offsets[-1], base, row, len(line) + 1))
        if not newline:
            tokens.append(Token("EOF", "", base, base, row, len(line) + 1))
            break
    return tokens


def check_positions(tokens):
    """字句の分類とは分けて、単純な名前の位置と点の接続を検査する。"""
    prev = None
    for token, following in zip(tokens, tokens[1:]):
        def reject(reason):
            raise Invalid(reason, token.start, token.line, token.column)

        if token.kind == "select" and (prev is None or prev.kind == "NL" or prev.end != token.start):
            reject("detached selector")
        if token.kind == "separator" and following.start == token.end and following.kind not in ("NL", "EOF"):
            reject("missing space after dot")
        if token.kind in ("keyword", "discard"):
            if prev and (prev.kind == "select" or prev.spelling in {
                "!", "fn", "type", "record", "entity", "effect", "proof", "use", "as", "on", "fresh"
            }):
                reject("expected name")
            if token.kind == "discard" and (following.kind == "select" or
                                            (prev and prev.spelling in {"≔", "ret", "fail"})):
                reject("discard as value")
            if token.kind == "keyword" and (following.spelling == ":" or (prev and prev.spelling == "let")):
                reject("reserved word")
        prev = token


def expect_error(source, reason, offset, *, names=False):
    raw = source.encode() if isinstance(source, str) else source
    try:
        tokens = scan(raw)
        if names:
            check_positions(tokens)
    except Invalid as err:
        assert (err.reason, err.offset) == (reason, offset), (source, err)
        assert Spot(err.line, err.column) == reference(Spot(1, 1), raw[:offset].decode())
    else:
        raise AssertionError(source)


def check_tokens():
    def single(word):
        token, nl, end = scan(word.encode())
        assert token.spelling == word and nl.kind == "NL" and end.kind == "EOF"
        return token.kind

    assert len(KEYWORDS) == len(WORDS.split()) == 40
    assert {"take", "show"} <= KEYWORDS
    assert single("auto") == "keyword" and single("automatic") == "name"
    assert len(SYMBOLS) == len(SIGNS.split()) == 51
    assert ESCAPES == {'"': "0022", "\\": "005C", "0": "0000", "n": "000A", "r": "000D", "t": "0009"}
    assert single("_") == "discard"
    assert single("LedgerState") == "name"
    expect_error("record $LedgerState {}", "character", 7)
    expect_error("let s: $ledger.Ledger.State ≔ x", "character", 7)
    expect_error("Ledger$State", "character", 6)
    assert single('"$ledger.Ledger.State"') == "text"
    for source in ("let _: T ≔ e", "let (a: T, _: T) ≔ pair", "Err(_) ↦ none", "_ ↦ e"):
        check_positions(scan(source.encode()))
    for prefix in ("fn ", "j!", "use "):
        expect_error(prefix + "_", "expected name", len(prefix), names=True)
    for prefix in ("let x: T ≔ ", "ret ", "fail "):
        expect_error(prefix + "_", "discard as value", len(prefix.encode()), names=True)
    expect_error("_.x", "discard as value", 0, names=True)
    for word in KEYWORDS:
        assert single(word) == "keyword"
        for name in (word + "2", word + "Value", word.capitalize()):
            assert single(name) == "name"
        expect_error("let " + word + ": T ≔ x", "reserved word", 4, names=True)
        for prefix in ("obj.", "j!", "fn ", "use ", "as "):
            expect_error(prefix + word, "expected name", len(prefix), names=True)
    for word in ("readFile", "x10", "Position", "recordWithFee", "Entry", "result2", "test", "smoke", "trap"):
        assert single(word) == "name"
    for word in SYMBOLS:
        assert single(word) == ("separator" if word == "." else "symbol")
    for word, kind in (("12", "integer"), ("12.0", "decimal"), ("12.00", "decimal"),
                       ("2⁻¹⁶", "step"), ("2⁻⁰", "step"), ("1" * 5000, "integer")):
        assert single(word) == kind
    assert [x.kind for x in scan("1e3 −12.5 ℕ".encode())] == [
        "integer", "name", "symbol", "decimal", "symbol", "NL", "EOF"]
    dots = {"select": ".選", "separator": ".区"}
    for line in CASES.splitlines():
        source, expected = line.split(" → ")
        tokens = scan(source.rstrip().encode())
        check_positions(tokens)
        assert [dots.get(t.kind, t.spelling) for t in tokens[:-2]] == expected.split(), line
    assert [t.kind for t in scan("∀x ∈ r.items.x.ok".encode()) if t.spelling == "."] == ["select"] * 3
    expect_error("a .b", "detached selector", 2, names=True)
    expect_error("a.5", "missing space after dot", 1, names=True)
    print(f"spec: {len(KEYWORDS)} reserved words, {len(SYMBOLS)} symbols, {len(CASES.splitlines())} examples")


def check_boundaries():
    for word, index in (("_x", 0), ("x_", 1), ("x_y", 1), ("read_file", 4), ("__", 0),
                        ("1_2", 1), ("_0", 0), ("x⁻²", 1), ("2⁻", 1), ("2⁻1", 1),
                        ("2 ⁻²", 2), ("a-b", 1), ("a*b", 1), ("a/b", 1), ("a\r", 1),
                        ("//日\r", 5), ("\ufefflet", 0), ("ℕ　x", 3), ("θ", 0), ("a１", 1)):
        expect_error(word, "CR" if "\r" in word else "character", index)
    expect_error(b"@\xe6\x97", "UTF-8", 1)
    expect_error("日\r\n\t".encode() + b"\xe6\x97", "UTF-8", 6)
    expect_error('a .b @', "character", 5, names=True)
    expect_error('"a\r', "unterminated", 0)
    expect_error('"a\\\r', "escape", 2)
    expect_error(b"//\xff", "UTF-8", 2)
    expect_error('"日\\z"', "escape", 4)
    expect_error('"a' + "\\", "escape", 2)
    expect_error('  "x\r\n"', "unterminated", 2)
    expect_error('x≔"y', "unterminated", 4)
    assert scan(b"") == [Token("EOF", "", 0, 0, 1, 1)]
    raw = '\t"日//" // 記録\r\n// 空行\n\n_'.encode()
    assert scan(raw) == [
        Token("text", '"日//"', 1, 8, 1, 2),
        Token("NL", "\r\n", 18, 20, 1, 13),
        Token("discard", "_", len(raw) - 1, len(raw), 4, 1),
        Token("NL", "", len(raw), len(raw), 4, 2),
        Token("EOF", "", len(raw), len(raw), 4, 2),
    ]
    assert scan(b"x\n")[-1] == Token("EOF", "", 2, 2, 2, 1)
    assert scan(b"//_") == [Token("EOF", "", 3, 3, 1, 4)]
    text = r'"\"\\\t\r\n\0"'
    assert scan(text.encode())[0].spelling == text
    assert scan('"が"'.encode())[0].spelling != scan('"か\u3099"'.encode())[0].spelling
    print("positions: UTF-8 priority, discard, CR LF, strings, comments and EOF OK")


def check_examples():
    counts = {".md": 0, ".wh": 0}
    for path, start, block in examples():
        raw = path.read_bytes() if path.suffix == ".wh" else block.encode()
        try:
            tokens = scan(raw)
            check_positions(tokens)
        except Invalid as err:
            raise AssertionError((path, start, str(err))) from err
        for token in tokens:
            assert raw[token.start:token.end] == token.spelling.encode()
        counts[path.suffix] += 1
    print(f"lexical checks: {counts['.wh']} source files, {counts['.md']} draft fragments")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("file", type=Path, nargs="?")
    args = parser.parse_args()
    if args.file is None:
        check_tokens()
        check_boundaries()
        check_examples()
    else:
        try:
            tokens = scan(args.file.read_bytes())
            check_positions(tokens)
        except (OSError, Invalid) as error:
            parser.exit(1, f"{args.file}: {error}\n")
        for token in tokens:
            print(f"{token.line}:{token.column} [{token.start},{token.end}) {token.kind} {token.spelling!r}")
