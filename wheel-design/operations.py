"""仕様06の照合用。仕様05の式の検査に、演算の選択と既知の値の計算を加える。"""
from dataclasses import dataclass, field
from fractions import Fraction
from itertools import combinations
from math import prod
import operator
import re

from check_inference import apply
from check_lexical import ESCAPES
from names import TEXT, operator_owner, require


@dataclass(frozen=True)
class Value:
    # 別の注釈で受け直しても同じ値。data がないときも値そのものはある。
    shape: object = field(compare=False)
    data: object = field(default=None, compare=False)
    declared: object = field(default=None, compare=False)
    identity: object = field(default_factory=object, repr=False)


SEQ = ("apply", "Seq")
SET = ("apply", "Set")
NUMBERS = ("ℤ", "ℚ")
ARITH = {"+": operator.add, "−": operator.sub, "×": operator.mul,
         "÷": lambda a, b: Fraction(a) / b}
ORDER = {"<": operator.lt, "≤": operator.le, ">": operator.gt, "≥": operator.ge}
SETS = {"∪": operator.or_, "∩": operator.and_, "∖": operator.sub, "△": operator.xor}


def string(text):
    decoded = re.sub(r"\\(.)", lambda m: chr(int(ESCAPES[m[1]], 16)), text[1:-1])
    return Value(TEXT, tuple(Value("Char", ch) for ch in decoded))


def plain(v):
    """モデルで比較できる値を作る。未知の中身を二つ比較して等しいと決めない。"""
    if v.data is None or not isinstance(v.data, tuple):
        return v.data
    if v.shape[0] == "→":
        items = [(plain(k), plain(x)) for k, x in v.data]
        return None if any(None in pair for pair in items) else frozenset(items)
    items = tuple(map(plain, v.data))
    if None in items:
        return None
    return frozenset(items) if v.shape[:2] == SET else items


def condition(check, ok, place, inputs):
    if check.active:
        if ok is None:
            check.residual.append((place, inputs, "pre"))
        else:
            require(ok, f"counterexample at {place}")


def named(check, name, args):
    require(len(args) == 1, f"arity {name}")
    arg, = args
    typ = apply(arg.shape, check.subst)
    data = arg.data
    if name == "Code":
        check.same(typ, "ℤ", name)
        valid = data is not None and (0 <= data < 55296 or 57344 <= data < 1114112)
        condition(check, valid if data is not None else None, name, args)
        return Value("Char", chr(data) if valid else None)
    if name in ("len", "count", "indices"):
        prefix = SET if name == "count" else SEQ
        require(isinstance(typ, tuple) and typ[:2] == prefix, f"input type {name}")
        n = len(data) if data is not None else None
        if name == "indices":
            return Value((*SET, "ℤ"), None if n is None else tuple(Value("ℤ", i) for i in range(n)))
        out = Value("ℤ", n, "ℕ")
        check.facts.add((out, "ℕ"))
        return out
    if name == "dom":
        require(isinstance(typ, tuple) and typ[0] == "→", "input type dom")
        return Value((*SET, typ[1]), None if data is None else tuple(k for k, _ in data))
    raise NotImplementedError(name)


def numeric(check, op, args, types):
    left = types[0]
    if len(args) == 2 and op in ("+", "−") and (owner := operator_owner(left)):
        return check.call(("value", owner, f"({op})"), args)[0]
    require(all(t in NUMBERS for t in types), f"numeric operands {op}")
    if op in ORDER:
        check.same(*types, op)
        result = "Bool"
    else:
        result = "ℚ" if "ℚ" in types or op == "÷" else "ℤ"
    data = tuple(v.data for v in args)
    if op == "÷":
        condition(check, None if data[1] is None else data[1] != 0, op, args)
    if None in data or not check.active:
        return Value(result)
    action = operator.neg if len(args) == 1 else (ORDER if op in ORDER else ARITH)[op]
    return Value(result, action(*data))


def in_branch(check, tree, env, active):
    # 短絡しても式の型を調べる。値の要求は選んだ経路に限る。
    previous = check.active
    try:
        check.active = previous and active
        return check.expr(tree, env)
    finally:
        check.active = previous


