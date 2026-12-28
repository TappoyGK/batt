"""第16章の音量設定。公開と取得の順序を固定し、渡した値と各サンプルを照合する。"""
from collections import Counter
from itertools import combinations, product
from pathlib import Path
import re

from check_modules import InvalidModule, check_imports, check_module, module_sources, read_entry


ROOT = Path(__file__).parent / "examples" / "audio"
SILENT = (0, 0)
MUSIC = (1, 0)
VOICE = (0, 1)
BLOCK = ((3, 7), (5, 11))
OUTPUT = {SILENT: (0, 0), MUSIC: (3, 5), VOICE: (7, 11)}


def declarations():
    spec, (body,) = module_sources(ROOT, "sound")
    signatures = check_module(spec, body)
    assert signatures["current", ("Seq[Levels]",)].result == "Levels"
    assert "failed ⇔ false" in spec
    rule = spec.split("post result = (\n")[1].split("\n    )")[0]
    expression = " ".join(rule.split())
    current = body.split("impl fn current(published: Seq[Levels]): Levels {", 1)[1]
    assert expression == " ".join(current.rsplit("}", 1)[0].split())
    assert expression == ("if len(published) = 0 then Levels { music ≔ 0, voice ≔ 0 } "
                          "else published[len(published) − 1]")

    platform, main = read_entry(ROOT / "main.entry.wh", "duet")
    check_imports(ROOT, platform)
    chapter = (ROOT.parents[1] / "16-effects.md").read_text(encoding="utf-8")
    assert platform in chapter and spec in chapter
    assert "levels = sound.current(published)" in platform
    assert platform.count("failed ⇔ false") == 2
    header = platform.replace("entry fn ", "fn ")
    signatures = check_module(header, main)
    assert signatures["frame", ("Bool",)].result == "sound.Levels"
    mix = signatures["mix", ("sound.Levels", "Seq[sound.Sample]")]
    assert mix.result == "(indices(@1) → ℤ)"
    assert "!" not in platform + main
    gains = re.findall(r"(?:if talking then|else) sound.Levels \{ music ≔ (\d), voice ≔ (\d) \}", main)
    assert [(int(m), int(v)) for m, v in gains] == [VOICE, MUSIC]
    formula = platform.split("post ∀i ∈ indices(block). result[i] =\n")[1].strip()
    assert formula == "levels.music × block[i].music + levels.voice × block[i].voice"
    assert "{ i ↦ " + formula + " | i ∈ indices(block) }" in " ".join(main.split())
    for change in (main.replace("levels: sound.Levels", "levels: sound.Sample"),
                   main.replace("indices(block)", "indices(levels)"),
                   main.replace("→ ℤ)", "→ ℤ) !{fresh Player}")):
        try:
            check_module(header, change)
        except InvalidModule as error:
            assert str(error) == "signature mismatch mix"
        else:
            raise AssertionError("accepted an incompatible mix")
    print("duet: two entry signatures, current and mix equations, 3 signature changes rejected")


def current(published):
    return published[-1] if published else SILENT


def mix(levels, sample):
    return levels[0] * sample[0] + levels[1] * sample[1]


def schedules():
    # メインの三回と音声の二回、それぞれの内部の順序は変えない。
    main = ("begin", "publish") * 3
    audio = ("take", "sample", "sample") * 2
    steps = range(len(main) + len(audio))
    for positions in combinations(steps, len(main)):
        left, right = iter(main), iter(audio)
        yield tuple(next(left if i in positions else right) for i in steps)


def run(order, frames):
    # 仕様との比較用にだけ全履歴を残す。正しい実装例は最新の値と取得済みの値だけを持つ。
    published = []
    latest = pending = SILENT
    slots = [SILENT, SILENT]
    active = 0
    errors = set()
    for step in order:
        if step == "begin":
            pending = frames[len(published)]
        elif step == "publish":
            published.append(pending)
            latest = pending
            active = 1 - active
            slots[active] = pending
        elif step == "take":
            expected = current(published)
            captured = latest
            assert captured == expected
            index = 0
            held = active
            previous = current(published[:-1])
            for name, levels in (("early", pending), ("stale", previous),
                                 ("torn", (previous[0], latest[1]))):
                if levels != expected:
                    errors.add(name)
        else:
            assert step == "sample"
            sample = BLOCK[index]
            correct = OUTPUT[expected][index]
            index += 1
            assert mix(captured, sample) == correct
            if mix(latest, sample) != correct:
                errors.add("reread")
            if mix(slots[held], sample) != correct:
                errors.add("reuse")
    return errors


def check_orders():
    assert current([]) == SILENT and current([MUSIC, VOICE]) == VOICE
    # 取得後に二回公開すると、最初に読んだ領域を再利用する実装は途中から変わり得る。
    overlap = ("begin", "publish", "take", "sample", "begin", "publish",
               "begin", "publish", "sample", "take", "sample", "sample")
    assert {"reread", "reuse"} <= run(overlap, (MUSIC, MUSIC, VOICE))
    mismatches = Counter()
    cases = 0
    for order in schedules():
        for frames in product((MUSIC, VOICE), repeat=3):
            mismatches.update(run(order, frames))
            cases += 1
    assert cases == 7392
    assert mismatches == {"early": 3732, "stale": 5174, "torn": 3520, "reread": 5774, "reuse": 2356}
    print(f"audio: {cases} cases, captured value and both samples match")
    print("mismatches per alternative:", dict(sorted(mismatches.items())))


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Run without -O so that assertions are checked.")
    declarations()
    check_orders()
