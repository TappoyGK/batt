"""第16章。外部から受け取った二つの整数列を、第2章の保存記録として使える条件。"""
from collections import Counter
from itertools import product

from check_early_return import bind
from check_functions import must_reject
from check_modules import check_module
from check_notation import BLOCK
from check_overloads import reject, select
from check_resume import Snapshot, fresh_rows, restore, save
from check_review import document
from check_transactions import Violation, fail, normal


def declarations():
    blocks = BLOCK.findall(document("16-effects"))
    header, = (b for b in blocks if b.startswith("fn snapshot("))
    impl, = (b for b in blocks if b.startswith("impl fn snapshot("))
    public = check_module(header, impl)
    inputs = ("Seq[ℤ]", "Seq[ℤ]")
    sig = public[select(public, "snapshot", inputs)]
    assert sig.inputs == inputs and sig.result == "Snapshot or none"
    condition = "points ∈ Seq[ℕ] ∧ shooters ∈ Seq[indices(points)]"
    assert header.splitlines()[1:] == [
        "    defined ⇔ " + condition, "    failed ⇔ false",
        "    post result.hp = points", "    post result.owner = shooters",
    ]
    assert impl.splitlines()[1:] == [
        "    if " + condition + " then", "        Snapshot { hp ≔ points, owner ≔ shooters }",
        "    else none", "}",
    ]
    # 受け取る前から HP の非負性を要求する実装では不正な入力を扱えない。
    reject("signature mismatch snapshot", check_module, header, impl.replace("Seq[ℤ]", "Seq[ℕ]", 1))
    reject("signature mismatch snapshot", check_module, header, impl.replace(" or none", ""))


def snapshot(points, shooters):
    if all(n >= 0 for n in points) and all(i in range(len(points)) for i in shooters):
        return normal(Snapshot(points, shooters))
    return normal()


def check_exit(points, shooters, end):
    # 列ごとの最小値と最大値から、公開契約が許す出口を独立に求める。
    defined = (min(points, default=0) >= 0 and min(shooters, default=0) >= 0
               and max(shooters, default=-1) < len(points))
    end.check(defined=defined, failed_iff=lambda _: False)
    if end.values:
        result, = end.values
        if result.hp != points:
            raise Violation("hp")
        if result.owner != shooters:
            raise Violation("owner")


def sequences(domain):
    return [xs for n in range(4) for xs in product(domain, repeat=n)]


def inputs():
    counts = Counter()
    calls = 0

    def resume(d):
        nonlocal calls
        calls += 1
        rows = fresh_rows(d)
        scene = restore(d, rows)
        assert save(scene, rows) == d
        return normal(scene)

    for hp, owner in product(sequences((-1, 0, 1)), sequences(range(-1, 4))):
        end = snapshot(hp, owner)
        check_exit(hp, owner, end)
        before = calls
        restored = bind(end, "name", resume)
        if end.values:
            assert calls == before + 1 and restored.values
            counts["valid"] += 1
        else:
            assert calls == before and restored == normal()
            # 同じ入力で、先に狭い型の値を作ってしまうと所属違反になる。
            field = "hp" if -1 in hp else "owner"
            must_reject(field, Snapshot, hp, owner)
            counts[field] += 1
    assert counts == {"valid": 389, "hp": 3900, "owner": 1951}
    assert snapshot((), ()) == normal(Snapshot((), ()))
    print(f"snapshot: {sum(counts.values())} pairs, {calls} calls to freshRows, {dict(counts)}")


def boundaries():
    hp, owner = (5, 5), (1,)
    for points, shooters, end, reason in (
        (hp, owner, normal(), "defined"),
        (hp, (2,), normal(Snapshot(hp, (0,))), "defined"),
        (hp, (2,), fail(), "failed"),
        (hp, owner, normal(Snapshot((0, 5), owner)), "hp"),
        (hp, owner, normal(Snapshot(hp, (0,))), "owner"),
    ):
        try:
            check_exit(points, shooters, end)
        except Violation as exc:
            assert str(exc) == reason
        else:
            raise AssertionError(reason)

    # 同じファイルの再読を別の値で模擬する。二つの版を混ぜても型に合う場合がある。
    first, = snapshot(hp, owner).values
    second, = snapshot((5,), (0,)).values
    assert snapshot(second.hp, first.owner) == normal()
    mixed, = snapshot(first.hp, second.owner).values
    assert mixed != first and mixed != second
    print("snapshot: five contract violations, two ways to mix versions")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Run without -O so that assertions are checked.")
    declarations()
    inputs()
    boundaries()
