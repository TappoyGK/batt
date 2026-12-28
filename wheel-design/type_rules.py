"""仕様 05 の適合例用。解決済みの式から型を求め、値を受け渡す位置に条件を置く。"""

from dataclasses import dataclass, field, replace as annotate
from fractions import Fraction

from check_inference import Var, apply, free, unify, Conflict
from check_modules import resolution_types
from check_resolution import fits
from check_static import decision
from names import TEXT, Scope, Signature, inputs, require


@dataclass(frozen=True)
class Value:
    # 別の注釈で受け直しても同じ値。data がないときも値そのものはある。
    shape: object = field(compare=False)
    data: object = field(default=None, compare=False)
    declared: object = field(default=None, compare=False)
    identity: object = field(default_factory=object, repr=False)


def replace(t, env):
    if t in env:
        return env[t]
    if isinstance(t, tuple):
        return tuple(replace(x, env) for x in t)
    return t


def evidence(pattern, actual, collected):
    """適合例のデータ型から T の位置に書かれた条件を取る。"""
    if pattern[0] == "generic":
        if not free(actual):
            collected.setdefault(pattern, set()).add(actual)
    elif pattern[0] in ("tuple", "apply") and isinstance(actual, tuple):
        for p, a in zip(pattern[1:], actual[1:]):
            evidence(p, a, collected)


def locals_of(values):
    return {("local", i): v for i, v in enumerate(values)}


