"""仕様 05、06 の適合例用。解決済みの式から型を求め、値を受け渡す位置に条件を置く。"""

from dataclasses import replace as annotate
from fractions import Fraction

from check_expressions import Located
from check_inference import Var, apply, free, unify, Conflict
from evaluation import natural
from check_resolution import fits
from check_static import decision
from names import Scope, Signature, inputs, require
from operations import Value, named, operation, string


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
        self.active = True
        self.pkg = scope.pkg
        self.subst = {}
        self.facts = set()
        self.calls = []
        self.targets = {}
        self.residual = []
        self.independent = {}
        self.pure_results = {}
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

    def comparable(self, typ):
        """再帰先で型が大きくなっても、各型引数に必要な情報は Eq の真偽だけ。"""
        answers = {}

        def eq(t, params):
            if isinstance(t, str):
                return True
            if t[0] == "fn":
                return False
            if t[0] == "local":
                return params[t[1]]
            if t[0] == "subset":
                return eq(t[1], params)
            if t[0] in ("tuple", "→", "⇀"):
                return all(eq(part, params) for part in t[1:])
            if t[0] in ("call", "field", "grid"):
                return eq(self.shape(t), params)
            if t[0] == "apply":
                if t[1] in ("Seq", "Set"):
                    return eq(t[2], params)
                return answers.setdefault((t[1], tuple(eq(a, params) for a in t[2:])), True)
            if t[0] == "type":
                return answers.setdefault((t, ()), True)
            raise NotImplementedError(t)

        while True:
            previous = answers.copy()
            result = eq(typ, ())
            for (ref, args), possible in previous.items():
                if possible and not all(eq(field, args) for field in self.fields(ref)):
                    answers[ref, args] = False
            if previous == answers:
                return result

    def fields(self, t):
        if self.pkg.kinds[t] == "entity":
            return ()
        if self.pkg.kinds[t] == "record":
            return self.pkg.data[t].values()
        if t in self.pkg.data:
            return (self.pkg.data[t],)
        return [field for (owner, _), fields in self.pkg.payloads.items() if owner == t
                for field in fields]

    def constrained(self, typ):
        if typ[0] == "type":
            definition = self.pkg.data.get(typ)
            return isinstance(definition, tuple) and self.constrained(definition)
        if typ[0] in ("apply", "tuple"):
            return any(self.constrained(x) for x in typ[1:])
        return typ == "ℕ" or typ[0] in ("subset", "grid", "call")

    def require_member(self, value, typ, place, *, static=False):
        """既知の条件を先に使い、未確認なら反例と実行可能性を区別する。"""
        if not self.active or (value, typ) in self.facts or not self.constrained(typ):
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
            elif value in self.independent and not self.residual:
                # この位置に到達する入力を実際に選べる。戻り型が ℤ というだけでは不可。
                name = self.independent[value]
                require(False, f"counterexample at {place}: {name} = −1 ∉ ℕ")
        elif typ[0] == "subset":
            self.require_member(value, typ[1], place, static=static)
            predicate = self.expr(typ[2], locals_of([value]))
            self.same(predicate.shape, "Bool", "subset")
            ok = predicate.data
        elif typ[0] == "grid":
            if data is not None:
                ok = fits(Fraction(data), typ[2])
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
        if isinstance(ref, str):
            return named(self, ref, args), False
        _, module, name = ref
        if self.pkg.kinds.get(ref) == "case":
            (file, decl), = self.pkg.exports[ref]
            payload, = [parts for _, case, *parts in decl.signature[1][1:] if case == name]
            require(len(payload) == len(args), f"arity {name}")
            for i, (arg, raw) in enumerate(zip(args, payload)):
                self.accept(arg, Scope(self.pkg, file).term(raw, {}, "type"), f"{name}({i})")
            return Value(("type", module, decl.name)), False

        # ここには呼び出しの期待結果型がまだ届いていない。
        known = tuple(apply(arg.shape, self.subst) for arg in args)
        where = self.pkg.select(module, name, known, internal=self.scope.internal_candidates(module))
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
        if not sig.effects and not sig.requirements and sig.returns[1] == ("limit", frozenset()):
            # 型引数のない純粋な直接呼び出し。評価は省かず、有値経路の同じ項を識別する。
            keys = tuple((v.shape, v.data) if type(v.data) in (int, bool, Fraction) else v for v in args)
            out = self.pure_results.setdefault((where, keys), out)
        self.facts.add((out, declared))
        return out, optional

    def expr(self, tree, env, *, optional=False):
        if isinstance(tree, str):
            if tree.startswith('"'):
                return string(tree)
            if tree[0].isdigit():
                return Value("ℚ", Fraction(tree)) if "." in tree else Value("ℤ", natural(tree))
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
        # 短絡・条件付き列挙の内側では、元の入力をそのまま反例にできない。
        if op in ("or", "∧", "∨", "⇒", "∀", "∃", "∑", "∏", "⋃", "⋂") or (
                op in ("seq", "set", "map") and parts and parts[0] in ("build", "filter")):
            self.independent.clear()
        if op == "or":
            a = self.expr(parts[0], env, optional=True)
            b = self.expr(parts[1], env)
            self.same(a.shape, b.shape, "or")
            return Value(a.shape)
        if op == "call":
            value, may_omit = self.call(parts[0], [self.expr(p, env) for p in parts[1:]])
            # 実引数の検査後、その入力で呼び出しが戻るとは限らない。
            self.independent.clear()
            if self.pkg.kinds.get(parts[0]) == "fn":
                self.targets[tree] = self.calls[-1]
            require(optional or not may_omit, f"value required at {parts[0][-1]}")
            return value
        if op == "tuple":
            values = tuple(self.expr(p, env) for p in parts)
            return Value(("tuple", *(v.shape for v in values)), values)
        if op == "seq" and (not parts or parts[0] not in ("build", "filter")):
            values = tuple(self.expr(p, env) for p in parts)
            item = self.variable("[]")
            for v in values:
                self.same(item, v.shape, "sequence")
            return Value(("apply", "Seq", item), values)
        return operation(self, op, parts, env)

    def block(self, body, env=None, result=None):
        env = dict(env or {})
        for op, *parts in body[1:]:
            if op in ("tail", "ret", "fail"):
                term, = parts
                optional = result[0] == "or"
                if term == "none":
                    require(optional, "no result permitted only with or none")
                elif op == "tail" and term[0] == "if":
                    _, condition, yes, no = term
                    self.accept(self.expr(condition, env), "Bool", "if")
                    self.independent.clear()
                    before = self.facts.copy()
                    for branch in (yes, no):
                        self.facts = before.copy()
                        self.block(branch, env, result)
                    self.facts = before
                else:
                    # 末尾呼び出しだけが不在を含めて委譲できる。ret e と fail e は値が要る。
                    typ = result[1] if optional else result
                    value = self.expr(term, env, optional=optional and op == "tail")
                    self.accept(value, typ, op, tuple(env.values()))
            else:
                assert op in ("let", "let?")
                if op == "let?":
                    require(result is not None and result[0] == "or", "cannot propagate absence")
                pat, rhs = parts
                value = self.expr(rhs, env, optional=op == "let?")
                multiple = pat[0] == "tuple"
                bindings = pat[1:] if multiple else [pat]
                types = [replace(p[2], env) for p in bindings]
                place = Located("let", op.byte) if isinstance(op, Located) else "let"
                self.accept(value, ("tuple", *types) if multiple else types[0], place)
                items = value.data if multiple else (value,)
                if items is None:  # 公開宣言から組の型だけが分かる場合
                    items = tuple(Value(self.shape(t)) for t in types)
                for (_, name, _), x, typ in zip(bindings, items, types):
                    self.facts.add((x, typ))
                    if name != "_":
                        env["local", len(env)] = annotate(x, declared=typ)
            self.finish()
        return env

    def function(self, declaration):
        """仮引数を任意の入力のまま扱い、公開仕様から使える所属を記録する。"""
        sig, local = self.scope.routine(declaration)
        env = locals_of(Value(self.shape(t), declared=t) for t in sig.values)
        # 自由に選べる整数入力だけを反例に使う。impl の pre は対応する公開宣言にある。
        contract = declaration
        if declaration.kind == "impl fn":
            source = f"{self.scope.file}:{declaration.line}"
            module = self.scope.module
            contract, = (d for d in self.pkg.units[module].declarations
                         if self.pkg.pairs.get(f"{module}:{d.line}") == source)
        if (not sig.effects and all(t in ("ℤ", "ℕ", "Bool") for t in sig.values)
                and not any(kind == "pre" for kind, _ in contract.contracts)):
            for i, (_, name, _) in enumerate(declaration.signature[1][1:]):
                if sig.values[i] == "ℤ":
                    self.independent[env["local", i]] = name
        for value, typ in zip(env.values(), sig.values):
            self.facts.add((value, replace(typ, env)))
        return self.scope.term(declaration.body, local), env, sig.returns[0]

    def guarded(self, declaration):
        """if x ∈ T then … else … の二枝。"""
        body, env, result = self.function(declaration)
        _, (tail, (op, (relation, x, typ), yes, no)) = body
        assert (tail, op, relation) == ("tail", "if", "∈")
        value = self.expr(x, env)
        self.independent.clear()
        self.same(value.shape, self.shape(typ), "∈")
        before = self.facts.copy()
        self.facts.add((value, replace(typ, env)))
        self.block(yes, env, result)
        self.facts = before
        self.block(no, env, result)
