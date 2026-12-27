"""草案 04 の四つの表現を、各個体の出現回数から求めた結果と照合する。"""

from collections import Counter
from dataclasses import dataclass
from itertools import product
from typing import Callable


@dataclass(frozen=True)
class Stage:
    x: dict
    right: dict


class Player:
    def update(self, state, dx):
        x = state.x.copy()
        x[self] += dx
        return Stage(x, state.right)

    def draw(self, state):
        return "Dot", state.x[self]


class Enemy:
    def update(self, state, dx):
        right = state.right.copy()
        right[self] = not right[self]
        return Stage(state.x, right)

    def draw(self, state):
        return "Arrow", state.right[self]


P, Q = Player(), Player()
E, F = Enemy(), Enemy()
ALL = (P, Q, E, F)


def stages():
    for a, b, c, d in product((0, 1), repeat=4):
        yield Stage({P: a, Q: b}, {E: bool(c), F: bool(d)})


def oracle(start, order, dx):
    """状態遷移を呼ばず、各位置までの回数から閉じた式で求める。"""
    count = Counter()
    pictures = []
    for key in order:
        count[key] += 1
        if key in start.x:
            pictures.append(("Dot", start.x[key] + count[key] * dx))
        else:
            pictures.append(("Arrow", start.right[key] != bool(count[key] % 2)))
    x = {p: n + count[p] * dx for p, n in start.x.items()}
    right = {e: b != bool(count[e] % 2) for e, b in start.right.items()}
    return Stage(x, right), pictures


# A  タグ付きのキー
def tagged(key):
    return ("P", key) if isinstance(key, Player) else ("E", key)


def step_tagged(s, item, dx):
    tag, key = item
    if tag == "P":
        t = Player.update(key, s, dx)
        return t, Player.draw(key, t)
    if tag == "E":
        t = Enemy.update(key, s, dx)
        return t, Enemy.draw(key, t)
    raise AssertionError(tag)


# B  個体だけを捕捉する二つの関数
@dataclass(frozen=True, eq=False)
class Actor:
    update: Callable
    draw: Callable


def bind(key):
    return Actor(lambda s, dx: key.update(s, dx), lambda s: key.draw(s))


def step_bound(s, actor, dx):
    t = actor.update(s, dx)
    return t, actor.draw(t)


# C  型を隠す表現の実行部分を模擬する。関数は個体を引数で受け取る。
@dataclass(frozen=True, eq=False)
class Packed:
    key: object
    update: Callable
    draw: Callable


def pack(key):
    return Packed(key, type(key).update, type(key).draw)


def step_packed(s, item, dx):
    t = item.update(item.key, s, dx)
    return t, item.draw(item.key, t)


# D  利用側が要求する名前の操作を探す。型や契約の検査は含まない。
def as_actor(key):
    for name in ("update", "draw"):
        if not callable(getattr(key, name, None)):
            raise TypeError(name)
    return key


def step_structural(s, key, dx):
    t = key.update(s, dx)
    return t, key.draw(t)


CASES = ((tagged, step_tagged), (bind, step_bound),
         (pack, step_packed), (as_actor, step_structural))


def frame(initial, schedule, dx, step):
    s = initial
    pictures = []
    for item in schedule:
        s, picture = step(s, item, dx)
        pictures.append(picture)
    return s, pictures


def check_frames():
    cases = 0
    for start in stages():
        before = Stage(start.x.copy(), start.right.copy())
        for length in range(5):
            for order in product(ALL, repeat=length):
                schedules = [(tuple(map(encode, order)), step) for encode, step in CASES]
                for dx in (-1, 0, 1):
                    expected = oracle(before, order, dx)
                    for schedule, step in schedules:
                        assert frame(start, schedule, dx, step) == expected, (step, order, dx)
                        assert start == before
                    cases += 1
    assert cases == 16368
    print("frames:", cases, "inputs,", cases * len(CASES), "comparisons")


def check_repeated():
    start = Stage({P: 0}, {E: False})
    p, e = bind(P), bind(E)
    order = [p, e, p]
    end, pictures = frame(start, order, 1, step_bound)
    assert end == Stage({P: 2}, {E: True})
    assert pictures == [("Dot", 1), ("Arrow", True), ("Dot", 2)]
    assert frame(start, [bind(P), bind(E), bind(P)], 1, step_bound) == (end, pictures)
    assert [a.draw(end) for a in order] != pictures
    assert [a.draw(a.update(start, 1)) for a in order] != pictures
    assert frame(start, [p, e], 1, step_bound) != (end, pictures)
    assert p.draw(start) == ("Dot", 0) and p.draw(end) == ("Dot", 2)

    class MissingDraw:
        def update(self, state, dx):
            return state

    try:
        as_actor(MissingDraw())
    except TypeError as exc:
        assert str(exc) == "draw"
    else:
        raise AssertionError("missing operation")
    print("repeated:", pictures, "negative examples OK")


