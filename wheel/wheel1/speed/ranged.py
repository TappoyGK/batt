"""設計側の対戦ゲームに、整数の範囲を付ける。規則と実装のほかの部分は変えない。

    python3 -B wheel/wheel1/speed/ranged.py <書き出すフォルダー>

- 標本は 16 ビット、合成の結果は 32 ビット。利得は 65535 で飽和する。
- HP は 30 まで、待ちは 59 まで、威力は 7 まで、描画の位置と大きさは 65535 まで。
"""
import sys
from pathlib import Path

GAME = Path(__file__).resolve().parents[2] / "design" / "examples" / "game"
EDITS = {
    "port.spec.wh": [
        ("type Button", "type Sample ≔ { n ∈ ℤ | −32768 ≤ n ∧ n ≤ 32767 }\ntype Mixed ≔ { n ∈ ℤ | −2147483648 ≤ n ∧ n ≤ 2147483647 }\n"
                        "type Place ≔ { n ∈ ℕ | n ≤ 65535 }\ntype Gain ≔ { n ∈ ℕ | n ≤ 65535 }\ntype Button"),
        ("Box(ℕ, ℕ, ℕ, ℕ, Ink)", "Box(Place, Place, Place, Place, Ink)"), ("Label(ℕ, ℕ, Text, Ink)", "Label(Place, Place, Text, Ink)"),
        ("Restart(ℕ, ℕ, ℕ, ℕ, Text)", "Restart(Place, Place, Place, Place, Text)")],
    "arcade.platform.wh": [("block: Seq[ℤ]): (indices(block) → ℤ)", "block: Seq[port.Sample]): (indices(block) → port.Mixed)")],
    "duel.spec.wh": [
        ("entity Player", "type Health ≔ { n ∈ ℕ | n ≤ 30 }\ntype Wait ≔ { n ∈ ℕ | n ≤ 59 }\ntype Power ≔ { n ∈ ℕ | n ≤ 7 }\n\nentity Player"),
        ("    hp: ℕ\n", "    hp: Health\n"), ("    wait: ℕ\n", "    wait: Wait\n"),
        ("fn powers(button: port.Button): Seq[ℕ]", "fn powers(button: port.Button): Seq[Power]"),
        ("port.Update[State, ℕ]", "port.Update[State, Power]")],
    "duel.wh": [("impl fn powers(button: port.Button): Seq[ℕ]", "impl fn powers(button: port.Button): Seq[Power]"), ("port.Update[State, ℕ]", "port.Update[State, Power]")],
    "main.entry.wh": [
        ("impl[duel.State, ℕ,", "impl[duel.State, duel.Power,"), ("port.Update[duel.State, ℕ]", "port.Update[duel.State, duel.Power]"),
        ("events: Seq[ℕ], block: Seq[ℤ]): (indices(block) → ℤ)", "events: Seq[duel.Power], block: Seq[port.Sample]): (indices(block) → port.Mixed)"),
        ("    let gain: ℕ ≔ alarm + ∑(j ∈ indices(events)) events[j]\n",
         "    let loud: ℕ ≔ alarm + ∑(j ∈ indices(events)) events[j]\n    let gain: port.Gain ≔ if loud ≤ 65535 then loud else 65535\n")],
}


def write(folder):
    folder.mkdir(parents=True, exist_ok=True)
    for file in GAME.glob("*.wh"):
        text = file.read_text()
        for old, new in EDITS.get(file.name, []):
            if text.count(old) != 1:
                sys.exit(f"{file}: {text.count(old)} places for {old}")
            text = text.replace(old, new)
        (folder / file.name).write_text(text)
    return folder


if __name__ == "__main__":
    write(Path(sys.argv[1]))
