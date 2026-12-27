"""第17章のテスト例だけを読み、可視性、作用の許可、結果の判定を照合する。"""

import ast
import re
from dataclasses import dataclass, replace
from pathlib import Path

from check_effects import Rejected, check_limit, effect_declarations, parse, require_call
from check_fixed_points import closure
from check_functions import Player
from check_modules import check_imports, load_module, platform_name
from check_operators import Damage, Health, hurt
from check_overloads import select
from check_transactions import check_context

EXAMPLES = Path(__file__).parent / "examples"
GAME = EXAMPLES / "overload"
APP = EXAMPLES / "platform"
KINDS, OPS = effect_declarations((APP / "fs.effect.wh").read_text(encoding="utf-8"), "fs")
CASES = re.compile(
    r'^(test|smoke|trap) "([^"\n]+)"(?: (\([^)]*\)))?( !\{[^}]+\})?'
    r'(?:, (pre|post|defined ⇔|failed ⇔) (\w+))? \{\n(.*?)^\}$', re.M | re.S)


@dataclass(frozen=True)
class Case:
    kind: str
    name: str
    arguments: str
    limit: str
    target: tuple
    body: str


def discover(root):
    return sorted([*root.glob("*.test.wh"), *(root / "tests").rglob("*.test.wh")])


def cases(root, path):
    module = path.name.removesuffix(".test.wh")
    internal = path.parent == root and (root / f"{module}.spec.wh").is_file()
    text = path.read_text()
    check_imports(root, text)
    found = []
    for kind, title, args, limit, clause, fn, body in CASES.findall(text):
        found.append(Case(kind, title, args or "()", limit, (clause, fn) if fn else (), body))
    assert len(found) == len(re.findall(r"^(?:test|trap|smoke) ", text, re.M))
    return module if internal else None, text, found


def check_assertions(kind, body, text):
    # この例の補助関数は一意の名前を持つ。静的に分かる直接呼び出しをたどる。
    bodies = dict(re.findall(r"^fn (\w+)\([^{}]*?\{(.*?)^\}", text, re.M | re.S))
    bodies[""] = body
    edges = {name: set(re.findall(r"\b(\w+)\(", source)) & bodies.keys()
             for name, source in bodies.items()}
    sources = [bodies[name] for name in closure(edges, {""})]
    has_assert = any(re.search(r"^\s*assert ", s, re.M) for s in sources)
    if has_assert != (kind == "test"):
        raise Rejected("assertion policy")
    if any(re.search(r"^\s*assert true\b", s, re.M) for s in sources):
        raise Rejected("constant true")


def check_case(case, internal, text, read):
    """範囲をこの章の直線的な例と一つの補助関数に限定する。"""
    if bool(case.target) != (case.kind == "trap"):
        raise Rejected("missing or unexpected trap target")
    check_assertions(case.kind, case.body, text)
    if re.search(r"\bpoints\(", case.body) and internal != "health":
        raise Rejected("private name")
    if "c." in case.body and "use health as c" not in text.splitlines():
        raise Rejected("unknown module")
    if case.target:
        clause, fn = case.target
        if not re.search(rf"^fn {fn}\([^\n]+\n    {clause} ", text, re.M):
            raise Rejected("unknown trap target")
    ops = OPS if platform_name(text) == "viewer" else {}
    entities = {"p.Player"} if "use players as p" in text.splitlines() else set()
    sig, names, _ = parse("fn run" + case.arguments + ": Unit" + case.limit, ops, entities)
    required = set()
    if "p.spawn!()" in case.body:
        if not entities:
            raise Rejected("unknown module")
        required.add((None, "p.Player"))
    for disk in re.findall(r"source\.load!\((\w+);", case.body):
        if "use source" not in text.splitlines():
            raise Rejected("unknown module")
        required.update(require_call(sig, names, read, (disk,)))
    check_limit(required, sig.allowed)
    check_context(sig.allowed, sig.effects, KINDS, ("disk",), False)


class Violation(Exception):
    pass


def outcome(case, assertions, event):
    if case.kind == "trap":
        return event == ("contract", *case.target)
    return event == ("returned",) and (case.kind == "smoke" or assertions > 0)


