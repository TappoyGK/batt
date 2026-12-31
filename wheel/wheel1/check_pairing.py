"""wheel1 の名前解決と宣言の照合をビルドし、仕様 04 の照合モデルと同じ結果を返すか調べる。

    python3 -B wheel/wheel1/check_pairing.py <コンパイラの実行ファイル> [<clang の引数>...]

入力は、モデルの適合例が作る全パッケージ、wheel/design/examples の各パッケージ、wheel1 自身、それらの
名前と宣言を無作為に変えたもの。受理なら対応と解決したシグネチャを、拒否なら理由の種類を比べる。
モデルが tx の型の誤りとしたものは、数だけを示す。
"""
import amount
from amount import CORES, QUICK, many, module
from collections import Counter
from concurrent.futures import ProcessPoolExecutor
import contextlib
import io
import os
from pathlib import Path
import random
import re
import subprocess
import sys
import tempfile

HERE = Path(__file__).resolve().parent
sys.path[:0] = [str(HERE.parent / "design"), str(HERE)]
import check_names  # noqa: E402
import check_typing  # noqa: E402
import names  # noqa: E402
from check_lexical import Invalid, scan  # noqa: E402
from check_modules import InvalidModule  # noqa: E402
from check_parser import Shown  # noqa: E402

CHANGES = many(4000)
# 理由の種類と、モデルの文の始まり
REASONS = {
    "Syntax": ("",),
    "MissingFile": ("missing ",),
    "AmbiguousUse": ("ambiguous use",),
    "PlatformMismatch": ("platform mismatch", "multiple platforms"),
    "PlatformRequired": ("platform required",),
    "Duplicate": ("duplicate",),
    "Unknown": ("unknown type", "unknown value", "unknown proof", "unknown operation", "unknown effect"),
    "Arity": ("type arity",),
    "WrongKind": ("local function used as value", "effect used as type", "type used as effect", "expected proof", "expected case"),
    "Unused": ("unused pattern variable",),
    "Binder": ("expected a comprehension binder",),
    "ZeroDivisor": ("zero divisor",),
    "BadStep": ("nonpositive step", "unsupported step"),
    "Domain": ("cyclic", "unknown domain", "unknown field", "expected a map", "expected a set"),
    "EntryArguments": ("entry arguments",),
    "Operator": ("operator",),
    "MissingMarker": ("missing impl marker",),
    "MissingImpl": ("missing impl ",),
    "UndeclaredImpl": ("undeclared impl",),
    "Mismatch": ("signature mismatch",),
}


def reason_of(message):
    found = [(len(p), r) for r, prefixes in REASONS.items() for p in prefixes if p and message.startswith(p)]
    assert found, message
    return max(found)[1]


# wheel1 の項からモデルの項へ

SPACES = {"TypeName": "type", "ValueName": "value", "ProofName": "proof"}


SCALARS = {"Integer": "ℤ", "Natural": "ℕ", "Rational": "ℚ", "Boolean": "Bool", "Character": "Char"}


def term(x):
    match x:
        case (name,) if name in SCALARS:
            return SCALARS[name]
        case ("SeqOf", item):
            return ("apply", "Seq", term(item))
        case ("SetOf", item):
            return ("apply", "Set", term(item))
        case ("TupleOf", xs):
            return ("tuple", *map(term, xs))
        case ("PartialMap", key, item):
            return ("⇀", term(key), term(item))
        case ("TotalMap", key, item):
            return ("→", term(key), term(item))
        case ("Word", w):
            return w
        case ("Count", n):
            return n
        case ("Local" | "Generic" | "Shared", n):
            return (x[0].lower(), n)
        case ("Bound", n):
            return ("bind", n)
        case ("Named", (space,), module, name):
            return (SPACES[space], module, name)
        case ("Member", module, ty, name):
            return ("field", ("type", module, ty), name)
        case ("Grid", base, size):
            return ("grid", term(base), size)
        case ("Together", xs):
            return ("tx", frozenset(map(term, xs)))
        case ("Operation", owner, name):
            return ("!", term(owner), name)
        case ("Fresh", item):
            return ("fresh", term(item))
        case ("LimitVariable", item):
            return ("variable", term(item))
        case ("Applied", head, args):
            return ("apply", term(head), *map(term, args))
        case ("FunctionType", f):
            return ("fn", tuple(map(term, f["effects"])), tuple(map(term, f["values"])), returns(f), tuple(map(term, f["clauses"])))
        case ("Optional", item):
            return ("or", term(item), "none")
        case ("Active", owner):
            return ("active", term(owner))
        case ("Subset", base, condition, level):
            return ("subset", term(base), term(condition), level)
        case ("Node", "with" | "record", (head, *fields)):
            return (x[1], term(head), *(tuple(map(term, f[2])) for f in fields))
        case ("Node", "" | "inputs", xs):
            return tuple(map(term, xs))
        case ("Node", tag, xs):
            return (tag, *map(term, xs))
    raise AssertionError(x)


