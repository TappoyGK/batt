"""第2章。分岐元との対応による復元と、ゲーム側で決めた統合規則を別々に確かめる。"""
from itertools import permutations, product

from check_examples import valid
from check_functions import Player, must_reject, partial_maps, require
from check_resume import Bullet, Rows, Snapshot, fresh_rows, restore, save


def inherited(rows, base):
    index = {x: i for i, x in enumerate(base)}
    return {i: index[x] for i, x in enumerate(rows) if x in index}


def resolve(links, base):
    require(all(type(k) is int and 0 <= k < len(base) for k in links.values()), "base row")
    return {i: base[k] for i, k in links.items()}


def extend_rows(d, people, shots):
    def extend(items, known, kind):
        require(all(type(i) is int and 0 <= i < len(items) for i in known), "branch row")
        require(all(isinstance(x, kind) for x in known.values()), "kind")
        require(len(set(known.values())) == len(known), "duplicate")
        return tuple(known[i] if i in known else kind() for i in range(len(items)))

    result = Rows(extend(d.hp, people, Player), extend(d.owner, shots, Bullet))
    assert result.distinct() and result.fits(d)
    return result


def reload_branch(scene, rows, old, shared):
    d = save(scene, rows)
    ps = inherited(rows.players, old.players)
    bs = inherited(rows.bullets, old.bullets)
    current = extend_rows(d, resolve(ps, shared.players), resolve(bs, shared.bullets))
    for saved, loaded, before, after in (
        (rows.players, current.players, old.players, shared.players),
        (rows.bullets, current.bullets, old.bullets, shared.bullets),
    ):
        for old_item, new_item in zip(saved, loaded, strict=True):
            if old_item in before:
                assert new_item == after[before.index(old_item)]
            else:
                assert new_item not in after
    loaded = restore(d, current)
    assert save(loaded, current) == d
    return loaded


def combine(base, left, right):
    def conflicts(old, a, b):
        missing = old.keys() & (a.keys() ^ b.keys())
        changed = {x for x in a.keys() & b.keys() if a[x] != b[x]}
        return missing | changed

    players = conflicts(base[0], left[0], right[0])
    bullets = conflicts(base[1], left[1], right[1])
    if players or bullets:
        return players, bullets, None
    return players, bullets, (left[0] | right[0], left[1] | right[1])


def orders():
    p, q, u, v = (Player() for _ in range(4))
    x, y, z = (Bullet() for _ in range(3))
    base = {p: 5, q: 5}, {x: p}
    left = {p: 5, q: 5, u: 5}, {x: p, y: p}
    right = {q: 5, p: 5, v: 5}, {z: p, x: p}
    checked = 0
    for order in permutations((p, q)):
        old = Rows(order, (x,))
        d = save(base, old)
        shared = fresh_rows(d)
        common = restore(d, shared)
        owner = shared.players[order.index(p)]
        for lp, lb, rp, rb in product(permutations(left[0]), permutations(left[1]),
                                      permutations(right[0]), permutations(right[1])):
            a = reload_branch(left, Rows(lp, lb), old, shared)
            b = reload_branch(right, Rows(rp, rb), old, shared)
            assert a[0].keys() & b[0].keys() == common[0].keys()
            assert a[1].keys() & b[1].keys() == common[1].keys()
            ps, bs, merged = combine(common, a, b)
            assert not ps and not bs and merged is not None
            hp, shots = merged
            assert len(hp) == 4 and len(shots) == 3
            assert set(hp.values()) == {5} and set(shots.values()) == {owner}
            checked += 1
    assert checked == 288
    print(f"branch rows: {checked} permutations, four players and three shots")


def variants(d, shared):
    # 左右の保存時には、同じ分岐元を別の実行で復元している。
    old = fresh_rows(d)
    players = (*old.players, Player())
    bullets = (*old.bullets, Bullet())
    for hp in partial_maps(players, (0, 1)):
        for owner in partial_maps(bullets, tuple(hp)):
            rows = Rows(tuple(hp), tuple(owner))
            yield reload_branch((hp, owner), rows, old, shared)


def combinations():
    d = Snapshot((1, 1), (0,))
    shared = fresh_rows(d)
    base = restore(d, shared)
    checked = accepted = 0
    for left, right in product(variants(d, shared), variants(d, shared)):
        ps, bs, merged = combine(base, left, right)
        assert (ps, bs, merged) == combine(base, right, left)
        # 両方に現れ得るのは分岐元の個体だけ。一つずつ不在と値の違いを判定する。
        expected = tuple({x for x in old if a.get(x) != b.get(x)}
                         for old, a, b in zip(base, left, right, strict=True))
        assert (ps, bs) == expected
        assert (merged is None) == any(expected)
        if merged is not None:
            for result, a, b in zip(merged, left, right, strict=True):
                assert result.keys() == a.keys() | b.keys()
                for side in (a, b):
                    assert {k: result[k] for k in side} == side
            hp, owner = merged
            assert valid(set(hp), hp, set(owner), owner)
            accepted += 1
        checked += 1
    assert (checked, accepted) == (68121, 1989)
    print(f"combine: {checked} pairs, {accepted} merged, {checked - accepted} conflicts")


def boundaries():
    one = Snapshot((5,), ())
    shared = fresh_rows(one)
    p, = shared.players
    must_reject("base row", resolve, {0: 1}, shared.players)
    must_reject("branch row", extend_rows, one, {-1: p}, {})
    must_reject("kind", extend_rows, one, {0: Bullet()}, {})
    must_reject("duplicate", extend_rows, Snapshot((5, 5), ()), {0: p, 1: p}, {})
    must_reject("duplicate", extend_rows, Snapshot((5,), (0, 0)), {}, dict.fromkeys((0, 1), Bullet()))

    # 同じ二つの Snapshot でも、一人の分岐と、別々の二人の参加を区別する必要がある。
    base = restore(one, shared)
    linked = [restore(one, extend_rows(one, {0: p}, {})) for _ in range(2)]
    independent = [restore(one, extend_rows(one, {}, {})) for _ in range(2)]
    assert combine(base, *linked)[2] == base
    assert len(combine(({}, {}), *independent)[2][0]) == 2

    # 同じ人の対応を左右とも落とすと、退出と新規参加に見えて衝突すら起こらない。
    ps, bs, wrong = combine(base, *independent)
    assert not ps and not bs and p not in wrong[0] and len(wrong[0]) == 2
    # 内容が等しい別の分岐元を使っても、範囲と単射性の検査を通る。
    other = fresh_rows(one)
    row = extend_rows(one, resolve({0: 0}, other.players), {})
    assert row.fits(one) and row.distinct() and p not in row.players
    assert combine(base, linked[0], restore(one, row)) == ({p}, set(), None)
    print("boundaries: invalid links rejected, missing or incorrect origin can pass shape checks")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Run without -O so that assertions are checked.")
    orders()
    combinations()
    boundaries()