class Check:
    def __init__(self, scope):
        self.scope = scope
        self.pkg = scope.pkg
        self.subst = {}
        self.facts = set()
        self.calls = []
        self.residual = []
        self.variables = []
        self.equality = []

    def shape(self, t):
        return inputs(Signature((), (), (t,), ()), self.pkg.data)[1][0]

    def variable(self, place):
        v = Var()
        self.variables.append((v, place))
        return v

    def same(self, actual, expected, place):
        try:
            unify(actual, expected, self.subst)
        except Conflict as error:
            require(False, f"type mismatch at {place}: {actual} / {expected} {error}")

    def finish(self):
        for var, place in self.variables:
            require(not free(apply(var, self.subst)), f"need type at {place}")
        for typ, place in self.equality:
            require(self.comparable(apply(typ, self.subst)), f"Eq required at {place}")
        self.variables.clear()
        self.equality.clear()

    def comparable(self, t, seen=()):
        if t in seen or isinstance(t, str):
            return True
        if t[0] == "apply":
            return self.comparable(t[2], seen)
        if t[0] == "tuple":
            return all(self.comparable(part, seen) for part in t[1:])
        if t[0] == "type":
            return all(field[0] != "fn" and self.comparable(self.shape(field), (*seen, t))
                       for field in self.fields(t))
        raise NotImplementedError(t)

    def fields(self, t):
        if self.pkg.kinds[t] == "entity":
            return ()
        if self.pkg.kinds[t] == "record":
            return self.pkg.data[t].values()
        (file, decl), = self.pkg.exports[t]
        return [Scope(self.pkg, file).term(p, {}, "type")
                for _, _, *payload in decl.signature[1][1:] for p in payload]

    def constrained(self, typ):
        if typ[0] == "type":
            definition = self.pkg.data.get(typ)
            return isinstance(definition, tuple) and self.constrained(definition)
        if typ[0] in ("apply", "tuple"):
            return any(self.constrained(x) for x in typ[1:])
        return typ == "ℕ" or typ[0] in ("subset", "×", "call")

    def require_member(self, value, typ, place, *, static=False):
        """既知の条件を先に使い、未確認なら反例と実行可能性を区別する。"""
        if (value, typ) in self.facts or not self.constrained(typ):
            return
        if typ[0] == "type" and typ in self.pkg.data:
            definition = self.pkg.data[typ]
            if not isinstance(definition, dict):
                return self.require_member(value, definition, place, static=static)
        data = value.data
        ok = None
        if typ == "ℕ":
            if data is not None:
                ok = data >= 0
        elif typ[0] == "subset" and typ[2] == (">", ("local", 0), "0"):
            self.require_member(value, typ[1], place, static=static)
            if data is not None:
                ok = data > 0
        elif typ[0] == "×" and isinstance(typ[1], str):
            step = resolution_types(f"type D ≔ {typ[1]} × ℤ")["D"][1]
            if data is not None:
                ok = fits(data, step)
        elif typ[:2] == ("call", "indices"):
            if data is not None and typ[2].data is not None:
                ok = 0 <= data < len(typ[2].data)
        elif typ[:2] == ("apply", "Seq") or typ[0] == "tuple":
            if data is not None:
                for i, item in enumerate(data):
                    target = typ[2] if typ[0] == "apply" else typ[i + 1]
                    self.require_member(item, target, f"{place}[{i}]", static=static)
                return
        else:
            raise NotImplementedError(typ)
        outcome = decision(ok is True, violation=ok is False, executable=True, static=static)
        if outcome == "runtime":
            self.residual.append((place, value, typ))
        else:
            require(outcome == "proved", f"{outcome} at {place}: {data} ∉ {typ}")

    def accept(self, value, typ, place, args=(), variables=None):
        shape = replace(self.shape(typ), variables or {})
        self.same(value.shape, shape, place)
        # 型引数の具体化で、受取先の所属を実引数全体に課さない。
        self.require_member(value, replace(typ, locals_of(args)), place)

    def common(self, types):
        first = next(iter(types))
        if len(types) == 1:
            return first
        if first[0] in ("tuple", "apply") and all(t[0] == first[0] for t in types):
            return (first[0], *(self.common(set(parts)) for parts in list(zip(*types))[1:]))
        return self.shape(first)

    def call(self, ref, args):
        _, module, name = ref
        if self.pkg.kinds[ref] == "case":
            (file, decl), = self.pkg.exports[ref]
            payload, = [parts for _, case, *parts in decl.signature[1][1:] if case == name]
            require(len(payload) == len(args), f"arity {name}")
            for i, (arg, raw) in enumerate(zip(args, payload)):
                self.accept(arg, Scope(self.pkg, file).term(raw, {}, "type"), f"{name}({i})")
            return Value(("type", module, decl.name)), False

        # ここには呼び出しの期待結果型がまだ届いていない。
        known = tuple(apply(arg.shape, self.subst) for arg in args)
        where = self.pkg.select(module, name, known)
        self.calls.append(where)
        sig = self.pkg.signatures[where]
        variables = {("generic", i): self.variable(where) for i in range(len(sig.requirements))}
        for var, eq in zip(variables.values(), sig.requirements):
            if eq:
                self.equality.append((var, where))
        collected = {}
        for arg, typ in zip(args, sig.values):
            evidence(typ, arg.declared or apply(arg.shape, self.subst), collected)
        for i, (arg, typ) in enumerate(zip(args, sig.values)):
            self.accept(arg, typ, f"{name}({i})", args, variables)
        result = sig.returns[0]
        optional = result[0] == "or"
        typ = result[1] if optional else result
        full = {key: self.common(ts) for key, ts in collected.items()}
        shape = replace(self.shape(typ), variables)
        declared = replace(typ, {**locals_of(args), **variables, **full})
        out = Value(shape, declared=declared)
        self.facts.add((out, declared))
        return out, optional

    def expr(self, tree, env, *, optional=False):
        if isinstance(tree, str):
            if tree.startswith('"') and "\\" not in tree:
                return Value(TEXT, tree[1:-1])
            if tree[0].isdigit():
                return Value("ℚ", Fraction(tree)) if "." in tree else Value("ℤ", int(tree))
            if tree in ("true", "false"):
                return Value("Bool", tree == "true")
            if tree == "∅":
                item = self.variable("∅")
                self.equality.append((item, "∅"))
                return Value(("apply", "Set", item), ())
            raise NotImplementedError(tree)
        op, *parts = tree
        if op == "local":
            return env[tree]
        if op == "or":
            a = self.expr(parts[0], env, optional=True)
            b = self.expr(parts[1], env)
            self.same(a.shape, b.shape, "or")
            return Value(a.shape)
        if op == "call":
            value, may_omit = self.call(parts[0], [self.expr(p, env) for p in parts[1:]])
            require(optional or not may_omit, f"value required at {parts[0][-1]}")
            return value
        values = tuple(self.expr(p, env) for p in parts)
        if op == "tuple":
            return Value(("tuple", *(v.shape for v in values)), values)
        if op == "seq":
            item = self.variable("[]")
            for v in values:
                self.same(item, v.shape, "sequence")
            return Value(("apply", "Seq", item), values)
        if op == "=":
            self.same(values[0].shape, values[1].shape, "=")
            self.equality.append((values[0].shape, "="))
            return Value("Bool")
        if op == "−" and len(values) == 1:
            self.same(values[0].shape, "ℤ", op)
            x = values[0].data
            return Value("ℤ", -x if x is not None else None)
        if op == "index":
            base, i = values
            shape = apply(base.shape, self.subst)
            require(isinstance(shape, tuple) and shape[:2] == ("apply", "Seq"),
                    "expected sequence")
            self.same(i.shape, "ℤ", "index")
            self.require_member(i, ("call", "indices", base), "index")
            if base.data is not None and i.data is not None:
                return Value("Char", base.data[i.data]) if isinstance(base.data, str) else base.data[i.data]
            item = Value(shape[2])
            for x, typ in list(self.facts):
                if x == base and typ[:2] == ("apply", "Seq"):
                    self.facts.add((item, typ[2]))
            return item
        raise NotImplementedError(tree)

    def block(self, body, env=None, result=None):
        env = dict(env or {})
        for op, *parts in body[1:]:
            if op == "assert":
                self.accept(self.expr(parts[0], env), "Bool", op)
            elif op == "tail":
                if parts[0] == "none":
                    require(result[0] == "or", "no result permitted only with or none")
                else:
                    typ = result[1] if result[0] == "or" else result
                    self.accept(self.expr(parts[0], env), typ, "tail", tuple(env.values()))
            else:
                assert op in ("let", "let?")
                if op == "let?":
                    require(result is not None and result[0] == "or", "cannot propagate absence")
                pat, rhs = parts
                value = self.expr(rhs, env, optional=op == "let?")
                multiple = pat[0] == "tuple"
                bindings = pat[1:] if multiple else [pat]
                types = [replace(p[2], env) for p in bindings]
                self.accept(value, ("tuple", *types) if multiple else types[0], "let")
                items = value.data if multiple else (value,)
                if items is None:  # 公開宣言から組の型だけが分かる場合
                    items = tuple(Value(self.shape(t)) for t in types)
                for (_, name, _), x, typ in zip(bindings, items, types):
                    if name != "_":
                        env["local", len(env)] = annotate(x, declared=typ)
                        self.facts.add((x, typ))
            self.finish()
        return env

    def guarded(self, declaration):
        """if x ∈ T then … else … の二枝。仮引数を任意の入力のまま扱う。"""
        sig, local = self.scope.routine(declaration)
        env = locals_of(Value(self.shape(t), declared=t) for t in sig.values)
        for value, typ in zip(env.values(), sig.values):
            self.facts.add((value, replace(typ, env)))
        body = self.scope.term(declaration.body, local)
        _, (tail, (op, (relation, x, typ), yes, no)) = body
        assert (tail, op, relation) == ("tail", "if", "∈")
        value = self.expr(x, env)
        self.same(value.shape, self.shape(typ), "∈")
        before = self.facts.copy()
        self.facts.add((value, replace(typ, env)))
        self.block(yes, env, sig.returns[0])
        self.facts = before
        self.block(no, env, sig.returns[0])
