"""wheel 草案 10。宣言した型を検査する案と、型を広く推論する案の比較。"""

from dataclasses import dataclass
from itertools import combinations, permutations, product

from check_errors import get


class Conflict(Exception):
    pass


class NeedAnnotation(Exception):
    pass


def check(actual, expected):
    if actual != expected:
        raise Conflict(actual, expected)
    return actual


def bind(name, declared, actual):
    if name not in declared:
        raise NeedAnnotation(name)
    return check(actual, declared[name])


def read(table, key):
    domain, result = table
    check(key, domain)
    return result


def preview(target, hp, power, params, output):
    # 式を外側から検査する。引数 b は tabulate の対象から決まる。
    b = "Bullet"
    p = read(target, b)
    check(read(hp, p), params[0])
    check(read(power, b), params[1])
    return check(("Map", b, output), ("Map", "Bullet", "Health"))


def check_explicit():
    decl = {"before": "Health", "after": "Health"}
    # 同じ関数を 2 回呼ぶ。戻り型を変えても、等値比較だけなら整合してしまう。
    for result in ("Health", "Damage"):
        before, after = Var(), Var()
        inferred = solve([(before, result), (after, result), (before, after)])
        assert apply(before, inferred) == apply(after, inferred) == result
        try:
            a = bind("before", decl, result)
            b = bind("after", decl, result)
        except Conflict as exc:
            assert exc.args == ("Damage", "Health") and result == "Damage"
        else:
            assert a == b == result == "Health"
    try:
        bind("empty", {}, ("Set", "Player"))
    except NeedAnnotation as exc:
        assert exc.args == ("empty",)
    else:
        raise AssertionError("unannotated binding accepted")

    # 4 つの位置でそれぞれ 2 種類の型を入れ替え、正しい組だけが通る。
    checks = accepted = 0
    values = ("Health", "Damage")
    for key, hp, power, result in product(("Player", "Bullet"), values, values, values):
        checks += 1
        try:
            preview(("Bullet", key), ("Player", hp), ("Bullet", power),
                    ("Health", "Damage"), result)
        except Conflict:
            continue
        assert (key, hp, power, result) == ("Player", "Health", "Damage", "Health")
        accepted += 1
    assert (checks, accepted) == (16, 1)
    print("explicit: return type drift and missing annotation rejected,", accepted, "of", checks, "previews OK")


# 以下は比較用。広い推論を許したときに得られる情報を調べる。
# 同じ変数を同じ場所に代入する。型は名前、型変数、または構成子を先頭に持つ組。
class Var:
    pass


def free(t):
    if isinstance(t, Var):
        return {t}
    if isinstance(t, tuple):
        return set().union(*(free(a) for a in t[1:]))
    return set()


def apply(t, subst):
    if isinstance(t, Var) and t in subst:
        return apply(subst[t], subst)
    if isinstance(t, tuple):
        return (t[0], *(apply(a, subst) for a in t[1:]))
    return t


def unify(a, b, subst):
    a, b = apply(a, subst), apply(b, subst)
    if a == b:
        return
    if isinstance(a, Var):
        if a in free(b):
            raise Conflict("infinite type")
        subst[a] = b
    elif isinstance(b, Var):
        unify(b, a, subst)
    elif (isinstance(a, tuple) and isinstance(b, tuple)
          and a[0] == b[0] and len(a) == len(b)):
        for left, right in zip(a[1:], b[1:]):
            unify(left, right, subst)
    else:
        raise Conflict(a, b)


FIELDS = {("Profile", "name"): "Text", ("Level", "name"): "Text"}


def solve(equations, fields=()):
    subst = {}
    for a, b in equations:
        unify(a, b, subst)
    pending = list(fields)
    while pending:
        waiting = []
        for receiver, name, result in pending:
            record = apply(receiver, subst)
            if isinstance(record, Var):
                waiting.append((receiver, name, result))
            elif (record, name) in FIELDS:
                unify(result, FIELDS[record, name], subst)
            else:
                raise Conflict(record, name)
        if len(waiting) == len(pending):
            raise NeedAnnotation(waiting[0][1])
        pending = waiting
    return subst


@dataclass(frozen=True)
class Scheme:
    body: object
    bound: frozenset

    def use(self):
        return apply(self.body, {a: Var() for a in self.bound})


def generalize(body, environment=()):
    captured = set().union(*(free(t) for t in environment))
    return Scheme(body, frozenset(free(body) - captured))


def rejects(kind, equations, fields=()):
    try:
        solve(equations, fields)
    except kind:
        return
    raise AssertionError("unexpected acceptance")


