"""第16章の例だけを読む。位置で対応付けた作用の上限を検査する。"""

import re
from dataclasses import dataclass
from itertools import combinations, product
from pathlib import Path

from check_modules import module_sources, platform_name, read_entry

ROOT = Path(__file__).parent / "examples" / "platform"
FRESH = (None, "Player")


class Rejected(Exception):
    pass


def effect_declarations(source, module):
    """単独の外部宣言例を構文解析する。取引の操作には開始中の型も登録する。"""
    from check_declarations import parse_file
    from check_lexical import Invalid
    suffix = ".tx.wh" if re.search(r"^tx\s", source, re.M) else ".effect.wh"
    try:
        unit = parse_file(Path(module + suffix), (source.rstrip() + "\n").encode())
    except Invalid as exc:
        raise Rejected("invalid external declaration") from exc
    kinds, operations = {}, {}
    for d in unit.declarations:
        if d.kind in ("effect", "tx"):
            key = module + "." + d.name
            if key in kinds:
                raise Rejected("duplicate effect " + key)
            kinds[key], operations[key] = d.kind, set()
            if d.kind == "tx":
                kinds["tx " + key], operations["tx " + key] = "active", operations[key]
    for d in unit.declarations:
        if d.kind == "operation":
            name, op = d.name.split("!")
            key = module + "." + name
            if key not in kinds or op in operations[key]:
                raise Rejected("unknown receiver or duplicate operation")
            operations[key].add(op)
    return kinds, operations


@dataclass(frozen=True)
class Tx:
    """一つの tx で使える操作の上限。別の tx とは区別する。"""
    operations: frozenset

    def __post_init__(self):
        if not self.operations or any(i is None for i, _ in self.operations):
            raise Rejected("invalid tx group")


@dataclass(frozen=True)
class Declaration:
    name: str
    effects: tuple
    values: tuple
    result: str | tuple
    allowed: frozenset

    def substitute(self, arguments):
        if len(self.effects) != len(arguments):
            raise Rejected("effect arity")
        def mapped(atom):
            if isinstance(atom, Tx):
                return Tx(frozenset(mapped(op) for op in atom.operations))
            i, op = atom
            return (arguments[i] if i is not None else None, op)

        return frozenset(map(mapped, self.allowed))


def check_limit(required, allowed):
    for need in required:
        if need in allowed:
            continue
        if isinstance(need, Tx) and any(isinstance(limit, Tx) and need.operations <= limit.operations
                                        for limit in allowed):
            continue
        raise Rejected("effect exceeds limit")


def check_context(allowed, types, kinds, instances, inside):
    if instances is not None and len(instances) != len(types):
        raise Rejected("effect arity")
    if any(kinds.get(typ) not in ("tx", "active", "effect") for typ in types):
        raise Rejected("invalid effect classification")
    for item in allowed:
        if isinstance(item, Tx):
            if inside:
                raise Rejected("nested tx")
            owners = {i for i, _ in item.operations}
            if len(owners) != 1:
                raise Rejected("multiple tx owners")
            if kinds[types[next(iter(owners))]] != "tx":
                raise Rejected("expected tx owner")
            continue
        i, _ = item
        if i is None:
            continue
        kind = kinds[types[i]]
        if kind == "tx":
            raise Rejected("active tx required")
        if inside and kind != "active":
            raise Rejected("cannot participate")
        if not inside and kind == "active":
            raise Rejected("tx required")


def parse_bound(bound, resolve):
    """直接の許可と tx(…) を最上位のコンマで区切る。tx の入れ子は許さない。"""
    if not bound:
        return frozenset()
    items = set()
    for item in re.split(r",\s*(?![^()]*\))", bound):
        if item.startswith("tx("):
            group = re.fullmatch(r"tx\(([^()]+)\)", item)
            if not group:
                raise Rejected("invalid tx group")
            items.add(Tx(frozenset(map(resolve, re.split(r",\s*", group[1])))))
        else:
            items.add(resolve(item))
    return frozenset(items)


