"""第2章。保存時の行を共有した復元と、新しい個体への復元を照合する。"""
from dataclasses import dataclass
from itertools import permutations, product
import re

from check_effects import parse
from check_examples import valid
from check_functions import Player, leave, must_reject, require
from check_review import document


class Bullet:
    __slots__ = ()


@dataclass(frozen=True)
class Snapshot:
    hp: tuple
    owner: tuple

    def __post_init__(self):
        require(all(type(n) is int and n >= 0 for n in self.hp), "hp")
        require(all(type(i) is int and 0 <= i < len(self.hp) for i in self.owner), "owner")


@dataclass(frozen=True)
class Rows:
    players: tuple
    bullets: tuple

    def __post_init__(self):
        require(all(isinstance(p, Player) for p in self.players), "playerAt")
        require(all(isinstance(b, Bullet) for b in self.bullets), "bulletAt")

    def distinct(self):
        return (len(set(self.players)) == len(self.players)
                and len(set(self.bullets)) == len(self.bullets))

    def fits(self, d):
        return len(self.players) == len(d.hp) and len(self.bullets) == len(d.owner)

    def created(self, issued):
        return all(x in issued for x in self.players + self.bullets)


def fresh_rows(d):
    players = tuple(Player() for _ in d.hp)
    bullets = tuple(Bullet() for _ in d.owner)
    issued = set(players + bullets)
    rows = Rows(players, bullets)
    assert rows.distinct() and rows.fits(d) and rows.created(issued)
    return rows


def save(scene, rows):
    hp, owner = scene
    require(rows.distinct(), "distinct")
    require(set(rows.players) == set(hp) and set(rows.bullets) == set(owner), "coverage")
    index = {p: i for i, p in enumerate(rows.players)}
    return Snapshot(tuple(hp[p] for p in rows.players),
                    tuple(index[owner[b]] for b in rows.bullets))


def restore(d, rows):
    require(rows.distinct(), "distinct")
    require(rows.fits(d), "length")
    hp = dict(zip(rows.players, d.hp, strict=True))
    owner = {b: rows.players[i] for b, i in zip(rows.bullets, d.owner, strict=True)}
    assert valid(set(rows.players), hp, set(rows.bullets), owner)
    return hp, owner


def declarations():
    chapter = document("02-functions")
    assert "owner: Seq[indices(hp)]" in chapter
    for name in ("save", "freshRows", "restore"):
        line, = re.findall(rf"^fn {name}\(.*$", chapter, re.M)
        api, _, _ = parse(line, {}, {"Player", "Bullet"})
        effects = {(None, "Player"), (None, "Bullet")} if name == "freshRows" else set()
        assert api.allowed == effects
        assert line + ("\n    failed ⇔ false" if effects else "\n    pre r.distinct") in chapter
    assert "post ∀p ∈ result.players. created(p)" in chapter
    assert "post ∀b ∈ result.bullets. created(b)" in chapter


def round_trips():
    snapshots = orders = departures = 0
    for n, m in product(range(4), repeat=2):
        for hp in product((0, 1), repeat=n):
            for owner in product(range(n), repeat=m):
                d = Snapshot(hp, owner)
                r, t = fresh_rows(d), fresh_rows(d)
                s, other = restore(d, r), restore(d, t)
                assert set(r.players).isdisjoint(t.players)
                assert set(r.bullets).isdisjoint(t.bullets)
                assert (s == other) == (n == m == 0)
                assert restore(d, r) == s and save(other, t) == d

                # 片方の世界のすべての参照を同じ対応で移すと、もう片方の世界になる。
                people = dict(zip(r.players, t.players, strict=True))
                shots = dict(zip(r.bullets, t.bullets, strict=True))
                assert {people[p]: v for p, v in s[0].items()} == other[0]
                assert {shots[b]: people[p] for b, p in s[1].items()} == other[1]
                snapshots += 1

                # 入力の行番号から別順の記録を直接求め、個体から保存した結果と比べる。
                for ps, bs in product(permutations(range(n)), permutations(range(m))):
                    order = Rows(tuple(r.players[i] for i in ps), tuple(r.bullets[j] for j in bs))
                    encoded = save(s, order)
                    assert encoded.hp == tuple(hp[i] for i in ps)
                    assert encoded.owner == tuple(ps.index(owner[j]) for j in bs)
                    assert restore(encoded, order) == s
                    orders += 1

                # 発射者を除いたとき、その人の弾だけが消える。残った人の行を詰め直す。
                for i, p in enumerate(t.players):
                    remaining = leave(other, p)
                    kept = Rows(t.players[:i] + t.players[i + 1:],
                                tuple(b for j, b in enumerate(t.bullets) if owner[j] != i))
                    after = save(remaining, kept)
                    assert after.hp == hp[:i] + hp[i + 1:]
                    assert after.owner == tuple(k - (k > i) for k in owner if k != i)
                    assert restore(d, t) == other
                    departures += 1
    assert (snapshots, orders, departures) == (389, 9325, 1088)
    print(f"resume: {snapshots} snapshots, {orders} save orders, {departures} departures")


def boundaries():
    d = Snapshot((5, 5), (0, 0, 1))
    previous = fresh_rows(d)
    r = fresh_rows(d)
    p, q = r.players
    x, y, z = r.bullets
    original = restore(d, r)
    assert original == ({p: 5, q: 5}, {x: p, y: p, z: q})

    # 新しく作った個体だけでも、同じ個体が二行に現れてはいけない。
    issued = set(r.players + r.bullets)
    for repeated in (Rows((p, p), r.bullets), Rows(r.players, (x, x, z))):
        assert repeated.created(issued) and repeated.fits(d)
        must_reject("distinct", restore, d, repeated)
    assert previous.distinct() and previous.fits(d) and not previous.created(issued)
    assert previous.players[0] not in original[0]
    must_reject("coverage", save, original, previous)
    must_reject("length", restore, d, Rows((p,), r.bullets))
    must_reject("playerAt", Rows, (x, q), r.bullets)
    must_reject("bulletAt", Rows, r.players, (x, y, p))
    must_reject("hp", Snapshot, (-1,), ())
    for hp, owner in (((), (0,)), ((1,), (-1,)), ((5, 5), (2,))):
        must_reject("owner", Snapshot, hp, owner)

    # 同じファイルを再現できても、元の対応を持っているとは限らない。
    swapped = Rows((q, p), r.bullets)
    changed = restore(d, swapped)
    assert changed[0] == original[0] and changed[1] == {x: q, y: q, z: p}
    assert save(changed, swapped) == d and changed != original
    print("identity: duplicate and stale bindings, invalid inputs, valid but swapped rows")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Run without -O so that assertions are checked.")
    declarations()
    round_trips()
    boundaries()