def returns(s):
    match s["returned"], s["limit"]:
        case [], _:
            return ()
        case [ty], [("Shared" | "LimitVariable", _) as limit]:
            return (term(ty), term(limit))
        case [ty], limit:
            return (term(ty), ("limit", frozenset(map(term, limit))))


def where(place):
    return f"{place['file']}:{place['at']['line']}"


def got(text):
    assert text.startswith("ret ") and text != "ret none\n", text
    kind, *parts = Shown(text[4:]).value()
    if kind == "Rejected":
        return ("reject", parts[0]["reason"][0])
    pairs = {where(p["public"]): where(p["supplied"]) for p in parts[0]}
    signatures = {}
    for d in parts[1]:
        s = d["signature"]
        signatures[where(d["at"])] = (tuple(s["generics"]), tuple(map(term, s["effects"])), tuple(map(term, s["values"])), returns(s))
    return ("accept", pairs, signatures)


def expected(files, roots):
    try:
        package = names.Package(files, roots).check()
    except Invalid:
        return ("reject", "Syntax")
    except InvalidModule as error:
        if str(error).startswith(("expected tx", "record fields")):
            return ("later", str(error))  # wheel1 では、この後の型検査で拒否する。
        return ("reject", reason_of(str(error)))
    except (AttributeError, IndexError, KeyError, TypeError, ValueError) as error:
        return ("model", repr(error))
    return ("accept", package.pairs, {k: (s.requirements, s.effects, s.values, s.returns)
                                      for k, s in package.signatures.items()})


# 入力

def text_of(source):
    return source if isinstance(source, str) else source.read_text(encoding="utf-8")


DATA = """type R ≔ X(ℕ) | Y
type Position ≔ 2⁻¹⁶ × ℤ
entity P
record W { ps: Set[P], hp: ps → ℕ, live ≔ { p ∈ ps | hp[p] > 0 } }
fn g(n: ℕ): ℕ
fn h(n: ℕ): R or none
proof q(n: ℕ)
post g(n) ≥ 0
"""
# 関数型の契約に置くと、式を解決した木までシグネチャとして比べられる。w: W と n: ℕ が見える。
EXPRESSIONS = """
∀ a, b ∈ indices([n]). a = b
∃ s ⊆ w.ps. s = ∅
∀ a, a ∈ w.ps. true
∑(p ∈ w.ps | w.hp[p] > 1) w.hp[p] = n
⋃(p ∈ w.ps) {p} = w.live
{ p ∈ w.ps | w.hp[p] = n } = ∅
{ w.hp[p] | p ∈ w.ps ∧ w.hp[p] > n ∧ p ∈ w.live } = {n}
{ p ↦ n | p ∈ w.ps } = w.hp
{ p ↦ w.hp[p] | n > 0 ∧ p ∈ w.ps } = w.hp
[ i + n | i ∈ indices([n]) ] = [n]
w with { hp[p ∈ w.live] ≔ w.hp[p] + n, ps ≔ w.ps } = w
w with { hp[p] ≔ n } = w
W { ps ≔ ∅, hp ≔ ∅ } = w
R { ps ≔ ∅ } = w
(match h(n) { X(a) ↦ a = n
Y ↦ false }) = true
(match h(n) { X(_) ↦ true
Y ↦ a = n }) = true
(match h(n) { X(_) ↦ true
_ ↦ false }) = true
(match n { (a, X(b)) ↦ a = b
(a, a) ↦ true }) = true
(if let X(a) ≔ h(n) then a = n else false) = true
(if let X(_) ≔ h(n) then true else a = n) = true
(if n > 0 then let (a: ℕ, _: ℕ) ≔ (n, n)
let a: ℕ ≔ a + 1
a else n) = n
(a ↦ a + n) = (b ↦ b)
((a, b) ↦ let c: ℕ ≔ a
c + b) = g
((a, a) ↦ a) = g
h(n) fail { X(a) ↦ a
none ↦ none } = n
g(n) by q(n) = n
g(n) by (a ↦ q(a)) = n
g(n) by g(n) = n
g(n) by n = n
g(n) by (a ↦ let b: ℕ ≔ a
q(b)) = n
g(n)↓
n ∈ ℕ
n ∉ Position
[n] ∈ Seq[Position]
[n] ∈ Seq[w.ps]
n ∈ Seq
P ∈ w.ps
created(n)
tx { ret n } = n
fresh P = n
fresh g = n
w.g = n
Code(65) = "A"[0]
missing = n
""".strip()


