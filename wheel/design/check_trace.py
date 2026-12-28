"""第3・13・16章。先頭と残りで再帰する実装を、公開した呼び出しの列と照合する。"""
from itertools import product
import re

from check_effects import Rejected, reject
from check_notation import BLOCK
from check_review import document
from check_termination import LENGTHS, relation, shorter_functions


def examples():
    for chapter in ("03-higher-order", "16-effects"):
        blocks = BLOCK.findall(document(chapter))
        header, = (b for b in blocks if b.startswith("fn traverse["))
        impl, = (b for b in blocks if b.startswith("impl fn traverse["))
        signature, body = impl.removeprefix("impl ").split(" {\n")
        assert header.startswith(signature + "\n    failed ⇔ false\n")
        yield header, body
    local, = (b for b in blocks if "\nfn readAll(" in b)
    yield local.split("\n{", 1)[0], local.split("{\n", 1)[1]


def tail_facts(chapter):
    # tailValue の証明自体は検査済みとする。長さの減少だけでは要素の対応は出ない。
    shorter = shorter_functions(chapter)
    properties = set()
    for block in BLOCK.findall(chapter):
        if block.startswith("proof tailValue[T]") and any(
                f"post {size}(tail(xs)) = {size}(xs) − 1" in block for size in LENGTHS):
            properties.add("value")
        if block.startswith("fn tail[T]") and "post ∀i ∈ indices(result). result[i] = xs[i + 1]" in block:
            properties.add("positions")
    return shorter, properties


TAIL = tail_facts(document("13-proofs"))


def prove(header, body, facts=TAIL):
    """対象は添字の全列を一つ指定する契約。型・作用・各回で値を受け取れる条件は前提。"""
    fn = re.search(r"^fn (\w+)", header, re.M)[1]
    clause = re.search(r"^    trace result = \[ (\w+)!\((.*?)\) \| (\w+) ∈ indices\((\w+)\) \]$",
                       header, re.M)
    if not clause:
        raise Rejected("trace missing or unsupported")
    callback, arguments, index, xs = clause.groups()
    caps, _, item = arguments.rpartition("; ")
    if item != f"{xs}[{index}]":
        raise Rejected("index mismatch")

    lines = [line.strip() for line in body.splitlines() if line.strip()]
    if lines[:2] != [f"if empty({xs}) then []", "else"] or lines[-1] != "}":
        raise Rejected("empty branch or guard")
    # 非空の指定を一件と長さ n − 1 の列に展開する。各区間からの応答は独立の変数。
    expected = [(callback, caps, "head"), (callback, caps, "suffix")]
    calls = []
    answers = {}
    shorter, properties = facts
    for line in lines[2:-2]:
        binding = re.fullmatch(r"let (\w+): [\w.\[\]]+ ≔ (\w+)!\((.*)\)", line)
        if not binding:
            raise Rejected("unknown step")
        name, target, args = binding.groups()
        actual, _, values = args.rpartition("; ")
        if target == fn:
            rest, _, passed = values.partition(", ")
            if relation(rest, nonempty={xs}, shorter=shorter) != (xs, True):
                raise Rejected("not smaller")
            if rest != f"tail({xs})" or properties != {"value", "positions"}:
                raise Rejected("suffix not proved")
            # 帰納法の仮定を実引数で具体化。tail の j は入力の j + 1。
            event = (passed, actual, "suffix")
        elif target == callback and values == f"{xs}[0]":
            event = (target, actual, "head")
        else:
            raise Rejected("unknown call or input")
        if name in answers or name in {xs, callback, fn, *caps.split(", ")}:
            raise Rejected("ambiguous binding")
        answers[name] = (len(calls), event[2])
        calls.append(event)
    if calls != expected:
        raise Rejected("call order or count")

    result = []
    for part in lines[-2].split(" ++ "):
        if part == "[]":
            continue
        single = re.fullmatch(r"\[(\w+)\]", part)
        answer = answers.get(single[1] if single else part)
        if not answer or bool(single) != (answer[1] == "head"):
            raise Rejected("unknown result")
        result.append(answer[0])
    if result != [0, 1]:
        raise Rejected("reply order or count")


def boundaries():
    plain, pair, read = examples()
    for header, body in (plain, pair, read):
        prove(header, body)
    header, body = pair
    prove(header, body.replace("rest", "later").replace("let b:", "let first:")
          .replace("[b]", "[first] ++ []"))
    reject("trace missing or unsupported", prove, header.split("    trace")[0], body)
    reject("index mismatch", prove, header.replace("xs[i]", "xs[0]"), body)
    reject("call order or count", prove, header.replace("x, y;", "y, x;"), body)
    reject("not smaller", prove, header, body.replace("tail(xs)", "xs"))
    reject("empty branch or guard", prove, header, body.replace("then []", "then loop()"))
    reject("unknown step", prove, header, body.replace("else", "else\n    let _: B ≔ loop()"))
    reject("unknown call or input", prove, header, body.replace("xs[0]", "xs[1]"))
    reject("call order or count", prove, header, body.replace(", f)", ", other)"))
    for evidence in ("value", "positions"):
        reject("suffix not proved", prove, header, body, (TAIL[0], TAIL[1] - {evidence}))
    print("trace: 3 declarations, renamed locals, order, progress and tail evidence OK")


def implementation(steps, output):
    lines = ["if empty(xs) then []", "else"]
    values = []
    for k, step in enumerate(steps):
        if step == "H":
            lines.append(f"let v{k}: B ≔ f!(x, y; xs[0])")
            values.append(f"[v{k}]")
        else:
            lines.append(f"let v{k}: Seq[B] ≔ traverse!(x, y; tail(xs), f)")
            values.append(f"v{k}")
    lines.append(" ++ ".join(values[k] for k in output) or "[]")
    return "\n".join(lines + ["}"])


def execute(steps, output, size):
    # 独立の具体実行。入力は位置の番号、応答はその実行での呼び出し番号。
    events = []

    def walk(i):
        if i == size:
            return []
        values = []
        for step in steps:
            if step == "H":
                values.append([len(events)])
                events.append(i)
            else:
                values.append(walk(i + 1))
        return [reply for k in output for reply in values[k]]

    result = walk(0)
    return events, result


def variants():
    _, (header, _), _ = examples()
    counts = {"ok": 0, "call order or count": 0, "reply order or count": 0}
    length_only = 0
    for n in range(4):
        for steps in product("HT", repeat=n):
            for width in range(4):
                for output in product(range(n), repeat=width):
                    try:
                        prove(header, implementation(steps, output))
                        verdict = "ok"
                    except Rejected as exc:
                        verdict = str(exc)
                    counts[verdict] += 1
                    runs = [execute(steps, output, size) for size in range(5)]
                    correct = all(events == result == list(range(size))
                                  for size, (events, result) in enumerate(runs))
                    assert (verdict == "ok") == correct, (steps, output, runs)
                    length_only += not correct and all(len(r) == i for i, (_, r) in enumerate(runs))
    assert sum(counts.values()) == 389 and counts["ok"] == 1
    print("trace variants:", counts, "wrong with correct lengths:", length_only)


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Run without -O so that assertions are checked.")
    boundaries()
    variants()
