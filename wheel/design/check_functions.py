"""wheel 草案 02 の関数と契約を有限の値で照合する。標準ライブラリのみ。"""

from collections import Counter
from dataclasses import dataclass
from itertools import product

from check_examples import valid


class Player:
    """実験中は個体を参照し続け、異なる生成を区別する。"""

    __slots__ = ()


class ContractViolation(Exception):
    pass


def require(condition, expression):
    if not condition:
        raise ContractViolation(expression)


def must_reject(expression, call, *args):
    try:
        call(*args)
    except ContractViolation as exc:
        assert str(exc) == expression
    else:
        raise AssertionError(expression)


# World の players は hp の定義域と一致するため、モデルでは hp だけを保持する。
def hit(w, p):
    require(p in w and w[p] > 0, "p ∈ w.alive")
    r = w.copy()
    r[p] -= 1
    return r


def try_hit(w, p):
    if p not in w:
        return "UnknownTarget", p
    if w[p] == 0:
        return "AlreadyDown", p
    return "Applied", hit(w, p)


def hit_up_to_twice(w, p):
    r = hit(w, p)
    return hit(r, p) if r[p] > 0 else r


def partial_maps(keys, values):
    for xs in product((None, *values), repeat=len(keys)):
        yield {k: x for k, x in zip(keys, xs) if x is not None}


def check_attack():
    p, q, r = Player(), Player(), Player()
    outcomes = Counter()
    for w in partial_maps((p, q, r), range(4)):
        before = w.copy()
        status, first = try_hit(w, p)
        if p not in before or before[p] == 0:
            assert status == ("UnknownTarget" if p not in before else "AlreadyDown")
            assert first is p
            must_reject("p ∈ w.alive", hit, w, p)
            outcomes[status] += 1
        else:
            assert status == "Applied"
            assert first == {k: v - int(k == p) for k, v in before.items()}
            try:
                second = hit(first, p)
            except ContractViolation as exc:
                assert str(exc) == "p ∈ w.alive"
                assert before[p] == 1
                outcomes["second rejected"] += 1
            else:
                assert before[p] >= 2 and second[p] == before[p] - 2
                outcomes["twice"] += 1
            limited = hit_up_to_twice(w, p)
            assert limited == {k: max(0, v - 2) if k == p else v
                               for k, v in before.items()}
        assert w == before
    assert outcomes == {"UnknownTarget": 25, "AlreadyDown": 25,
                        "second rejected": 25, "twice": 50}
    print("attack:", sum(outcomes.values()), "inputs", dict(outcomes))


def scenes():
    # 1 人が退出しても、残る 2 人の間で所有者を取り違える例を含める。
    players = Player(), Player(), Player()
    for hp in partial_maps(players, (0, 1)):
        for owner in partial_maps(("x", "y"), players):
            if valid(set(hp), hp, set(owner), owner):
                yield hp, owner


def leave(scene, p):
    hp, owner = scene
    remaining = {q: n for q, n in hp.items() if q != p}
    return remaining, {b: q for b, q in owner.items() if q in remaining}


def keeps_players_hp_and_bullets(scene, p, result):
    hp, owner = scene
    new_hp, new_owner = result
    return (set(new_hp) == set(hp).difference({p})
            and all(new_hp[q] == hp[q] for q in new_hp)
            and set(new_owner) == {b for b in owner if owner[b] != p})


def check_leave():
    candidates = list(scenes())
    calls = wrong_empty = wrong_owner = 0
    for scene in candidates:
        hp, original = scene
        for p in hp:
            weak = [r for r in candidates if keeps_players_hp_and_bullets(scene, p, r)]
            matches = [r for r in weak if all(r[1][b] == original[b] for b in r[1])]
            # 写像の等値は定義域の一致を含む。出力側の集合を先に仮定しない。
            kept_hp = {q: hp[q] for q in hp if q != p}
            kept_owner = {b: q for b, q in original.items() if q != p}
            short = [r for r in candidates if r[0] == kept_hp and r[1] == kept_owner]
            assert matches == short == [leave(scene, p)]
            wrong_owner += len(weak) - len(matches)
            if ({}, {}) not in matches:
                wrong_empty += 1
            calls += 1
    assert (len(candidates), calls, wrong_empty, wrong_owner) == (261, 624, 600, 480)
    print("leave: four and two clauses agree,", calls, "calls x", len(candidates), "valid results,",
          wrong_empty, "wrong empty results,", wrong_owner, "wrong owners excluded")


@dataclass(frozen=True)
class Joined:
    player: Player
    hp: int


def issue(h):
    require(h > 0, "h > 0")
    return Joined(Player(), h)


def apply_event(w, event):
    require(event.player not in w, "e.player ∉ w.players")
    result = w.copy()
    result[event.player] = event.hp
    return result


def replay(events):
    w = {}
    for e in events:
        w = apply_event(w, e)
    return w


def check_events():
    must_reject("h > 0", issue, 0)
    cases = 0
    for values in product((1, 2, 3), repeat=3):
        events = [issue(n) for n in values]
        expected = {e.player: hp for e, hp in zip(events, values)}
        assert len(expected) == len(events)
        assert replay(events) == replay(events) == expected

        fork = replay(events[:-1])
        last = events[-1]
        branch = apply_event(fork, last)
        assert branch == expected and last.player not in fork
        must_reject("e.player ∉ w.players", apply_event, branch, last)
        other = issue(last.hp)
        independent = apply_event(fork, other)
        assert independent != branch
        assert set(branch).intersection(independent) == set(fork)

        # 退出によって所属の検査は再び通るが、新規生成の証拠にはならない。
        retired = branch.copy()
        del retired[last.player]
        assert apply_event(retired, last) == branch
        assert issue(last.hp).player != last.player
        cases += 1
    print("events:", cases, "histories, replay, independent issuance, duplicates OK")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Run without -O so that assertions are checked.")
    check_attack()
    check_leave()
    check_events()
