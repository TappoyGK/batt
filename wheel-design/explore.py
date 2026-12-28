"""仕様10の例で、公開・非公開の関数を契約から直接検査する。実機には接続しない。"""
import argparse
from contextlib import closing
from dataclasses import asdict, dataclass
from hashlib import sha256
from itertools import product
import json
from pathlib import Path
import random
import sqlite3

from check_effects import check_context
from check_names import EXAMPLES, provide, source_files
from check_transactions import Violation
from effects import Effects
from evaluation import Case
from verification import Excluded, Fork, Incomplete, Program, Run


# 例の配置と、無限の入力空間で使う標本の作り方。期待値は対象の宣言から読む。
TARGETS = {"damage": ("game", "duel"), "powers": ("game", "duel"),
           "remaining": ("game", "duel"), "points": ("overload", "health"),
           "load": ("platform", "source"), "spawn": ("platform", "players"),
           "transfer": ("database", "fees")}


@dataclass(frozen=True)
class Budget:
    cases: int = 32
    steps: int = 10000
    paths: int = 32
    seed: int = 0
    size: int = 1000


@dataclass
class Report:
    status: str = "sampled"
    checked: int = 0
    paths: int = 0
    reused: int = 0
    excluded: int = 0
    detail: str = ""
    witness: tuple = ()
    observed: str = ""
    operations: tuple = ()


def display(end):
    def show(v):
        if isinstance(v, Case):
            args = "(" + ", ".join(map(show, v.fields)) + ")" if v.fields else ""
            return v.ref[-1] + args
        if isinstance(v, (str, bool)):
            return json.dumps(v, ensure_ascii=False)
        return str(v)

    return ("fail " if end.failed else "ret ") + (show(end.values[0]) if end.values else "none")


def connect(program, routine, instances, groups):
    effects = Effects(program.pkg)
    declaration = effects.declarations[routine.where]
    active = effects.inside[routine.where]
    check_context(declaration.allowed, declaration.effects, effects.kinds, instances, active, groups)
    return active


def instance(name, inputs):
    """入力から実体を毎回作り直す。振込では同じ Store が二実体を一緒に確定する。"""
    if name == "transfer":
        balance, amount, destination, closed = inputs
        values = {} if balance is None else {"p": balance}
        if destination in ("open", "closed"):
            values["q"] = 1
        limit = ({"p"} if closed else set()) | ({"q"} if destination == "closed" else set())
        state = {"accounts": {"balance": values, "closed": frozenset(limit)}, "journal": {"history": ()}}
        def ledger(kind, n):
            return Case(("value", "ledger.effect.wh", kind), (n,))
        request = {"source": "p", "target": "p" if destination == "self" else "q",
                   "amount": ledger("Yen", amount), "ticket": ledger("Receipt", 0)}
        return state, ("accounts", "journal", request)
    if name == "load":
        return {}, ("disk", Case(("value", "fs.effect.wh", "File"), inputs))
    return {}, inputs


def samples(name, budget, arity):
    """先に比較の境界と口座の有無、同一性を変える。以降は種から同じ列を再現する。"""
    rng = random.Random(budget.seed)
    if name == "spawn":
        yield ()
        return
    if name == "transfer":
        for amount in (1, 2):
            for balance in (None, amount - 1, amount, amount + 1):
                for target, closed in (("open", False), ("self", False), ("closed", False),
                                       ("absent", False), ("open", True)):
                    yield balance, amount, target, closed
        while True:
            yield (rng.randrange(budget.size + 1), rng.randint(1, budget.size),
                   rng.choice(("open", "self", "closed", "absent")), False)
    elif name == "load":
        yield ("",)
        yield ("a",)
        while True:
            yield (str(rng.randrange(budget.size + 1)),)
    else:
        yield from product((0, 1, 2), repeat=arity)
        while True:
            yield tuple(rng.randrange(budget.size + 1) for _ in range(arity))


def snapshot(files):
    # 照合モデルではパッケージ全体と検査器を保守的に含める。
    models = {f.name: f.read_text() for f in Path(__file__).parent.glob("*.py")}
    return sha256(json.dumps([files, models], sort_keys=True).encode()).hexdigest()