def check_schemes():
    a = Var()
    identity = generalize(("Fn", a, a))
    p, b = identity.use(), identity.use()
    solve([(p, ("Fn", "Player", "Player")), (b, ("Fn", "Bullet", "Bullet"))])
    rejects(Conflict, [(identity.use(), ("Fn", "Player", "Bullet"))])
    rejects(Conflict, [(a, ("Fn", a, Var()))])

    empty = generalize(("Set", Var()))
    solve([(empty.use(), ("Set", "Player")), (empty.use(), ("Set", "Bullet"))])
    players = generalize(("Set", "Player"))
    rejects(Conflict, [(players.use(), ("Set", "Bullet"))])

    # x ↦ captured の結果の型は、呼び出しごとに選び直せない。
    outer = Var()
    const = generalize(("Fn", Var(), outer), [outer])
    rejects(Conflict, [(const.use(), ("Fn", "Player", "Health")),
                       (const.use(), ("Fn", "Bullet", "Damage"))])

    arg, result = Var(), Var()
    field = [(arg, "name", result)]
    rejects(NeedAnnotation, [(result, "Text")], field)
    rejects(Conflict, [(arg, "Player")], field)
    for record in ("Profile", "Level"):
        inferred = solve([(("Fn", arg, result), ("Fn", record, "Text"))], field)
        assert apply(arg, inferred) == record and apply(result, inferred) == "Text"
    print("schemes: identity, empty set, captures, field selection, occurs check OK")


def check_volley():
    # tabulate(v.bullets, b ↦ hurt(v.hp[v.target[b]], v.power[b]))
    # ここで扱うのは型の形。写像の定義域は別に検査する。
    b, p, h, d, r = (Var() for _ in range(5))
    equations = [
        (("Set", b), ("Set", "Bullet")),
        (("Map", b, p), ("Map", "Bullet", "Player")),
        (("Map", p, h), ("Map", "Player", "Health")),
        (("Map", b, d), ("Map", "Bullet", "Damage")),
        (("Fn", h, d, r), ("Fn", "Health", "Damage", "Health")),
    ]
    for order in permutations(equations):
        subst = solve(order)
        assert apply(("Map", b, r), subst) == ("Map", "Bullet", "Health")
        assert apply(p, subst) == "Player"
        assert apply(("Fn", h, d, r), subst) == ("Fn", "Health", "Damage", "Health")
    rejects(Conflict, equations[:4] + [(("Fn", d, h, r), equations[4][1])])
    rejects(Conflict, equations[:2] + [(("Map", b, h), equations[2][1])])
    rejects(Conflict, [("ℤ", "Health")])

    # 同じ Player でも、関係する状態の所属条件が変われば添字は使えない。
    inputs = 0
    for present, target in product(product((False, True), repeat=2), range(2)):
        players = {p for p, inside in enumerate(present) if inside}
        hp = {p: 5 for p in players}
        assert get(hp, target, lambda h: h == 5, lambda: False) == present[target]
        inputs += 1
    print("volley: 120 orders, swapped arguments and index rejected,", inputs, "domain cases OK")


def check_first():
    # first の値を渡す出口と or の代替式が同じ型を要求する。
    # 引数が空列でも両方の式の型は検査する。実行時の分岐とは別の検査。
    item, value = Var(), Var()
    rule = [(("Seq", item), ("Seq", value)), (value, "Player")]
    assert apply(item, solve(rule)) == "Player"
    rejects(Conflict, rule + [(item, "Bullet")])
    print("first: fallback fixes the empty sequence type, incompatible fallback rejected")


def check_relations():
    # 変数 3 個、具体型 4 種、異なる 15 個の等式から 0〜4 個を選ぶ。
    atoms = ("Player", "Bullet", "Health", "Damage")
    vs = (Var(), Var(), Var())
    pool = list(combinations(vs, 2)) + list(product(vs, atoms))
    samples = [(row, dict(zip(vs, row))) for row in product(atoms, repeat=3)]
    counts = {"unsatisfiable": 0, "unique": 0, "multiple": 0}
    orders = 0
    for size in range(5):
        for equations in combinations(pool, size):
            # 参照計算は変数の代入を 4³ 通りすべて試す。
            expected = {row for row, env in samples
                        if all(env.get(a, a) == env.get(b, b) for a, b in equations)}
            status = ("unsatisfiable" if not expected else
                      "unique" if len(expected) == 1 else "multiple")
            counts[status] += 1
            for order in permutations(equations):
                try:
                    subst = solve(order)
                except Conflict:
                    assert not expected
                else:
                    # 残った変数を共有したまま具体化し、解の集合そのものを比べる。
                    pattern = apply(("Tuple", *vs), subst)
                    unknown = tuple(free(pattern))
                    actual = {apply(pattern, dict(zip(unknown, row)))[1:]
                              for row in product(atoms, repeat=len(unknown))}
                    assert actual == expected
                orders += 1
    assert sum(counts.values()) == 1941 and orders == 35716
    print("relations:", counts, orders, "orders OK")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Run without -O so that assertions are checked.")
    check_explicit()
    check_schemes()
    check_volley()
    check_first()
    check_relations()
