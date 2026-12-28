"""arcade の入口を照合するためのモデル。wheel の処理系ができるまでの実行用。"""

from dataclasses import dataclass
from pathlib import Path
import re
from typing import Generic, Protocol, TypeVar


S = TypeVar("S")
E = TypeVar("E")
Buttons = tuple[str, str]
Samples = tuple[int, ...]
ROOT = Path(__file__).parent


@dataclass(frozen=True)
class Update(Generic[S, E]):
    state: S
    sounds: tuple[E, ...]


class App(Protocol[S, E]):
    def init(self) -> S: ...
    def update(self, state: S, buttons: Buttons) -> Update[S, E]: ...
    def draw(self, state: S) -> tuple: ...
    def mix(self, state: S, events: tuple[E, ...], block: Samples) -> Samples: ...


RESTART = "restart"


def restart_button(commands):
    return next((cmd for cmd in commands if cmd[0] == "Restart"), None)


class Arcade(Generic[S, E]):
    """公開と取得を直列化する。描画と合成の計算には取得時の値だけを渡す。"""

    def __init__(self, app: App[S, E], *, record=False):
        self.app = app
        self.state = app.init()
        self.pending = []
        self.inputs = [] if record else None

    def update(self, buttons: Buttons):
        result = self.app.update(self.state, buttons)
        self.state = result.state
        self.pending.extend(result.sounds)
        if self.inputs is not None:
            self.inputs.append(buttons)

    def restart(self):
        if restart_button(self.draw()) is None:
            raise ValueError("restart unavailable")
        self.state = self.app.init()
        self.pending.clear()
        if self.inputs is not None:
            self.inputs.append(RESTART)

    def draw(self):
        return self.app.draw(self.state)

    def acquire(self, block):
        if not block:
            raise ValueError("empty block")
        args = self.state, tuple(self.pending), block
        self.pending.clear()
        return args

    def mix(self, block):
        return self.app.mix(*self.acquire(block))


def replay(app, inputs):
    host = Arcade(app)
    for buttons in inputs:
        if buttons == RESTART:
            host.restart()
        else:
            host.update(buttons)
    return host


class Player:
    pass


class Bullet:
    pass


@dataclass(frozen=True)
class Fighter:
    who: Player
    hp: int


@dataclass(frozen=True)
class State:
    left: Fighter
    right: Fighter
    wait: int
    held: Buttons = ("Idle", "Idle")

    @property
    def over(self):
        return min(self.left.hp, self.right.hp) == 0


class Duel:
    """数表と描画命令は例のソースから読む。分岐と同時更新は Python で表す。"""

    def __init__(self, source=None):
        if source is None:
            source = (ROOT / "duel.wh").read_text()
        self.powers = {
            name: tuple(map(int, re.findall(r"\d+", powers)))
            for name, powers in re.findall(r"port\.(\w+) ↦ \[([0-9, ]*)\]", source)
        }
        self.armor = int(re.search(r"guard = port.C then (\d+) else 0", source)[1])
        self.start_hp = int(re.search(r"who ≔ p, hp ≔ (\d+)", source)[1])
        self.wait = int(re.search(r"wait ≔ (\d+)", source)[1])
        main = (ROOT / "main.entry.wh").read_text()
        restart = re.search(
            r'if state\.over then \[port\.Restart\((\d+), (\d+), (\d+), (\d+), "([^"]+)"\)\] else \[\]',
            main)
        if not restart:
            raise ValueError("expected end-of-match button")
        self.restart_command = ("Restart", *map(int, restart.groups()[:4]), restart[5])
        self.commands = []
        for name, args in re.findall(r"^ +port\.(Box|Label)\((.+)\),?$", main, re.M):
            self.commands.append((name, *args.split(", ")))

    def init(self):
        return State(Fighter(Player(), self.start_hp), Fighter(Player(), self.start_hp), self.wait)

    def hit(self, fighter, shots, guard):
        armor = self.armor if guard == "C" else 0
        loss = sum(max(0, power - armor) for power in shots.values())
        return Fighter(fighter.who, max(0, fighter.hp - loss))

    def update(self, state, buttons):
        if state.over:
            return Update(state, ())
        if state.wait:
            return Update(State(state.left, state.right, state.wait - 1, buttons), ())
        left, right = buttons
        a = {Bullet(): n for n in self.powers[left]}
        b = {Bullet(): n for n in self.powers[right]}
        return Update(State(self.hit(state.left, b, left), self.hit(state.right, a, right),
                            self.wait, buttons), self.powers[left] + self.powers[right])

    def draw(self, state):
        lhp, rhp = state.left.hp, state.right.hp
        banner = ("HOLD A KEY" if not state.over else "DOUBLE KO" if lhp == rhp
                  else "BLUE WINS" if lhp else "RED WINS")
        fields = {"banner": banner, "6 × l": 6 * lhp, "6 × r": 6 * rhp, "7 × state.wait": 7 * state.wait}

        for side, selected, ink in zip(("left", "right"), state.held, ("Indigo", "Rose")):
            for key in "ABC":
                fields[side + key] = ink if selected == key else "Slate"

        def value(term):
            if term.isdecimal():
                return int(term)
            if term.startswith('"'):
                return term.strip('"')
            if term.startswith("port."):
                return term[5:]
            return fields[term]

        commands = tuple((name, *(value(term) for term in args)) for name, *args in self.commands)
        return commands + (self.restart_command,) if state.over else commands

    def mix(self, state, events, block):
        low = state.left.hp <= 8 or state.right.hp <= 8
        gain = int(low and not state.over) + sum(events)
        return tuple(gain * sample for sample in block)