def boolean(check, op, parts, env):
    a = check.expr(parts[0], env)
    check.same(a.shape, "Bool", op)
    x = a.data
    if op == "¬":
        return Value("Bool", None if x is None else not x)
    skip = (op in ("∧", "⇒") and x is False) or (op == "∨" and x is True)
    b = in_branch(check, parts[1], env, not skip)
    check.same(b.shape, "Bool", op)
    if skip:
        return Value("Bool", op != "∧")
    if x is None or b.data is None:
        return Value("Bool")
    return Value("Bool", x == b.data if op == "⇔" else b.data)


def distinct(check, typ, items):
    check.equality.append((typ, "Set"))
    keys = list(map(plain, items))
    data = None if None in keys else tuple(dict(zip(keys, items)).values())
    return Value((*SET, typ), data)


def mapping(check, key, item, pairs):
    check.equality.append((key, "map key"))
    keys = [plain(k) for k, _ in pairs]
    valid = None if None in keys else len(set(keys)) == len(keys)
    condition(check, valid, "map keys", pairs)
    return Value(("→", key, item), tuple(pairs) if valid else None)


def collection(check, op, parts, env):
    key = check.variable(op)
    if op == "set":
        items = [check.expr(p, env) for p in parts]
        for x in items:
            check.same(key, x.shape, op)
        return distinct(check, key, items)
    item = check.variable(op)
    pairs = []
    for _, a, b in parts:
        k, x = check.expr(a, env), check.expr(b, env)
        check.same(key, k.shape, "map key")
        check.same(item, x.shape, "map value")
        pairs.append((k, x))
    return mapping(check, key, item, pairs)


def binary(check, op, args, types):
    a, b = args
    ta, tb = types
    if op in ("∈", "∉"):
        require(isinstance(tb, tuple) and tb[:2] == SET, f"set required {op}")
        check.same(ta, tb[2], op)
        x, s = plain(a), plain(b)
        return Value("Bool", None if x is None or s is None else (x in s) == (op == "∈"))
    check.same(ta, tb, op)
    if op in ("=", "≠"):
        check.equality.append((ta, op))
        x, y = plain(a), plain(b)
        return Value("Bool", None if x is None or y is None else (x == y) == (op == "="))
    typ = apply(ta, check.subst)
    known = a.data is not None and b.data is not None
    if op == "++":
        require(isinstance(typ, tuple) and typ[:2] == SEQ, "sequence required ++")
        return Value(typ, a.data + b.data if known else None)
    if op == "∪" and isinstance(typ, tuple) and typ[0] == "→":
        if known:
            return mapping(check, *typ[1:], a.data + b.data)
        condition(check, None, "map keys", args)
        return Value(typ)
    require(isinstance(typ, tuple) and typ[:2] == SET, f"set required {op}")
    if op == "⊆":
        return Value("Bool", plain(a) <= plain(b) if known else None)
    if not known:
        return Value(typ)
    entries = {plain(x): x for x in a.data + b.data}
    keys = SETS[op](plain(a), plain(b))
    return Value(typ, tuple(entries[k] for k in keys))


def lookup(check, base, i):
    typ = apply(base.shape, check.subst)
    if isinstance(typ, tuple) and typ[0] == "→":
        check.same(i.shape, typ[1], "map index")
        table = None if base.data is None else {plain(k): x for k, x in base.data}
        key = plain(i)
        present = None if table is None or key is None else key in table
        condition(check, present, "map index", (base, i))
        return table[key] if present else Value(typ[2])
    require(isinstance(typ, tuple) and typ[:2] == SEQ, "expected sequence")
    check.same(i.shape, "ℤ", "index")
    check.require_member(i, ("call", "indices", base), "index")
    if check.active and base.data is not None and i.data is not None:
        return base.data[i.data]
    item = Value(typ[2])
    for x, t in list(check.facts):
        if x == base and t[:2] == SEQ:
            check.facts.add((item, t[2]))
    return item

