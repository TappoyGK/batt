"""第3・4・6章。比較できない値を選ぶ実装を、既知の束縛と入力だけで照合する。"""

from itertools import product

from check_errors import first, get, impossible, keep
from check_interfaces import Actor, P, Q, Stage, bind
from check_review import document, search_contract


def singleton(x):
    return (x,)


def tabulate(keys, f):
    return {x: f(x) for x in keys}


def check_choices(terms, expected, candidates):
    # 項は (束縛名, 添字または引数)。同じ項なら同じ値だと証明できる。
    # 独立な照合用に、各項が二通りの描画結果を取るすべての割り当てを作る。
    assignments = [dict(zip(terms, bits)) for bits in product((0, 1), repeat=len(terms))]

    def observe(row, output):
        return tuple(row[t] for t in output)

    checked = accepted = 0
    for actual in candidates:
        proven = actual == expected  # 比較するのは項の並びだけ。
        assert proven == all(observe(row, actual) == observe(row, expected)
                             for row in assignments)
        checked += 1
        accepted += proven
    assert accepted == 1
    return checked


def selections():
    assert search_contract("06-errors", "first")[-1].strip() == "post result = xs[0]"
    assert search_contract("06-errors", "get")[-1].strip() == "post result = m[k]"
    assert "post ∀x ∈ s. result[x] = f(x)" in document("03-higher-order")
    heads = lookups = tables = 0
    for n in range(4):
        keys = range(n)
        xs = tuple(("xs", i) for i in keys)
        # 空の組は引数なしの出口。値がある場合は一引数の出口。
        assert first(xs, singleton, tuple) == xs[:1]
        heads += check_choices(xs, xs[:1], [(), *map(singleton, xs)])

        m = {k: ("m", k) for k in keys}
        terms = tuple(m.values())
        for k in range(n + 1):
            expected = (m[k],) if k in m else ()
            assert get(m, k, singleton, tuple) == expected
            lookups += check_choices(terms, expected, [(), *map(singleton, terms)])

        # f と g は別の束縛。各キーに別のキーや別の関数の結果を入れてみる。
        calls = tuple(product(("f", "g"), keys))
        expected = tuple(("f", k) for k in keys)
        result = tabulate(keys, lambda x: ("f", x))
        assert result.keys() == set(keys) and tuple(result[k] for k in keys) == expected
        tables += check_choices(calls, expected, product(calls, repeat=n))
    assert (heads, lookups, tables) == (10, 30, 235)
    print(f"symbolic choices: first {heads}, get {lookups}, tabulate {tables}")


class OpaqueActor(Actor):
    def __eq__(self, other):
        raise AssertionError("actor comparison")


def actors():
    seen = []

    def make(p):
        seen.append(p)
        actor = bind(p)
        return OpaqueActor(actor.update, actor.draw)

    # 同じ関数本体で別のプレイヤーを捕捉する二つの値。
    m = tabulate((P, Q), make)
    assert len(seen) == 2 and set(seen) == {P, Q}
    state = Stage({P: 7, Q: 8}, {})
    a = first([m[P], m[Q]], keep, impossible)
    b = get(m, Q, keep, impossible)
    assert a.draw(state) == ("Dot", 7) and b.draw(state) == ("Dot", 8)
    # ある状態で描画結果が同じでも、関数全体の等しさの根拠にはならない。
    same = Stage({P: 7, Q: 7}, {})
    assert a.draw(same) == b.draw(same)
    assert a.update(same, 1) != b.update(same, 1)
    print("actors: distinct captures, equal drawings, different updates, no actor comparison")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Run without -O so that assertions are checked.")
    selections()
    actors()
