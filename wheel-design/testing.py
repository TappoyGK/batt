"""仕様10の照合モデル。テストの静的検査と実行した一件の判定を分ける。"""
from dataclasses import dataclass

from check_effects import Rejected, Tx, check_context, check_limit
from check_fixed_points import closure
from check_lexical import text_value
from check_transactions import Violation, normal
from effects import Effects
from evaluation import Case, Evaluation, bind, receive
from names import Scope, require
from type_rules import Check


def outcome(case, assertions, event):
    if case.kind == "trap":
        return assertions == 0 and event == ("contract", *case.target)
    if case.kind == "smoke":
        return assertions == 0 and event == ("returned",)
    return case.kind == "test" and assertions > 0 and event == ("returned",)


def assertions(tree):
    if not isinstance(tree, tuple) or not tree:
        return
    if tree[0] == "assert":
        yield tree[1]
    for child in tree[1:]:
        yield from assertions(child)


def count_bindings(pattern):
    if isinstance(pattern, str):
        return 0
    if pattern[0] == "bind":
        return 1
    if pattern[0] == ":":
        return count_bindings(pattern[1])
    return sum(count_bindings(p) for p in pattern[1:])


class Suite(Effects):
    """テスト用補助関数への呼び出しを、宣言の位置でたどる。"""
    def __init__(self, pkg):
        super().__init__(pkg)
        self.limits = {}
        self.edges = {}
        self.asserting = set()
        for file, unit in pkg.units.items():
            if unit.role != ".test.wh":
                continue
            scope = Scope(pkg, file)
            for d in unit.declarations:
                if d.kind == "fn":
                    where = f"{file}:{d.line}"
                    decl = self.declarations[where]
                    tree = scope.term(d.body, scope.routine(d)[1])
                    self.inspect(scope, where, tree, decl.effects, decl.values, decl.allowed, self.inside[where])

        for key, case in pkg.tests.items():
            scope = Scope(pkg, case.file)
            require(not any(t in self.kinds for t in case.values), f"effect used as a value {key}")
            allowed = frozenset(self.permission(p, case.effects) for p in case.limit[1])
            check_context(allowed, case.effects, self.kinds, None, False)
            self.limits[key] = allowed
            self.inspect(scope, key, case.steps, case.effects, case.values, allowed, False)
            has_assert = bool(closure(self.edges, {key}) & self.asserting)
            require(has_assert == (case.kind == "test"), f"assertion policy {key}")

    def inspect(self, scope, owner, tree, types, values, allowed, inside):
        self.callees = self.edges[owner] = set()
        self.tree = tree
        self.typed = None
        for condition in assertions(tree):
            if isinstance(condition, str):
                require(condition != "true", f"assert true {owner}")
                require(condition == "false", f"assert requires Bool {owner}")
            self.asserting.add(owner)
        # 例の関数値は同じファイルの一意な関数を、同じ型で単独の変数に受ける。
        self.aliases = {}
        index = len(types) + len(values)
        for step in tree[1:]:
            match step:
                case ("let", (":", ("bind", _), ("fn", caps, args, result, ())), ("value", file, name) as ref):
                    where = self.pkg.select(file, name, args, caps, internal=file == scope.file)
                    sig = self.pkg.signatures[where]
                    require((sig.effects, sig.values, sig.returns) == (caps, args, result), "function type")
                    self.aliases["local", index] = ref
                    index += 1
                case ("let" | "let?", pat, _):
                    index += count_bindings(pat)
        check_limit(self.collect(scope, types, tree, inside), allowed)

    def collect(self, scope, types, node, inside):
        if isinstance(node, tuple) and node:
            if node[0] == "assert":
                if self.collect(scope, types, node[1], inside):
                    raise Rejected("effect in assertion")
                return set()
            if node[0] in ("let", "let?"):
                return self.collect(scope, types, node[2], inside)
            if node[0] in ("call", "call!") and node[1] in self.aliases:
                node = (node[0], self.aliases[node[1]], *node[2:])
        return super().collect(scope, types, node, inside)

    def resolve(self, scope, node, effect_types, arity):
        ref = node[1]
        if len(self.pkg.exports.get(ref, ())) > 1:
            # HP の二つの apply は型検査で選んだ宣言を使う。
            if self.typed is None:
                self.typed = Check(scope)
                self.typed.block(self.tree)
            where = self.typed.targets[node]
        else:
            where = super().resolve(scope, node, effect_types, arity)
        if ref[1] == scope.file:
            self.callees.add(where)
        return where

    def prepare(self, key, instances=(), groups=()):
        """実機への接続は行わない。実体の組と保証をテストごとに明示する。"""
        case = self.pkg.tests[key]
        if tuple(t for t, _ in instances) != case.effects:
            raise Rejected("missing or incompatible mock")
        check_context(self.limits[key], case.effects, self.kinds,
                      tuple(name for _, name in instances), False, groups)


@dataclass(frozen=True)
class Result:
    passed: bool
    assertions: int
    event: tuple


