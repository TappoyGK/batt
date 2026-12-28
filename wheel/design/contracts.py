"""仕様08の照合モデル。有限の列・集合に対する定数の総和と、その一次式を扱う。"""
from dataclasses import dataclass

from check_arithmetic import add, negate, sub, witness
from names import InvalidModule, Scope, require


ARG = ("local", 0)
DOMAINS = {"Seq": ("call", "indices", ARG), "Set": ARG}
# (c, k) は c + k n。n は引数の列の長さまたは集合の要素数。
SIZE = (0, 1)
ONE = (1, 0)


@dataclass(frozen=True)
class SizeClaim:
    module: str
    kind: str
    function: str
    proof: str
    declaration: str
    lemma: str
    contracts: tuple


def size_claims(scope):
    """公開宣言から仕様06の形を拾う。この段階ではまだ根拠に使えない。"""
    pkg = scope.pkg
    for d in scope.unit.declarations:
        if d.kind != "proof":
            continue
        sig, local = scope.routine(d)
        if sig.effects or sig.requirements != (False,):
            continue
        match sig.values:
            case (("apply", kind, ("generic", 0)),) if kind in DOMAINS:
                domain = DOMAINS[kind]
            case _:
                continue
        clauses = tuple((tag, scope.term(expr, local)) for tag, expr in d.contracts)
        match clauses:
            case (("post", ("↓", ("call", ("value", module, name), arg) as call)),
                  ("post", ("=", left, right))):
                if module != scope.module or arg != ARG or left != call or right != ("∑", domain, "1"):
                    continue
            case _:
                continue
        declaration = pkg.select(module, name, sig.values)
        fn = pkg.signatures[declaration]
        if (fn.requirements, fn.values, fn.returns) != ((False,), sig.values, ("ℕ", ("limit", frozenset()))):
            continue
        lemma = pkg.select(module, d.name, sig.values, category="proof")
        yield SizeClaim(module, kind, name, d.name, declaration, lemma, resolved(pkg, declaration))


def resolved(pkg, where):
    file, line = where.rsplit(":", 1)
    scope = Scope(pkg, file)
    d, = (d for d in scope.unit.declarations if d.line == int(line))
    _, local = scope.routine(d)
    if d.body:
        return scope.term(d.body, local)
    return tuple((tag, scope.term(expr, local)) for tag, expr in d.contracts)


def linear(expr, domain, values):
    """values には既に値を得る根拠のある項だけを入れる。"""
    if expr in values:
        return values[expr]
    match expr:
        case str(n) if n.isdecimal():
            return (int(n), 0)
        case ("∑", source, str(n)) if source == domain and n.isdecimal():
            return (0, int(n))
        case ("+" | "−" as op, a, b):
            combine = add if op == "+" else sub
            return combine(linear(a, domain, values), linear(b, domain, values))
    raise InvalidModule(f"unproved value {expr}")


def establish(label, inequalities, given=(SIZE,)):
    for goal in inequalities:
        point = witness((*given, negate(goal)))
        if point is not None:
            raise InvalidModule(f"{label}: n = {point[0]}")


def check_clause(label, clause, domain, values):
    if clause == "true":
        return
    if clause == "false":
        raise InvalidModule(f"{label}: n = 0")
    require(isinstance(clause, tuple) and len(clause) == 3, f"unsupported {label}")
    op, left, right = clause
    a, b = linear(left, domain, values), linear(right, domain, values)
    goals = {"=": (sub(a, b), sub(b, a)), "≥": (sub(a, b),), ">": (sub(sub(a, b), ONE),)}
    require(op in goals, f"unsupported {label}")
    establish(label, goals[op])


def verify_size(pkg, claim):
    """実装の停止、正常な値、関数の契約、証明の全手順、公開結論の順に調べる。"""
    domain = DOMAINS[claim.kind]
    contracts = claim.contracts
    require(contracts[:1] == (("failed", "false"),), "expected failed ⇔ false")
    match resolved(pkg, pkg.pairs[claim.declaration]):
        case ("body", ("tail" | "ret", expr)):
            # 自分自身の呼び出しに事後条件や証明の結論を先に与えない。
            result = linear(expr, domain, {})
        case ("body", ("fail", _)):
            raise InvalidModule("failed ⇔ false violated")
        case _:
            raise InvalidModule("unproved normal return")
    establish("result ∈ ℕ", (result,))
    for tag, expr in contracts[1:]:
        require(tag == "post", "unexpected contract")
        check_clause("function post", expr, domain, {"result": result})

    call = ("call", ("value", claim.module, claim.function), ARG)
    values = {call: result}
    steps = resolved(pkg, pkg.pairs[claim.lemma])
    require(steps[0] == "steps", "expected proof steps")
    for step in steps[1:]:
        require(step[0] == "assert", "unsupported proof step")
        check_clause("assert", step[1], domain, values)
    stop, equation = resolved(pkg, claim.lemma)
    require(stop == ("post", ("↓", call)), "missing termination claim")
    check_clause("proof post", equation[1], domain, values)


@dataclass(frozen=True)
class VerifiedSizes:
    """同じ検査の中で提供側から渡す公開命題。実装や内部の導出を含まない。"""
    claims: tuple[SizeClaim, ...]


def verified_sizes(pkg, module):
    require(pkg.complete, "missing provider")
    claims = tuple(size_claims(Scope(pkg, module)))
    for claim in claims:
        verify_size(pkg, claim)
    return VerifiedSizes(claims)


def check_index(scope, evidence, sequence, expr):
    """公開仕様の if f(xs) = 0 then … else xs[i] で、後者の添字の所属を示す。"""
    match expr:
        case ("if", ("=", ("call", ("value", module, name), arg) as call, "0"), _,
              ("body", ("tail", ("index", target, index)))) if arg == target == ARG:
            require(sequence[:2] == ("apply", "Seq"), "expected sequence")
        case _:
            raise InvalidModule("unsupported index guard")
    where = scope.pkg.select(module, name, (sequence,))
    require(isinstance(evidence, VerifiedSizes), "missing provider verification")
    candidates = size_claims(Scope(scope.pkg, module))
    require(any(c.kind == "Seq" and c.declaration == where and c in evidence.claims
                for c in candidates), "missing verified size")
    i = linear(index, DOMAINS["Seq"], {call: SIZE})
    # n ≥ 0 かつ n ≠ 0。列そのものや要素を列挙しない。
    establish("index ∈ indices", (i, sub(sub(SIZE, ONE), i)), given=(sub(SIZE, ONE),))
