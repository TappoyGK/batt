"""第2段階の対戦例。公開型の対応、対戦の規則、入口をまたぐ順序を調べる。"""

from dataclasses import replace
from itertools import product
import re

from check_modules import InvalidModule, check_imports, check_module, module_sources, read_entry
from examples.game.model import Arcade, Duel, RESTART, ROOT, Update, replay, restart_button


def specialize(platform, app):
    # このモデルは状態型、発音イベント型、生成の許可二つの順に限る。
    groups = re.findall(r"^entry\[(\w+), (\w+), (\w+), (\w+)\]$", platform, re.M)
    applications = re.findall(r"^impl\[.*\]$", app, re.M)
    if len(groups) != 1 or len(set(groups[0])) != 4 or len(applications) != 1:
        raise InvalidModule("entry parameters")
    type_name = r"(?:\w+\.)?\w+"
    effects = r"!\{(?:fresh \w+\.\w+)?\}"
    args = re.fullmatch(rf"impl\[({type_name}), ({type_name}), ({effects}), ({effects})\]",
                        applications[0])
    if not args:
        raise InvalidModule("entry arguments")
    state, event, init, step = groups[0]
    refs = set(re.findall(r"\b(\w+)\.", applications[0]))
    imports = set(re.findall(r"^use (\w+)$", app, re.M))
    if not refs <= imports:
        raise InvalidModule("missing import")
    # 具体型は入口ファイルの use、プラットフォームの型は自身の use で解決する。
    header = "".join(f"use {ref}\n" for ref in sorted(refs))
    for line in platform.splitlines():
        if line.startswith("entry fn "):
            line = line.removeprefix("entry ")
            for name, value in ((init, args[3]), (step, args[4])):
                if line.endswith(" !" + name):
                    line = line.removesuffix(" !" + name)
                    if value != "!{}":
                        line += " " + value
            types = {state: args[1], event: args[2]}
            line = re.sub(r"(?<![\w.])\w+", lambda m: types.get(m[0], m[0]), line)
        header += line + "\n"
    return check_module(header, app)


def entries():
    platform, app = read_entry(ROOT / "main.entry.wh", "arcade")
    check_imports(ROOT, platform)
    assert "duel" not in platform
    assert "record Update[S, E]" in (ROOT / "port.spec.wh").read_text()
    assert platform.count("failed ⇔ false") == 4
    assert "pre 0 ∈ indices(block)" in platform
    assert "alarm + ∑(j ∈ indices(events)) events[j]" in app
    assert "{ i ↦ gain × block[i] | i ∈ indices(block) }" in app
    assert len(specialize(platform, app)) == 4
    # 別アプリの入口も、同じプラットフォームに対して型と作用を照合する。
    meter = """on arcade
use port
impl[ℕ, port.Button, !{}, !{}]
impl fn init(): ℕ { 0 }
impl fn update(state: ℕ, input: port.Input): port.Update[ℕ, port.Button] {
    port.Update { state ≔ state + 1, sounds ≔ [input.left] }
}
impl fn draw(state: ℕ): Seq[port.Draw] { [] }
impl fn mix(state: ℕ, events: Seq[port.Button], block: Seq[ℤ]): (indices(block) → ℤ) {
    { i ↦ 0 | i ∈ indices(block) }
}
"""
    assert len(specialize(platform, meter)) == 4
    wrong = [
        app.replace("impl[duel.State, ℕ,", "impl[ℕ,"),
        app + "\nimpl[ℕ, ℕ, !{}, !{}]\n",
        app.replace("init(): duel.State", "init(): ℕ"),
        app.replace("update(state: duel.State", "update(state: ℕ"),
        app.replace("Update[duel.State, ℕ]", "Update[ℕ, ℕ]"),
        app.replace("draw(state: duel.State", "draw(state: ℕ"),
        app.replace("mix(state: duel.State", "mix(state: ℕ"),
        app.replace("events: Seq[ℕ]", "events: Seq[port.Button]"),
        app.replace("!{fresh duel.Bullet} {", "!{fresh duel.Player} {"),
        app.replace("→ ℤ) {", "→ ℤ) !{fresh duel.Player} {"),
        app.replace("impl fn draw", "fn draw"),
    ]
    for source in wrong:
        try:
            specialize(platform, source)
        except InvalidModule:
            continue
        raise AssertionError("inconsistent entry group")
    print(f"arcade: two applications agree with one platform, {len(wrong)} mutations rejected")