def check_exit():
    # e の出番で p の退出が決まる。以後の出番を残すかどうかを明示する。
    start = Stage({P: 0}, {E: False})
    order = (P, E, P)

    def remove_p(s):
        return Stage({k: v for k, v in s.x.items() if k is not P}, s.right)

    def turn(s, key, dx):
        if isinstance(key, Player) and key not in s.x:
            return s, []
        t, d = step_structural(s, key, dx)
        return (remove_p(t) if key is E else t), [d]

    immediate, parts = frame(start, order, 1, turn)
    draws = [cmd for part in parts for cmd in part]
    before_exit, delayed_draws = frame(start, order, 1, step_structural)
    delayed = remove_p(before_exit)
    assert immediate == delayed == Stage({}, {E: True})
    assert draws == [("Dot", 1), ("Arrow", True)]
    assert delayed_draws == [("Dot", 1), ("Arrow", True), ("Dot", 2)]
    assert start == Stage({P: 0}, {E: False})
    print("exit: same final state, different pictures OK")


def swap_field(values, a, b):
    out = values.copy()
    out[a], out[b] = values[b], values[a]
    return out


def swap_players(s, a, b):
    return Stage(swap_field(s.x, a, b), s.right)


def swap_enemies(s, a, b):
    return Stage(s.x, swap_field(s.right, a, b))


def by_tags(s, first, second):
    if first[0] != second[0]:
        return "DifferentKinds"
    swap = swap_players if first[0] == "P" else swap_enemies
    return swap(s, first[1], second[1])


@dataclass(frozen=True)
class Team:
    members: tuple
    swap: Callable


@dataclass(frozen=True, eq=False)
class Exchange:
    positions: frozenset
    swap_at: Callable


def exchange(team):
    positions = frozenset(range(len(team.members)))

    def swap_at(s, i, j):
        if i not in positions or j not in positions:
            raise ValueError((i, j))  # Python の添字参照が投げる IndexError と区別する。
        return team.swap(s, team.members[i], team.members[j])

    return Exchange(positions, swap_at)


def check_pairs():
    same = mixed = 0
    for s in stages():
        teams = {Player: Team(tuple(s.x), swap_players), Enemy: Team(tuple(s.right), swap_enemies)}
        for a, b in product(ALL, repeat=2):
            result = by_tags(s, tagged(a), tagged(b))
            if type(a) is not type(b):
                assert result == "DifferentKinds"
                mixed += 1
                continue
            team = teams[type(a)]
            i, j = team.members.index(a), team.members.index(b)
            swap_at = exchange(team).swap_at
            assert result == swap_at(s, i, j)
            assert swap_at(result, i, j) == s
            for key in ALL:
                source = b if key is a else a if key is b else key
                assert key.draw(result) == source.draw(s)
            same += 1
    assert (same, mixed) == (128, 128)
    print("pairs:", same, "same kind,", mixed, "different kinds")


def check_positions():
    valid = outside = 0
    for s in stages():
        for keys, swap in ((s.x, swap_players), (s.right, swap_enemies)):
            for n in range(4):
                for xs in product(keys, repeat=n):
                    view = exchange(Team(xs, swap))
                    assert view.positions == set(range(n))
                    for i, j in product(range(-1, n + 1), repeat=2):
                        if 0 <= i < n and 0 <= j < n:
                            result = view.swap_at(s, i, j)
                            assert result == by_tags(s, tagged(xs[i]), tagged(xs[j]))
                            if xs[i] is xs[j]:
                                assert result == s
                            valid += 1
                            continue
                        try:
                            view.swap_at(s, i, j)
                        except ValueError:
                            outside += 1
                        else:
                            raise AssertionError((xs, i, j))
    # 同じ添字の組でも、捕捉した列によって交換の相手は変わる。
    s = Stage({P: 0, Q: 1}, {})
    a = exchange(Team((P, P, Q), swap_players))
    b = exchange(Team((P, Q, P), swap_players))
    assert a.positions == b.positions
    assert a.swap_at(s, 0, 1) == s != b.swap_at(s, 0, 1)
    assert (valid, outside) == (2880, 6272)
    print("positions:", valid, "in range,", outside, "out of range")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Run without -O so that assertions are checked.")
    check_frames()
    check_repeated()
    check_exit()
    check_pairs()
    check_positions()
