"""meaning.program が返す命令列を Python の関数に直して動かす。"""
import re


class Stopped(Exception):
    """実行時の検査が見つけた違反。型か節と位置。"""


OPERATIONS = {"+": "+", "−": "-", "×": "*", "=": "==", "⇔": "==", "≠": "!=", "<": "<", "≤": "<=", ">": ">", "≥": ">=",
              "∧": "and", "∨": "or", "++": "+"}
ESCAPES = {"n": "\n", "t": "\t", "r": "\r", "0": "\0"}


def key(place):
    return place["file"], place["at"]["byte"]


def shown(ty):
    match ty:
        case ("Word", w):
            return w
        case ("Named", _, module, name):
            return f"{module.removesuffix('.spec.wh').removesuffix('.wh')}.{name}"
        case ("Node", "apply", [("Word", "Seq"), ("Word", "Char")]):
            return "Text"
        case ("Node", "apply", [("Word", "Seq"), item]):
            return f"Seq[{shown(item)}]"
    raise ValueError(ty)


def characters(spelling):
    return tuple(re.sub(r"\\(.)", lambda m: ESCAPES.get(m[1], m[1]), spelling[1:-1], flags=re.S))


class Machine:
    """値は int、bool、文字（str）、列（tuple）、ケース（名前で始まる tuple の Case）、レコード（dict の Record）。"""

    def __init__(self, program):
        self.fields, self.aliases = {}, {}
        for d in program["definitions"]:
            if d["meaning"] == ("Stored",):
                self.fields.setdefault((d["module"], d["name"]), []).append(d["field"])
            elif d["meaning"] == ("Alias",):
                self.aliases[d["module"], d["name"]] = d["body"]
        self.types, self.lines = [], []
        self.names = {}
        self.env = {"Case": Case, "Record": Record, "Stopped": Stopped, "T": self.types, "member": self.member,
                    "chars": characters, "shown": shown}
        self.subsets = {}
        for i, s in enumerate(program["subsets"]):
            self.lines.append(f"def s{i}(v1): return {self.value(s['condition'])}")
            self.subsets[str(s["ty"])] = (s["base"], f"s{i}")
        for i, f in enumerate(program["functions"]):
            for place in [f["at"], *f["public"]]:
                self.names[key(place)] = f"f{i}"
        self.public = {}
        for f in program["functions"]:
            self.function(f)
            name = self.names[key(f["at"])]
            self.public[f["module"].removesuffix(".spec.wh"), f["name"]] = name
        exec(compile("\n".join(self.lines), "<wheel1>", "exec"), self.env)

    def call(self, module, name, args):
        return self.env[self.public[module, name]](*args)

    def member(self, ty, v):
        if ty == ("Word", "ℕ"):
            return v >= 0
        if str(ty) in self.subsets:
            base, condition = self.subsets[str(ty)]
            return self.member(base, v) and self.env[condition](v)
        if ty[0] == "Named" and ty[2:] in self.aliases:
            return self.member(self.aliases[ty[2:]], v)
        if ty[0] == "Node" and ty[1] == "apply" and ty[2][0] == ("Word", "Seq"):
            return all(self.member(ty[2][1], x) for x in v)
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
            case ("Operation", w, _, a, b):
                return f"({v(a)} {OPERATIONS[w]} {v(b)})"
            case ("Items", _, xs):
                return f"({''.join(v(a) + ', ' for a in xs)})"
            case ("Fields", ty, xs):
                names = self.fields.get(ty[2:], [])
                assert len(names) == len(xs)
                return f"Record({{{', '.join(f'{n!r}: {v(a)}' for n, a in zip(names, xs))}}})"
            case ("CaseValue", _, name, xs):
                return f"Case(({name!r}, {''.join(v(a) + ', ' for a in xs)}))"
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
        self.lines.append(f"def {self.names[key(f['at'])]}({params}):")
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
            case ("Again", xs):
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
                case ("Call", slot, target, args):
                    self.put(depth, f"e{slot['id']} = {self.names[key(target)]}({', '.join(map(v, args))})")
                case ("Set", slot, a):
                    self.put(depth, f"v{slot['id']} = {v(a)}")
                case ("Pick", slot, c, yes, no):
                    for head, side in ((f"if {v(c)}:", yes), ("else:", no)):
                        self.put(depth, head)
                        self.steps(side["steps"], depth + 1)
                        self.put(depth + 1, f"v{slot['id']} = {v(side['value'])}")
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
                    self.put(depth, f"if {given}not member({self.type(ty)}, {v(a)}): raise Stopped(({shown(ty)!r}, {key(place)!r}))")
                case ("Keep", n, kind, a, place):
                    test = {"post": f"e{n}[1] and not {v(a)}", "defined": f"e{n}[1] != {v(a)}", "failed": f"e{n}[0] != {v(a)}"}[kind]
                    self.put(depth, f"if {test}: raise Stopped(({kind!r}, {key(place)!r}))")
                case _:
                    raise ValueError(s)


class Case(tuple):
    def part(self, name, i):
        assert self[0] == name, (self[0], name)
        return self[i + 1]


class Record(dict):
    pass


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
