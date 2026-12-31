"""meaning.program が返す命令列を Python の関数に直して動かす。"""
from fractions import Fraction
from functools import partial
from itertools import combinations
import re

# 関数の値を呼ぶ Call の呼び出し先（walk.applied）
APPLIED = ("", 0)


class Stopped(Exception):
    """実行時の検査が見つけた違反。型か節と位置。"""


OPERATIONS = {"+": "+", "−": "-", "×": "*", "=": "==", "⇔": "==", "≠": "!=", "<": "<", "≤": "<=", ">": ">", "≥": ">=",
              "∧": "and", "∨": "or", "++": "+", "∪": "|", "∩": "&", "∖": "-", "△": "^", "⊆": "<="}
# 集め方ごとの、始めの値と、要素ごとの文
LOOPS = {"Kept": ("Group()", "if {x}: {to}[{item}] = None"), "Group": ("Group()", "{to}[{x}] = None"), "Row": ("()", "{to} += ({x},)"),
         "Image": ("Group()", "assert {x} not in {to}; {to}[{x}] = {y}"), "Pairs": ("Group()", "{to}.setdefault({x}, {y})"), "Union": ("Group()", "{to} |= {x}"),
         "Common": ("None", "{to} = {x} if {to} is None else {to} & {x}"), "Sum": ("0", "{to} += {x}"), "Product": ("1", "{to} *= {x}"),
         "Every": ("True", "{to} = {to} and {x}"), "Some": ("False", "{to} = {to} or {x}")}
ESCAPES = {"n": "\n", "t": "\t", "r": "\r", "0": "\0"}


def key(place):
    return place["file"], place["at"]["byte"]


SCALARS = {"Integer": "ℤ", "Natural": "ℕ", "Rational": "ℚ", "Boolean": "Bool", "Character": "Char"}


def shown(ty):
    match ty:
        case (name,) if name in SCALARS:
            return SCALARS[name]
        case ("Word", w):
            return w
        case ("Named", _, module, name):
            return f"{module.removesuffix('.spec.wh').removesuffix('.wh')}.{name}"
        case ("SeqOf", ("Character",)):
            return "Text"
        case ("SeqOf", item):
            return f"Seq[{shown(item)}]"
        case ("SetOf", item):
            return f"Set[{shown(item)}]"
        case ("Applied", head, [item]):
            return f"{shown(head)}[{shown(item)}]"
        case ("InSet", _, _, written):
            return shown(written)
        case ("PartialMap", key, item):
            return f"{shown(key)}⇀{shown(item)}"
        case ("TotalMap", key, item):
            return f"{shown(key)}→{shown(item)}"
        case ("TupleOf", xs):
            return f"({','.join(map(shown, xs))})"
        case ("Node", ".", [a, b]):
            return f"{shown(a)}.{shown(b)}"
        case ("Node", "call", [f, a]):
            return f"{shown(f)}({shown(a)})"
        case ("Member", _, _, name):
            return name
        case ("Local", i):
            return f"${i + 1}"
    raise ValueError(ty)


def characters(spelling):
    return tuple(re.sub(r"\\(.)", lambda m: ESCAPES.get(m[1], m[1]), spelling[1:-1], flags=re.S))


