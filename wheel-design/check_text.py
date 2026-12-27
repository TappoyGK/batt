"""第1・5・7章の文字列、UTF-8 の境界と診断位置を照合する。"""

import codecs
import re
from itertools import product
from unicodedata import normalize

from check_inference import Conflict, rejects
from check_operators import Spot, measure, move, reference
from check_review import document


def literals():
    chapter = document("README")
    bounds, = re.findall(
        r"type Char ≔ Code\(\{ n ∈ ℕ \| n < (\d+) ∨ \((\d+) ≤ n ∧ n < (\d+)\) \}\)", chapter)
    lo, hi, end = map(int, bounds)
    for n in (-1, 0, 0xD7FF, 0xD800, 0xDFFF, 0xE000, 0x10FFFF, 0x110000):
        try:
            chr(n).encode("utf-8")
        except (ValueError, OverflowError):
            valid = False
        else:
            valid = True
        assert (0 <= n < lo or hi <= n < end) == valid

    t, raw = re.search(r'let t: Text ≔ "(.*?)"\nlet bytes: Seq\[Octet\] ≔ \[([\d, ]+)\]',
                       chapter).groups()
    data = bytes(map(int, raw.split(",")))
    assert t == "日" and ord(t[0]) == 26085 and t.encode("utf-8") == data
    assert len(data) == 3 and all(b < lo for b in data)
    assert "".join(map(chr, data)) != t
    rejects(Conflict, [(("Seq", "Char"), ("Seq", "Octet"))])
    rejects(Conflict, [("ByteOffset", "CharOffset")])

    a, head, mark = re.search(
        r'let a: Text ≔ "(.*?)"\nlet b: Text ≔ "(.*?)" \+\+ \[Code\((\d+)\)\]', chapter).groups()
    b = head + chr(int(mark))
    assert a == "が" and len(a) == 1 and len(b) == 2 and a != b
    assert len({a, b}) == 2 and normalize("NFC", b) == a
    print("text: scalar bounds, distinct element and position types, combining mark OK")


def positions():
    src = "日か\u3099\r\n🍎x"
    rows = re.findall(r"^\| (日|濁点 U\+3099|🍎|x|入力末尾) \| (\d+) \| (\d+) \| (\d+) \| (\d+) \|$",
                      document("07-diagnostics"), re.M)
    assert len(rows) == 5
    for label, offset, index, line, column in rows:
        char = {"濁点 U+3099": "\u3099", "入力末尾": ""}.get(label, label)
        prefix = src[:int(index)]
        assert src[int(index):int(index) + 1] == char
        assert len(prefix.encode("utf-8")) == int(offset)
        assert reference(Spot(1, 1), prefix) == Spot(int(line), int(column))
    assert src[2] == "\u3099" and src[6] == "x"


def error_at(data, start):
    try:
        data.decode("utf-8")
    except UnicodeDecodeError as error:
        assert error.start == start
    else:
        raise AssertionError(data)


def boundaries():
    decoder = codecs.getincrementaldecoder("utf-8")
    seen = set()
    complete = partial = 0
    for n in range(5):
        for chars in product("a日がか\u3099🍎\r\n", repeat=n):
            text = "".join(chars)
            data = text.encode("utf-8")
            assert data not in seen
            seen.add(data)
            assert move(Spot(1, 1), measure(text)) == reference(Spot(1, 1), text)
            # UTF-8 の先頭バイトをたどる方法と、分割して復号した列を比べる。
            starts = [i for i, b in enumerate(data) if not 128 <= b <= 191] + [len(data)]
            assert len(starts) == n + 1
            for cut in range(len(data) + 1):
                d = decoder()
                prefix = d.decode(data[:cut])
                assert prefix + d.decode(data[cut:], final=True) == text
                offset = starts[len(prefix)]
                assert data[:offset] == prefix.encode("utf-8")
                if offset == cut:
                    complete += 1
                else:
                    error_at(data[:cut], offset)
                    partial += 1
    assert (len(seen), complete, partial) == (4681, 22737, 24827)
    print(f"UTF-8: {len(seen)} texts, {complete} boundaries, {partial} splits inside a character")


def malformed():
    # 孤立した継続バイト、過長、サロゲート、上限超過、不正な続き、途中の EOF。
    for bad in ("80", "C0 AF", "ED A0 80", "F4 90 80 80", "E6 41", "E6 97"):
        for prefix in ("", "A", "日🍎"):
            data = prefix.encode("utf-8")
            error_at(data + bytes.fromhex(bad), len(data))
    print("UTF-8: 18 invalid inputs, first invalid byte sequence located")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Run without -O so that assertions are checked.")
    literals()
    positions()
    boundaries()
    malformed()