def written():
    """ほかの入力に現れにくい宣言と式"""
    expressions, at = [], ""
    for line in EXPRESSIONS.split("\n"):
        at = f"{at}\n{line}" if at else line
        if at.count("{") == at.count("}") and at.count("(") == at.count(")"):
            expressions.append(at)
            at = ""
    assert not at
    for e in expressions:
        yield {"m.spec.wh": f"{DATA}fn f(w: W, c: fn(n: ℕ): ℕ post {e}): ℕ"}, ("m.spec.wh",)
    for step in ("2", "0", "−2", "0.5", "0.0", "2⁻¹", "(1 ÷ 2)", "(2 ÷ 4)", "(−1 ÷ −2)", "(1 ÷ −2)", "(1 ÷ 0)", "(0 ÷ 3)",
                 "0⁻¹", "2⁻⁰", "10⁻²", "0.01", "(1 ÷ 100)", "12⁻¹²", "(4 ÷ 2)"):
        for other in ("2", "0.50", "2⁻¹", "0.0100", "(4 ÷ 2)"):
            yield {"m.spec.wh": f"fn f(x: {step} × ℤ): ℕ", "m.wh": f"impl fn f(y: {other} × ℤ): ℕ ≔ 0"}, None
    never = "\nfailed ⇔ false"
    for sig in ("(a: P, b: P): P" + never, "(a: P, b: ℕ): ℕ\npost ¬failed", "(a: P, b: P): P", "(a: ℕ, b: P): P" + never,
                "(a: P): P" + never, "(a: P, b: P): P or none" + never, "(a: P, b: P; c: ℕ): P" + never,
                "(a: Seq[P], b: P): P" + never, "(a: S, b: P): P" + never):
        for name in ("(+)", "(−)", "plus"):
            head = sig.split("\n")[0]
            yield {"m.spec.wh": f"entity P\ntype S ≔ {{ p ∈ P | true }}\nfn {name}{sig}",
                   "m.wh": f"impl fn {name}{head} ≔ a"}, None


def collected():
    """モデルの適合例が作るパッケージ"""
    found = list(written())
    build = names.Package.__init__

    def record(self, sources, roots=None):
        if all(p.endswith(".wh") for p in sources):
            found.append(({p: text_of(s) for p, s in sources.items()}, roots and tuple(roots)))
        build(self, sources, roots)

    names.Package.__init__ = record
    try:
        with contextlib.redirect_stdout(io.StringIO()):
            for module in (check_names, check_typing):
                for name, check in list(vars(module).items()):
                    if name.startswith("check_") and callable(check) and check.__module__ == module.__name__ \
                            and not check.__code__.co_argcount:
                        check()
    finally:
        names.Package.__init__ = build
    if not QUICK:  # wheel1 全体は Python のモデルでは遅い。短い版では自己ビルドで確かめる。
        found.append((amount.texts(), None))
    return found


