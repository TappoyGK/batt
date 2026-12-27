"""第10章の型引数。公開宣言の要求、具体化、組み込みの等値判定を区別する。"""
from itertools import product
import re

from check_errors import first, impossible, keep
from check_inference import Conflict, Var, solve
from check_interfaces import P, Q, Stage
from check_modules import check_module, read_declarations
from check_notation import BLOCK
from check_operators import Damage, Player, binary
from check_overloads import reject, select
from check_review import document
from check_selection import OpaqueActor


def declaration(chapter, name):
    block, = (s for s in BLOCK.findall(document(chapter)) if s.startswith(f"fn {name}["))
    return block


def requirements(decl):
    # 本文の型パラメータが直接 Set の要素または部分写像のキーになる例に限る。
    # post や pre から演算の要求を拾わない。
    sig = re.split(r"\n    (?:pre |post |defined |failed )|≔", decl, maxsplit=1)[0]
    params = re.search(r"^fn \w+\[([^]]+)\]", sig)[1]
    explicit = set(re.findall(r"(\w+): Eq", params))
    elements = set(re.findall(r"Set\[(\w+)\]", sig))
    keys = set(re.findall(r"\b(\w+) ⇀", sig))
    return explicit | elements | keys


def signatures():
    chapter = "10-inference"
    header = declaration(chapter, "positions")
    impl, = (s for s in BLOCK.findall(document(chapter)) if s.startswith("impl fn positions["))
    public = check_module(header, impl)
    sig = public["positions", ("Seq[$T]", "$T")]
    assert sig.explicit_eq and sig.result == "Set[indices(@0)]"
    assert "xs[i] = x" in impl
    assert check_module(header, impl.replace("T", "U").replace("xs", "ys")) == public
    plain = header.replace(": Eq", "")
    reject("signature mismatch positions", check_module, plain, impl)
    reject("signature mismatch positions", check_module, header, impl.replace(": Eq", ""))
    reject("duplicate positions", check_module, header + plain)
    assert not requirements(plain)  # 添字の集合を返すだけでは要素の比較はできない。

    # Eq を満たさない型でも、それを理由に候補を取り除かない。
    labels = read_declarations("fn label[T: Eq](x: T): Text\nfn label(a: Actor): Text", header=True)
    reject("ambiguous label", select, labels, "label", ("Actor",))

    first_decl = declaration("06-errors", "first")
    get = declaration("06-errors", "get")
    tabulate = declaration("03-higher-order", "tabulate")
    assert "post result = xs[0]" in first_decl and not requirements(first_decl)
    assert not requirements(declaration(chapter, "positionsBy"))
    assert requirements(get) == {"K"} and requirements(tabulate) == {"A"}
    assert requirements(header) == {"T"}
    print("positions: renamed impl matched, 2 mismatches, duplicate and ambiguity rejected")
    return sig


def aggregation():
    headers = {name: declaration("12-laws", name) for name in
               ("outcomes", "commuteAt", "foldSet", "compatibleAt", "total")}

    def covered(fold, total):
        needed = requirements(headers["outcomes"]) | requirements(headers["commuteAt"])
        if not needed <= requirements(fold):
            return False
        # total の foldSet(keys, m.unit, …) で S に T を代入する。
        return {("T" if x == "S" else x) for x in requirements(fold)} <= requirements(total)

    assert requirements(headers["outcomes"]) == {"K", "S"}
    assert requirements(headers["commuteAt"]) == requirements(headers["compatibleAt"]) == {"S"}
    fold, total = headers["foldSet"], headers["total"]
    assert covered(fold, total)
    assert not covered(fold.replace(": Eq", ""), total)
    assert not covered(fold, total.replace(": Eq", ""))
    print("foldSet and total: both missing Eq requirements detected")


def comparable(typ):
    if isinstance(typ, tuple):
        return typ[0] != "fn" and all(comparable(field) for field in typ[1:])
    return typ in ("Player", "Bullet", "Damage", "Text")


def calls(sig):
    # 評価する型は第4章の関数を持つレコードと、比較可能な値および両者の列。
    actor = ("Actor", ("fn", "Stage", "Context", "Stage"), ("fn", "Stage", "Draw"))
    atoms = ("Player", "Bullet", "Damage", "Text", actor)
    types = atoms + tuple(("Seq", a) for a in atoms)
    t = Var()
    params = {"Seq[$T]": ("Seq", t), "$T": t}
    inputs = tuple(params[p] for p in sig.inputs)
    accepted = missing = mismatch = 0
    for element, key in product(types, repeat=2):
        try:
            subst = solve(zip(inputs, (("Seq", element), key), strict=True))
        except Conflict:
            assert element != key
            mismatch += 1
            continue
        assert subst[t] == element == key
        if sig.explicit_eq and not comparable(subst[t]):
            assert key in (actor, ("Seq", actor))
            missing += 1
        else:
            assert key not in (actor, ("Seq", actor))
            accepted += 1
    assert (accepted, missing, mismatch) == (8, 2, 90)
    print("positions:", accepted, "accepted,", missing, "missing Eq,", mismatch, "type mismatches")


def values():
    p, q = Player(), Player()
    hp = {p: 3, q: 3}
    xs = [p, q, p]
    assert {i for i in range(len(xs)) if xs[i] == p} == {0, 2}

    def positions_by(items, accept):
        return {i for i, x in enumerate(items) if accept(x)}

    assert positions_by(xs, lambda x: hp[x] == hp[p]) == {0, 1, 2}
    actors = [OpaqueActor(player.update, player.draw) for player in (P, Q, P)]
    stage = Stage({P: 3, Q: 4}, {})
    assert first(actors, keep, impossible).draw(stage) == ("Dot", 3)
    assert len(first([actors], keep, impossible)) == 3
    assert positions_by(actors, lambda a: a.draw(stage) == ("Dot", 3)) == {0, 2}

    def join3(a, b, c, join):
        return join(join(a, b), c)

    assert join3(Damage(2), Damage(3), Damage(4), lambda x, y: binary(x, "+", y)) == Damage(9)
    try:
        binary(p, "+", q)
    except TypeError as error:
        assert error.args == ((Player, "+", Player),)
    else:
        raise AssertionError("Player + Player")
    assert join3(2, 3, 4, lambda x, y: x - y) == -5 != 2 - (3 - 4)
    print("values: identity vs HP, Damage addition, Player rejection, subtraction order OK")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Run without -O so that assertions are checked.")
    calls(signatures())
    aggregation()
    values()
