"""仕様10の例で、公開・非公開の関数を契約から直接検査する。実機には接続しない。"""
import argparse
from contextlib import closing
from dataclasses import asdict, dataclass
from hashlib import sha256
from itertools import count, product
import json
from math import prod
from pathlib import Path
import random
import sqlite3

from check_effects import check_context
from check_names import EXAMPLES, provide, source_files
from check_transactions import Violation
from effects import Effects
from evaluation import Case, natural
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
        return hex(v) if type(v) is int and v.bit_length() > 2048 else str(v)

    return ("fail " if end.failed else "ret ") + (show(end.values[0]) if end.values else "none")


def connect(program, routine, instances, groups):
    effects = Effects(program.pkg)
    declaration = effects.declarations[routine.where]
    active = effects.inside[routine.where]
    check_context(declaration.allowed, declaration.effects, effects.kinds, instances, active, groups)
    return active


def coordinates(rank):
    """任意の有限個の自然数を一つの番号から取り出す。末尾は 0 が続く。"""
    while True:
        # 下位から 1 が k 個、区切りの 0、値の下位 k ビット。各 n は n+1 の先頭の 1 を省く。
        k = (rank ^ (rank + 1)).bit_length() - 1
        rank >>= k + 1
        mask = (1 << k) - 1
        yield mask + (rank & mask)
        rank >>= k


def random_coordinates(seed, index):
    rng = random.Random(f"{seed}/{index}")
    while True:
        # 小さい値も大きい値も早く試す。網羅の根拠は番号順の列挙に置く。
        bits = 1
        while rng.getrandbits(1):
            bits += 16
        yield rng.getrandbits(bits)


def text_at(rank):
    """空列と、サロゲートを除いた全 Unicode スカラ値からなる有限列。"""
    chars = []
    while rank:
        rank, digit = divmod(rank - 1, 0x110000 - 0x800)
        chars.append(chr(digit if digit < 0xD800 else digit + 0x800))
    return "".join(chars)


def transfer_input(numbers):
    """口座番号は一つの候補内で同一性を表す。口座数と履歴長も生成する。"""
    def request():
        return next(numbers), next(numbers), next(numbers), next(numbers) + 1

    current = request()
    balances, closed, history = {}, set(), []
    while next(numbers) % 2:
        account = next(numbers)
        if next(numbers) % 2:
            balances[account] = next(numbers)
        if next(numbers) % 2:
            closed.add(account)
    while next(numbers) % 2:
        history.append((request(), next(numbers) % 4))
    return current, tuple(sorted(balances.items())), tuple(sorted(closed)), tuple(history)


def payment(balance, amount, destination, closed=False):
    """残高との比較と同一口座の境界を先に調べるための候補。"""
    balances = [] if balance is None else [(0, balance)]
    if destination in ("open", "closed"):
        balances.append((1, 1))
    unavailable = ([0] if closed else []) + ([1] if destination == "closed" else [])
    return (0, 0, int(destination != "self"), amount), tuple(balances), tuple(unavailable), ()


