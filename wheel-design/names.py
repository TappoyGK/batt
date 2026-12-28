"""仕様 04 の照合用モデル。構文木の名前とシグネチャを比較し、本体の型推論は行わない。"""
from dataclasses import dataclass
from pathlib import Path

from check_declarations import parse_file
from check_lexical import text_value
from check_inference import Conflict, Var, unify
from check_modules import InvalidModule, check_dependency, resolution_step
from check_expressions import ATOMS


TEXT = ("apply", "Seq", "Char")
BUILTINS = {"type": {"ℕ", "ℤ", "ℚ", "Text", "Char", "Bool", "Seq", "Set"},
            "value": {"indices", "dom", "Code"}}
DATA = {"type", "entity", "record", "tx effect", "final effect"}
ROUTINES = {"fn", "proof", "entry fn", "impl fn", "impl proof", "operation"}


def require(ok, message):
    if not ok:
        raise InvalidModule(message)


def add(table, key, value, label):
    if key in table:
        raise InvalidModule(f"duplicate {label}: {table[key]} / {value}")
    table[key] = value


def operator_owner(typ):
    """所属を外した左の型を宣言したモジュール。組み込みには定義元がない。"""
    if isinstance(typ, tuple) and typ[0] == "apply":
        typ = typ[1]
    return typ[1] if isinstance(typ, tuple) and typ[0] == "type" else None


def owner(file, unit):
    if unit.role == ".wh":
        return file.split("/")[0][:-3] + ".spec.wh"
    if unit.role == ".entry.wh":
        return unit.platform + ".platform.wh"
    return file


def simple(name):
    return name if isinstance(name, str) else name[1]


def declare(env, names):
    """束縛位置を外から番号付けする。同じ綴りの外側の変数も区別する。"""
    result = dict(env)
    seen = set()
    for name in names:
        if name == "_":
            continue
        require(name not in seen, f"duplicate binding {name}")
        seen.add(name)
        n = result.get(None, 0)
        result[name] = ("local", n)
        result[None] = n + 1
    return result


@dataclass(frozen=True)
class Signature:
    requirements: tuple
    effects: tuple
    values: tuple
    returns: tuple


@dataclass(frozen=True)
class TestCase:
    file: str
    line: int
    kind: str
    effects: tuple
    values: tuple
    limit: tuple
    target: tuple
    steps: tuple