def parse(line, operations, entities):
    # 仮引数名は各ファイル内で解決し、公開仕様との照合には引数の位置を使う。
    m = re.fullmatch(r"(?:entry |impl )?fn (\w+)\(([^()]*)\): ([\w.]+)(?: !\{([^}]*)\})?",
                     line.removesuffix(" {"))
    if not m:
        raise Rejected("unsupported declaration")
    name, arguments, result, bound = m.groups()
    caps, _, args = arguments.rpartition(";")

    def pairs(section):
        return [item.strip().split(": ") for item in section.split(",") if item.strip()]

    names = [key for key, _ in pairs(caps)]
    types = tuple(t for _, t in pairs(caps))
    ordinary = tuple(t for _, t in pairs(args))
    if len(set(names)) != len(names) or any(t not in operations for t in types):
        raise Rejected("unknown or duplicate effect argument")
    if any(t in operations for t in (*ordinary, result)):
        raise Rejected("effect used as a value")

    def resolve(atom):
        if atom.startswith("fresh ") and atom[6:] in entities:
            return None, atom[6:]
        receiver, _, op = atom.partition("!")
        if receiver not in names:
            raise Rejected("unknown effect argument")
        position = names.index(receiver)
        if op not in operations[types[position]]:
            raise Rejected("unknown operation")
        return position, op

    allowed = parse_bound(bound, resolve)
    return Declaration(name, types, ordinary, result, allowed), names, resolve


def require_call(caller, names, target, actual):
    if any(name not in names for name in actual):
        raise Rejected("unknown effect argument")
    places = tuple(names.index(name) for name in actual)
    if tuple(caller.effects[i] for i in places) != target.effects:
        raise Rejected("effect argument mismatch")
    return target.substitute(places)


def verify(source, declaration, operations, entities, imports):
    """例の本体に現れる直接操作、通常の呼び出し、個体生成を照合する。"""
    start, body = source.split("impl fn ")
    first, *lines = body.strip().splitlines()
    impl, names, resolve = parse("impl fn " + first, operations, entities)
    if impl != declaration:
        raise Rejected("implementation mismatch")
    if lines.pop() != "}":
        raise Rejected("incomplete body")
    uses = set(re.findall(r"^use (\w+)$", start, re.M))
    required = set()
    for line in lines:
        expr = line.strip()
        if expr.startswith("let _: fs.WriteResult ≔ "):
            expr = expr.split(" ≔ ", 1)[1]
        direct = re.fullmatch(r"(\w+!\w+)\([^()]*\)", expr)
        call = re.fullmatch(r"(\w+)\.(\w+)!\(([^;]*);[^()]*\)", expr)
        if direct:
            required.add(resolve(direct[1]))
        elif call:
            module, fn, caps = call.groups()
            if module not in uses or module not in imports or imports[module].name != fn:
                raise Rejected("unknown function")
            required.update(require_call(impl, names, imports[module], caps.split(", ")))
        elif expr.startswith("fresh "):
            required.add(resolve(expr))
        else:
            raise Rejected("unsupported body")
    check_limit(required, impl.allowed)
    return required


def reject(reason, fn, *args):
    try:
        fn(*args)
    except Rejected as error:
        assert str(error) == reason, (error, reason)
    else:
        raise AssertionError(reason)


