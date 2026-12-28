"""IR の設計実験。既存の名前解決から、写像の同時更新のうち一つの形を取り出す。"""
from dataclasses import dataclass

from evaluation import natural
from names import Package, Scope


@dataclass(frozen=True)
class Term:
    column: tuple
    row: tuple
    discount: int = 0


@dataclass(frozen=True)
class Sum:
    row: tuple
    domain: tuple
    predicate: tuple
    term: Term


@dataclass(frozen=True)
class Update:
    base: tuple
    key: tuple
    keys: tuple
    initial: tuple
    action: str
    amount: Sum


@dataclass(frozen=True)
class Group:
    domain: tuple
    key_map: tuple
    term: Term


@dataclass(frozen=True)
class Scatter:
    base: tuple
    group: Group
    action: str


@dataclass(frozen=True)
class Layout:
    # 呼び出し箇所と配置を選んだ後で分かる事実。未知は常に保守的に扱う。
    bits: int
    aligned_rows: bool
    dense_slots: bool
    last_use: bool = False
    exclusive: bool = False
    independent_inputs: bool = False


@dataclass(frozen=True)
class Loop:
    update: Scatter
    bits: int
    copy: bool


def local(i):
    return ("local", i)


def at(mapping, key):
    return ("index", mapping, key)


def body(term):
    return ("body", ("tail", term))


def contribution(expr, ops, column, row):
    """一行から決まる非負の整数。減算の下限を総和の外へ移さない。"""
    if expr == at(column, row):
        return Term(column, row)
    match expr:
        case ("call", op, "0", ("−", value, str(d))) if d.isdecimal():
            if ops.get(op) == "max" and value == at(column, row):
                return Term(column, row, natural(d))
    return None


def read(header, source):
    """単一モジュールの例。参照先・変数を解決し、式中の二つの呼び出しの定義を調べる。"""
    pkg = Package({"example.spec.wh": header, "example.wh": source}).check()
    spec = Scope(pkg, "example.spec.wh")
    scope = Scope(pkg, "example.wh")
    funcs = {}
    for decl in scope.unit.declarations:
        if decl.kind != "fn":
            return None
        ref = scope.lookup(decl.name, "value")
        if ref in funcs:
            return None
        sig, env = scope.routine(decl)
        expr = scope.term(decl.body, env)
        conditions = tuple((op, scope.term(t, env)) for op, t in decl.contracts)
        if sig.effects or sig.returns[1] != ("limit", frozenset()):
            return None
        funcs[ref] = sig, expr, conditions

    # 名前だけで max や image を組み込み扱いしない。未知の前提・検査を落とさない。
    x, y = local(0), local(1)
    maximum = body(("if", ("≥", x, y), body(x), body(y)))
    image = ("set", "build", at(x, y), ("∈", ("call", "dom", x)))
    ops = {}
    entry = None
    for ref, (sig, expr, conditions) in funcs.items():
        if (expr == maximum and sig.values == ("ℤ", "ℤ") and sig.returns[0] == "ℤ"
                and conditions == (("failed", "false"),)):
            ops[ref] = "max"
        elif (expr == body(image) and sig.values == (("⇀", ("generic", 0), ("generic", 1)),)
              and sig.returns[0] == ("apply", "Set", ("generic", 1))
              and conditions == (("failed", "false"), ("post", ("=", "result", image)))):
            ops[ref] = "image"
        elif entry is None and not conditions:
            entry = sig, expr
        else:
            return None
    if entry is None:
        return None
    sig, expr = entry
    if len(sig.values) != 4 or sig.requirements:
        return None
    world, rows, targets, weights = sig.values
    w, domain, target, weight, p, b = map(local, range(6))
    if sig.returns[0] != world or rows[:2] != ("apply", "Set"):
        return None
    if pkg.kinds.get(rows[2]) != "entity" or targets[:2] != ("→", domain):
        return None
    if weights != ("→", domain, "ℕ") or targets[2][:2] != (".", w):
        return None
    # 対象は旧版の定義域に含まれる。導出項目も含め、実験で扱うレコードの形を確認。
    if pkg.kinds.get(world) != "record" or world not in pkg.exports:
        return None
    (_, record), = pkg.exports[world]
    match record.signature:
        case ((), ((":", members, ("apply", "Set", entity)), (":", field, ("→", base, "ℕ")),
                   ("≔", subset, ("set", ("∈", item, group), ("|", (">", ("index", col, i), "0")))))):
            if not (members == base == group and field == col and item == i and subset == targets[2][2]):
                return None
            if pkg.kinds.get(spec.lookup(entity, "type")) != "entity":
                return None
        case _:
            return None

    match expr:
        case ("body", ("tail", ("with", owner,
              (("index", dest, ("∈", ("call", keys, key_map))),
               ("call", op, "0", ("−", init, ("∑", collection, pred, term))))))):
            if owner != w or dest != field or key_map != target or ops.get(keys) != "image":
                return None
            part = contribution(term, ops, weight, b)
            if ops.get(op) != "max" or collection != domain or part is None:
                return None
            return Update((".", w, field), p, ("image", key_map), init, "subSat",
                          Sum(b, collection, pred, part))
    return None


def group_by(update):
    """対象の像と等値条件の両方が同じ写像を指すとき、行を一度ずつ分類できる。"""
    amount = update.amount
    image, key_map = update.keys
    if image != "image" or amount.term.row != amount.row:
        return None
    match amount.predicate:
        case ("=", a, b):
            key = at(key_map, amount.row)
            if (a, b) in ((key, update.key), (update.key, key)):
                return Group(amount.domain, key_map, amount.term)
    return None


def fuse(update, *, total_used_elsewhere=False):
    """この例の項は、全域の写像参照と停止・無違反が分かる非負の演算だけ。"""
    group = group_by(update)
    if group is None or total_used_elsewhere or update.initial != at(update.base, update.key):
        return None
    # subSat(h, a + b) = subSat(subSat(h, a), b)。総和のための格納領域も消える。
    if update.action == "subSat":
        return Scatter(update.base, group, update.action)
    return None


def lower(scatter, layout):
    if not layout.aligned_rows or not layout.dense_slots or layout.bits not in (32, 64):
        return None
    if scatter.group.term.discount >= 1 << layout.bits:
        return None
    reuse = layout.last_use and layout.exclusive and layout.independent_inputs
    return Loop(scatter, layout.bits, copy=not reuse)


def emit(loop):
    """列の対応は Group の二つの写像と更新列の順で決める。出力先は専有する。"""
    word = f"uint{loop.bits}_t"
    args = f"size_t n, const uint32_t *key, const {word} *amount, {word} *restrict out"
    steps = []
    if loop.copy:
        args += f", size_t width, const {word} *old"
        steps.append("    if (width) memcpy(out, old, width * sizeof *out);")
    if loop.update.action != "subSat":
        raise ValueError(loop.update.action)
    steps.extend([
        "    for (size_t row = 0; row < n; ++row) {",
        "        uint32_t slot = key[row];",
        f"        {word} before = out[slot];",
        f"        {word} d = amount[row];",
    ])
    discount = loop.update.group.term.discount
    if discount:
        k = f"UINT{loop.bits}_C({discount})"
        steps.append(f"        d = d > {k} ? d - {k} : 0;")
    steps.extend([
        "        out[slot] = d >= before ? 0 : before - d;",
        "    }",
    ])
    return ("#include <stdint.h>\n#include <stddef.h>\n#include <string.h>\n"
            + f"void apply({args}) {{\n" + "\n".join(steps) + "\n}\n")
