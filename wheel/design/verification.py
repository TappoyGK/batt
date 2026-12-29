"""仕様10の適合例。名前解決済みの式を使い、操作の公開契約から許される応答を選ぶ。"""
from dataclasses import dataclass
from itertools import product
import operator

from check_lexical import text_value
from check_transactions import Exit, Store, Violation, normal
from evaluation import Case, Evaluation, receive
from names import GeneratedIdentifier, Scope, TEXT, require


class Incomplete(Exception):
    """未指定の状態、未対応の式、探索の打ち切りを成功に含めない。"""


class Excluded(Exception):
    """検査の出発点で pre が偽。内部呼び出しでの違反とは区別する。"""


class Fork(Exception):
    """次に試せる応答が複数ある。各経路で同じ初期状態から再生する。"""


@dataclass(frozen=True)
class Routine:
    name: str
    where: str
    signature: object
    names: tuple
    conditions: tuple
    body: tuple


def routines(pkg):
    """公開・非公開を同じ方法で取り出す。内部参照の権限は各宣言の Scope のまま。"""
    by_location = {(file, str(d.line)): d for file, u in pkg.units.items() for d in u.declarations}
    for (file, line), d in by_location.items():
        if d.kind not in ("fn", "operation"):
            continue
        where = f"{file}:{line}"
        sig, clauses = pkg.signatures[where], pkg.contracts[where]
        names = tuple(p[1] for p in d.signature[1][1][1:]) if sig.effects else ()
        tree = ()
        if d.kind == "fn":
            path, pos = pkg.pairs.get(where, where).rsplit(":", 1)
            impl = by_location[path, pos]
            local = Scope(pkg, path)
            tree = local.term(impl.body, local.routine(impl)[1])
        yield d.name, Routine(d.name, where, sig, names, clauses, tree)


class Program:
    def __init__(self, pkg):
        self.pkg = pkg
        self.functions = {}
        self.operations = {}
        self.constructors = {ref for ref, k in pkg.kinds.items() if k == "case"}
        for name, routine in routines(pkg):
            file = routine.where.rsplit(":", 1)[0]
            if "!" in name:
                receiver, op = name.split("!")
                self.operations[("type", file, receiver), op] = routine
            else:
                self.functions[routine.where] = routine

    def select(self, ref):
        # ここで実行する例では同じモジュール・名前の候補は一つ。
        candidates = self.pkg.exports.get(ref, []) + self.pkg.private.get(ref, [])
        if len(candidates) != 1:
            raise Incomplete(f"ambiguous target {ref}")
        file, d = candidates[0]
        return self.functions[f"{file}:{d.line}"]

    def variants(self, typ):
        if self.pkg.kinds.get(typ) != "type":
            raise Incomplete(f"unsupported type {typ}")
        (_, d), = self.pkg.exports.get(typ, []) + self.pkg.private.get(typ, [])
        tag, *items = d.signature[1]
        if tag != "variants":
            raise Incomplete(f"unsupported type {typ}")
        for _, name, *_ in items:
            yield ("value", typ[1], name), self.pkg.payloads[typ, name]

    def domain(self, typ, texts=None, visiting=frozenset()):
        """texts を与えた場合だけ文字列の有限標本を使う。無限型を勝手に切らない。"""
        if typ == "Bool":
            return (False, True)
        if typ == TEXT and texts is not None:
            return texts
        if typ in visiting:
            raise Incomplete(f"recursive domain {typ}")
        return tuple(Case(ref, args) for ref, fields in self.variants(typ)
                     for args in product(*(self.domain(t, texts, visiting | {typ}) for t in fields)))

    def member(self, value, typ):
        if typ == "ℤ":
            return type(value) is int
        if typ == "ℕ":
            return type(value) is int and value >= 0
        if typ == "Bool":
            return type(value) is bool
        if typ == TEXT:
            return isinstance(value, str)
        if typ[0] == "tuple":
            return (isinstance(value, tuple) and len(value) == len(typ) - 1
                    and all(self.member(v, t) for v, t in zip(value, typ[1:])))
        if typ[:2] == ("apply", "Seq"):
            return isinstance(value, tuple) and all(self.member(v, typ[2]) for v in value)
        if self.pkg.kinds.get(typ) == "entity":
            return isinstance(value, Identity) and value.typ == typ
        fields = dict(self.variants(typ)).get(value.ref) if isinstance(value, Case) else None
        return fields is not None and len(fields) == len(value.fields) and all(
            self.member(v, t) for v, t in zip(value.fields, fields))


@dataclass(frozen=True, eq=False)
class Identity:
    typ: tuple