class Machine:
    """値は int、bool、文字（str）、列（tuple）、ケース（名前で始まる tuple の Case）、レコード（dict の Record）、
    集合と写像（Group。集合の値はすべて None）。組はラベルが "0"、"1" のレコード。"""

    def __init__(self, program):
        self.fields, self.aliases = {}, {}
        for d in program["definitions"]["all"]:
            if d["meaning"] == ("Stored",):
                self.fields.setdefault((d["module"], d["name"]), []).append(d["field"])
            elif d["meaning"] == ("Alias",):
                self.aliases[d["module"], d["name"]] = d["body"]
        self.types, self.lines = [], []
        self.names = {}
        self.folds = []  # 囲む反復の、状態、添字、添字の進み方
        self.env = {"Case": Case, "Record": Record, "Stopped": Stopped, "T": self.types, "member": self.member,
                    "chars": characters, "Group": Group, "Fraction": Fraction, "partial": partial, "group": group, "domain": lambda m: Group.fromkeys(m),
                    "subsets": lambda s: [Group.fromkeys(x) for n in range(len(s) + 1) for x in combinations(s, n)]}
        # 部分型の条件と計算で決まる項目も、関数を呼ぶ。
        for i, f in enumerate(program["functions"]):
            for place in [f["at"], *f["public"]]:
                self.names[key(place), str(f["args"])] = f"f{i}"
        self.subsets = {}
        self.derived = {(str(d["ty"]), d["field"]): f"d{i}" for i, d in enumerate(program["derived"])}
        for i, d in enumerate(program["derived"]):
            self.side(f"d{i}", d["value"])
        for i, s in enumerate(program["subsets"]):
            self.side(f"s{i}", s["condition"])
            self.subsets[str(s["ty"])] = (s["base"], f"s{i}")
        self.public = {}
        for f in program["functions"]:
            self.function(f)
            name = self.names[key(f["at"]), str(f["args"])]
            self.public[f["module"].removesuffix(".spec.wh"), f["name"]] = name
        exec(compile("\n".join(self.lines), "<wheel1>", "exec"), self.env)

    def call(self, module, name, args):
        return self.env[self.public[module, name]](*args)

    def side(self, name, x):
        self.lines.append(f"def {name}(v1):")
        self.steps(x["steps"], 2)
        self.put(2, f"return {self.value(x['value'])}")

    def member(self, ty, v):
        if ty == ("Natural",):
            return v >= 0
        if str(ty) in self.subsets:
            base, condition = self.subsets[str(ty)]
            return self.member(base, v) and self.env[condition](v)
        if ty[0] == "Named" and ty[2:] in self.aliases:
            return self.member(self.aliases[ty[2:]], v)
        if ty[0] == "SeqOf":
            return all(self.member(ty[1], x) for x in v)
        return True

    def type(self, ty):
        self.types.append(ty)
        return f"T[{len(self.types) - 1}]"

    def value(self, x):
        v = self.value
        match x:
            case ("Variable", n):
                return f"v{n}"
            case ("Integer", negative, digits):
                return f"(-{int(digits)})" if negative else str(int(digits))
            case ("Fraction", q):
                return f"Fraction({q.numerator}, {q.denominator})"
            case ("RationalOf" | "Given" , a):
                return v(a)
            case ("Recast", _, _, a):
                return v(a)
            case ("Closure", _, target, types, held):
                return f"partial({self.names[key(target), str(types)]}, {''.join(v(a) + ', ' for a in held)})"
            case ("ExitWhole", n):
                return f"e{n}"
            case ("Truth", b):
                return str(b)
            case ("Quoted", w):
                return f"chars({w!r})"
            case ("Minus", a):
                return f"(-{v(a)})"
            case ("Not", a):
                return f"(not {v(a)})"
            case ("Operation", "⇒", _, a, b):
                return f"(not {v(a)} or {v(b)})"
            case ("Operation", "÷", _, a, b):
                return f"(Fraction({v(a)}) / {v(b)})"
            case ("Operation", w, _, a, b):
                return f"({v(a)} {OPERATIONS[w]} {v(b)})"
            case ("Items", _, xs):
                return f"({''.join(v(a) + ', ' for a in xs)})"
            case ("Group", ty, xs) if ty[0] == "SetOf":
                return f"Group.fromkeys(({''.join(v(a) + ', ' for a in xs)}))"
            case ("Group", _, xs):
                return f"group(({''.join(f'({v(a)}, {v(b)}), ' for a, b in zip(xs[::2], xs[1::2]))}))"
            case ("HasItem", _, a, b):
                return f"({v(b)} in {v(a)})"
            case ("ValueAt", _, a, b):
                return f"{v(a)}[{v(b)}]"
            case ("KeysOf", _, a):
                return f"domain({v(a)})"
            case ("IndicesOf", _, a):
                return f"Group.fromkeys(range(len({v(a)})))"
            case ("SubsetsOf", _, a):
                return f"subsets({v(a)})"
            case ("AsMany", a, b):
                return f"(len({v(a)}) == len({v(b)}))"
            case ("Replaced", _, a, b):
                return f"Group({{**{v(a)}, **{v(b)}}})"
            case ("Fields", ty, xs):
                head = ty[1] if ty[0] == "Applied" else ty
                names = [str(i) for i in range(len(xs))] if ty[0] == "TupleOf" else self.fields.get(head[2:], [])
                assert len(names) == len(xs)
                return f"Record({{{', '.join(f'{n!r}: {v(a)}' for n, a in zip(names, xs))}}})"
            case ("CaseValue", _, name, xs):
                return f"Case(({name!r}, {''.join(v(a) + ', ' for a in xs)}))"
            case ("FieldAt", ty, a, name) if (str(ty), name) in self.derived:
                return f"{self.derived[str(ty), name]}({v(a)})"
            case ("FieldAt", _, a, name):
                return f"{v(a)}[{name!r}]"
            case ("PayloadAt", _, a, name, i):
                return f"{v(a)}.part({name!r}, {i})"
            case ("IsCase", _, a, name):
                return f"({v(a)}[0] == {name!r})"
            case ("IndexAt", _, a, i):
                return f"{v(a)}[{v(i)}]"
            case ("IsIndex", _, a, i):
                return f"(0 <= {v(i)} < len({v(a)}))"
            case ("IsMember", ty, a):
                return f"member({self.type(ty)}, {v(a)})"
            case ("NumberOf", a):
                return f"ord({v(a)})"
            case ("CharOf", a):
                return f"chr({v(a)})"
            case ("ExitValue", n):
                return f"e{n}[2]"
            case ("ExitDefined", n):
                return f"e{n}[1]"
            case ("ExitFailed", n):
                return f"e{n}[0]"
        raise ValueError(x)

    def function(self, f):
        params = ", ".join(f"v{p['id']}" for p in f["params"])
        self.lines.append(f"def {self.names[key(f['at']), str(f['args'])]}({params}):")
        self.lines.append("  while True:")
        self.params = params
        self.block(f["body"], 4)

    def put(self, depth, line):
        self.lines.append(" " * depth + line)

    def block(self, b, depth):
        self.steps(b["steps"], depth)
        match b["end"]:
            case ("Return", n):
                self.put(depth, f"return e{n}")
            case ("Next", xs):
                states, item, pace = self.folds[-1]
                if xs:
                    self.put(depth, f"{states}, = {''.join(self.value(x) + ', ' for x in xs)}")
                self.put(depth, f"{item} += {pace}")
                self.put(depth, "continue")
            case ("Again", _, xs):
                if self.folds:
                    raise ValueError("a call of the function itself from a fold")
                if xs:
                    self.put(depth, f"{self.params}, = {''.join(self.value(x) + ', ' for x in xs)}")
                self.put(depth, "continue")
            case ("Branch", c, yes, no):
                self.put(depth, f"if {self.value(c)}:")
                self.block(yes, depth + 1)
                self.block(no, depth)

    def steps(self, steps, depth):
        v = self.value
        for s in steps:
            match s:
                case ("Call", slot, target, types, _, args) if key(target) == APPLIED:
                    self.put(depth, f"e{slot['id']} = {v(args[0])}({', '.join(map(v, args[1:]))})")
                case ("Call", slot, target, types, _, args):
                    self.put(depth, f"e{slot['id']} = {self.names[key(target), str(types)]}({', '.join(map(v, args))})")
                case ("Set", slot, a):
                    self.put(depth, f"v{slot['id']} = {v(a)}")
                case ("Pick", slot, c, yes, no):
                    to = "e" if slot["ty"][0] == "Exit" else "v"
                    for head, side in ((f"if {v(c)}:", yes), ("else:", no)):
                        self.put(depth, head)
                        self.steps(side["steps"], depth + 1)
                        self.put(depth + 1, f"{to}{slot['id']} = {v(side['value'])}")
                case ("Leave", c, other):
                    self.put(depth, f"if not {v(c)}:")
                    self.block(other, depth + 1)
                case ("Take", n, slot, absent):
                    for b in absent:
                        self.put(depth, f"if not e{n}[1]:")
                        self.block(b, depth + 1)
                    self.put(depth, f"v{slot['id']} = e{n}[2]")
                case ("Make", slot, fails, given):
                    self.put(depth, f"e{slot['id']} = ({v(fails)}, {bool(given)}, {v(given[0]) if given else None})")
                case ("Require", ty, a, place, exits):
                    given = "".join(f"e{n}[1] and " for n in exits)
                    self.put(depth, f"if {given}not {v(a)}: raise Stopped(({shown(ty)!r}, {key(place)!r}))")
                case ("Keep", n, (kind,), a, place):
                    word = kind.lower()
                    test = {"pre": f"not {v(a)}", "post": f"e{n}[1] and not {v(a)}", "defined": f"e{n}[1] != {v(a)}", "failed": f"e{n}[0] != {v(a)}"}[word]
                    self.put(depth, f"if {test}: raise Stopped(({word!r}, {key(place)!r}))")
                case ("Here", _, _):
                    pass
                case ("Fold", slot, states, starts, _, a, item, course, body):
                    names, at = ", ".join(f"v{x['id']}" for x in states), f"v{item['id']}"
                    if states:
                        self.put(depth, f"{names}, = {''.join(v(x) + ', ' for x in starts)}")
                    self.put(depth, f"{at} = {v(course['start'])}")
                    self.put(depth, f"while {at} < len({v(a)}):")
                    self.folds.append((names, at, course["pace"]))
                    self.block(body, depth + 1)
                    self.folds.pop()
                    self.put(depth, f"v{slot['id']} = " + (names if len(states) == 1 else "Record({" + ", ".join(f"'{i}': v{x['id']}" for i, x in enumerate(states)) + "})"))
                case ("Loop", slot, (kind,), _, a, item, inner, xs):
                    to, start, line = f"v{slot['id']}", *LOOPS[kind]
                    self.put(depth, f"{to} = {start}")
                    self.put(depth, f"for v{item['id']} in {v(a)}:")
                    self.steps(inner, depth + 1)
                    self.put(depth + 1, line.format(to=to, item=f"v{item['id']}", x=v(xs[0]), y=v(xs[-1])))
                case _:
                    raise ValueError(s)