class Search:
    def __init__(self, name, budget=Budget(), changes=None, *, package=None):
        self.name, self.budget = name, budget
        folder, module = package or TARGETS[name]
        self.target = f"{folder}/{module}.{name}"
        self.files = {k: p.read_text() for k, p in source_files(EXAMPLES / folder).items()}
        self.files.update(changes or {})
        self.program = Program(provide(self.files))
        self.root = self.program.select(("value", module + ".spec.wh", name))
        self.active = False
        self.wrap = None
        # 変更後の反例は入力の表現が同じ場合に再利用する。
        self.target += repr(self.root.signature.values)
        if self.root.signature.effects:
            ids = ("accounts", "journal") if name == "transfer" else ("disk",)
            group = frozenset(zip(self.root.signature.effects, ids))
            self.active = connect(self.program, self.root, ids, (group,))

    def finite(self):
        # この評価器で全域を閉じられる、作用のない列挙型の関数に限る。
        sig = self.root.signature
        if sig.effects or sig.returns[1][1]:
            if self.name not in ("transfer", "load", "spawn"):
                raise Incomplete("unknown environment")
            return None
        if sig.values and all(t == "ℕ" for t in sig.values):
            return None
        if len(sig.values) == 1 and self.program.pkg.kinds.get(sig.values[0]) == "type":
            variants = list(self.program.variants(sig.values[0]))
            if len(variants) == 1 and variants[0][1] == ("ℕ",):
                self.wrap = variants[0][0]
                return None
        return product(*(self.program.domain(t) for t in sig.values))

    def paths(self, inputs):
        pending = [()]
        count = 0
        while pending:
            if count >= self.budget.paths:
                raise Incomplete("path limit")
            choices = pending.pop()
            state, args = instance(self.name, inputs)
            if self.wrap:
                args = (Case(self.wrap, inputs),)
            run = Run(self.program, state, choices, self.budget.steps)
            def invoke():
                return run.call_routine(self.root, args)
            try:
                end = run.store.tx(invoke) if self.active else invoke()
            except Fork as fork:
                prefix = tuple(t[0] for t in run.trace)
                pending.extend((*prefix, i) for i in reversed(fork.args[0]))
                continue
            except Violation as exc:
                exc.path = tuple(t[0] for t in run.trace)
                exc.operations = tuple((name, display(end)) for _, name, _, end in run.trace)
                raise
            count += 1
            yield end, run

    def shrink(self, inputs, error):
        # 同じ宣言・節の違反を保つ、小さい非負の整数を試す。最小性は主張しない。
        for i, n in enumerate(inputs):
            if type(n) is not int:
                continue
            minimum = int(self.name == "transfer" and i == 1)
            for x in sorted({minimum, max(minimum, n // 2), max(minimum, n - 1)}):
                if x >= n:
                    continue
                smaller = inputs[:i] + (x,) + inputs[i + 1:]
                try:
                    list(self.paths(smaller))
                except Violation as other:
                    if other.args == error.args and other.path == error.path:
                        inputs, error = smaller, other
                        break
                except (Excluded, Incomplete):
                    pass
        return inputs, error

    def run(self, cache=":memory:"):
        report = Report()
        try:
            domain = self.finite()
            if domain is not None:
                # 以前の標本の成功を証明に昇格させない。有限証明は必ず全件を再検査。
                for inputs in domain:
                    if report.checked + report.excluded >= self.budget.cases:
                        raise Incomplete("case limit")
                    labels = tuple(v.ref[-1] if isinstance(v, Case) and not v.fields else
                                   repr(v) if isinstance(v, Case) else v for v in inputs)
                    if not self.check(inputs, labels, report):
                        return report
                report.status = "exhaustive" if report.checked else "empty"
                return report
            with closing(sqlite3.connect(cache)) as db:
                self.sample(db, report)
        except (Incomplete, NotImplementedError, RecursionError) as error:
            report.status, report.detail = "incomplete", str(error)
        return report

    def check(self, inputs, labels, report):
        try:
            for _ in self.paths(inputs):
                report.paths += 1
        except Excluded:
            report.excluded += 1
            return True
        except Violation as exc:
            if inputs == labels:
                labels, exc = self.shrink(labels, exc)
            report.status, report.detail = "counterexample", " ".join(map(str, exc.args))
            report.witness = (labels, exc.path)
            report.operations = exc.operations
            if hasattr(exc, "observed"):
                report.observed = display(exc.observed)
            return False
        report.checked += 1
        return True

    def sample(self, db, report):
        # 反例の入力は変更後も先に試す。各入力を再生するときは全応答を生成し直す。
        revision = snapshot(self.files)
        db.execute("CREATE TABLE IF NOT EXISTS samples (target, revision, input, failed, "
                   "PRIMARY KEY(target, revision, input))")
        rows = db.execute("SELECT DISTINCT input FROM samples WHERE target=? AND failed=1 ORDER BY input",
                          (self.target,))
        queue = [tuple(json.loads(row[0])) for row in rows]
        series = samples(self.name, self.budget, len(self.root.signature.values))
        seen = set()
        previous_count, = db.execute("SELECT COUNT(*) FROM samples WHERE target=? AND revision=?",
                                     (self.target, revision)).fetchone()
        for attempt in range(100 + 10 * (self.budget.cases + previous_count) + len(queue)):
            if report.checked + report.excluded >= self.budget.cases:
                break
            inputs = queue[attempt] if attempt < len(queue) else next(series, None)
            if inputs is None:
                break
            if inputs in seen:
                continue
            seen.add(inputs)
            key = self.target, revision, json.dumps(inputs)
            old = db.execute("SELECT failed FROM samples WHERE target=? AND revision=? AND input=?", key).fetchone()
            if old == (0,):
                report.reused += 1
                continue
            previous = report.excluded
            passed = self.check(inputs, inputs, report)
            if previous == report.excluded:
                if not passed:
                    key = self.target, revision, json.dumps(report.witness[0])
                with db:
                    db.execute("INSERT OR REPLACE INTO samples VALUES (?,?,?,?)", (*key, int(not passed)))
            if not passed:
                return
        else:
            report.detail = "candidate limit"
        if report.checked == 0:
            report.status = "no new cases"


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("target", help="例の関数名 " + ", ".join(TARGETS))
    parser.add_argument("--module", nargs=2, metavar=("EXAMPLE", "MODULE"),
                        help="別の純粋関数を調べる例のディレクトリ名とモジュール名")
    parser.add_argument("--cache", default=":memory:", help="標本と反例を保存する SQLite ファイル")
    for key, value in asdict(Budget()).items():
        parser.add_argument("--" + key, type=int, default=value, help=f"既定値 {value}")
    args = vars(parser.parse_args())
    name, cache = args.pop("target"), args.pop("cache")
    package = args.pop("module")
    if package is None and name not in TARGETS:
        parser.error("specify --module for this target")
    if any(n <= 0 for k, n in args.items() if k != "seed"):
        parser.error("budgets must be positive")
    try:
        report = Search(name, Budget(**args), package=package).run(cache)
    except Incomplete as error:
        report = Report(status="incomplete", detail=str(error))
    print(json.dumps(asdict(report), ensure_ascii=False))
    if report.status in ("incomplete", "counterexample"):
        raise SystemExit(1)
