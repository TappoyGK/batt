"""仕様09。具体的な作用上限を持つ関数と操作を名前解決後の構文木から照合する。"""

from check_effects import Declaration, Rejected, Tx, check_context, check_limit
from names import Scope


class Effects:
    def __init__(self, pkg):
        self.pkg = pkg
        self.kinds = {ref: kind for ref, kind in pkg.kinds.items() if kind in ("tx", "effect")}
        self.kinds.update({("active", ref): "active" for ref, kind in pkg.kinds.items() if kind == "tx"})
        self.session = None
        self.declarations = {}
        self.entries = set()
        self.inside = {}
        for key, data in pkg.data.items():
            if isinstance(key, tuple) and key[0] == "field":
                continue
            for typ in data.values() if isinstance(data, dict) else (data,):
                self.value_type(typ)
        for payload in pkg.payloads.values():
            for typ in payload:
                self.value_type(typ)
        for file, unit in pkg.units.items():
            for d in unit.declarations:
                where = f"{file}:{d.line}"
                if where not in pkg.signatures or d.kind.endswith("proof"):
                    continue
                if d.kind == "entry fn":
                    self.entries.add(where)
                sig = pkg.signatures[where]
                limit = sig.returns[1]
                if limit[0] != "limit":
                    raise Rejected("uninstantiated effect variable")
                allowed = frozenset(self.permission(item, sig.effects) for item in limit[1])
                if any(t not in self.kinds for t in sig.effects):
                    raise Rejected("expected effect type")
                for typ in (*sig.values, sig.returns[0]):
                    self.value_type(typ)
                self.declarations[where] = Declaration(d.name, sig.effects, sig.values, sig.returns[0], allowed)
                active = sum(self.kinds[t] == "active" for t in sig.effects)
                if active > 1:
                    raise Rejected("multiple active transactions")
                if active and unit.role in (".platform.wh", ".entry.wh", ".effect.wh"):
                    raise Rejected("unexpected active tx")
                inside = bool(active)
                if d.kind == "operation" and unit.role == ".tx.wh":
                    if sig.effects or allowed:
                        raise Rejected("tx method has external effects")
                    inside = True
                check_context(allowed, sig.effects, self.kinds, None, inside)
                self.inside[where] = inside

        # 後ろで宣言された関数を契約が呼ぶ場合も、公開上限が必要になる。
        for where, clauses in pkg.contracts.items():
            if not clauses or where not in self.declarations:
                continue
            scope = Scope(pkg, where.rsplit(":", 1)[0])
            for _, expr in clauses:
                if self.collect(scope, pkg.signatures[where].effects, expr, self.inside[where]):
                    raise Rejected("effect in contract")

    def value_type(self, typ):
        if typ in self.kinds:
            raise Rejected("effect used as a value")
        if not isinstance(typ, tuple) or not typ:
            return
        if typ[0] == "fn":
            # 関数値の実体引数は呼び出し時に渡す。関数値への格納ではない。
            _, _, values, result, _ = typ
            for t in (*values, result[0]):
                self.value_type(t)
        elif typ[0] == "subset":
            self.value_type(typ[1])
        else:
            for t in typ[1:]:
                self.value_type(t)

    def position(self, ref, types):
        if self.session == ref:
            return len(types) - 1
        if ref[:1] != ("local",) or ref[1] >= len(types) - int(self.session is not None):
            raise Rejected("expected effect argument")
        return ref[1]

    def permission(self, item, types):
        match item:
            case ("!", ref, op):
                return self.position(ref, types), op
            case ("fresh", typ):
                if self.pkg.kinds.get(typ) != "entity":
                    raise Rejected("fresh requires entity")
                return None, typ
            case ("tx", group):
                return Tx(frozenset(self.permission(atom, types) for atom in group))
        raise Rejected("unsupported permission")

    def connect(self, where, instances):
        """入口の公開上限を使う。実装の中で使われなかった許可も検査する。"""
        if where not in self.entries:
            raise Rejected("expected platform entry")
        entry = self.declarations[where]
        if len(instances) != len(entry.effects):
            raise Rejected("effect arity")
        check_context(entry.allowed, entry.effects, self.kinds, instances, False)

    def body(self, file, d):
        where = f"{file}:{d.line}"
        scope = Scope(self.pkg, file)
        _, env = scope.routine(d)
        decl = self.declarations[where]
        body = scope.term(d.body, env)
        required = self.collect(scope, decl.effects, body, self.inside[where])
        check_limit(required, decl.allowed)
        return required

    def resolve(self, scope, node, effect_types, arity):
        _, module, name = node[1]
        return self.pkg.select(module, name, (None,) * arity, effect_types,
                               internal=scope.internal_candidates(module))

    def call(self, scope, types, node):
        tag, head, *args = node
        actual = ()
        if args and args[0][0] == "effects":
            actual = tuple(self.position(ref, types) for ref in args[0][1:])
            args = args[1:]
        effect_types = tuple(types[i] for i in actual)
        direct = set()
        match head:
            case ("!", receiver, op):
                i = self.position(receiver, types)
                typ = types[i]
                where = self.pkg.operations[typ[1] if typ[0] == "active" else typ, op]
                direct.add((i, op))
            case ("value", _, _) if self.pkg.kinds[head] == "fn":
                where = self.resolve(scope, node, effect_types, len(args))
            case _ if tag == "call" and not actual and (
                    isinstance(head, str) or self.pkg.kinds.get(head) == "case"):
                return set(), args
            case _:
                raise Rejected("unsupported callee")
        callee = self.declarations[where]
        if effect_types != callee.effects or len(args) != len(callee.values):
            raise Rejected("call arguments")
        if tag == "call" and (callee.allowed or actual or direct):
            raise Rejected("missing !")
        return direct | callee.substitute(actual), args

    def collect(self, scope, types, node, inside):
        if not isinstance(node, tuple) or not node:
            return set()
        tag, *parts = node
        if tag == "transaction":
            if inside:
                raise Rejected("nested tx")
            owner, session, body = parts
            i = self.position(owner, types)
            self.session = session
            try:
                needed = self.collect(scope, types + (("active", types[i]),), body, True)
            finally:
                self.session = None
            operations = frozenset((i, op) for pos, op in needed if pos is not None)
            return {atom for atom in needed if atom[0] is None} | {Tx(operations)}
        if tag in ("call", "call!"):
            needed, args = self.call(scope, types, node)
            check_context(needed, types, self.kinds, None, inside)
            for arg in args:
                if self.collect(scope, types, arg, inside):
                    raise Rejected("effect in value argument")
            return needed
        if tag == "fresh":
            return {self.permission(node, types)}
        if tag == "local" and (node == self.session or parts[0] < len(types) - int(self.session is not None)):
            raise Rejected("effect used as a value")
        if tag in ("lambda", "by", "fn", "proof"):
            raise Rejected("unsupported higher-order or proof term")
        if tag in ("value", "type", "local", "bind"):
            return set()
        return set().union(*(self.collect(scope, types, part, inside) for part in parts))
