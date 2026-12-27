"""wheel 草案 13。HP の式と foldSet の帰納段階に絞った証明の照合。"""

from itertools import permutations, product

from check_laws import commutes, outcomes, run


class Unproved(Exception):
    """与えた根拠では示せなかった。反例があるとは限らない。"""


# 係数 (h, x, y)。状態は一次式の最大値として表す。x, y は適用する威力。
ZERO = (0, 0, 0)
H = (1, 0, 0)
X = (0, 1, 0)
Y = (0, 0, 1)
NATURAL = frozenset(range(3))


def add(a, b):
    return tuple(x + y for x, y in zip(a, b))


def hp_form(losses, nonnegative):
    # max(0, max(a, b) - x) = max(0, a - x, b - x)
    terms = {H}
    for loss in losses:
        if len(loss) != 3 or any(type(c) is not int for c in loss):
            raise Unproved("invalid linear form")
        terms = {ZERO} | {tuple(a - b for a, b in zip(t, loss)) for t in terms}

    def dominates(u, v):
        # 非負が分からない変数については係数の一致が必要。
        return all((a >= b if i in nonnegative else a == b)
                   for i, (a, b) in enumerate(zip(u, v)))

    return {t for t in terms if not any(u != t and dominates(u, t) for u in terms)}


def check_hit_chain(chain, nonnegative):
    if not chain or chain[0] != (X, Y) or chain[-1] != (Y, X):
        raise Unproved("wrong goal")
    for left, right in zip(chain, chain[1:]):
        if hp_form(left, nonnegative) != hp_form(right, nonnegative):
            raise Unproved("unjustified equality")


def must_reject(reason, check, *args):
    try:
        check(*args)
    except Unproved as exc:
        assert exc.args == (reason,), exc
    else:
        raise AssertionError("invalid evidence accepted")


def match_swap(x, y):
    # 検証済みの swapHits を remaining の呼び出し箇所で具体化する。
    # s, a, b は変数のままで、power の実際の値は使わない。
    def hit(s, d):
        return ("hurt", s, d)

    def step(s, k):
        return hit(s, ("effective", ("power", k)))

    required = (step(step("s", "a"), "b"), step(step("s", "b"), "a"))
    offered = (hit(hit("s", x), y), hit(hit("s", y), x))
    if required != offered:
        raise Unproved("conclusion does not match")


def check_hits():
    # 同じ正規形になる二式は、途中の式も swapHits の指定も要らない。
    direct = ((X, Y), (Y, X))
    check_hit_chain(direct, NATURAL)
    must_reject("unjustified equality", check_hit_chain, direct, NATURAL - {2})
    chain = ((X, Y), (add(X, Y),), (add(Y, X),), (Y, X))
    check_hit_chain(chain, NATURAL)
    assert hp_form((X, Y), NATURAL) == {ZERO, (1, -1, -1)}
    must_reject("unjustified equality", check_hit_chain, chain, NATURAL - {2})
    must_reject("unjustified equality", check_hit_chain,
                ((X, Y), (X,), (Y, X)), NATURAL)
    must_reject("wrong goal", check_hit_chain, chain[:-1], NATURAL)
    a, b = ("power", "a"), ("power", "b")
    match_swap(("effective", a), ("effective", b))
    must_reject("conclusion does not match", match_swap, a, b)
    # 非負の条件を落とした反例。h=1, x=3, y=-2 の場合、順序で結果が変わる。
    def hit(h, d):
        return max(0, h - d)
    assert hit(hit(1, 3), -2) == 2 and hit(hit(1, -2), 3) == 0
    print("HP: direct and explicit proofs OK, five invalid arguments rejected")


# 記号列 p は、任意の残り集合 R と区別した a, b のうち、すでに適用した順序。
# p が a なら outcomes(R ∪ {b}, step(s,a), step)。
# p が ab なら outcomes(R, step(step(s,a),b), step)。R の大きさは固定しない。
PAIR = frozenset("ab")


def check_first_branch(path, can_swap):
    if not path or path[0] != "a" or path[-1] != "b":
        raise Unproved("wrong branches")
    for p in path:
        if not set(p) <= PAIR or len(set(p)) != len(p):
            raise Unproved("invalid key")
    for p, q in zip(path, path[1:]):
        if len(p) == len(q):
            if len(p) != 2 or p != q[::-1]:
                raise Unproved("not an adjacent exchange")
            if not can_swap:
                raise Unproved("missing premise")
        else:
            short, long = sorted((p, q), key=len)
            if not short:
                # ここで帰納法の仮定を使うと、元の keys の結論を先取りする。
                raise Unproved("non-decreasing induction")
            if len(long) != len(short) + 1 or not long.startswith(short):
                raise Unproved("wrong subproblem")


def check_induction():
    # 帰納法の仮定、二つの更新の交換、帰納法の仮定を逆向きに使用。
    path = ("a", "ab", "ba", "b")
    check_first_branch(path, True)
    must_reject("missing premise", check_first_branch, path, False)
    must_reject("non-decreasing induction", check_first_branch, ("a", "", "b"), True)
    must_reject("invalid key", check_first_branch, ("a", "aa", "b"), True)
    must_reject("wrong subproblem", check_first_branch, ("a", "ba", "b"), True)
    must_reject("not an adjacent exchange", check_first_branch, ("a", "b"), True)
    must_reject("wrong branches", check_first_branch, path[:-1], True)
    print("foldSet: symbolic branch equality OK, six invalid arguments rejected")


def scan(keys, order, start, step):
    if len(order) != len(keys) or frozenset(order) != keys:
        raise Unproved("not a permutation")
    return run(order, start, step)


def check_concrete():
    # 抽象的な証明とは独立に、有限表で契約と走査を照合する。
    # 同じ表に基づいて検査と実行を行い、キーの欠落と重複も検出する。
    states = tuple(range(3))
    functions = tuple(product(states, repeat=len(states)))
    for bad in ("a", "aa", "aac", "abc"):
        must_reject("not a permutation", scan, PAIR, bad, 0, lambda s, k: s)
    accepted = scans = refused = unique_but_refused = 0
    calls = 0
    for count in range(4):
        keys = frozenset(range(count))
        orders = tuple(permutations(keys))
        for table in product(functions, repeat=count):
            def step(s, k):
                return table[k][s]

            if not commutes(states, keys, step):
                refused += 1
                if len(outcomes(keys, 0, step)) == 1:
                    unique_but_refused += 1
                continue
            accepted += 1
            for start in states:
                expected = outcomes(keys, start, step)
                for order in orders:
                    seen = []

                    def counted_step(s, k):
                        seen.append(k)
                        return step(s, k)

                    assert expected == {scan(keys, order, start, counted_step)}
                    assert tuple(seen) == order
                    calls += len(seen)
                    scans += 1
    assert (accepted, scans, refused, unique_but_refused) == (742, 11244, 19698, 1920)
    print("finite:", accepted, "tables accepted,", scans, "scans OK,", refused,
          "tables rejected,", unique_but_refused, "of those unique at start 0,",
          calls, "steps in scans")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Run without -O so that assertions are checked.")
    check_hits()
    check_induction()
    check_concrete()
