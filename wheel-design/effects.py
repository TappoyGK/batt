"""仕様09。具体的な作用上限を持つ関数と操作を名前解決後の構文木から照合する。"""

from check_effects import Declaration, Rejected, Tx, check_context, check_limit
from names import Scope


class Effects:
    def __init__(self, pkg):
        self.pkg = pkg
        self.kinds = {ref: kind.split()[0] for ref, kind in pkg.kinds.items()
                      if kind in ("tx effect", "final effect")}
        self.declarations = {}
        self.entries = set()
        self.inside = {}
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
                if any(t in self.kinds for t in (*sig.values, sig.returns[0])):
                    raise Rejected("effect used as a value")
                self.declarations[where] = Declaration(d.name, sig.effects, sig.values, sig.returns[0], allowed)
                # 実体を受け取っただけでは取引に参加しない。上限にある操作で判定する。
                if d.kind == "operation":
                    receiver = ("type", file, d.name.split("!")[0])
                    inside = self.kinds[receiver] == "tx"
                elif unit.role in (".platform.wh", ".entry.wh"):
                    inside = False
                else:
                    inside = any(not isinstance(atom, Tx) and atom[0] is not None
                                 and self.kinds[sig.effects[atom[0]]] == "tx" for atom in allowed)
                check_context(allowed, sig.effects, self.kinds, None, inside)
                self.inside[where] = inside

    @staticmethod
    def position(ref, types):
        if ref[:1] != ("local",) or ref[1] >= len(types):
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

    def connect(self, where, instances, groups=()):
        """入口の公開上限を使う。実装の中で使われなかった許可も検査する。"""
        if where not in self.entries:
            raise Rejected("expected platform entry")
        entry = self.declarations[where]
        if len(instances) != len(entry.effects):
            raise Rejected("effect arity")
        check_context(entry.allowed, entry.effects, self.kinds, instances, False, groups)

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
                where = self.pkg.operations[types[i], op]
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
        if tag == "tx":
            if inside:
                raise Rejected("nested tx")
            needed = self.collect(scope, types, parts[0], True)
            # その tx の本体から集める。囲む関数の上限や fresh は参加の根拠にならない。
            operations = frozenset(op for op in needed if op[0] is not None)
            return (needed - operations) | {Tx(operations)}
        if tag in ("call", "call!"):
            needed, args = self.call(scope, types, node)
            check_context(needed, types, self.kinds, None, inside)
            for arg in args:
                if self.collect(scope, types, arg, inside):
                    raise Rejected("effect in value argument")
            return needed
        if tag == "fresh":
            return {self.permission(node, types)}
        if tag == "local" and parts[0] < len(types):
            raise Rejected("effect used as a value")
        if tag in ("lambda", "by", "fn", "proof"):
            raise Rejected("unsupported higher-order or proof term")
        if tag == "assert" and self.collect(scope, types, parts[0], inside):
            raise Rejected("effect in assertion")
        if tag in ("assert", "value", "type", "local", "bind"):
            return set()
        return set().union(*(self.collect(scope, types, part, inside) for part in parts))