class Package:
    """キーはパッケージ内の論理パス。値は Path または検査用のソース文字列。"""
    def __init__(self, sources, roots=None):
        self.sources = sources
        self.complete = roots is None
        self.units = {}
        self.exports = {}
        self.private = {}
        self.namespaces = {}
        self.operations = {}
        self.data = {}
        self.signatures = {}
        self.pairs = {}
        self.tests = {}
        self.kinds = {}
        for file in sorted(sources if roots is None else roots):
            self.read(file)
        for file, unit in self.units.items():
            self.collect(file, unit)
        for file, unit in self.units.items():
            if unit.platform:
                bindings = self.namespaces[file]
                for alias, target in self.namespaces[unit.platform + ".platform.wh"].items():
                    if target.endswith(".effect.wh"):
                        add(bindings, alias, target, alias)
            for d in unit.declarations:
                if d.kind == "operation":
                    receiver, op = d.name.split("!")
                    ref = ("type", file, receiver)
                    require(self.kinds.get(ref) in ("tx effect", "final effect"), f"unknown effect {receiver}")
                    add(self.operations, (ref, op), f"{file}:{d.line}", d.name)

    def read(self, file):
        if file in self.units:
            return self.units[file]
        require(file in self.sources, f"missing {file}")
        source = self.sources[file]
        unit = parse_file(Path(file), source.encode() if isinstance(source, str) else source.read_bytes())
        self.units[file] = unit
        bindings = self.namespaces[file] = {}
        if unit.platform:
            self.read(unit.platform + ".platform.wh")
        if unit.role == ".wh":
            header = self.read(owner(file, unit))
            check_dependency(header.platform, unit.platform or None)
        if unit.role == ".test.wh" and "/" not in file:
            header = file.removesuffix(".test.wh") + ".spec.wh"
            if header in self.sources:
                self.read(header)
        for original, alias in unit.imports:
            target = original + ".spec.wh"
            effect = original + ".effect.wh"
            if unit.role == ".platform.wh" and effect in self.sources:
                require(target not in self.sources, f"ambiguous use {original}")
                target = effect
            add(bindings, alias, target, alias)
            check_dependency(unit.platform, self.read(target).platform or None)
        return unit

    def collect(self, file, unit):
        module = owner(file, unit)
        table = self.private if unit.role == ".wh" else self.exports
        for d in unit.declarations:
            if d.kind not in DATA | {"fn", "proof"}:
                continue
            kind = "type" if d.kind in DATA else "proof" if d.kind == "proof" else "value"
            items = [(kind, d.name, d.kind)]
            if d.kind == "type" and d.signature[1][0] == "variants":
                items += [("value", v[1], "case") for v in d.signature[1][1:]]
            for space, name, category in items:
                ref = (space, module, name)
                overload = category in ("fn", "proof") and self.kinds.get(ref) == category
                require(ref not in self.kinds or overload,
                        f"duplicate {name} at {file}:{d.line}")
                self.kinds[ref] = category
                table.setdefault(ref, []).append((file, d))

    def check(self):
        scopes = {p: Scope(self, p) for p in self.units}
        shared = {}
        for file, unit in self.units.items():
            if unit.role == ".entry.wh" and unit.shared:
                args = tuple(scopes[file].term(a, {}, "type") for a in unit.shared)
                add(shared, owner(file, unit), (file, args), "impl[...]")
        platforms = {owner(f, u) for f, u in self.units.items() if u.role == ".entry.wh"}
        require(len(platforms) <= 1, "multiple platforms for one application")
        for file, unit in self.units.items():
            scope = scopes[file]
            if unit.role == ".platform.wh":
                names = tuple(map(simple, unit.shared))
                require(len(set(names)) == len(names), f"duplicate entry parameter in {file}")
                if file in platforms:
                    args = shared.get(file, ("", ()))[1]
                    require(len(args) == len(names), f"entry arguments in {file}")
                else:
                    args = tuple(("shared", i) for i in range(len(names)))
                scope.shared = dict(zip(names, args))
            for d in unit.declarations:
                if d.kind in DATA:
                    scope.data(d)

        declared, supplied, helpers = {}, {}, {}
        bodies, tests = [], []
        for file, unit in self.units.items():
            scope = scopes[file]
            for d in unit.declarations:
                if d.kind in DATA:
                    continue
                if d.kind not in ROUTINES:
                    tests.append((scope, d))
                    continue
                sig, bindings = scope.routine(d)
                if d.body:
                    bodies.append((scope, d, bindings))
                if d.kind == "operation":
                    self.signatures[f"{file}:{d.line}"] = sig
                    continue
                kind = "proof" if d.kind.endswith("proof") else "fn"
                module = owner(file, unit)
                shape = inputs(sig, self.data)
                if d.name in ("(+)", "(−)"):
                    require(not sig.effects and len(sig.values) == 2, f"operator inputs {d.name}")
                    require(operator_owner(shape[1][0]) == module, f"operator owner {d.name}")
                    result, limit = sig.returns
                    require(result[0] != "or" and limit == ("limit", frozenset()),
                            f"operator result or effect {d.name}")
                    if d.kind != "impl fn":
                        require(("failed", "false") in d.contracts or ("post", ("¬", "failed")) in d.contracts,
                                f"operator failure {d.name}")
                key = (module, kind, d.name, shape)
                where = f"{file}:{d.line}"
                impl = d.kind.startswith("impl ")
                table = supplied if impl else helpers if d.body else declared
                add(table, key, where, d.name)
                self.signatures[where] = sig

        providers = {owner(f, u) for f, u in self.units.items() if u.role == ".wh"} | platforms
        if self.complete:
            providers.update(f for f, u in self.units.items() if u.role == ".spec.wh")
        for key, place in declared.items():
            module, _, name, _ = key
            require(key not in helpers, f"missing impl marker {name} at {helpers.get(key)}")
            if module not in providers:
                continue
            require(key in supplied, f"missing impl {name} for {place}")
            actual = supplied[key]
            require(self.signatures[place] == self.signatures[actual],
                    f"signature mismatch {name}: {place} / {actual}")
            self.pairs[place] = actual
        for key, actual in supplied.items():
            require(key in declared, f"undeclared impl {key[2]} at {actual}")
        # 本体のエラーで公開宣言との不一致を隠さない。
        self.declared = declared
        self.helpers = helpers
        for scope, d, bindings in bodies:
            scope.term(d.body, bindings)
        for scope, d in tests:
            key = scope.file, text_value(d.name)
            if key in self.tests:
                raise InvalidModule(f"duplicate test {key}: {self.tests[key].line} / {d.line}")
            self.tests[key] = scope.test(d)
        return self

    def select(self, module, name, values, effects=(), *, internal=False, category="fn"):
        """None はそれぞれ独立した未知の型。共通する未知の型には同じ Var を使う。"""
        def term(t, params=None):
            if t is None:
                return Var()
            if not isinstance(t, tuple):
                return t
            if params is not None and t[:1] == ("generic",):
                return params.setdefault(t, Var())
            # 引数列には空のものもある。単一化する木には常に先頭のタグを付ける。
            return ("parts", *(term(item, params) for item in t))

        actual = term(inputs(Signature((), effects, values, ()), self.data))
        found = []
        visible = self.declared | self.helpers if internal else self.declared
        for (source, kind, candidate, expected), where in visible.items():
            if (source, kind, candidate) != (module, category, name):
                continue
            try:
                # 候補を試す間の代入は他の候補や呼び出し元へ持ち出さない。
                unify(term(expected, {}), actual, {})
            except Conflict:
                continue
            found.append(where)
        require(found, f"no match {name}")
        require(len(found) == 1, f"ambiguous {name}: {found}")
        return found[0]


