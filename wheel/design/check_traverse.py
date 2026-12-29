"""第16章。二つのエフェクト引数を位置で対応させる走査と、一件ごとの確定。"""
from dataclasses import replace
from itertools import product
import re

from check_declarations import example as parse_example
from check_effects import FRESH, ROOT as VIEWER, Rejected, Tx, check_limit, parse, reject, require_call
from check_higher_order import subsets
from check_notation import BLOCK
from check_review import document
from check_shared_effects import KINDS, OPS
from check_transactions import (
    FAILED_IFF_ERR, NORMAL, ROOT, State, Store, check_context, fail, normal, signature_of, transfer,
)
from names import effective_contracts


BLOCKS = BLOCK.findall(document("16-effects"))
FS = {"fs.Fs": {"readFile", "writeFile"}}


def example(name):
    block, = (b for b in BLOCKS if b.startswith("fn " + name + "("))
    return block


def forward(signature, body):
    # この例の二つの仮引数と、f と再帰に渡す位置だけを読む。
    names = re.findall(r"(\w+): [XY]\b", signature.split(";")[0])
    calls = re.findall(r"\b(f|traverse)!\((\w+), (\w+);", body)
    assert [name for name, _, _ in calls] == ["f", "traverse"]
    for name, first, second in calls:
        if [first, second] != names:
            raise Rejected("position mismatch " + name)


def generic():
    header, = (b for b in BLOCKS if b.startswith("fn traverse["))
    impl, = (b for b in BLOCKS if b.startswith("impl fn traverse["))
    signature, body = impl.removeprefix("impl ").split(" {\n")
    assert header == (signature + "\n    failed ⇔ false\n    post indices(result) = indices(xs)\n"
                      "    trace result = [ f!(x, y; xs[i]) | i ∈ indices(xs) ]\n")
    assert "x: X, y: Y;" in signature and "xs: Seq[A]" in signature
    assert "f: fn(u: X, v: Y; item: A): B !E\n        failed ⇔ false\n): Seq[B] !E" in signature
    forward(signature, body)
    for call, pair in product(("f", "traverse"), ("x, x", "y, x", "y, y")):
        bad = body.replace(call + "!(x, y;", call + "!(" + pair + ";")
        reject("position mismatch " + call, forward, signature, bad)

    # X と Y がともに Fs でも、位置を変えた呼び出しには反例となる上限がある。
    copy = signature_of(example("copyOne"), FS)[0]
    atoms = (*product(range(2), ("readFile", "writeFile")), FRESH)
    failures = {}
    for route in product(range(2), repeat=2):
        failures[route] = 0
        for allowed in subsets(atoms):
            actual = replace(copy, allowed=allowed).substitute(route)
            assert (FRESH in actual) == (FRESH in allowed)
            failures[route] += not actual <= allowed
    assert failures == {(0, 0): 14, (0, 1): 0, (1, 0): 24, (1, 1): 14}
    print("forward: 32 bounds per route, counterexamples", failures)


def instantiate(caller, names, actual, callback, ops, item, result):
    # この例の戻り型に or none はない。既定または明示の禁止を確認する。
    fn = signature_of(callback, ops)[0]
    bound = require_call(caller, names, fn, actual)
    if fn.values != (item,) or fn.result != result:
        raise Rejected("value signature")
    declaration, = parse_example(".spec.wh", callback.partition("\n{")[0]).declarations
    clauses = effective_contracts(declaration.contracts)
    if ("failed", "false") not in clauses and ("post", ("¬", "failed")) not in clauses:
        raise Rejected("may fail")
    check_limit(bound, caller.allowed)
    return bound


