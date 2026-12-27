"""列の区間、重複した呼び出しの削除、空の添字を含む有限例を照合する。"""

from collections import Counter
from itertools import product

from check_control import lex
from check_fixed_points import closure, edit, reachable, subsets
from check_modules import check_module
from check_notation import BLOCK
from check_overloads import reject, select
from check_review import document
from check_static import at, check_read


def index_types():
    header, = (b for b in BLOCK.findall(document("README")) if b.startswith("fn tokenAt("))
    impl = "impl fn tokenAt(ts: Seq[Token], k: indices(ts)): Token { ts[k] }"
    public = check_module(header, impl)
    key = select(public, "tokenAt", ("Seq[Token]", "ℤ"))
    assert public[key].inputs == ("Seq[Token]", "indices(@0)")
    assert select(public, "tokenAt", ("Seq[Token]", "indices(ts)")) == key
    plain = impl.replace("indices(ts)", "ℤ")
    reject("signature mismatch tokenAt", check_module, header, plain)
    reject("duplicate tokenAt", check_module, header + header.replace("indices(tokens)", "ℤ"))
    reject("invalid index source tokens", check_module, header.replace("Seq[Token]", "ℕ"))
    reject("invalid index source ts", check_module, header, impl.replace("ts: Seq", "other: Seq"))
    two = header.replace("i: indices", "other: Seq[Token], i: indices")
    both = impl.replace("k: indices", "ys: Seq[Token], k: indices")
    check_module(two, both)
    reject("signature mismatch tokenAt", check_module, two, both.replace("indices(ts)", "indices(ys)"))

    # 既に確認した所属を、同じ束縛または等式が成立した枝だけで再利用する。
    known = at("xs", "i")
    assert check_read(known, known, []) == "proved"
    assert check_read(at("ys", "j"), known, [("xs", "ys"), ("i", "j")]) == "proved"
    assert check_read(at("xs2", "i"), known, []) == "unproved"
    assert check_read(at("xs", "j"), known, []) == "unproved"

    for n, m in product(range(9), repeat=2):
        old, new = set(range(n)), set(range(m))
        assert (old <= new) == (n <= m)
        for i in range(-1, n + 2):
            assert (i in old) == (0 <= i < n)
            if i in old:
                assert (i + 1 in old) == (i < n - 1)
    xs, i = [10, 20], 1
    assert xs[i] == 20 and ([30] + xs)[i] == 10 and i not in range(len(xs[1:]))
    print("indices: declarations, renamed and mismatched sources, 81 length pairs OK")


def token_sequences():
    # 末尾への追加前に保持した列と、同じ領域に対する区間を比較する。
    cases = ranges = reads = 0
    for size in range(6):
        for words in product(("x", "1", "+"), repeat=size):
            tokens = lex(" ".join(words))
            assert len(tokens) == size + 1 and tokens[-1][0] == "EOF"
            storage, snapshots = [], []
            xs = ()
            for token in tokens:
                snapshots.append((len(storage), xs))
                storage.append(token)
                xs = xs + (token,)
            assert snapshots[0][1] == () and storage
            snapshots.append((len(storage), xs))
            for hi, saved in snapshots:
                for lo in range(hi + 1):
                    part = saved[lo:]
                    assert len(part) == hi - lo
                    assert saved == saved[:lo] + part
                    assert all(t == storage[lo + i] for i, t in enumerate(part))
                    if part:
                        assert part[0] == storage[lo] and part[-1] == storage[hi - 1]
                        assert part[1:] == tuple(storage[lo + 1:hi])
                        assert part[:-1] == tuple(storage[lo:hi - 1])
                    ranges += 1

            # 未読の列を返す仕様と、元の列を残して開始位置だけを進める手順。
            rest, pos = xs, 0
            for _ in range(len(xs) + 1):
                assert rest[0] == storage[pos] and rest[-1] == storage[-1]
                if rest[0][0] != "EOF":
                    rest = rest[1:]
                pos = min(pos + 1, len(storage) - 1)
                reads += 1
            assert rest == (tokens[-1],)
            cases += 1
    assert (cases, ranges, reads) == (364, 9021, 2369)
    print(f"tokens: {cases} inputs, {ranges} intervals, {reads} reads including repeated EOF")


def branching():
    # 長さを分けても、異なる末尾まで同じ領域を更新すると先に作った列が変わる。
    xs = (1, 2)
    for x, z in product(range(3), repeat=2):
        ys, zs = xs + (x,), xs + (z,)
        storage = list(ys)
        storage[len(xs)] = z
        assert tuple(storage[:len(xs)]) == xs and tuple(storage) == zs
        assert (tuple(storage) == ys) == (x == z)


def delete_call():
    assert "targets[f][i] | i ∈ indices(targets[f])" in document("09-fixed-points")
    nodes, roots = ("main", "A", "B"), frozenset({"main"})
    universe = frozenset(nodes)
    rows = [row for n in range(3) for row in product(nodes, repeat=n)]
    cases = kept = wrong = 0
    for targets in product(rows, repeat=len(nodes)):
        calls = {f: frozenset(row) for f, row in zip(nodes, targets)}
        old = reachable(universe, calls, roots)
        for f, row in zip(nodes, targets):
            counts = Counter(row)
            for i, target in enumerate(row):
                # 削除後の列から作り直す場合と、最後の出現でのみ辺を消す場合。
                after = {**calls, f: frozenset(row[:i] + row[i + 1:])}
                expected = reachable(universe, after, roots)
                removed = {**calls, f: calls[f] - {target}}
                if counts[target] > 1:
                    assert after == calls and expected == old
                    kept += 1
                    wrong += closure(removed, roots) != expected
                else:
                    assert after == removed
                    assert edit(calls, roots, old, removed, roots)[0] == expected
                cases += 1
    assert (cases, kept, wrong) == (10647, 3042, 884)
    print(f"calls: {cases} deletions, {kept} edges retained, {wrong} reachability errors if dropped")


def intersections():
    assert "{ p ∈ allowed | ∀x ∈ group. p ∈ permissions[x] }" in document("notation")
    choices = tuple(subsets("abc"))
    groups = tuple(subsets("xy"))
    cases = empty = wrong = 0
    for allowed, a, b in product(choices, repeat=3):
        permissions = {"x": a, "y": b}
        for group in groups:
            expected = {p for p in allowed if all(p in permissions[x] for x in group)}
            result = allowed
            for x in group:
                result = result & permissions[x]
            assert result == expected
            if group:
                common = frozenset.intersection(*(permissions[x] for x in group))
                assert allowed & common == expected
            else:
                assert expected == allowed
                empty += 1
                wrong += expected != set()
            cases += 1
    assert (cases, empty, wrong) == (2048, 512, 448)
    print(f"intersection: {cases} cases, {empty} empty groups, {wrong} mismatches if empty set")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Run without -O so that assertions are checked.")
    index_types()
    token_sequences()
    branching()
    delete_call()
    intersections()