def changed(packages):
    choose = random.Random(1)
    small = [p for p in packages if sum(map(len, p[0].values())) < 6000]
    for _ in range(CHANGES):
        files, roots = choose.choice(small)
        files = dict(files)
        for _ in range(choose.choice((1, 1, 2))):
            path = choose.choice(sorted(files))
            source = files[path]
            try:
                raw = source.encode()
                tokens = [t for t in scan(raw) if t.kind == "name" or t.spelling in ("ℕ", "ℤ", "→", "⇀", "impl", "none")]
                every = [t.spelling for s in files.values() for t in scan(s.encode()) if t.kind == "name"]
            except Invalid:
                continue
            way = choose.randrange(6)
            lines = source.split("\n")
            if way == 0:
                del lines[choose.randrange(len(lines))]
                files[path] = "\n".join(lines)
            elif way == 1:
                lines.append(choose.choice(lines))
                files[path] = "\n".join(lines)
            elif way == 2 and len(files) > 1:
                del files[path]
            elif tokens and every:
                t = choose.choice(tokens)
                new = {"ℕ": "ℤ", "ℤ": "ℕ", "→": "⇀", "⇀": "→", "impl": ""}.get(t.spelling)
                if new is None or choose.random() < 0.2:
                    new = choose.choice(every)
                files[path] = (raw[:t.start] + new.encode() + raw[t.end:]).decode()
        yield files, roots


def lower_case(source):
    """小文字で始まるケースを、宣言かパターンに書いているか"""
    return bool(re.search(r"[{\n][^{\n↦≔]*\b[a-z]\w*\([^{\n↦≔]*↦", source)) or any(re.match(r"\s*[a-z]\w*\s*(\(.*)?$", v) for d in re.findall(r"(?m)^type [^≔\n]*≔ ([^{\n×]*)$", source) for v in d.split("|"))


def compare(item):
    program, folder, index, files, roots = item
    base = Path(folder, str(index))
    paths = sorted(files)
    for path in paths:
        (base / path).parent.mkdir(parents=True, exist_ok=True)
        (base / path).write_text(files[path], encoding="utf-8")
    (base / "paths").write_text("\n".join(paths))
    (base / "roots").write_text("\n".join(roots or ()))
    done = amount.run([program, "host.check", "@paths", "@paths", "@roots"], cwd=base, stdout=subprocess.PIPE)
    text = done.stdout.decode()
    a, b = got(text) if text else ("crash", done.returncode), expected(files, roots)
    if a == ("reject", "NotPublic"):
        a = ("reject", "Unknown")  # モデルは、公開されていない名前と、どこにもない名前を区別しない。
    if a == ("reject", "Syntax") and any(lower_case(s) for s in files.values()):
        b = a  # モデルは、小文字で始まるケースを断らない（仕様02 と仕様03）。
    return a == b, *((x[0], x[1] if x[0] == "reject" else str(x[1:])) for x in (a, b))


def main():
    if len(sys.argv) < 2:
        sys.exit(__doc__)
    sys.setrecursionlimit(20000)
    packages = collected()
    inputs, seen = [], set()
    for files, roots in packages + list(changed(packages)):
        key = (tuple(sorted(files.items())), roots)
        if key not in seen and files:
            seen.add(key)
            inputs.append((files, roots))
    with tempfile.TemporaryDirectory(prefix="wheel1-") as folder:
        program = module(sys.argv[1], sys.argv[2:])
        with ProcessPoolExecutor(CORES) as pool:
            results = list(pool.map(compare, [(program, folder, i, *x) for i, x in enumerate(inputs)], chunksize=4))
    skipped = sum(b[0] == "model" for _, _, b in results)
    later = sum(b[0] == "later" for _, _, b in results)
    different = [(i, a, b) for i, (equal, a, b) in zip(inputs, results) if not equal and b[0] not in ("model", "later")]
    # 無作為に変えて問題が二つ以上になった入力では、先に見つける方が違ってよい。
    # 変えていない入力では、理由の種類も同じでなければならない。
    original = [(files, roots) for files, roots in packages]
    order = [x for x in different if x[1][0] == x[2][0] == "reject" and x[0] not in original]
    different = [x for x in different if x not in order]
    for (files, roots), a, b in different[:5]:
        print("---", roots, *(f"[{p}]\n{s}" for p, s in files.items() if len(files) < 9), sep="\n")
        print("wheel1:", str(a)[:900], "\nmodel: ", str(b)[:900])
    if different:
        sys.exit(f"{len(different)} of {len(inputs)} inputs differ")
    print(f"wheel1 pairing: {len(inputs)} packages, {sum(a[0] == 'accept' for _, a, _ in results)} accepted, "
          f"{skipped} skipped (the model stops), {later} left to a later stage, {len(order)} rejected for another reason first")
    print("reasons:", dict(Counter(a[1] for _, a, _ in results if a[0] == "reject")))


if __name__ == "__main__":
    main()