def files():
    copy = example("copyOne")
    runner, names, _ = parse("fn run(input: fs.Fs, output: fs.Fs;): Results "
                             "!{input!readFile, output!writeFile}", FS, set())
    args = ("input", "output")

    def check(target, actual=args, caller=runner):
        return instantiate(caller, names, actual, target, FS, "fs.Path", "CopyResult")

    assert check(copy) == runner.allowed
    reject("may fail", check, example("copy"))
    assert check(example("copy").replace("\n    may fail", "")) == runner.allowed
    reject("effect argument mismatch", check, (VIEWER / "source.spec.wh").read_text())
    reject("value signature", check, copy.replace("fs.Path", "Text"))
    reject("value signature", check, copy.replace("CopyResult", "Text"))
    reject("effect exceeds limit", check, copy, args[::-1])
    reject("effect exceeds limit", check, copy, ("input", "input"))
    both = frozenset({(0, "readFile"), (0, "writeFile")})
    assert check(copy, ("input", "input"), replace(runner, allowed=both)) == both
    print("copy: order, shared instance, arity, input, output and exits OK")


def bank():
    attempt = example("attempt")
    payment = (ROOT / "payment.spec.wh").read_text()
    caller, names, _ = parse("fn run(db: ledger.Ledger;): Replies "
                             "!{tx(db!debit, db!credit, db!accept)}", OPS, set())
    args = ("db",)

    def check(target, actual=args, outer=caller):
        return instantiate(outer, names, actual, target, OPS, "ledger.Request", "ledger.Reply")

    assert "let reply: ledger.Reply ≔ tx db as s { payment.transfer!(s; t) }\n    ret reply" in attempt
    required = check(attempt)
    assert required == caller.allowed == {Tx(signature_of(payment, OPS)[0].substitute((0,)))}
    reject("effect argument mismatch", check, attempt, ())
    reject("may fail", check, attempt.replace("failed ⇔ false","failed ⇔ true"))
    group, = required
    split = frozenset(Tx(frozenset({item})) for item in group.operations)
    reject("effect exceeds limit", check, attempt, args, replace(caller, allowed=split))
    check_context(required, caller.effects, KINDS, ("bank",), False)
    reject("nested tx", check_context, required, caller.effects, KINDS, ("bank",), True)
    print("attempt: positional substitution under tx, grouping, context and provider OK")


def series(amounts):
    initial = State(10, 2)

    def send(n):
        return db.call(lambda: transfer(db, n, False, False), FAILED_IFF_ERR)

    def attempt(n):
        reply = db.tx(lambda: send(n))
        return normal(*reply.values)

    def walk(xs):
        if not xs:
            return ()
        first, = db.call(lambda: attempt(xs[0]), NORMAL).values
        return (first,) + walk(xs[1:])

    db = Store(initial)
    replies = walk(amounts)
    # 先頭から送れる額だけを引いた結果と、一件ずつの確定時点を照合する。
    remaining = initial.source
    expected = []
    for n, reply in zip(amounts, replies, strict=True):
        if n <= remaining:
            assert reply == "Ok"
            remaining -= n
            expected.append(State(remaining, 12 - remaining, ("accepted",) * (len(expected) + 1)))
        else:
            assert reply == "Insufficient"
    assert db.publications == expected
    assert db.visible == (expected[-1] if expected else initial)

    # 同じ要求を一つの取引に入れた場合は、全額を送れるかで結果が決まる。
    def together():
        for n in amounts:
            send(n)
        return normal("Ok")

    db = Store(initial)
    result = db.tx(together)
    if sum(amounts) > 10:
        assert result == fail("Insufficient") and db.visible == initial and not db.publications
    else:
        assert result == normal("Ok") and db.publications == [db.visible]
        assert db.visible == State(10 - sum(amounts), 2 + sum(amounts), ("accepted",) * len(amounts))
    return replies, remaining, db.visible.source


def orders():
    assert series((6, 5)) == (("Ok", "Insufficient"), 4, 10)
    assert series((5, 6)) == (("Ok", "Insufficient"), 5, 10)
    assert series((6, 5, 2)) == (("Ok", "Insufficient", "Ok"), 2, 10)
    cases = changed = 0
    for size in range(5):
        for requests in product((2, 5, 6, 11), repeat=size):
            replies, balance, total = series(requests)
            reverse, other, same = series(requests[::-1])
            assert total == same
            changed += (replies, balance) != (reverse[::-1], other)
            cases += 1
    assert (cases, changed) == (341, 204)
    print(f"transfers: {cases} sequences, {changed} changed replies or balance in reverse order")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Run without -O so that assertions are checked.")
    generic()
    files()
    bank()
    orders()