def combat():
    spec, (source,) = module_sources(ROOT, "duel")
    check_module(spec, source)
    def losses(header):
        assert "port.Idle ↦ 0" in header
        rows = re.findall(r"port\.(\w+) ↦ if defense = port.C then (\d+) else (\d+)", header)
        assert len(rows) == 3
        return {"Idle": (0, 0), **{key: (int(base), int(reduced)) for key, reduced, base in rows}}

    expected = losses(spec)
    assert expected == {"Idle": (0, 0), "A": (8, 2), "B": (7, 4), "C": (3, 0)}
    assert "left ≔ hit(s.left, right, input.left)" in source
    assert "right ≔ hit(s.right, left, input.right)" in source
    assert "∑(b ∈ dom(shots)) remaining(shots[b], armor)" in source
    game = Duel()
    initial = game.init()
    assert initial.left.who != initial.right.who and initial.wait == 59
    assert initial.left.hp == initial.right.hp == 30
    count = 0
    for lhp, rhp, a, b in product(range(31), range(31), expected, expected):
        old = replace(initial, left=replace(initial.left, hp=lhp),
                      right=replace(initial.right, hp=rhp), wait=0)
        result = game.update(old, (a, b))
        if lhp and rhp:
            left = replace(old.left, hp=max(0, lhp - expected[b][a == "C"]))
            right = replace(old.right, hp=max(0, rhp - expected[a][b == "C"]))
            assert result == Update(replace(old, left=left, right=right, wait=59, held=(a, b)),
                                    game.powers[a] + game.powers[b])
        else:
            assert result == Update(old, ())
        count += 1

    # 防御値を 3 から 2 へ。宣言との型照合だけでは誤りが分からない。
    altered = source.replace("= port.C then 3", "= port.C then 2")
    check_module(spec, altered)
    start = replace(initial, wait=0)
    changed = Duel(altered).update(start, ("A", "C"))
    assert changed.state.right.hp == 26 and game.update(start, ("A", "C")).state.right.hp == 28
    revised = spec.replace("then 2 else 8", "then 4 else 8").replace(
        "then 4 else 7", "then 5 else 7").replace("then 0 else 3", "then 1 else 3")
    check_module(revised, altered)
    revised_table = losses(revised)
    revised_game = Duel(altered)
    for a, b in product(expected, repeat=2):
        after = revised_game.update(start, (a, b)).state
        assert 30 - after.right.hp == revised_table[a][b == "C"]
    # 同じ二発を一発にまとめる誤り。右が先に倒れたとき反撃を消す誤り。
    assert max(0, 4 - game.armor) != expected["A"][1]
    final = replace(start, left=replace(start.left, hp=1), right=replace(start.right, hp=1))
    end = game.update(final, ("A", "A")).state
    assert end.left.hp == end.right.hp == 0
    print(f"duel: {count} actions, old contract detects HP 26 instead of 28, revised armor agrees")


def schedule():
    game = Duel()
    # 一手は 60 回の更新。左右が同時に 4 回ずつ二連射し、最後の一手で相打ちになる。
    inputs = (("A", "A"),) * 240
    reference = replay(game, inputs)
    picture = reference.draw()
    assert ("Label", 200, 112, "DOUBLE KO", "Gold") in picture
    count = 0
    for times in product(range(3), repeat=4):
        host = Arcade(game)
        assert host.mix((1,)) == (0,)
        pending = ()
        for turn, repeats in enumerate(times):
            for buttons in inputs[turn * 60:(turn + 1) * 60]:
                host.update(buttons)
            pending += (4, 4, 4, 4)
            for _ in range(2 - repeats):
                assert host.draw()[4][3] == 6 * (22, 14, 6, 0)[turn]
            for _ in range(repeats):
                state, events, block = host.acquire((1, -2, 0))
                assert events == pending
                pending = ()
                gain = sum(events) + int(turn == 2)
                assert game.mix(state, events, block) == (gain, -2 * gain, 0)
        assert host.mix((1,)) == (sum(pending),)
        assert host.draw() == picture
        assert host.state.left.who != reference.state.left.who
        count += 1

    # 一回の取得の後に新たな命中が起きても、取得済みの状態と発音の列は変わらない。
    host = replay(game, inputs[:180])
    try:
        host.mix(())
    except ValueError:
        pass
    else:
        raise AssertionError("empty block consumed events")
    third = host.acquire((1, -1))
    for buttons in inputs[180:]:
        host.update(buttons)
    assert game.mix(*third) == (49, -49)
    assert game.mix(host.state, third[1], third[2]) == (48, -48)  # 途中で最新値に戻る誤り
    assert game.mix(third[0], (), (1,)) == (1,)  # 新しい発音がなくても警告は続く
    assert host.mix((1,)) == (16,)
    assert host.mix((1,)) == (0,)
    assert replay(game, [("A", "C")] * 60 + [("B", "A")] * 60).acquire((1,))[1] == (4, 4, 3, 7, 4, 4)
    print(f"replay: {count} schedules, fresh players, repeated sounds, low HP and delayed mix agree")


def rematches():
    host = Arcade(Duel(), record=True)
    initial = host.draw()
    for pair, banner in [(("A", "Idle"), "BLUE WINS"), (("Idle", "A"), "RED WINS"),
                         (("A", "A"), "DOUBLE KO")]:
        assert restart_button(host.draw()) is None
        try:
            host.restart()
        except ValueError:
            pass
        else:
            raise AssertionError("restart before KO")
        for _ in range(240):
            host.update(pair)
        end = host.state
        assert end.over and host.pending
        assert ("Label", 200, 112, banner, "Gold") in host.draw()
        assert restart_button(host.draw()) is not None
        host.restart()
        assert host.state.left.hp == host.state.right.hp == 30
        assert host.state.wait == 59 and host.state.held == ("Idle", "Idle")
        assert {host.state.left.who, host.state.right.who}.isdisjoint({end.left.who, end.right.who})
        assert host.draw() == initial and not host.pending
    assert host.inputs.count(RESTART) == 3
    for _ in range(60):
        host.update(("C", "A"))
    restored = replay(Duel(), host.inputs)
    assert restored.draw() == host.draw() and restored.pending == [3, 4, 4]
    print("restart: both winners and draw, 3 restarts and replay into match 4 agree")


if __name__ == "__main__":
    entries()
    combat()
    schedule()
    rematches()