def registered(inputs, index):
    """両口座が有効な場合を優先する標本。無関係な口座と過去の履歴は残す。"""
    (ticket, source, target, amount), balances, closed, history = inputs
    if index % 2 == 0:
        target = source
    elif target == source:
        target += 1
    values = dict(balances)
    values.setdefault(target, 0)
    values[source] = amount + (0, 1, -1)[(index // 2) % 3]
    active = tuple(p for p in closed if p not in (source, target))
    return (ticket, source, target, amount), tuple(sorted(values.items())), active, history


def instance(name, inputs):
    """入力から実体を毎回作り直す。振込では同じ Store が二実体を一緒に確定する。"""
    if name == "transfer":
        current, balances, closed, history = inputs

        def ledger(kind, *values):
            return Case(("value", "ledger.effect.wh", kind), values)

        def request(row):
            ticket, source, target, amount = row
            return {"source": source, "target": target, "amount": ledger("Yen", amount),
                    "ticket": ledger("Receipt", ticket)}

        def event(row, code):
            if code == 0:
                return ledger("Accepted", request(row))
            reason = ("Insufficient", "Closed", "Unavailable")[code - 1]
            return ledger("Rejected", request(row), ledger(reason))

        state = {"accounts": {"balance": dict(balances), "closed": frozenset(closed)},
                 "journal": {"history": tuple(event(*item) for item in history)}}
        return state, ("accounts", "journal", request(current))
    if name == "load":
        return {}, ("disk", Case(("value", "fs.effect.wh", "File"), (inputs[0],)))
    return {}, inputs


def candidate(name, numbers, arity):
    if name == "transfer":
        return transfer_input(numbers)
    if name == "load":
        return text_at(next(numbers)), text_at(next(numbers))
    return tuple(next(numbers) for _ in range(arity))


def boundaries(name, arity, hints):
    if name == "transfer":
        for amount in (1, 2):
            for balance in (amount, amount + 1, amount - 1, None):
                for target, closed in (("self", False), ("open", False), ("closed", False),
                                       ("absent", False), ("open", True)):
                    yield payment(balance, amount, target, closed)
    elif name == "load":
        yield from product(("", "a"), repeat=2)
    else:
        for n in sorted({0, 1, 2} | set(hints)):
            yield (n,) * arity
            for j in range(arity):
                for other in (max(0, n - 1), n + 1):
                    yield (n,) * j + (other,) + (n,) * (arity - j - 1)


def samples(name, budget, arity, hints=(), start=0):
    """各周に必ず一つ番号順の候補を入れる。優先候補や乱数が偏っても進む。"""
    if name == "spawn":
        if start == 0:
            yield ()
        return
    priority = tuple(dict.fromkeys(boundaries(name, arity, hints)))
    for position in count(start):
        if position < len(priority) * 3:
            index, mode = divmod(position, 3)
            if mode == 0:
                yield priority[index]
                continue
        else:
            index, mode = divmod(position - len(priority), 2)
            mode += 1
        if mode == 2:
            point = candidate(name, random_coordinates(budget.seed, index), arity)
            if name == "transfer" and index % 2:
                point = registered(point, index // 2)
            yield point
        elif arity == 1 and name not in ("transfer", "load"):
            yield (index,)
        else:
            yield candidate(name, coordinates(index), arity)


def constants(tree):
    if isinstance(tree, str) and tree.isdecimal():
        yield natural(tree)
    elif isinstance(tree, tuple):
        for child in tree:
            yield from constants(child)


def serial(value):
    """非常に大きい数にもホストの十進変換の桁数制限を持ち込まない。"""
    if type(value) is int and value.bit_length() > 2048:
        return {"ℕ": hex(value)}
    if isinstance(value, (tuple, list)):
        return [serial(v) for v in value]
    if isinstance(value, dict):
        return {k: serial(v) for k, v in value.items()}
    return value


def restore(value):
    if isinstance(value, dict):
        return int(value["ℕ"], 16)
    if isinstance(value, list):
        return tuple(restore(v) for v in value)
    return value


def snapshot(files):
    # 照合モデルではパッケージ全体と検査器を保守的に含める。
    models = {f.name: f.read_text() for f in Path(__file__).parent.glob("*.py")}
    return sha256(json.dumps([files, models], sort_keys=True).encode()).hexdigest()


class Search:
    def __init__(self, name, budget=Budget(), changes=None, *, package=None, sources=None):
        self.name, self.budget = name, budget
        folder, module = package or TARGETS[name]
        self.target = f"{folder}/{module}.{name}"
        if sources is None:
            sources = source_files(EXAMPLES / folder)
        self.files = {k: p.read_text() if isinstance(p, Path) else p for k, p in sources.items()}
        self.files.update(changes or {})
        self.program = Program(provide(self.files))
        self.root = self.program.select(("value", module + ".spec.wh", name))
        self.active = False
        self.wrap = None
        # 変更後の反例は入力の表現が同じ場合に再利用する。
        self.target += repr(self.root.signature.values)
        if name in ("transfer", "load"):
            self.target += "/2"  # 保存する入力に初期状態や応答の文字列を含めた。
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
        return tuple(self.program.domain(t) for t in sig.values)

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
            texts = (inputs[1],) if self.name == "load" else None
            run = Run(self.program, state, choices, self.budget.steps, texts)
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
            for x in sorted({0, n // 2, n - 1}):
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

    def sweep(self, db, domains, report):
        # 予算が小さくても先頭の組だけを繰り返さない。証明するときは今回だけで全件を調べる。
        total = prod(map(len, domains))
        start = 0
        if total > self.budget.cases:
            key = self.target, snapshot(self.files)
            db.execute("CREATE TABLE IF NOT EXISTS sweep (target, revision, position, PRIMARY KEY(target, revision))")
            row = db.execute("SELECT position FROM sweep WHERE target=? AND revision=?", key).fetchone()
            if row:
                start = int(row[0], 16)
        for i in range(min(total, self.budget.cases)):
            index = (start + i) % total
            values = []
            for pool in reversed(domains):
                index, digit = divmod(index, len(pool))
                values.append(pool[digit])
            inputs = tuple(reversed(values))
            labels = tuple(v.ref[-1] if isinstance(v, Case) and not v.fields else
                           repr(v) if isinstance(v, Case) else v for v in inputs)
            if not self.check(inputs, labels, report):
                return
        if total > self.budget.cases:
            with db:
                db.execute("INSERT OR REPLACE INTO sweep VALUES (?,?,?)",
                           (*key, hex((start + self.budget.cases) % total)))
            raise Incomplete("case limit")
        report.status = "exhaustive" if report.checked else "empty"

    def run(self, cache=":memory:"):
        report = Report()
        try:
            domain = self.finite()
            with closing(sqlite3.connect(cache)) as db:
                if domain is not None:
                    self.sweep(db, domain, report)
                else:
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
        queue = [restore(json.loads(row[0])) for row in rows]
        db.execute("CREATE TABLE IF NOT EXISTS progress (target, revision, seed, position, completed, "
                   "PRIMARY KEY(target, revision, seed))")
        stream = self.target, revision, hex(self.budget.seed)
        row = db.execute("SELECT position, completed FROM progress "
                         "WHERE target=? AND revision=? AND seed=?", stream).fetchone()
        start, done = (int(v, 16) for v in row) if row else (0, 0)
        report.reused = done
        hints = constants((self.root.conditions, self.root.body))
        series = samples(self.name, self.budget, len(self.root.signature.values), hints, start)
        # 未完了の候補は次回も同じ位置で再生する。pre が偽なら判定は済んでいる。
        def visit(inputs):
            key = self.target, revision, json.dumps(serial(inputs))
            row = db.execute("SELECT failed FROM samples WHERE target=? AND revision=? AND input=?", key).fetchone()
            if row and row[0] != 1:
                return True
            previous = report.excluded
            passed = self.check(inputs, inputs, report)
            if not passed:
                key = self.target, revision, json.dumps(serial(report.witness[0]))
            status = 1 if not passed else (-1 if previous != report.excluded else 0)
            db.execute("INSERT OR REPLACE INTO samples VALUES (?,?,?,?)", (*key, status))
            return passed

        def save(position):
            db.execute("INSERT OR REPLACE INTO progress VALUES (?,?,?,?,?)",
                       (*stream, hex(position), hex(done + report.checked)))

        for inputs in queue:
            if report.checked + report.excluded >= self.budget.cases:
                break
            with db:
                if not visit(inputs):
                    return
                save(start)
        for position, inputs in enumerate(series, start):
            if report.checked + report.excluded >= self.budget.cases:
                break
            with db:
                if not visit(inputs):
                    return
                save(position + 1)
        if report.checked == 0:
            report.status = "no new cases"


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("target", help="例の関数名 " + ", ".join(TARGETS))
    parser.add_argument("--module", nargs=2, metavar=("EXAMPLE", "MODULE"),
                        help="別の純粋関数を調べる例のディレクトリ名とモジュール名")
    parser.add_argument("--cache", default=":memory:", help="標本と反例を保存する SQLite ファイル")
    descriptions = {"cases": "今回調べる入力候補の件数", "steps": "一回の再生で評価する式の数",
                    "paths": "入力ごとに完了させる経路の数", "seed": "擬似乱数の種"}
    for key, value in asdict(Budget()).items():
        parser.add_argument("--" + key, type=int, default=value, help=f"{descriptions[key]}（既定値 {value}）")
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
    print(json.dumps(serial(asdict(report)), ensure_ascii=False))
    if report.status in ("incomplete", "counterexample"):
        raise SystemExit(1)
