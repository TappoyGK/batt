"""仕様07の適合例で使う本体だけを、名前解決後の木から評価する。"""
from dataclasses import dataclass

from check_modules import InvalidModule
from check_transactions import Propagate, Store, Violation, fail, normal


@dataclass(frozen=True)
class Case:
    ref: tuple
    fields: tuple = ()


def natural(token):
    # 一度に十進変換するのは短い断片だけ。数値そのものの桁数は制限しない。
    value = 0
    for start in range(0, len(token), 500):
        part = token[start:start + 500]
        value = value * 10 ** len(part) + int(part)
    return value


def receive(end):
    """値を使う位置。取引中の fail は Store.call が先に伝播する。"""
    if not end.values:
        raise InvalidModule("value required")
    value, = end.values
    return value


def bind(pattern, end):
    """この例の束縛で追加される値。None は不一致、空の組は束縛名なしで一致。"""
    if pattern == "none":
        return () if not end.values else None
    if not end.values:
        return None
    value, = end.values
    match pattern:
        case (":", slot, typ):
            if typ == "ℕ" and value < 0:
                raise Violation("ℕ")
            return () if slot == "_" else (value,)
        case ("value", _, _):
            return () if value == Case(pattern) else None
        case ("bind", _):
            return (value,)
        case "_":
            return ()
        case ("case", ref, *parts):
            if not isinstance(value, Case) or value.ref != ref:
                return None
            fields = value.fields
        case ("tuple", *parts):
            if not isinstance(value, tuple):
                return None
            fields = value
        case _:
            raise NotImplementedError(pattern)
    if len(parts) != len(fields):
        return None
    additions = []
    for part, field in zip(parts, fields):
        bound = bind(part, normal(field))
        if bound is None:
            return None
        additions.extend(bound)
    return tuple(additions)


class Evaluation:
    """例の外部入力、計算、契約は呼び出しごとに指定する。値は束縛順に保持する。"""

    def __init__(self, store=None):
        self.store = store or Store(0)
        self.functions = {}
        self.constructors = set()

    def register(self, ref, function, *, optional=False, check=None):
        self.functions[ref] = function, optional, check

    def call(self, node, env, repack=None):
        _, head, *parts = node
        # エフェクト実体の指定だけでは操作を起こさない。
        if head[0] == "!":
            ref = ("!", receive(self.expr(head[1], env)), head[2])
        elif head[0] == "value":
            ref = head
        else:
            ref = receive(self.expr(head, env))
        if parts and parts[0][0] == "effects":
            effects, *parts = parts
            parts = [*effects[1:], *parts]
        args = [receive(self.expr(term, env)) for term in parts]
        return self.invoke(ref, args, repack)

    def invoke(self, ref, args, repack):
        if ref in self.constructors:
            return normal(Case(ref, tuple(args)))
        if callable(ref):
            return self.store.call(lambda: ref(*args), defined=None, repack=repack)
        fn, optional, check = self.functions[ref]
        return self.store.call(lambda: fn(*args), check, defined=None if optional else True, repack=repack)

    def select(self, arms, end, env, *, converting=False):
        for _, pattern, rhs in arms:
            additions = bind(pattern, end)
            if additions is not None:
                return self.expr(rhs, env + additions)
        if converting:
            return end  # この例で未指定の経路は同じ型のまま渡せる。
        raise InvalidModule("missing branch")

    def statement(self, step, env):
        tag, target, source = step
        end = self.expr(source, env)
        try:
            additions = bind(target, end)
        except Violation as exc:
            exc.byte = getattr(tag, "byte", None)
            raise
        if additions is None:
            if tag == "let?":
                raise Propagate(end)
            raise InvalidModule("unhandled alternative")
        return env + additions

    def body(self, body, env=()):
        # 枝は出口を作らない。Propagate を受け取るのは関数と tx だけ。
        _, *steps, (exit_kind, last) = body
        for step in steps:
            env = self.statement(step, env)
        end = self.expr(last, env)
        if exit_kind == "tail":
            return end
        values = () if last == "none" else (receive(end),)
        raise Propagate((normal if exit_kind == "ret" else fail)(*values))

    def expr(self, node, env):
        match node:
            case "none":
                return normal()
            case "true" | "false":
                return normal(node == "true")
            case str(token) if token.isdigit():
                return normal(natural(token))
            case ("local", index):
                return normal(env[index])
            case ("=", left, right):
                return normal(receive(self.expr(left, env)) == receive(self.expr(right, env)))
            case ("value", _, _) if node in self.constructors:
                return normal(Case(node))
            case (".", base, name):
                return normal(receive(self.expr(base, env))[name])
            case ("lambda", _, body):
                return normal(lambda *args: self.body(body, env + args))
            case ("body", *_):
                return self.body(node, env)
            case ("transaction", ("local", i), _, body):
                return self.store.tx(lambda: self.body(body, env + (env[i],)))
            case ("if", ("let", pattern, source), yes, no):
                end = self.expr(source, env)
                if not end.values:
                    return self.body(no, env)
                additions = bind(pattern, end)
                if additions is None:
                    raise InvalidModule("unhandled alternative")
                return self.body(yes, env + additions)
            case ("if", test, yes, no):
                return self.body(yes if receive(self.expr(test, env)) else no, env)
            case ("or", left, right):
                end = self.expr(left, env)
                return end if end.values else self.expr(right, env)
            case ("match", source, *arms):
                end = self.expr(source, env)
                receive(end)
                return self.select(arms, end, env)
            case ("convert", call, *arms):
                def repack(values):
                    return self.select(arms, fail(*values), env, converting=True).values
                return self.call(call, env, repack)
            case ("call" | "call!", *_):
                return self.call(node, env)
        raise NotImplementedError(node)