class Scope:
    """use と on は一ファイルのものだけ。env はさらに内側で束縛した名前。"""
    def __init__(self, package, file):
        self.pkg = package
        self.file = file
        self.unit = package.units[file]
        self.module = owner(file, self.unit)
        self.aliases = package.namespaces[file]
        self.shared = {}
        self.internal = self.unit.role == ".wh"
        self.tested = ""
        if self.unit.role == ".test.wh" and "/" not in file:
            name = file.removesuffix(".test.wh") + ".spec.wh"
            if name in package.units:
                self.tested = name

    def internal_candidates(self, module):
        return module == self.tested or (module == self.module and self.unit.role in (".wh", ".test.wh"))

    def lookup(self, name, space, module=None):
        for target in ([module] if module else [self.module, self.tested]):
            if not target:
                continue
            ref = (space, target, name)
            visible = self.pkg.exports.get(ref, [])
            if not module and (self.internal or target == self.tested):
                visible = visible + self.pkg.private.get(ref, [])
            if visible:
                require(any(not self.pkg.units[f].platform or self.pkg.units[f].platform == self.unit.platform
                            or self.unit.role == ".platform.wh" for f, _ in visible),
                        f"platform required for {name} in {self.file}")
                return ref
        if not module and name in BUILTINS.get(space, ()):
            return TEXT if space == "type" and name == "Text" else name
        raise InvalidModule(f"unknown {space} {name} in {module or self.file}")

    def params(self, params, env):
        args = params[1:]
        effects = ()
        if args and args[0][0] == "effects":
            effects, args = args[0][1:], args[1:]
        names, types = set(), []
        for item in (*effects, *args):
            name, typ = item[1:] if item[0] == ":" else ("_", item)
            require(name == "_" or name not in names, f"duplicate parameter {name}")
            names.add(name)
            value = self.term(typ, env, "type")
            types.append(value)
            # 匿名の仮引数にも位置がある。
            env = dict(env)
            i = env.get(None, 0)
            if name != "_":
                env[name] = ("local", i)
                env["type", i] = value
            env[None] = i + 1
        return tuple(types[:len(effects)]), tuple(types[len(effects):]), env

    def result(self, returns, env):
        if not returns:
            return ()
        return self.term(returns[1], env, "type"), self.term(returns[2], env)

    def routine(self, decl):
        generic, params, returns = decl.signature
        env = declare({}, map(simple, generic))
        for i, parameter in enumerate(generic):
            env[simple(parameter)] = ("generic", i)
        env[None] = 0
        effects, values, local = self.params(params, env)
        result = self.result(returns, local)
        for _, expr in decl.contracts:
            self.term(expr, local)
        eq = tuple(not isinstance(g, str) for g in generic)
        return Signature(eq, effects, values, result), local

    def data(self, d):
        identity = ("type", self.module, d.name)
        if d.kind == "entity":
            return
        if d.kind == "type":
            generic, desc = d.signature
            env = declare({}, map(simple, generic))
            if desc[0] == "variants":
                for _, _, *payload in desc[1:]:
                    for typ in payload:
                        self.term(typ, env, "type")
            else:
                self.pkg.data[identity] = self.term(desc, env, "type")
            return
        generic, members = d.signature if d.kind == "record" else ((), d.signature)
        env = declare({}, map(simple, generic))
        local = declare(env, [name for _, name, _ in members])
        local.update({name: ("field", identity, name) for _, name, _ in members})
        fields = {}
        for kind, name, expr in members:
            if kind == ":":
                fields[name] = self.term(expr, local, "type")
            else:
                self.term(expr, local)
        self.pkg.data[identity] = fields

    def test(self, d):
        params, limit, target = d.signature
        effects, values, env = self.params(params, {}) if params else ((), (), {})
        if target:
            clause, path = target
            ref = self.term(path, {})
            require(self.pkg.kinds.get(ref) == "fn", f"expected function for trap {path}")
            candidates = self.pkg.exports.get(ref, [])
            if isinstance(path, str) and self.tested == ref[1]:
                candidates = candidates + self.pkg.private.get(ref, [])
            # 期待する契約の種類や本体の呼び出しから同名の宣言を選び直さない。
            require(len(candidates) == 1, f"ambiguous trap target {path}")
            file, fn = candidates[0]
            require(any(tag == clause for tag, _ in fn.contracts), f"missing {clause} for trap {path}")
            target = (clause, f"{file}:{fn.line}")
        return TestCase(self.file, d.line, d.kind, effects, values, self.term(limit, env),
                        target, self.term(d.body, env))

    def pattern(self, pat, env, names, *, root=True):
        if pat in ("_", "none"):
            return pat
        if isinstance(pat, str):
            if root:
                return self.lookup(pat, "value")
            names.append(pat)
            return ("bind", len(names) - 1)
        if pat[0] == ".":
            return self.term(pat, env)
        if pat[0] == ":":
            return (":", self.pattern(pat[1], env, names, root=False), self.term(pat[2], env, "type"))
        if pat[0] == "case":
            head = ("case", self.term(pat[1], env))
            parts = pat[2:]
        else:
            head, parts = ("tuple",), pat[1:]
        return (*head, *(self.pattern(p, env, names, root=False) for p in parts))

    def bind(self, pat, env):
        names = []
        tree = self.pattern(pat, env, names)
        return tree, declare(env, names)

    def domain(self, node, env):
        # ∈ の右の Seq[T] と buckets[i] は式の構文木ではどちらも index。
        head = node[1] if node[0] == "index" else node
        if isinstance(head, str):
            is_type = head not in env and (("type", self.module, head) in self.pkg.kinds
                                           or head in BUILTINS["type"])
        else:
            is_type = (head[0] == "." and head[1] in self.aliases and head[1] not in env
                       and ("type", self.aliases[head[1]], head[2]) in self.pkg.exports)
        if is_type:
            typ = self.term(head, env, "type", arity=int(head != node))
            return typ if head == node else ("apply", typ, self.domain(node[2], env))
        return self.term(node, env)

    def qualifier(self, part, env):
        # x ∈ s ∧ p(x) の先頭だけが x を導入する。
        if part[0] == "∧":
            first, local = self.qualifier(part[1], env)
            return ("∧", first, self.term(part[2], local)), local
        require(part[0] == "∈" and isinstance(part[1], str), "expected a comprehension binder")
        return ("∈", self.term(part[2], env)), declare(env, [part[1]])

    def term(self, node, env, space="value", *, arity=0):
        """束縛名を位置に置き換え、別名を宣言元に戻す。項目名はそのまま残す。"""
        if isinstance(node, str):
            if node in env:
                return env[node]
            if node in self.shared:
                actual = self.shared[node]
                require(actual[0] != "limit", f"effect used as type {node}")
                return actual
            if node in ATOMS or node == "none" or node[0] == '"' or node[0].isdigit():
                return node
            resolved = self.lookup(node, space)
            if space == "type" and node in BUILTINS["type"] and (resolved == node or resolved == TEXT):
                expected = 1 if node in ("Seq", "Set") else 0
                require(arity == expected, f"type arity {node}: expected {expected}, got {arity}")
            return resolved
        tag, *parts = node
        if tag == "apply":
            head = self.term(parts[0], env, "type", arity=len(parts) - 1)
            return ("apply", head, *(self.term(p, env, "type") for p in parts[1:]))
        if tag == ".":
            left, name = parts
            if left in self.aliases and left not in env:
                return self.lookup(name, space, self.aliases[left])
            return (".", self.term(left, env), name)
        if tag == "variable":
            if parts[0] in self.shared:
                limit = self.shared[parts[0]]
                require(limit[0] in ("limit", "shared"), f"type used as effect {parts[0]}")
                return limit
            require(parts[0] in env and env[parts[0]][0] == "generic", f"unknown effect {parts[0]}")
            return ("variable", env[parts[0]])
        if tag == "!":
            ref = self.term(parts[0], env)
            typ = env.get(("type", ref[1])) if ref[0] == "local" else None
            require((typ, parts[1]) in self.pkg.operations, f"unknown operation {parts[1]}")
            return ("!", ref, parts[1])
        if tag == "limit" or (tag == "tx" and parts[0][0] == "!"):
            return (tag, frozenset(self.term(p, env) for p in parts))
        if tag == "fn":
            effects, values, local = self.params(parts[0], env)
            return ("fn", effects, values, self.result(parts[1], local),
                    tuple((k, self.term(e, local)) for k, e in parts[2]))
        if tag == "×" and space == "type":
            # 型の照合には刻みの表記によらず、基底型と正確な数値を残す。
            def literal(x):
                return x if isinstance(x, str) else "−" + x[1]

            d = parts[0]
            step = (f"({literal(d[1])} ÷ {literal(d[2])})" if d[0] == "÷" else literal(d))
            return ("grid", *resolution_step(step, step))
        if tag == "subset":
            name, base, predicate = parts
            return ("subset", self.term(base, env, "type"), self.term(predicate, declare(env, [name])))
        if tag in ("body", "steps"):
            items = []
            for part in parts:
                if part[0] in ("let", "let?"):
                    value = self.term(part[2], env)
                    pat, env = self.bind(part[1], env)
                    items.append((part[0], pat, value))
                else:
                    items.append(self.term(part, env))
            return (tag, *items)
        if tag == "if" and parts[0][0] == "let":
            _, pattern, value = parts[0]
            pat, local = self.bind(pattern, env)
            return (tag, ("let", pat, self.term(value, env)), self.term(parts[1], local), self.term(parts[2], env))
        if tag in ("match", "convert"):
            arms = []
            for _, pattern, body in parts[1:]:
                pat, local = self.bind(pattern, env)
                arms.append(("↦", pat, self.term(body, local)))
            return (tag, self.term(parts[0], env), *arms)
        if tag in ("∈", "∉"):
            return (tag, self.term(parts[0], env), self.domain(parts[1], env))
        if tag in ("∀", "∃"):
            relation, *names, domain = parts[0]
            return (tag, relation, len(names), self.domain(domain, env),
                    self.term(parts[1], declare(env, names)))
        if tag in ("∑", "∏", "⋃", "⋂"):
            _, name, domain, *test = parts[0]
            local = declare(env, [name])
            return (tag, self.term(domain, env), *(self.term(e, local) for e in test), self.term(parts[1], local))
        if tag == "lambda":
            return (tag, len(parts) - 1, self.term(parts[-1], declare(env, parts[:-1])))
        if tag in ("map", "set", "seq") and parts and parts[-1][0] == "|":
            head, (_, condition) = parts
            if head[0] == "∈":
                domain, local = self.qualifier(head, env)
                return (tag, "filter", domain, self.term(condition, local))
            domain, local = self.qualifier(condition, env)
            return (tag, "build", self.term(head, local), domain)
        if tag in ("with", "record"):
            fields = []
            for _, target, expr in parts[1:]:
                local = env
                if not isinstance(target, str):
                    _, key, index = target
                    if index[0] == "∈":
                        index, local = self.qualifier(index, env)
                    else:
                        index = self.term(index, env)
                    target = ("index", key, index)
                fields.append((target, self.term(expr, local)))
            return (tag, self.term(parts[0], env, "type" if tag == "record" else "value"), *fields)
        if tag == "by":
            # 証明名として引くのは右辺の一番外側の呼び出しだけ。実引数は値の式。
            match parts[1]:
                case ("call", head, *args):
                    evidence = ("proof", head, *args)
                case ("lambda", *params, ("body", ("tail", ("call", head, *args)))):
                    evidence = ("lambda", *params, ("body", ("tail", ("proof", head, *args))))
                case _:
                    raise InvalidModule("expected proof call after by")
            return (tag, self.term(parts[0], env), self.term(evidence, env))
        if tag == "proof":
            target = self.term(parts[0], env, "proof")
            require(target[0] == "proof", "expected proof name")
            return (tag, target, *(self.term(e, env) for e in parts[1:]))
        if tag == "fresh":
            return (tag, self.term(parts[0], env, "type"))
        if tag == "call":
            space = "value"
        return (tag, *(self.term(p, env, space) for p in parts))