def indexed(check, op, parts, env):
    """有限の具体例。対象が空でも、項を一度は型検査する。"""
    predicate = None
    if op in ("∀", "∃"):
        relation, n, domain, term = parts
        if n != 1:
            raise NotImplementedError("multiple binders")
    elif op in ("set", "map", "seq"):
        relation = "∈"
        style, term, source = parts
        if style == "filter":
            predicate, source, term = source, term, ("local", len(env))
        elif source[0] == "∧":
            _, source, predicate = source
        _, domain = source
        if op == "seq":
            require(domain[:2] == ("call", "indices"), "order required")
    else:
        relation = "∈"
        domain, *filters, term = parts
        if filters:
            predicate, = filters
    source = check.expr(domain, env)
    shape = apply(source.shape, check.subst)
    require(isinstance(shape, tuple) and shape[:2] == SET, f"set required {op}")
    if source.data is None:
        raise NotImplementedError("unknown index set")
    members = source.data
    element = shape[2]
    if relation == "⊆":
        members = tuple(Value(shape, xs) for n in range(len(members) + 1)
                        for xs in combinations(members, n))
        element = shape

    def at(tree, member, active):
        local = {**env, ("local", len(env)): member}
        return in_branch(check, tree, local, active)

    if predicate is not None:
        selected = []
        for member in members or (Value(element),):
            test = at(predicate, member, bool(members))
            check.same(test.shape, "Bool", "filter")
            if members and check.active and test.data is None:
                raise NotImplementedError("unknown filter")
            if test.data and members:
                selected.append(member)
        members = selected
    if op == "⋂":
        condition(check, bool(members), op, source)

    def terms(tree):
        values = [at(tree, x, bool(members)) for x in members or (Value(element),)]
        for v in values[1:]:
            check.same(values[0].shape, v.shape, op)
        return apply(values[0].shape, check.subst), values if members else []

    if op == "map":
        key, keys = terms(term[1])
        item, items = terms(term[2])
        return mapping(check, key, item, list(zip(keys, items)))
    typ, values = terms(term)
    if op == "set":
        return distinct(check, typ, values)
    if op == "seq":
        return Value((*SEQ, typ), tuple(values))
    data = [v.data for v in values]
    if op in ("∀", "∃"):
        check.same(typ, "Bool", op)
        return Value("Bool", None if None in data else (all if op == "∀" else any)(data))
    if op in ("∑", "∏"):
        require(typ in NUMBERS, f"numeric terms {op}")
        zero = Fraction(0) if typ == "ℚ" else 0
        if None in data:
            return Value(typ)
        return Value(typ, sum(data, zero) if op == "∑" else prod(data, start=zero + 1))
    require(isinstance(typ, tuple) and typ[:2] == SET, f"set terms {op}")
    if not values:
        return Value(typ, ())
    out = values[0]
    for v in values[1:]:
        out = binary(check, "∪" if op == "⋃" else "∩", (out, v), (typ, typ))
    return out


def operation(check, op, parts, env):
    if op in ("¬", "∧", "∨", "⇒", "⇔"):
        return boolean(check, op, parts, env)
    if op in ("∀", "∃", "∑", "∏", "⋃", "⋂") or (
            op in ("seq", "map", "set") and parts and parts[0] in ("build", "filter")):
        return indexed(check, op, parts, env)
    if op in ("set", "map"):
        return collection(check, op, parts, env)
    if op in ("∈", "∉") and parts[1] in ("ℕ", "ℤ", "ℚ"):
        value = check.expr(parts[0], env)
        check.same(value.shape, check.shape(parts[1]), op)
        if parts[1] == "ℕ" and value.data is None:
            return Value("Bool")
        inside = parts[1] != "ℕ" or value.data >= 0
        return Value("Bool", inside == (op == "∈"))
    args = tuple(check.expr(p, env) for p in parts)
    types = tuple(apply(v.shape, check.subst) for v in args)
    if op == "index":
        return lookup(check, *args)
    if op in ARITH or op in ORDER:
        return numeric(check, op, args, types)
    if op in SETS or op in ("⊆", "∈", "∉", "=", "≠", "++"):
        return binary(check, op, args, types)
    raise NotImplementedError(op)
