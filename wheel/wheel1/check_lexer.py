"""wheel1 の字句解析器をビルドし、仕様 01 の照合モデルと同じ字句と位置を返すか調べる。

    python3 -B wheel/wheel1/check_lexer.py <コンパイラの実行ファイル> [<clang の引数>...]

入力は、すべての予約語と記号、字句の断片を無作為に並べた 3,000 件、wheel/ 以下の全 .wh ファイル。
"""
from concurrent.futures import ThreadPoolExecutor
import os
from pathlib import Path
import random
import subprocess
import sys
import tempfile

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent / "design"))
from check_lexical import Invalid, KEYWORDS, SYMBOLS, scan  # noqa: E402

KINDS = {"name": "Name", "keyword": "Keyword", "integer": "Integer", "decimal": "Decimal", "step": "Step",
         "text": "String", "discard": "Discard", "symbol": "Symbol", "select": "Select",
         "separator": "Separator", "NL": "Newline", "EOF": "End"}
REASONS = {"UTF-8": "Encoding", "character": "Character", "CR": "CarriageReturn", "escape": "Escape",
           "unterminated": "Unterminated"}
ESCAPES = {"\n": "\\n", "\r": "\\r", "\t": "\\t", '"': '\\"', "\\": "\\\\", "\0": "\\0"}
COMMON = [w.encode() for w in ("_", "x", "x1", "1", "12", ".", "..", "2⁻¹", "⁻", "¹", '"', "\\", "\\n", '"a"', "//",
                               "/", "\r\n", "\r", "\n", " ", "\t", "日", "é", "😀", "\ufeff", "+", "++", "-", "−",
                               "let", "result", "lets", "\\q", "\\0")]
RARE = [w.encode() for w in sorted(SYMBOLS)] + [
    b"\xe6", b"\x97", b"\xff", b"\xc0\x80", b"\xe0\x9f\xbf", b"\xed\xa0\x80", b"\xf0\x8f\xbf\xbf",
    b"\xf4\x8f\xbf\xbf", b"\xf4\x90\x80\x80", b"\xf8\x88\x80\x80\x80"]


def inputs():
    yield b""
    for word in sorted(KEYWORDS | SYMBOLS):
        yield word.encode()
    choose = random.Random(1)
    for _ in range(3000):
        parts = COMMON if choose.random() < 0.6 else COMMON + RARE
        yield b"".join(choose.choice(parts) for _ in range(choose.choice((1, 2, 3, 5, 9))))
    for path in sorted(HERE.parent.rglob("*.wh")):
        if path.is_file():
            yield path.read_bytes()


def position(byte, line, column):
    return f"Pos {{ byte ≔ {byte}, line ≔ {line}, column ≔ {column} }}"


def expected(raw):
    try:
        tokens = scan(raw)
    except Invalid as error:
        before = raw[:error.offset].decode()
        place = position(error.offset, before.count("\n") + 1, len(before) - before.rfind("\n"))
        return f"ret Invalid({REASONS[error.reason]}, {place})\n"
    shown = []
    for t in tokens:
        spelling = "\n" if t.kind == "NL" else t.spelling
        quoted = "".join(ESCAPES.get(c, c) for c in spelling)
        shown.append(f'Token {{ kind ≔ {KINDS[t.kind]}, spelling ≔ "{quoted}", '
                     f"start ≔ {position(t.start, t.line, t.column)}, end ≔ {t.end} }}")
    return f"ret Tokens([{', '.join(shown)}])\n"


def main():
    if len(sys.argv) < 2:
        sys.exit(__doc__)
    with tempfile.TemporaryDirectory(prefix="wheel1-") as folder:
        source, program = Path(folder, "wheel1.c"), Path(folder, "wheel1")
        source.write_bytes(subprocess.run([sys.argv[1], "emit", HERE], stdout=subprocess.PIPE, check=True).stdout)
        subprocess.run([os.environ.get("CC", "clang"), "-std=c23", "-Wall", "-Wextra", "-Werror", *sys.argv[2:],
                        "-o", program, source], check=True)

        def compare(item):
            index, raw = item
            path = Path(folder, f"{index}.wh")
            path.write_bytes(raw)
            done = subprocess.run([program, "lexer.lex", f"@{path}"], stdout=subprocess.PIPE)
            assert done.stdout.decode() == expected(raw), (raw[:200], done.stdout.decode()[:400], expected(raw)[:400])
            return done.stdout.startswith(b"ret Tokens")

        with ThreadPoolExecutor(4) as pool:
            accepted = list(pool.map(compare, enumerate(inputs())))
    print(f"wheel1 lexer: {len(accepted)} inputs matched, {sum(accepted)} without an error")


if __name__ == "__main__":
    main()
