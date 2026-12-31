"""第15章の呼び出し先の選択と第14章のモジュール分割を照合する。"""

from itertools import permutations, product
from pathlib import Path
from tempfile import TemporaryDirectory

from check_modules import (InvalidModule, check_imports, check_module, examples,
                           load_module, numeric_bases, read_declarations, read_entry, selection_type)


def select(public, name, inputs, *, ranges=None):
    """一つのモジュールで、既知の入力型だけから候補を選ぶ。None は入力型が未確定。"""
    inputs = tuple(selection_type(typ, ranges) for typ in inputs)
    matches = []
    for key in public:
        candidate, params = key
        if name != candidate or len(params) != len(inputs):
            continue
        t = None
        for param, actual in zip(params, inputs):
            if actual is None:
                continue
            if param == "$T":
                if t is None:
                    t = actual
                param = t
            if actual != param:
                break
        else:
            matches.append(key)
    if not matches:
        raise InvalidModule("no match " + name)
    if len(matches) != 1:
        raise InvalidModule("ambiguous " + name)
    return matches[0]


def reject(reason, operation, *args):
    try:
        operation(*args)
    except InvalidModule as error:
        assert str(error) == reason, (error, reason)
    else:
        raise AssertionError(reason)


def check_layout():
    root = Path(__file__).parent / "examples" / "overload"
    header = (root / "health.spec.wh").read_text()
    parts = [path.read_text() for path in sorted((root / "health.wh").glob("*.wh"))]
    public = load_module(root, "health")
    assert set(public) == {("apply", ("Health", "Damage")),
                           ("apply", ("Health", "Recovery"))}
    assert len(parts) == 3
    for order in permutations(parts):
        assert check_module(header, *order) == public
        assert check_module(header, "\n".join(order)) == public
    damage = next(p for p in parts if "d: Damage" in p)
    for source in (header, damage):
        assert "if n < x then 0 else n − x" in source and "max(" not in source
    for n, x in product(range(11), repeat=2):
        assert (0 if n < x else n - x) == max(0, n - x)
    reject("duplicate apply", check_module, header, *parts, damage)
    reject("missing impl apply", check_module, header, *(p for p in parts if p != damage))
    reject("signature mismatch apply", check_module, header,
           "\n".join(parts).replace("): Health", "): Damage", 1))

    with TemporaryDirectory() as tmp:
        base = Path(tmp)
        (base / "health.spec.wh").write_text(header)
        reject("missing impl apply", load_module, base, "health")
        (base / "health.wh").write_text("\n".join(parts))
        assert load_module(base, "health") == public
        (base / "world.spec.wh").write_text("entity Bullet\n")
        assert load_module(base, "world") == {}
        (base / "bare.wh").write_text(damage)
        reject("missing header bare.spec.wh", load_module, base, "bare")

        # 別のディレクトリで分割。対象外のファイルには重複する実装を置く。
        split = base / "split"
        folder = split / "health.wh"
        folder.mkdir(parents=True)
        (split / "health.spec.wh").write_text(header)
        reject("missing impl apply", load_module, split, "health")
        for role in ("spec", "entry", "platform", "effect"):
            (folder / f"other.{role}.wh").write_text(damage)
        nested = folder / "deep"
        nested.mkdir()
        (nested / "nested.wh").write_text(damage)
        reject("missing impl apply", load_module, split, "health")
        for i, part in enumerate(reversed(parts)):
            (folder / f"part{i}.wh").write_text(part)
        assert load_module(split, "health") == public
        (folder / "again.wh").write_text(damage)
        reject("duplicate apply", load_module, split, "health")

    combat, body = examples()
    helpers, remaining = body.split("impl fn remaining")
    remaining = "impl fn remaining" + remaining
    reject("unknown module world", check_module, combat, helpers, remaining)
    assert check_module(combat, helpers, "use world\n" + remaining) == check_module(combat, body)
    print("layout: single and split agree in all 6 orders, file scope and exclusions OK")
    return public


def check_file_roles():
    # 同じ拡張子のまま、宣言だけでプラットフォーム依存の有無が変わる。
    with TemporaryDirectory() as tmp:
        directory = Path(tmp)
        spec = directory / "codec.spec.wh"
        folder = directory / "codec.wh"
        folder.mkdir()
        (folder / "helper.wh").write_text("fn helper(x: Text): Text { x }\n")
        part = folder / "decode.wh"
        for head, body in product(("", "on viewer\n", "on other\n"), repeat=2):
            spec.write_text(head + "fn decode(x: Text): Text\n")
            part.write_text(body + "impl fn decode(x: Text): Text { helper(x) }\n")
            if body and body != head:
                reject("platform mismatch", load_module, directory, "codec")
            else:
                assert ("decode", ("Text",)) in load_module(directory, "codec")

        spec.write_text("on viewer\nfn decode(x: Text): Text\n")
        # 依存先の本体を読まず、公開仕様だけで use の可否を決める。
        check_imports(directory, "on viewer\nuse codec as c")
        reject("platform mismatch", check_imports, directory, "use codec")
        reject("platform mismatch", check_imports, directory, "on other\nuse codec")
        reject("invalid platform declaration", check_imports, directory, "use codec\non viewer")
        reject("invalid platform declaration", check_imports, directory, "platform viewer")

        entry = directory / "reader.entry.wh"
        definition = "entry fn run(): Text\n"
        (directory / "viewer.platform.wh").write_text(definition)
        main = 'on viewer\nuse codec\nimpl fn run(): Text { codec.decode("abc") }\n'
        entry.write_text(main)
        assert read_entry(entry, "viewer") == (definition, main)
        reject("missing header reader.spec.wh", check_imports, directory, "use reader")
        reject("entry platform mismatch", read_entry, entry, "other")
        entry.write_text("use codec\n")
        reject("entry platform mismatch", read_entry, entry, "viewer")
        bare = directory / "main.wh"
        bare.write_text(main)
        reject("expected .entry.wh", read_entry, bare, "viewer")
        reject("missing header main.spec.wh", load_module, directory, "main")
    print("roles: entry and module resolution separated, 9 platform pairs checked")