def inputs(signature, data):
    """候補を区別できる部分だけを残す。元の注釈は Signature に保存しておく。"""
    assigned = {}

    def value_type(ref, seen=()):
        require(ref not in seen, f"cyclic domain {ref}")
        if ref[0] == "local":
            require(ref in assigned, f"unknown domain {ref}")
            return assigned[ref]
        if ref[0] in (".", "field"):
            owner_type = ref[1] if ref[0] == "field" else value_type(ref[1], seen)
            fields = data.get(owner_type)
            require(isinstance(fields, dict) and ref[2] in fields, f"unknown field {ref[2]}")
            return shape(fields[ref[2]], (*seen, ref))
        raise InvalidModule(f"unknown domain {ref}")

    def shape(t, seen=()):
        if t is None or isinstance(t, Var):
            return t
        if t == "Text":
            return TEXT
        if t == "ℕ":
            return "ℤ"
        if isinstance(t, str):
            return t
        if t[0] == "type":
            definition = data.get(t)
            if definition is None or isinstance(definition, dict):
                return t
            require(t not in seen, f"cyclic type {t}")
            return shape(definition, (*seen, t))
        if t[0] == "subset":
            return shape(t[1], seen)
        if t[0] == "grid":
            return t[1]
        if t[0] == "call" and t[1] == "indices":
            return "ℤ"
        if t[0] == "call" and t[1] == "dom":
            domain = value_type(t[2])
            require(domain[0] == "→", "expected a map")
            return domain[1]
        if t[0] in ("local", ".", "field"):
            value = value_type(t, seen)
            require(value[:2] == ("apply", "Set"), "expected a set")
            return value[2]
        if t[0] == "fn":
            _, effects, values, (result, _), _ = t
            if result[0] == "or":
                result = result[1]
            outer = assigned.copy()
            groups = arguments(effects, values)
            resolved = ("fn", *groups, shape(result))
            assigned.clear()
            assigned.update(outer)
            return resolved
        if t[0] in ("generic", "shared"):
            return t
        return ("→" if t[0] == "⇀" else t[0], *(shape(x, seen) for x in t[1:]))

    def arguments(effects, values):
        items = []
        for typ in (*effects, *values):
            value = shape(typ)
            assigned["local", len(assigned)] = value
            items.append(value)
        return tuple(items[:len(effects)]), tuple(items[len(effects):])

    return arguments(signature.effects, signature.values)
