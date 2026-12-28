"""設計中の IR から得たループを手書き C と比較する。wheel0 の実行は含まない。"""
import argparse
import ctypes as c
from dataclasses import replace
from itertools import product
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from check_examples import impact
from check_lexical import ROOT
from ir import Layout, emit, fuse, group_by, lower, read


def sources():
    example = (ROOT / "README.md").read_text(encoding="utf-8")
    functions = (ROOT / "spec/06-operations.md").read_text(encoding="utf-8")
    world = example[example.index("entity Player\n"):].split("```", 1)[0]
    header, impl = world.split("fn max", 1)
    image = functions[functions.index("fn image["):].split("\n\n", 1)[0]
    return header, image + "\n\nfn max" + impl


def plans():
    header, source = sources()
    original = read(header, source)
    assert original is not None
    update = fuse(original)
    assert update is not None
    assert group_by(original) == update.group
    assert fuse(original, total_used_elsewhere=True) is None
    assert fuse(replace(original, initial="0")) is None

    def changed(before, after):
        assert before in source
        return read(header, source.replace(before, after))

    renamed = source.replace("image", "targetsOf").replace("max", "higher").replace("impact", "applyHits")
    assert fuse(read(header, renamed)) == update
    assert fuse(changed("target[b] = p", "p = target[b]")) == update
    assert group_by(changed("target[b] = p", "target[b] ≠ p")) is None
    assert changed("hits → ℕ", "hits → ℤ") is None
    assert changed("if a ≥ b", "if a < b") is None
    assert changed("≔ { m[k] | k ∈ dom(m) }", "≔ ∅") is None
    assert changed("≔ if a ≥ b", "    post result > 0\n≔ if a ≥ b") is None

    full = Layout(bits=64, aligned_rows=True, dense_slots=True, last_use=True,
                  exclusive=True, independent_inputs=True)
    for name in ("exclusive", "last_use", "independent_inputs"):
        assert lower(update, replace(full, **{name: False})).copy
    for name in ("dense_slots", "aligned_rows"):
        assert lower(update, replace(full, **{name: False})) is None
    assert lower(update, replace(full, bits=128)) is None
    guarded = fuse(changed("power[b]", "max(0, power[b] − 1)"))
    assert guarded.group.term.discount == 1
    large = fuse(changed("power[b]", "max(0, power[b] − 18446744073709551616)"))
    assert lower(large, full) is None
    return update, guarded, full


def compile_c(source, path):
    subprocess.run(["clang", "-std=c11", "-O3", "-fPIC", "-c", "-x", "c", "-", "-o", path],
                   input=source.encode(), check=True)
    return path.read_bytes()


def inputs(bits):
    top = (1 << bits) - 1
    # 複数の被弾者、空の入力、重複する値、幅に収まらない総和。
    for n in range(4):
        for targets in product(range(2), repeat=n):
            for power in product((0, 3, top), repeat=n):
                yield (10, top, 0), targets, power
    yield (), (), ()
    yield (top,), (0, 0), (top, 1)
    yield (10,), (0, 0), (3, 3)
    yield (6, 3), (1, 0), (6, 3)


def execute(obj, plan):
    library = obj.with_suffix(".so")
    subprocess.run(["clang", "-shared", obj, "-o", library], check=True)
    fn = c.CDLL(str(library)).apply
    word = {32: c.c_uint32, 64: c.c_uint64}[plan.bits]
    fn.argtypes = [c.c_size_t, c.POINTER(c.c_uint32), c.POINTER(word), c.POINTER(word)]
    if plan.copy:
        fn.argtypes += [c.c_size_t, c.POINTER(word)]
    fn.restype = None
    discount = plan.update.group.term.discount
    count = 0
    for hp, targets, power in inputs(plan.bits):
        powers = {i: max(0, d - discount) for i, d in enumerate(power)}
        expected = impact(dict(enumerate(hp)), set(powers), dict(enumerate(targets)), powers)
        n = len(power)
        keys = (c.c_uint32 * n)(*targets)
        before = (word * len(hp))(*hp)
        data = (word * n)(*power)
        if plan.copy:
            out = (word * len(hp))()
            # 旧版を別名からも読む。早過ぎる上書きなら後の弾の威力まで変わる。
            if hp == power:
                data = before
            fn(n, keys, data, out, len(hp), before)
            assert tuple(before) == hp
        else:
            out = before
            fn(n, keys, data, out)
        assert dict(enumerate(out)) == expected, (hp, targets, power)
        count += 1
    return count


def check(strict):
    update, guarded, full = plans()
    hand = (ROOT / "fixtures/impact.c").read_text(encoding="utf-8")
    matches = cases = 0
    with TemporaryDirectory() as directory:
        root = Path(directory)
        for bits, keep in product((32, 64), (False, True)):
            layout = replace(full, bits=bits, last_use=not keep)
            plan = lower(update, layout)
            assert plan.copy == keep
            path = root / f"apply{bits}keep{int(keep)}.o"
            generated = compile_c(emit(plan), path)
            source = f"#define Word uint{bits}_t\n#define KEEP_OLD {int(keep)}\n" + hand
            reference = compile_c(source, root / "hand.o")
            same = generated == reference
            matches += int(same)
            cases += execute(path, plan)
            print(f"{bits} bit, keep old = {keep}, identical object = {same}")
            variant = lower(guarded, layout)
            other = root / ("guarded" + path.name)
            compile_c(emit(variant), other)
            cases += execute(other, variant)
    print(f"{cases} generated calls matched; {matches}/4 objects identical to hand-written C")
    if strict and matches != 4:
        raise SystemExit("Object files differ. Inspect before drawing performance conclusions.")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Run without -O so that assertions are checked.")
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--require-identical", action="store_true", help="手書き C とオブジェクトが異なれば終了コード 1")
    check(parser.parse_args().require_identical)
