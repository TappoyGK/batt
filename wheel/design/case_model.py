"""適合例の入力を既存の仕様別モデルに渡し、照合用の観測結果に変換する。"""
from pathlib import Path
import re

from check_declarations import parse_file
from check_effects import Rejected, Tx
from check_lexical import Invalid
from check_modules import InvalidModule
from check_names import provide, public
from check_transactions import Violation
from contracts import verified_sizes
from effects import Effects
from explore import Budget, Search, display
from names import Scope
from type_rules import Check
from verification import Program, Run


def source_error(files):
    for file, text in files.items():
        try:
            parse_file(Path(file), text.encode())
        except Invalid as exc:
            if exc.reason == "character":
                rule = "character"
            elif exc.reason.startswith("expected expression"):
                rule = "expression"
            else:
                raise
            return dict(status="reject", rule=rule, file=file, byte=exc.offset,
                        line=exc.line, column=exc.column)
    raise ValueError("unlocated source error")


def rejection(exc):
    # 既存モデルの診断文をここで吸収する。未対応のエラーを期待した拒否に含めない。
    message = str(exc)
    for prefix, rule in (("signature mismatch ", "signature"), ("unknown value ", "visibility"),
                         ("value required at ", "valueRequired"),
                         ("effect exceeds limit", "permission")):
        if message.startswith(prefix):
            return dict(status="reject", rule=rule)
    if message.startswith("counterexample at ") and " ∉ " in message:
        return dict(status="reject", rule="membership")
    if match := re.fullmatch(r"assert: n = ([0-9]+)", message):
        return dict(status="reject", rule="assert", length=int(match[1]))
    raise exc


class ObservedRun(Run):
    def call_routine(self, routine, args, receiver=None, repack=None):
        try:
            return super().call_routine(routine, args, receiver, repack)
        except Violation as exc:
            # 最も内側で違反した実装の位置。呼び出し元や公開宣言に付け替えない。
            if not hasattr(exc, "file"):
                impl = self.program.pkg.pairs.get(routine.where, routine.where)
                exc.file = impl.rsplit(":", 1)[0]
            raise


def functions(pkg, calls):
    checks = []
    for file, unit in pkg.units.items():
        for d in unit.declarations:
            if not d.body:
                continue
            scope = Scope(pkg, file)
            check = Check(scope)
            check.block(*check.function(d))
            name = scope.module.removesuffix(".spec.wh") + "." + d.name
            for place, _, typ in check.residual:
                if not hasattr(place, "byte"):
                    raise ValueError(f"unlocated check in {name}: {place}")
                checks.append(dict(function=name, kind=str(place), type=typ, file=file, byte=place.byte))
    result = dict(status="accept", checks=checks)
    if calls:
        if not pkg.complete:
            raise ValueError("implementation required for calls")
        program = Program(pkg)
        exits = result["exits"] = []
        for target, *args in calls:
            module, name = target.split(".")
            routine = program.select(("value", module + ".spec.wh", name))
            types = routine.signature.values
            if len(args) != len(types) or not all(program.member(x, t) for x, t in zip(args, types)):
                raise ValueError(f"invalid arguments to {target}")
            try:
                exits.append(display(ObservedRun(program).call_routine(routine, tuple(args))))
            except Violation as exc:
                if getattr(exc, "byte", None) is None:
                    raise ValueError(f"unlocated violation in {target}: {exc}") from exc
                exits.append(dict(violation=" ".join(exc.args), file=exc.file, byte=exc.byte))
    return result


def inspect(request):
    files = request["files"]
    mode = request["inspect"]
    if mode == "enumerate":
        module, name = request["target"].split(".")
        model = Search(name, Budget(cases=request["cases"]), package=("conformance", module), sources=files)
        report = model.run()
        if report.status == "incomplete" and report.detail != "case limit":
            raise ValueError(report.detail)
        return dict(status=report.status, checked=report.checked)
    if mode == "transfer":
        model = Search("transfer", sources=files)
        outcomes = []
        for end, run in model.paths(request["input"]):
            state = run.store.visible
            outcomes.append(dict(exit=display(end), commits=len(run.store.publications),
                                 balances=[list(pair) for pair in sorted(state["ledger"]["balance"].items())],
                                 events=[entry.ref[-1] for entry in state["ledger"]["history"]]))
        return dict(status="accept", outcomes=sorted(outcomes, key=lambda outcome: outcome["exit"]))

    pkg = public(files, *request["roots"]) if "roots" in request else provide(files)
    if set(pkg.units) != set(files):
        raise ValueError("unused package files")
    if mode == "functions":
        return functions(pkg, request.get("calls", []))
    if mode == "proofs":
        proofs = []
        for file in files:
            if file.endswith(".spec.wh"):
                verified = verified_sizes(pkg, file)
                proofs.extend(file.removesuffix(".spec.wh") + "." + c.proof for c in verified.claims)
        return dict(status="accept", verified=sorted(proofs))
    if mode == "effects":
        model, required = Effects(pkg), []
        for file, unit in pkg.units.items():
            for d in unit.declarations:
                if d.kind == "impl fn":
                    name = file.removesuffix(".wh") + "." + d.name
                    for item in model.body(file, d):
                        if isinstance(item, Tx):
                            owner, = {i for i, _ in item.operations}
                            methods = ",".join(sorted(op for _, op in item.operations))
                            required.append(f"{name}({owner})!tx({methods})")
                        else:
                            i, op = item
                            required.append(f"{name}({i})!{op}")
        return dict(status="accept", required=sorted(required))
    raise ValueError(f"unknown inspection {mode}")


def observe(request):
    try:
        return inspect(request)
    except Invalid:
        return source_error(request["files"])
    except (InvalidModule, Rejected) as exc:
        return rejection(exc)