def check_integer_inputs():
    ranges = """type Positive ≔ { n ∈ ℕ | n > 0 }
type Small ≔ { n ∈ Positive | n < 256 }
type Count ≔ Wrap(ℕ)
"""
    names = numeric_bases(ranges)
    types = ("ℤ", "ℕ", "Positive", "Small")
    for declared in types:
        signature = f"fn formatValue(x: {declared}): Text"
        spec = ranges + signature
        public = check_module(spec, "impl " + signature + " {\n}\n")
        for actual in types:
            key = select(public, "formatValue", (actual,), ranges=names)
            assert key == ("formatValue", ("ℤ",)) and public[key].inputs == (declared,)
            if actual != declared:
                other = f"fn formatValue(x: {actual}): Text"
                reject("duplicate formatValue", check_module, spec + "\n" + other)
                reject("signature mismatch formatValue", check_module, spec, "impl " + other + " {\n}\n")
        reject("no match formatValue", select, public, "formatValue", ("Count",))
    # Positive の綴りだけから整数の範囲とは判定しない。
    distinct = "type Positive ≔ Pos(ℕ)\nfn formatValue(x: Positive): Text\nfn formatValue(x: ℤ): Text"
    assert len(read_declarations(distinct, header=True)) == 2
    print("integer ranges: 16 selections, 12 duplicate and 12 mismatch cases OK")


def check_rational_inputs():
    radius = "type Radius ≔ { r ∈ ℚ | r ≥ 0.0 }\n"
    integer = "fn formatValue(x: ℤ): Text"
    rational = "fn formatValue(x: ℚ): Text"
    limited = "fn formatValue(x: Radius): Text"
    names = numeric_bases(radius)
    public = check_module(radius + integer + "\n" + limited,
                          "impl " + integer + " {\n}\n", "impl " + limited + " {\n}\n")
    for actual, expected in (("ℤ", "ℤ"), ("ℕ", "ℤ"), ("ℚ", "Radius"), ("Radius", "Radius")):
        key = select(public, "formatValue", (actual,), ranges=names)
        assert public[key].inputs == (expected,)
    reject("duplicate formatValue", check_module, radius + limited + "\n" + rational)
    reject("signature mismatch formatValue", check_module, radius + limited, "impl " + rational + " {\n}\n")
    reject("no match formatValue", select, read_declarations(integer, header=True), "formatValue", ("ℚ",))
    reject("no match formatValue", select, read_declarations(rational, header=True), "formatValue", ("ℤ",))
    print("rational inputs: 4 selections, duplicate, mismatch and implicit conversions checked")


def check_selection(public):
    types = ("Health", "Damage", "Recovery", "ℕ")
    accepted = 0
    for args in product(types, repeat=2):
        if args in (("Health", "Damage"), ("Health", "Recovery")):
            assert select(public, "apply", args) == ("apply", args)
            accepted += 1
        else:
            reject("no match apply", select, public, "apply", args)
    reject("no match points", select, public, "points", ("Health",))
    reject("ambiguous apply", select, public, "apply", ("Health", None))
    reject("no match apply", select, public, "apply", ("Health",))
    # 関数値の期待型でも、選択時に用いるのは入力部分だけ。
    take_hit = (("Health", "Damage"), "Health")
    key = select(public, "apply", take_hit[0])
    assert public[key].result == take_hit[1]

    decl = "fn pick(x: Health): Health\n"
    for result in ("Damage", "Health !{Clock}", "Health or none", "Health\n    pre true"):
        reject("duplicate pick", check_module, decl + f"fn pick(h: Health): {result}\n")
    reject("malformed signature", check_module, "fn Health.pick(): Health")
    reject("duplicate id", check_module, "fn id[T](x: T): T\nfn id[U](v: U): U")
    player = "fn pick(ps: Set[Player], live: Set[Player], p: ps): Health"
    alive = player.replace("p: ps", "p: live")
    reject("duplicate pick", check_module, player + "\n" + alive)
    reject("signature mismatch pick", check_module, player, "impl " + alive + " {\n}\n")

    # 宣言だけで選択を調べる。実装の有無を検査する段階とは分ける。
    short = "fn label(h: Health): Text\n"
    more = short + "fn label[T](x: T): Text\nfn label(a: Health, b: Health): Text\n"
    assert select(read_declarations(short, header=True), "label", ("Health",)) == ("label", ("Health",))
    labels = read_declarations(more, header=True)
    reject("ambiguous label", select, labels, "label", ("Health",))
    assert select(labels, "label", ("Damage",)) == ("label", ("$T",))
    assert select(labels, "label", ("Health", "Health")) == ("label", ("Health", "Health"))
    sizes = read_declarations("fn size(xs: Seq[Player]): ℕ\n"
                              "fn size(xs: Seq[Bullet]): ℕ", header=True)
    reject("ambiguous size", select, sizes, "size", (None,))
    assert select(sizes, "size", ("Seq[Bullet]",)) == ("size", ("Seq[Bullet]",))
    print(f"overload: {accepted}/16 input pairs selected, ambiguity and duplicate checks OK")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Run without -O so that assertions are checked.")
    check_file_roles()
    check_integer_inputs()
    check_rational_inputs()
    check_selection(check_layout())