class Run(Evaluation):
    """直線的なテストと分岐、補助関数、模擬ファイルの適合例を実行する。"""
    def __init__(self, pkg, case):
        super().__init__()
        self.pkg = pkg
        self.case = case
        self.file = case.file
        self.checked = 0
        self.exit = None
        self.generated = []
        self.start = 0
        self.constructors = {ref for ref, kind in pkg.kinds.items() if kind == "case"}

    def assertion(self, term, env):
        require(self.file == self.case.file and self.case.kind == "test", "assertion policy")
        self.checked += 1
        value = receive(self.expr(term, env))
        require(type(value) is bool, "assert requires Bool")
        if not value:
            raise Violation("assert")

    def expr(self, node, env):
        if isinstance(node, str):
            if node.startswith('"'):
                return normal(text_value(node))
            if node in ("defined", "failed", "result"):
                if node == "result":
                    return normal(receive(self.exit))
                return normal(bool(self.exit.values) if node == "defined" else self.exit.failed)
        match node:
            case ("value", _, _) if self.pkg.kinds.get(node) == "fn":
                return normal(node)
            case ("fresh", _):
                value = object()
                self.generated.append(value)
                return normal(value)
            case ("created", term):
                value = receive(self.expr(term, env))
                return normal(value in self.generated[self.start:])
            case ("=" | "≠" as op, left, right):
                a, b = receive(self.expr(left, env)), receive(self.expr(right, env))
                return normal((a == b) == (op == "="))
            case ("¬", term):
                return normal(not receive(self.expr(term, env)))
        return super().expr(node, env)

    def invoke(self, ref, args, repack):
        if self.pkg.kinds.get(ref) != "fn":
            return super().invoke(ref, args, repack)
        # この実行例の関数は同名の別候補を持たない。契約は宣言側で解決する。
        declarations = self.pkg.exports.get(ref, []) + self.pkg.private.get(ref, [])
        require(len(declarations) == 1, f"unsupported overloaded execution {ref}")
        file, d = declarations[0]
        where = f"{file}:{d.line}"
        scope = Scope(self.pkg, file)
        sig, env = scope.routine(d)
        terms = [(tag, scope.term(expr, env)) for tag, expr in d.contracts]
        actual = tuple(args)
        for tag, term in terms:
            if tag == "pre" and not receive(self.expr(term, actual)):
                raise Violation(tag, where)

        def check(end):
            saved, self.exit = self.exit, end
            try:
                for tag, term in terms:
                    if tag == "pre" or tag == "post" and not end.values:
                        continue
                    expected = {"defined": bool(end.values), "failed": end.failed, "post": True}[tag]
                    if receive(self.expr(term, actual)) != expected:
                        raise Violation(tag, where)
            finally:
                self.exit = saved

        path, line = self.pkg.pairs.get(where, where).rsplit(":", 1)
        impl = Scope(self.pkg, path)
        body, = (item for item in impl.unit.declarations if item.line == int(line))
        tree = impl.term(body.body, impl.routine(body)[1])
        saved = self.file, self.start
        self.file, self.start = path, len(self.generated)
        try:
            return self.store.call(lambda: self.body(tree, actual), check,
                                   defined=None if sig.returns[0][0] == "or" else True, repack=repack)
        finally:
            self.file, self.start = saved

    def statement(self, step, env):
        match step:
            case ("assert", condition):
                self.assertion(condition, env)
                return env
            case ("if", condition, yes, no):
                return self.statement(yes if receive(self.expr(condition, env)) else no, env)
            case ("match", subject, *arms):
                end = self.expr(subject, env)
                for _, pattern, action in arms:
                    added = bind(pattern, end)
                    if added is not None:
                        self.statement(action, env + added)
                        return env
                raise ValueError("missing branch")
        return super().statement(step, env)


def execute(suite, key, *, values=(), instances=(), groups=(), mocks=None):
    """準備できなければ開始しない。実行状態とモックは毎回作り直す。"""
    require(suite.pkg.complete, "missing implementations")
    case = suite.pkg.tests[key]
    suite.prepare(key, instances, groups)
    require(len(values) == len(case.values), "missing test inputs")
    for i, (typ, value) in enumerate(zip(case.values, values)):
        if typ == "Bool":
            valid = type(value) is bool
        elif typ in ("ℕ", "ℤ"):
            valid = type(value) is int and (typ == "ℤ" or value >= 0)
        else:
            raise NotImplementedError(typ)
        require(valid, f"test input {i} requires {typ}")
    runner = Run(suite.pkg, case)
    operations = mocks() if mocks else {}
    for item in suite.limits[key]:
        needed = item.operations if isinstance(item, Tx) else (item,)
        for i, op in needed:
            if i is not None and (instances[i], op) not in operations:
                raise Rejected("missing mock operation")
    for (instance, op), fn in operations.items():
        runner.register(("!", instance, op), fn)
    env = instances + values
    try:
        for step in case.steps[1:]:
            env = runner.statement(step, env)
        event = ("returned",)
    except Violation as exc:
        event = ("contract", *exc.args) if len(exc.args) == 2 else ("violation", *exc.args)
    return Result(outcome(case, runner.checked, event), runner.checked, event)
