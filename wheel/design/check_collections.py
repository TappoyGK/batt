"""列の内包表記と区間、重複した呼び出しの削除、空の添字を含む例を照合する。"""

import argparse
from collections import Counter
from itertools import combinations_with_replacement, product
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from check_arithmetic import witness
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
        assert (old == new) == (n == m)
        for i in range(-1, n + 2):
            assert (i in old) == (0 <= i < n)
            if i in old:
                assert (i + 1 in old) == (i < n - 1)
    xs, i = [10, 20], 1
    assert xs[i] == 20 and ([30] + xs)[i] == 10 and i not in range(len(xs[1:]))
    print("indices: declarations, renamed and mismatched sources, 81 length pairs OK")


def filtered_positions():
    # 実際に選べる元の位置の組と、除いた個数の不等式が許す組を両方向に照合する。
    choices = pairs = 0
    for n in range(9):
        actual = set()
        for kept in subsets(range(n)):
            positions = sorted(kept)
            m = len(positions)
            assert m <= n and (m != n or positions == list(range(n)))
            actual.update((m, k, l, positions[k], positions[l])
                          for k, l in combinations_with_replacement(range(m), 2))
            choices += 1
        allowed = {(m, k, l, i, j) for m in range(n + 1)
                   for k, l in combinations_with_replacement(range(m), 2)
                   for i, j in product(range(n), repeat=2)
                   if 0 <= i - k <= j - l <= n - m and (k != l or i == j)}
        assert actual == allowed, actual ^ allowed
        pairs += len(actual)

    # 長さに上限を置かず、k < l かつ除いた個数が減らないのに i ≥ j になるか。
    # 各行は 定数 + a k + b l + c i + d j ≥ 0。i, j は二つの元の位置。
    before = (-1, -1, 1, 0, 0)
    skipped = (0, 1, -1, -1, 1)
    reversed_order = (0, 0, 0, 1, -1)
    assert witness([before, skipped, reversed_order]) is None
    assert witness([before, reversed_order]) is not None
    print(f"filtered positions: {choices} selections, {pairs} possible pairs, strict order OK")


def compare_positions(compiler):
    example, = (s for s in BLOCK.findall(document("13-proofs")) if s.startswith("fn nonzero("))
    kept = "[i | i ∈ indices(xs) ∧ xs[i] ≠ 0]"
    k, l = f"{kept}[k]", f"{kept}[l]"
    n = "(∑(i ∈ indices(xs)) 1)"
    m = f"(∑(i ∈ indices({kept})) 1)"
    valid = f"k ∈ indices({kept})"
    pair = [valid, f"l ∈ indices({kept})", "k < l"]

    def proof(premises, claim, inputs="xs: Seq[ℤ], k: ℕ, l: ℕ"):
        pre = "".join(f"    pre {p}\n" for p in premises)
        return f"proof t({inputs})\n{pre}    post {claim}\n{{ auto }}\n"

    rows = "xs: Seq[ℤ], ys: Seq[Bool]"
    same_length = f"{n} = (∑(j ∈ indices(ys)) 1)"
    same_indices = "indices(xs) = indices(ys)"
    first = "[xs[i] | i ∈ indices(xs) ∧ i = 0]"
    third = "[xs[i] | i ∈ indices(xs) ∧ i = 2]"
    cases = [
        ("length to indices", proof([same_length], same_indices, rows), True),
        ("indices to length", proof([same_indices], same_length, rows), True),
        ("unfiltered", proof(["k ∈ indices(xs)"], "[xs[i] + 1 | i ∈ indices(xs)][k] = xs[k] + 1"), True),
        ("count", proof([], f"{m} = (∑(i ∈ indices(xs) | xs[i] ≠ 0) 1)"), True),
        ("lower", proof([valid], f"k ≤ {k}"), True),
        ("upper", proof([valid], f"{k} − k ≤ {n} − {m}"), True),
        ("order", proof(pair, f"{k} < {l}"), True),
        ("gap", proof(pair, f"{l} − {k} ≥ l − k"), True),
        ("sorted", example, True),
        ("same index", proof([valid], f"k = {k}"), False),
        ("adjacent", proof([*pair, "l = k + 1"], f"{l} = {k} + 1"), False),
        # [7, 1, 7] の先頭と三番目は、値が一致しても元の位置は異なる。
        ("separate filters", proof(["2 ∈ indices(xs)", f"{first} = {third}",
                                    f"0 ∈ indices({first})"], f"{first}[0] ≠ {third}[0]"), False),
        ("duplicates", example.replace("result[k] ≤", "result[k] <"), False),
        ("negated", example.replace("[xs[i] |", "[−xs[i] |"), False),
    ]
    failed = 0
    with TemporaryDirectory() as folder:
        Path(folder, "m.spec.wh").write_text("")
        for name, source, required in cases:
            Path(folder, "m.wh").write_text(source)
            run = subprocess.run([compiler, "check", folder], capture_output=True, text=True, timeout=30)
            lines = run.stdout.splitlines()
            accepted = run.returncode == 0 and lines[:1] == ["accept"]
            if source.startswith("proof "):
                shown = accepted and len(lines) == 2 and lines[1].startswith("proof m.t ")
            else:
                shown = accepted and len(lines) == 1
            rejected = run.returncode == 1 and run.stdout.startswith(("reject unproven ", "reject contract "))
            checked = accepted and any(x.startswith("contract m.nonzero post ") for x in lines[1:])
            matches = shown if required else rejected or checked
            if not matches:
                print(name, "expected", "proved" if required else "not proved", "got", *lines, run.stderr.strip())
                failed += 1
    print(f"comprehensions: {len(cases) - failed}/{len(cases)} matched, {failed} differences")
    return bool(failed)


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
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--compiler", type=Path, help="列の内包表記の証明を処理系と照合する")
    args = parser.parse_args()
    index_types()
    filtered_positions()
    token_sequences()
    branching()
    delete_call()
    intersections()
    if args.compiler:
        raise SystemExit(compare_positions(args.compiler.resolve()))