class Case(tuple):
    def part(self, name, i):
        assert self[0] == name, (self[0], name)
        return self[i + 1]


class Record(dict):
    def __hash__(self):
        return hash(tuple(self.items()))


class Group(dict):
    """取り出す順は加えた順。等しさは順によらない。"""

    def __hash__(self):
        return hash(frozenset(self.items()))

    def __le__(self, other):
        return all(x in other for x in self)

    def __or__(self, other):
        return Group({**self, **other})

    def __and__(self, other):
        return Group.fromkeys(x for x in self if x in other)

    def __sub__(self, other):
        return Group.fromkeys(x for x in self if x not in other)

    def __xor__(self, other):
        return (self - other) | (other - self)


def group(pairs):
    assert len({k for k, _ in pairs}) == len(pairs), pairs
    return Group(pairs)


def plain(v):
    """check_parser.Shown が生成 C の出力から読む形。空の列と空の文字列は区別しない。"""
    if isinstance(v, Case):
        return (v[0], *map(plain, v[1:]))
    if isinstance(v, Record):
        return {k: plain(x) for k, x in v.items()}
    if isinstance(v, (tuple, list)):
        return "".join(v) if v and all(isinstance(x, str) for x in v) else [plain(x) for x in v]
    return [] if v == "" else v


def same_form(v):
    """Shown が読んだ値を plain と同じ形にする。"""
    if isinstance(v, tuple):
        return (v[0], *map(same_form, v[1:]))
    if isinstance(v, dict):
        return {k: same_form(x) for k, x in v.items()}
    if isinstance(v, list):
        return [same_form(x) for x in v]
    return [] if v == "" else v