def execute(case, health, disk):
    # 例に登場する式だけを読む。ホスト言語の式を直接実行しない。
    env = {"fs.NotFound": ("NotFound",), "disk": disk}
    operations = []

    def expr(node):
        if isinstance(node, ast.Constant):
            return node.value
        if isinstance(node, (ast.Name, ast.Attribute)):
            return env[ast.unparse(node)]
        if isinstance(node, ast.Compare) and len(node.ops) == 1:
            left = expr(node.left)
            right = expr(node.comparators[0])
            if isinstance(node.ops[0], ast.Eq):
                return left == right
            if isinstance(node.ops[0], ast.NotEq):
                return left != right
        if isinstance(node, ast.Call):
            name = ast.unparse(node.func)
            args = [expr(a) for a in node.args]
            if name in ("c.Hp", "Hp"):
                return Health(*args)
            if name == "c.Power":
                return Damage(*args)
            if name == "c.Heal":
                return ("Recovery", args[0])
            if name == "points":
                return args[0].points
            if name == "c.apply":
                h, d = args
                t = "Damage" if isinstance(d, Damage) else "Recovery"
                select(health, "apply", ("Health", t))
                return hurt(h, d) if t == "Damage" else Health(h.points + d[1])
            if name == "p.spawn":
                return Player()
            if name == "fs.File":
                return args[0]
            if name == "source.load":
                storage, path = args
                operations.append(("read_file", path))
                return storage.get(path, env["fs.NotFound"])
            if name == "requireFound":
                if args[0] == env["fs.NotFound"]:
                    raise Violation("pre", name)
                return args[0]
        raise ValueError(ast.dump(node))

    def evaluate(source):
        # 文字列の中身は保ち、例に登場する記号だけを Python の式の表記に移す。
        symbols = {"=": "==", "≠": "!=", "!(": "(", ";": ","}
        code = re.sub(r'"(?:\\.|[^"\\])*"|!\(|[=≠;]',
                      lambda m: symbols.get(m[0], m[0]), source)
        return expr(ast.parse(code, mode="eval").body)

    checked = 0
    event = ("returned",)
    try:
        for raw in case.body.strip().splitlines():
            line = raw.strip()
            binding = re.fullmatch(r"let (\w+): [\w.]+ ≔ (.+)", line)
            if binding:
                env[binding[1]] = evaluate(binding[2])
            elif line.startswith("assert "):
                checked += 1
                if not evaluate(line[7:]):
                    event = ("assertion",)
                    break
            else:
                raise ValueError(line)
    except Violation as failure:
        event = ("contract", *failure.args)
    return outcome(case, checked, event), operations


def check_all():
    health = load_module(GAME, "health")
    header = (APP / "source.spec.wh").read_text()
    signature, = [line for line in header.splitlines() if line.startswith("fn load(")]
    read, _, _ = parse(signature, OPS, set())
    tests = []
    for root in (GAME, APP):
        for path in discover(root):
            owner, source, found = cases(root, path)
            for case in found:
                check_case(case, owner, source, read)
                tests.append((case, owner, source))
    assert len(tests) == 7
    disk = {"empty": ("Data", "")}
    for case, _, _ in tests:
        success, calls = execute(case, health, disk.copy())
        assert success, case.name
        if "source.load!" in case.body:
            assert calls == [("read_file", "empty" if case.kind == "smoke" else "missing")]
        else:
            assert not calls

    internal, = [c for c in tests if c[1] == "health"]
    external, = [c for c in tests if "c.Heal(" in c[0].body]
    io, = [c for c in tests if c[0].kind == "test" and "source.load!" in c[0].body]
    smoke, = [c for c in tests if c[0].kind == "smoke"]
    trap, = [c for c in tests if c[0].kind == "trap"]
    fresh, = [c for c in tests if "p.spawn!" in c[0].body]
    helpers = "fn start() {\n    verify()\n}\nfn verify() {\n    assert x = y\n}\n"
    check_assertions("test", "start()", helpers)
    check_assertions("smoke", "other()", helpers)
    invalid = [
        ("private name", internal[0], None, external[2]),
        ("constant true", replace(external[0], body="assert true"), None, external[2]),
        ("assertion policy", replace(smoke[0], kind="test"), None, smoke[2]),
        ("assertion policy", replace(io[0], kind="smoke"), None, io[2]),
        ("assertion policy", replace(trap[0], body=io[0].body), None, trap[2]),
        ("unknown trap target", replace(trap[0], target=("pre", "other")), None, trap[2]),
        ("effect exceeds limit", replace(io[0], limit=""), None, io[2]),
        ("effect exceeds limit", replace(fresh[0], limit=""), None, fresh[2]),
        ("unknown or duplicate effect argument", io[0], None, "use source\n"),
        ("assertion policy", replace(smoke[0], body="start()"), None, helpers),
        ("assertion policy", replace(trap[0], body="start()"), None, helpers),
    ]
    for reason, case, owner, text in invalid:
        try:
            check_case(case, owner, text, read)
        except Rejected as error:
            assert str(error) == reason, error
        else:
            raise AssertionError(reason)

    # 期待値の変更、指定した違反の消失、異なる原因の停止。
    wrong = replace(external[0], body=external[0].body.replace("c.Hp(9)", "c.Hp(8)"))
    assert not execute(wrong, health, disk)[0]
    assert not execute(trap[0], health, {"missing": ("Data", "")})[0]
    assert not outcome(external[0], 0, ("returned",))
    for event in (("assertion",), ("fault",), ("timeout",), ("static error",),
                  ("contract", "post", "requireFound"), ("contract", "pre", "other")):
        assert not outcome(trap[0], 0, event)
    for case in (external[0], smoke[0], trap[0]):
        assert not outcome(case, 1 if case.kind == "test" else 0, ("unconfirmed",))
    print("unconfirmed transaction: test, smoke and trap cannot pass")
    print(f"{len(tests)} example cases passed, {len(invalid)} invalid cases rejected")
    print("wrong value, missing trap, zero assertions and 6 unrelated failures cannot pass")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Run without -O so that assertions are checked.")
    check_all()
