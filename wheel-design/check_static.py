"""第13章の規則案。本文の探索と写像の例に限り、型検査後の条件を照合する。"""

from itertools import permutations, product
import re

from check_review import document, search_contract


# 葉は束縛を区別した名前または定数。複合項は読み取りと純粋な呼び出しだけ。
def at(container, key):
    return ("at", container, key)


def call(function, arg):
    return ("call", function, arg)


def proves(left, right, *, given=(), values=()):
    """given は確認済みの値の等式。目標は前提に入れない。"""
    parent = {}

    def add(term):
        if term not in parent:
            parent[term] = term
            if isinstance(term, tuple):
                op, x, y = term
                assert op in ("at", "call")
                add(x)
                add(y)

    def root(term):
        while term != parent[term]:
            term = parent[term]
        return term

    def merge(a, b):
        a, b = root(a), root(b)
        if a == b:
            return False
        parent[b] = a
        return True

    add(left)
    add(right)
    for term in values:
        add(term)
    for x, y in given:
        add(x)
        add(y)
        merge(x, y)

    while True:
        seen = {}
        changed = False
        for term in parent:
            if isinstance(term, tuple):
                op, x, y = term
                key = op, root(x), root(y)
                changed |= merge(term, seen.setdefault(key, term))
        if not changed:
            break

    # f(x) が目標に二度現れただけでは、その呼び出しの値は得られない。
    # ただし g(f(x)) の値を得た経路では、引数の f(x) も値を渡している。
    obtained = {root(t) for t in parent if not isinstance(t, tuple)}

    def record_value(term):
        if isinstance(term, tuple):
            obtained.add(root(term))
            record_value(term[1])
            record_value(term[2])

    for term in values:
        record_value(term)
    for x, y in given:
        record_value(x)
        record_value(y)
    return root(left) == root(right) and root(left) in obtained


def decision(proven, *, violation=False, executable=False, static=False):
    if violation:
        return "counterexample"
    if proven:
        return "proved"
    if executable and not static:
        return "runtime"
    return "unproved"


def body(chapter, name):
    source, = re.findall(rf"^impl fn {name}\[.*? \{{\n(.*?)^\}}$",
                         document(chapter), re.M | re.S)
    return " ".join(source.split())


def access(expr):
    source, key = re.fullmatch(r"(\w+)\[(\w+)\]", expr).groups()
    return at(source, key)


def condition(expr):
    # 読み取る項と条件の極性。empty のときは偽の枝で読める。
    sequence = re.fullmatch(r"empty\((\w+)\)|0 ∈ indices\((\w+)\)", expr)
    if sequence:
        empty, nonempty = sequence.groups()
        return at(empty or nonempty, "0"), bool(nonempty)
    k, m = re.fullmatch(r"(\w+) ∈ dom\((\w+)\)", expr).groups()
    return at(m, k), True


def check_read(term, selected, given):
    # この枝で有効な添字と同じであることを、読み取りの前に確かめる。
    _, container, key = term
    if not proves(container, selected[1], given=given):
        return "unproved"
    if proves(key, selected[2], given=given):
        return "proved"
    if selected == at("xs", "0") and proves(key, "1", given=given):
        return "counterexample"  # 長さ 1 の列
    return "unproved"


def search(name, source):
    _, defined, failed, post = search_contract("06-errors", name)
    expected, positive = condition(defined.strip().removeprefix("defined ⇔ "))
    assert positive and failed.strip() == "failed ⇔ false"
    target = access(post.strip().removeprefix("post result = "))
    guard, yes, no = re.fullmatch(r"if (.+?) then (.+?) else (.+)", source).groups()
    selected, polarity = condition(guard)
    assert selected == expected  # このモデルではどちらの枝にも到達できる。
    for holds, branch in ((polarity, yes), (not polarity, no)):
        expr = branch.removeprefix("fail ")
        if expr != branch or (expr != "none") != holds:
            return decision(False, violation=True)
        if not holds:
            continue  # post に現れる添字にも触れない。
        given = []
        while expr.startswith("let "):
            alias, rhs, expr = re.fullmatch(r"let (\w+): \w+ ≔ (\S+) (.+)", expr).groups()
            value = access(rhs) if "[" in rhs else rhs
            if isinstance(value, tuple):
                status = check_read(value, selected, given)
                if status != "proved":
                    return status
            given.append((alias, value))

        returned = access(expr) if "[" in expr else expr
        if isinstance(returned, tuple):
            status = check_read(returned, selected, given)
            if status != "proved":
                return status
        if not proves(returned, target, given=given, values=[returned]):
            return "unproved"
    return "proved"