BINARY = {"=": operator.eq, "≠": operator.ne, "⇔": operator.eq, "≥": operator.ge,
          "<": operator.lt, ">": operator.gt, "≤": operator.le, "+": operator.add,
          "−": operator.sub, "×": operator.mul, "++": operator.add, "⊆": operator.le, "∖": operator.sub,
          "∈": lambda x, s: x in s, "∉": lambda x, s: x not in s}


class Run(Evaluation):
    """評価順、fail の伝播、取引の確定・取り消しは仕様07のモデルと共有する。"""
    def __init__(self, program, state=None, choices=(), steps=10000, texts=None):
        super().__init__(Store(state or {}))
        self.program = program
        self.constructors = program.constructors
        self.choices = choices
        self.trace = []
        self.steps = steps
        self.texts = texts
        self.fresh = []
        self.frame = {}
        self.types = {}
        self.observed = set()

    def value(self, node, env):
        return receive(self.expr(node, env))

    def expr(self, node, env):
        self.steps -= 1
        if self.steps < 0:
            raise Incomplete("step limit")
        if isinstance(node, str):
            if node.startswith('"'):
                return normal(text_value(node))
            if node in ("before", "after"):
                return normal(self.frame[node][self.frame["receiver"]])
            if node in ("defined", "failed", "result"):
                end = self.frame["exit"]
                if node == "result":
                    return normal(receive(end))
                return normal(end.failed if node == "failed" else bool(end.values))
        match node:
            case (".", "before" | "after" as side, name) if name in self.frame["names"]:
                return normal(self.frame[side][self.frame["names"][name]])
            case ("¬", x):
                return normal(not self.value(x, env))
            case ("∧", x, y):
                return normal(self.value(x, env) and self.value(y, env))
            case ("∨", x, y):
                return normal(self.value(x, env) or self.value(y, env))
            case ("⇒", x, y):
                return normal(not self.value(x, env) or self.value(y, env))
            case (op, x, y) if op in BINARY:
                return normal(BINARY[op](self.value(x, env), self.value(y, env)))
            case ("call", "dom", m):
                return normal(frozenset(self.value(m, env)))
            case ("call", "indices", xs):
                return normal(range(len(self.value(xs, env))))
            case ("index", xs, i):
                return normal(self.value(xs, env)[self.value(i, env)])
            case ("∑", domain, term):
                return normal(sum(self.value(term, env + (v,)) for v in self.value(domain, env)))
            case ("tuple", *items):
                return normal(tuple(self.value(x, env) for x in items))
            case ("seq" | "set" as kind, *items):
                values = tuple(self.value(x, env) for x in items)
                return normal(values if kind == "seq" else frozenset(values))
            case ("with", base, *items):
                old = self.value(base, env)
                result = dict(old)
                changed = set()
                for key, source in items:
                    field = key if isinstance(key, str) else key[1]
                    if field in changed:
                        raise Incomplete("multiple updates to one field")
                    changed.add(field)
                    if isinstance(key, str):
                        result[key] = self.value(source, env)
                    else:
                        _, _, index = key
                        if index[0] == "∈":
                            updates = {p: self.value(source, env + (p,)) for p in self.value(index[1], env)}
                        else:
                            updates = {self.value(index, env): self.value(source, env)}
                        result[field] = {**old[field], **updates}
                return normal(result)
            case ("fresh", typ):
                self.fresh.append(Identity(typ))
                return normal(self.fresh[-1])
            case ("created", term):
                return normal(self.value(term, env) in self.fresh[self.frame["start"]:])
        return super().expr(node, env)

    def invoke(self, ref, args, repack):
        if ref[0] == "!":
            _, receiver, op = ref
            routine = self.program.operations[self.types[receiver], op]
            return self.call_routine(routine, tuple(args), receiver, repack)
        if self.program.pkg.kinds.get(ref) == "fn":
            return self.call_routine(self.program.select(ref), tuple(args), repack=repack)
        return super().invoke(ref, args, repack)

    def exit_flags(self, routine, args, end):
        self.frame["exit"] = end
        for clause, actual in (("defined", bool(end.values)), ("failed", end.failed)):
            for kind, term in routine.conditions:
                if kind == clause and self.value(term, args) != actual:
                    return clause

    def conditions(self, routine, args, end):
        error = self.exit_flags(routine, args, end)
        if error or not end.values:
            return error
        for i, term in enumerate((t for k, t in routine.conditions if k == "post"), 1):
            if not self.value(term, args):
                return f"post[{i}]"

    def transition(self, routine, args, end):
        """例の after 等式から状態を構築。指定のない正常出口を不変と仮定しない。"""
        frame = self.frame
        if self.exit_flags(routine, args, end):
            return None
        updates = {}
        frame["after"] = updates
        for kind, term in routine.conditions:
            if kind != "post" or not end.values:
                continue
            if term[0] == "⇒":
                if not self.value(term[1], args):
                    continue
                term = term[2]
            # 先行する節を満たさない応答では、残高の参照自体が未定義になり得る。
            if term[0] != "=" or not (term[1] == "after" or term[1][:2] == (".", "after")):
                if not self.value(term, args):
                    return None
                continue
            lhs, rhs = term[1:]
            if lhs == "after":
                key = frame["receiver"]
            else:
                key = frame["names"][lhs[2]]
            if end.failed:
                return None
            value = self.value(rhs, args)
            if key in updates and updates[key] != value:
                return None
            updates[key] = value
        if not end.failed:
            for key in (frame["receiver"], *frame["names"].values()):
                if frame["before"].get(key) and key not in updates:
                    raise Incomplete(f"unspecified after {routine.where}")
            if any(n < 0 for state in updates.values() for n in state.get("balance", {}).values()):
                return None
        return {**frame["before"], **updates}

    def before_states(self):
        """初回の状態は入力で固定。通常の操作の間には外界からの変更を許す。"""
        if self.store.active:
            yield self.store.work
            return
        # 同じ実体を複数の位置に渡しても、直前の状態は一つ。
        keys = dict.fromkeys((self.frame["receiver"], *self.frame["names"].values()))
        seen = [key for key in keys if key in self.observed]
        self.observed.update(keys)

        def states(key):
            fields = self.program.pkg.data[GeneratedIdentifier(self.types[key], "State")]
            for values in product(*(self.program.domain(t, self.texts) for t in fields.values())):
                yield dict(zip(fields, values))

        for values in product(*(states(key) for key in seen)):
            yield {**self.store.work, **dict(zip(seen, values))}

    def operation(self, routine, args, pre):
        # 戻り型の各値と終了区分を組にして、契約に合わないものを除く。
        typ = routine.signature.returns[0]
        optional = typ[0] == "or"
        results = [(v,) for v in self.program.domain(typ[1] if optional else typ, self.texts)]
        if optional:
            results.append(())  # 不在は値域に加えず、値を渡さない出口を試す。
        allowed = []
        for before in self.before_states():
            self.frame["before"] = before
            pre()
            count = len(allowed)
            for values in results:
                for failed in (False, True):
                    end = Exit(failed, values)
                    state = self.transition(routine, args, end)
                    if state is not None:
                        allowed.append((before, end, state))
            if count == len(allowed):
                raise Incomplete(f"no admissible response {routine.where}")
        if not allowed:
            raise Incomplete(f"no initial state {routine.where}")
        at = len(self.trace)
        if len(allowed) > 1 and at >= len(self.choices):
            raise Fork(tuple(range(len(allowed))))
        index = self.choices[at] if at < len(self.choices) else 0
        self.frame["before"], end, self.store.work = allowed[index]
        if not self.store.active:
            self.store.visible = self.store.work
        self.trace.append((index, routine.name, args, end))
        return end

    def call_routine(self, routine, args, receiver=None, repack=None):
        saved = self.frame
        names = dict(zip(routine.names, args))
        self.frame = {"before": self.store.work, "receiver": receiver, "names": names, "start": len(self.fresh)}
        for name, typ in zip(args, routine.signature.effects):
            if typ[0] == "active":
                typ = typ[1]
            require(self.types.setdefault(name, typ) == typ, "effect type")

        result = routine.signature.returns[0]
        optional = result[0] == "or"
        value_type = result[1] if optional else result

        def check(end):
            self.frame["after"] = self.store.work
            if end.values and not self.program.member(receive(end), value_type):
                raise Violation("return type", routine.where)
            error = self.conditions(routine, args, end)
            if error:
                violation = Violation(error, routine.where)
                violation.observed = end
                raise violation

        def pre():
            for index, term in enumerate((x for k, x in routine.conditions if k == "pre"), 1):
                if not self.value(term, args):
                    if not saved and receiver is None:
                        raise Excluded(routine.where)
                    raise Violation(f"pre[{index}]", routine.where)

        try:
            if receiver is None:
                pre()
                body = lambda: self.body(routine.body, args)
            else:
                body = lambda: self.operation(routine, args, pre)
            return self.store.call(body, check, defined=None if optional else True, repack=repack)
        finally:
            self.frame = saved