def check_examples():
    platform, main = read_entry(ROOT / "main.entry.wh", "viewer")
    module, (implementation,) = module_sources(ROOT, "source")
    players, (player_body,) = module_sources(ROOT, "players")
    effect = (ROOT / "fs.effect.wh").read_text()
    entities = set(re.findall(r"^entity (\w+)$", players, re.M))
    assert "use fs" in platform.splitlines()
    assert platform_name(module) == platform_name(implementation) == "viewer"
    assert platform_name(players) is platform_name(player_body) is None
    kinds, operations = effect_declarations(effect, "fs")
    assert kinds == {"fs.Fs": "effect"}
    assert operations == {"fs.Fs": {"readFile", "writeFile"}}

    def declared(src, prefix="fn "):
        line, = [s for s in src.splitlines() if s.startswith(prefix)]
        return parse(line, operations, entities)[0]

    entry = declared(platform, "entry fn ")
    load = declared(module)
    spawn = declared(players)
    assert entry.allowed == load.allowed == {(0, "readFile")}
    assert verify(main, entry, operations, entities, {"source": load}) == load.allowed
    assert verify(implementation, load, operations, entities, {}) == load.allowed
    assert verify(player_body, spawn, {}, entities, {}) == {FRESH}
    reject("implementation mismatch", verify, main.replace("openFile", "other"),
           entry, operations, entities, {"source": load})

    # 呼び出し側は依存先の公開宣言だけで検査し、その実装の正しさは別に検査する。
    direct = implementation.replace(
        "    f!readFile(path)",
        '    let _: fs.WriteResult ≔ f!writeFile(path, "data")\n    f!readFile(path)')
    reject("effect exceeds limit", verify, direct, load, operations, entities, {})
    save = declared("fn save(dst: fs.Fs; path: fs.Path, data: Text): fs.WriteResult !{dst!writeFile}")
    indirect = direct.replace("on viewer", "on viewer\nuse storage").replace(
        "f!writeFile(", "storage.save!(f; ")
    reject("effect exceeds limit", verify, indirect, load, operations, entities, {"storage": save})
    # 書き込みの上限を隠した場合は、save の実装自身で検査に失敗する。
    hidden = declared("fn save(dst: fs.Fs; path: fs.Path, data: Text): fs.WriteResult")
    body = ("on viewer\nimpl fn save(dst: fs.Fs; path: fs.Path, data: Text)"
            ": fs.WriteResult {\n    dst!writeFile(path, data)\n}\n")
    reject("effect exceeds limit", verify, body, hidden, operations, entities, {})
    broad = declared(module.replace("src!readFile", "src!readFile, src!writeFile"))
    # 呼び出し側では現在の本体を参照せず、宣言から余分な許可を見つける。
    reject("effect exceeds limit", verify, main, entry, operations, entities, {"source": broad})
    wider = implementation.replace("!{f!readFile}", "!{f!readFile, f!writeFile}")
    reject("implementation mismatch", verify, wider, load, operations, entities, {})
    assert verify(wider, broad, operations, entities, {}) == {(0, "readFile")}
    assert verify(indirect.replace("!{f!readFile}", "!{f!readFile, f!writeFile}"),
                  broad, operations, entities, {"storage": save}) == broad.allowed
    reject("unknown operation", declared, module.replace("readFile", "deleteFile"))
    reject("unknown effect argument", declared, module.replace("src!", "other!"))
    reject("effect used as a value", declared, "fn leak(x: fs.Fs;): fs.Fs")
    reject("effect used as a value", declared, "fn keep(x: fs.Fs): Text")
    signature, = (s for s in module.splitlines() if s.startswith("fn load("))
    reject("unknown or duplicate effect argument", parse, signature, {}, entities)
    pure = declared("fn spawn(): Player")
    reject("effect exceeds limit", verify, player_body.replace(" !{fresh Player}", ""),
           pure, {}, entities, {})
    assert not pure.allowed
    print("viewer: entry, load, spawn pass; direct, delegated and hidden writes rejected")

    copy, _, _ = parse("fn copy(src: fs.Fs, dst: fs.Fs; path: fs.Path): CopyResult "
                       "!{src!readFile, dst!writeFile}", operations, entities)
    caller, names, _ = parse("fn run(input: fs.Fs, output: fs.Fs; path: fs.Path): CopyResult "
                             "!{input!readFile, output!writeFile}", operations, entities)
    assert require_call(caller, names, copy, ("input", "output")) == caller.allowed
    for args in (("output", "input"), ("input", "input"), ("output", "output")):
        reject("effect exceeds limit", check_limit, require_call(caller, names, copy, args),
               caller.allowed)
    assert copy.substitute((0, 0)) == {(0, "readFile"), (0, "writeFile")}
    print("copy: order and shared arguments checked")


def check_all_bindings():
    # 二つの Fs と個体生成。呼び出し側の許可を仮引数へ逆に写した結果と比較する。
    atoms = (*product(range(2), ("readFile", "writeFile")), FRESH)
    bounds = [frozenset(xs) for n in range(len(atoms) + 1) for xs in combinations(atoms, n)]
    accepted = rejected = 0
    for callee, caller, actual in product(bounds, bounds, product(range(2), repeat=2)):
        fn = Declaration("copy", ("fs.Fs", "fs.Fs"), (), "Result", callee)
        permitted = {FRESH} if FRESH in caller else set()
        for i, target in enumerate(actual):
            permitted.update((i, op) for receiver, op in caller if receiver == target)
        try:
            check_limit(fn.substitute(actual), caller)
            accepted += 1
            assert callee <= permitted
        except Rejected:
            rejected += 1
            assert not callee <= permitted
    assert accepted + rejected == 4096
    print(f"bounds: {accepted} accepted, {rejected} rejected; all 4096 match")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Run without -O so that assertions are checked.")
    check_examples()
    check_all_bindings()