def tabulate_contract():
    declaration, = re.findall(r"^fn tabulate\[.*?(?=^\x60{3})", document("03-higher-order"), re.M | re.S)
    assert "f: fn(x: s): B\n        failed ⇔ false" in declaration
    assert "): (s → B)\n    failed ⇔ false" in declaration
    post = declaration.splitlines()[-1].strip()
    binder, domain, lookup, fn, arg = re.fullmatch(
        r"post ∀(\w+) ∈ (\w+)\. result\[(\w+)\] = (\w+)\((\w+)\)", post).groups()
    assert binder == lookup == arg
    return domain, fn


def mapping(source):
    domain, fn = tabulate_contract()
    key, func, actual, bound, keys = re.fullmatch(
        r"\{ (\w+) ↦ (\w+)\((\w+)\) \| (\w+) ∈ (\w+) \}", source).groups()
    if keys != domain or key != bound or actual != bound:
        return "unproved"
    # 量化と内包表記の仮引数を同じ任意のキーで具体化する。
    k = "arbitrary key"
    return decision(proves(at("result", k), call(fn, k),
                           given=[(at("result", k), call(func, k))]))


def examples():
    first = body("06-errors", "first")
    get = body("06-errors", "get")
    table = body("03-higher-order", "tabulate")
    assert search("first", first) == search("get", get) == mapping(table) == "proved"
    assert search("first", "if 0 ∈ indices(xs) then xs[0] else none") == "proved"
    indirect = first.replace("xs[0]", "xs[i]").replace("let a:", "let i: ℕ ≔ 0 let a:")
    assert search("first", indirect) == "proved"
    assert search("first", indirect.replace("ℕ ≔ 0", "ℕ ≔ 1")) == "counterexample"
    assert search("first", first.replace("then none", "then fail none")) == "counterexample"
    assert search("get", get.replace("else none", "else fail none")) == "counterexample"
    assert search("get", get.replace("then m[k]", "then fail m[k]")) == "counterexample"
    assert mapping("{ y ↦ f(y) | y ∈ s }") == "proved"
    print("first, get, tabulate: declarations and bodies, branch polarity, fail none, bound key OK")


def lookup_after_tabulate(memberships):
    # 本文の呼び出しと同じ仮引数名。二つのヘッダーだけで到達し得る枝を求める。
    domain, fn = tabulate_contract()
    _, defined, failed, post = search_contract("06-errors", "get")
    assert defined.strip() == "defined ⇔ k ∈ dom(m)"
    assert failed.strip() == "failed ⇔ false"
    lookup = access(post.strip().removeprefix("post result = "))
    assert lookup == at("m", "k")
    if ("k", domain) not in memberships:
        # or の後で使える事実だけを残す。値を渡す枝の等式を外に持ち出さない。
        return {"value", "fallback"}, []
    return {"value"}, [("v", lookup), (lookup, call(fn, "k"))]


def composition():
    branches, public = lookup_after_tabulate({("k", "s")})
    assert branches == {"value"} and proves("v", call("f", "k"), given=public)
    for missing in (set(), {("i", "s")}, {("k", "other")}):
        branches, facts = lookup_after_tabulate(missing)
        assert "fallback" in branches and not proves("v", call("f", "k"), given=facts)

    # さらに i = k を加えて向きと順序を変える。
    obtained = [("v", at("m", "i")), public[1], ("i", "k")]
    for order in permutations(obtained):
        for directions in product((False, True), repeat=len(order)):
            facts = [pair[::-1] if reverse else pair for pair, reverse in zip(order, directions)]
            assert proves("v", call("f", "i"), given=facts)
            for missing in range(len(facts)):
                fewer = facts[:missing] + facts[missing + 1:]
                assert not proves("v", call("f", "i"), given=fewer)

    fx, fy = call("f", "x"), call("f", "y")
    assert not proves(fx, fx)
    assert proves(fx, fx, values=[fx])
    assert proves(fx, fx, values=[call("g", fx)])
    assert not proves("x", "y", given=[(fx, fy)])
    assert not proves(at("f", "x"), fx, values=[fx])
    assert proves(call("g", fx), call("g", fy),
                  given=[("x", "y")], values=[call("g", fx)])
    assert not proves(fx, call("g", "x"), values=[fx])
    assert not proves(at("m", "k"), at("other", "k"), values=[at("m", "k")])
    # 実行時の判定可否と、静的に示す必要の有無を変える。
    assert decision(False, executable=True) == "runtime"
    assert decision(False, executable=True, static=True) == "unproved"
    assert decision(False) == "unproved"
    print("composition: 4 membership cases, 48 orientations/orders, 144 missing premises OK")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Run without -O so that assertions are checked.")
    examples()
    composition()
