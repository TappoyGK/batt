"""草案と .wh の例で、旧表記や記号の取り違えを調べる。"""
from pathlib import Path
import re


ROOT = Path(__file__).resolve().parent
BLOCK = re.compile(r"^```wheel\n(.*?)^```$", re.M | re.S)
LITERAL = re.compile(r'"(?:\\.|[^"\\])*"|//.*')
SPELLINGS = {
    "->": ":", "=>": "↦", "~>": "!", "iff": "⇔",
    "==": "=", "!=": "≠", ">=": "≥", "<=": "≤", ":=": "≔",
    "&&": "∧", "||": "∨", "not": "¬", "-": "−", "*": "×", "/": "÷",
    "Integer": "ℤ", "Natural": "ℕ", "sum": "∑", "product": "∏",
    "transaction": "tx", "transactional": "tx", "irreversible": "final",
    "requires": "pre", "ensures": "post", "platform": "on", "return": "ret",
}
SYMBOLS = (re.escape(s) for s in SPELLINGS if not s.isalpha())
WORDS = (s for s in SPELLINGS if s.isalpha() and s not in {"sum", "product"})
OLD = re.compile("|".join(SYMBOLS) + r"|\b(?:" + "|".join(WORDS)
                 + r")\b|\b(?:sum|product)(?=\s*\()")
BINDING = re.compile(r"\b(?:let|type)\s+[^≔={}]*=(?!=)")

INDEXED = {"∪": "⋃", "∩": "⋂"}
BINARY = {v: k for k, v in INDEXED.items()}
INDEX = re.compile(r"\s*\(\s*\w+\s*∈")


def set_corrections(code):
    """同じ行にある、単純な添字宣言と二項演算の例だけを扱う。"""
    for match in re.finditer(r"[∪∩⋃⋂]", code):
        symbol = match[0]
        left = code[:match.start()].rstrip()
        right = code[match.end():].lstrip()
        prefix = not left or left[-1] in "(,≔↦=∪∩∖△" or re.search(
            r"\b(?:ret|fail|then|else|pre|post|assert)$", left)
        if symbol in INDEXED and prefix and INDEX.match(right):
            yield symbol, INDEXED[symbol]
        if symbol in BINARY and not prefix and right and not INDEX.match(right):
            if re.search(r"[\w∅)\]}]$", left):
                yield symbol, BINARY[symbol]


def corrections(line):
    code = LITERAL.sub("", line)
    for token in OLD.findall(code):
        yield token, SPELLINGS[token]
    yield from set_corrections(code)
    if BINDING.search(code):
        yield "=", "≔"


def examples():
    for path in sorted(ROOT.rglob("*.md")):
        document = path.read_text(encoding="utf-8")
        for block in BLOCK.finditer(document):
            yield path, document.count("\n", 0, block.start(1)) + 1, block[1]
    for path in sorted((ROOT / "examples").rglob("*.wh")):
        if path.is_file():
            yield path, 1, path.read_text(encoding="utf-8")


def main():
    for old, new in SPELLINGS.items():
        assert (old, new) in list(corrections(f"{old}(x)"))
    assert list(corrections("let x: ℕ = 1")) == [("=", "≔")]
    assert not list(corrections('let x: Bool ≔ a = b // x == y'))
    assert not list(corrections('let x: Text ≔ "-> == /"'))
    assert not list(corrections("tx effect Accounts // transactional effect"))
    assert not list(corrections("post failed ⇔ result ≠ Ok"))
    assert list(corrections("transactional effect Log")) == [("transactional", "tx")]
    for small, big in INDEXED.items():
        assert list(corrections(f"a {big} b")) == [(big, small)]
        assert list(corrections(f"{small}(x ∈ s) m[x]")) == [(small, big)]
        assert list(corrections(f"a ∪ {small}(x ∈ s) m[x]")) == [(small, big)]
        assert not list(corrections(f"a {small} {big}(x ∈ s) m[x]"))
        assert not list(corrections(f"else {big}(x ∈ s) m[x]"))
    assert not list(corrections("a ∪ (b ∩ c)"))
    assert not list(corrections("⋃(x ∈ keys) ⋃(y ∈ m[x]) n[y]"))
    assert not list(corrections('"a ⋃ b" // ∩(x ∈ s) m[x]'))
    blocks = files = 0
    errors = []
    for path, start, source in examples():
        if path.suffix == ".md":
            blocks += 1
        else:
            files += 1
        for number, line in enumerate(source.splitlines(), start):
            for old, new in corrections(line):
                errors.append(f"{path.relative_to(ROOT)}:{number}  {old} を {new} に変更")
    if errors:
        raise SystemExit("\n".join(errors))
    assert blocks and files
    print(f"記法の照合  wheel のコードブロック {blocks} 件、.wh ファイル {files} 件")


if __name__ == "__main__":
    main()
