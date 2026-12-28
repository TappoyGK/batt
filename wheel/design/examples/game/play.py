"""Double Beat。arcade の Python モデルを SDL3 に接続する試作。"""

import argparse
import ctypes as c
from ctypes.util import find_library
import json
import math
import os
from pathlib import Path
import sys
import time
from tempfile import TemporaryDirectory

from model import Arcade, Duel, RESTART, replay as replay_log, restart_button


COLORS = {"Paper": (230, 239, 255), "Muted": (43, 53, 78), "Blue": (75, 217, 255),
          "Red": (255, 100, 126), "Gold": (255, 204, 94), "Slate": (26, 33, 53),
          "Indigo": (23, 99, 142), "Rose": (158, 44, 78)}
# 48 kHz、1/60 秒。800 サンプル内で減衰する基準波形をゲームへ渡す。
PULSE = tuple(round(1100 * math.sin(2 * math.pi * (9 * i / 800 - 3 * (i / 800) ** 2))
                    * (1 - i / 800) ** 2) for i in range(800))


class AudioSpec(c.Structure):
    _fields_ = [("format", c.c_int), ("channels", c.c_int), ("freq", c.c_int)]


# SDL3 のマウスボタンとキーボードに共通の先頭 24 バイト。
class MouseButton(c.Structure):
    _fields_ = [("header", c.c_uint64 * 3), ("button", c.c_uint8), ("down", c.c_bool),
                ("clicks", c.c_uint8), ("padding", c.c_uint8), ("x", c.c_float), ("y", c.c_float)]


class Keyboard(c.Structure):
    _fields_ = [("header", c.c_uint64 * 3), ("scancode", c.c_int), ("key", c.c_uint32),
                ("mod", c.c_uint16), ("raw", c.c_uint16), ("down", c.c_bool), ("repeat", c.c_bool)]


def sdl3():
    lib = find_library("SDL3")
    if not lib:
        raise RuntimeError("SDL3 library not found")
    api = c.CDLL(lib)
    p, i, b, f, s = c.c_void_p, c.c_int, c.c_bool, c.c_float, c.c_char_p

    def bind(name, result, *args):
        fn = getattr(api, "SDL_" + name)
        fn.argtypes, fn.restype = args, result
        setattr(api, name, fn)

    bind("GetError", s)
    bind("Init", b, c.c_uint32)
    bind("Quit", None)
    bind("CreateWindowAndRenderer", b, s, i, i, c.c_uint64, c.POINTER(p), c.POINTER(p))
    bind("SetRenderLogicalPresentation", b, p, i, i, i)
    bind("PollEvent", b, p)
    bind("GetKeyboardState", c.POINTER(b), c.POINTER(i))
    bind("GetMouseState", c.c_uint32, c.POINTER(f), c.POINTER(f))
    bind("RenderCoordinatesFromWindow", b, p, f, f, c.POINTER(f), c.POINTER(f))
    bind("SetRenderDrawColor", b, p, *([c.c_ubyte] * 4))
    bind("RenderClear", b, p)
    bind("RenderFillRect", b, p, p)
    bind("RenderDebugText", b, p, f, f, s)
    bind("RenderPresent", b, p)
    bind("OpenAudioDeviceStream", p, c.c_uint32, c.POINTER(AudioSpec), p, p)
    bind("ResumeAudioStreamDevice", b, p)
    bind("GetAudioStreamQueued", i, p)
    bind("PutAudioStreamData", b, p, p, i)
    bind("ClearAudioStream", b, p)
    bind("DestroyAudioStream", None, p)
    bind("DestroyRenderer", None, p)
    bind("DestroyWindow", None, p)
    return api


def require(api, ok):
    if not ok:
        raise RuntimeError(api.GetError().decode(errors="replace"))


def inside(api, renderer, button, window_x, window_y):
    # ウィンドウの拡大率と余白を考慮して、描画に使った座標で判定する。
    px, py = c.c_float(), c.c_float()
    require(api, api.RenderCoordinatesFromWindow(renderer, window_x, window_y,
                                                  c.byref(px), c.byref(py)))
    _, x, y, width, height, _ = button
    return x <= px.value < x + width and y <= py.value < y + height


def activate(api, renderer, button, event):
    if button is None:
        return False
    kind = c.c_uint32.from_buffer(event).value
    if kind == 0x300:  # SDL_EVENT_KEY_DOWN
        key = Keyboard.from_buffer(event)
        return key.scancode in (40, 88) and not key.repeat  # Return / keypad Enter
    if kind == 0x401:  # SDL_EVENT_MOUSE_BUTTON_DOWN
        click = MouseButton.from_buffer(event)
        return click.button == 1 and inside(api, renderer, button, click.x, click.y)
    return False


def draw_button(api, renderer, button):
    _, x, y, width, height, text = button
    mx, my = c.c_float(), c.c_float()
    api.GetMouseState(c.byref(mx), c.byref(my))
    hover = inside(api, renderer, button, mx.value, my.value)
    require(api, api.SetRenderDrawColor(renderer, *COLORS["Paper" if hover else "Gold"], 255))
    require(api, api.RenderFillRect(renderer, (c.c_float * 4)(x, y, width, height)))
    require(api, api.SetRenderDrawColor(renderer, *COLORS["Slate"], 255))
    require(api, api.RenderDebugText(renderer, x + (width - 8 * len(text)) / 2,
                                     y + (height - 8) / 2, text.encode("ascii")))
    require(api, api.SetRenderDrawColor(renderer, *COLORS["Paper"], 255))
    require(api, api.RenderDebugText(renderer, x + width / 2 - 20, y + height + 8, b"ENTER"))


def paint(api, renderer, commands, *, interactive=True):
    require(api, api.SetRenderDrawColor(renderer, 13, 17, 31, 255))
    require(api, api.RenderClear(renderer))
    for command in commands:
        if command[0] == "Restart":
            if interactive:
                draw_button(api, renderer, command)
            continue
        name, x, y, *args, color = command
        require(api, api.SetRenderDrawColor(renderer, *COLORS[color], 255))
        if name == "Box":
            require(api, api.RenderFillRect(renderer, (c.c_float * 4)(x, y, *args)))
        elif name == "Label":
            require(api, api.RenderDebugText(renderer, x, y, args[0].encode("ascii")))
        else:
            raise ValueError(name)
    require(api, api.RenderPresent(renderer))
    return restart_button(commands) if interactive else None


def sound(api, stream, samples):
    pcm = (c.c_int16 * len(samples))(*(max(-32768, min(32767, s)) for s in samples))
    require(api, api.PutAudioStreamData(stream, pcm, c.sizeof(pcm)))


def write_log(path, inputs):
    with path.open("x") as file:
        json.dump(inputs, file)


def read_log(path):
    data = json.loads(path.read_text())
    if not isinstance(data, list):
        raise ValueError("expected a sequence of inputs")
    result = []
    for pair in data:
        if pair == RESTART:
            result.append(RESTART)
            continue
        if not isinstance(pair, list) or len(pair) != 2 or any(
                key not in ("Idle", "A", "B", "C") for key in pair):
            raise ValueError("invalid input pair")
        result.append(tuple(pair))
    return result


def next_match(api, stream, host):
    host.restart()
    require(api, api.ClearAudioStream(stream))


def run(api, host, renderer, stream, replay, check):
    event = (c.c_uint64 * 16)()  # SDL_Event の先頭に種類がある
    epoch = time.monotonic_ns()
    frame = 0
    audible = 0
    button = None
    while True:
        while api.PollEvent(event):
            if c.c_uint32.from_buffer(event).value == 0x100:  # SDL_EVENT_QUIT
                return host
            if activate(api, renderer, button, event):
                next_match(api, stream, host)
                button = None
                replay = None
                epoch = time.monotonic_ns()
                frame = 0
        keys = api.GetKeyboardState(None)
        if keys[41]:  # Escape
            return host

        def pad(codes):
            return next((k for k, sc in zip("ABC", codes) if keys[sc]), "Idle")

        # 入力を一度ずつ記録する。描画の遅れで論理時刻を飛ばさない。
        now = (time.monotonic_ns() - epoch) * 60 // 1_000_000_000
        target = frame + 1 if check else now
        while frame < target and (replay is None or frame < len(replay)):
            item = replay[frame] if replay is not None else (pad((4, 22, 7)), pad((13, 14, 15)))
            if item == RESTART:
                next_match(api, stream, host)
            else:
                host.update(item)
            frame += 1

        queued = api.GetAudioStreamQueued(stream)
        require(api, queued >= 0)
        if check or queued < 2 * len(PULSE) * 2:
            samples = host.mix(PULSE)
            audible += any(samples)
            sound(api, stream, samples)
        button = paint(api, renderer, host.draw(), interactive=replay is None or frame == len(replay))
        if check and frame == len(replay):
            assert audible == 63 and not host.pending
            print(f"SDL3 dummy: {frame} updates, draws and audio blocks, {audible} audible")
            return host
        if not check:
            time.sleep(0.005)


def check_restart(api, renderer, stream, host):
    button = paint(api, renderer, host.draw())
    assert button is not None
    # 960 × 540 のウィンドウ上で、外側と中央へのクリックをそれぞれ試す。
    event = (c.c_uint64 * 16)()
    kind = c.c_uint32.from_buffer(event)
    kind.value = 0x401
    click = MouseButton.from_buffer(event)
    click.button, click.x, click.y = 1, 20, 20
    assert not activate(api, renderer, button, event)
    click.x, click.y = 480, 340
    assert activate(api, renderer, button, event)
    next_match(api, stream, host)
    assert paint(api, renderer, host.draw()) is None
    assert not activate(api, renderer, None, event)
    assert not any(host.mix(PULSE))
    kind.value = 0x300
    key = Keyboard.from_buffer(event)
    key.scancode, key.repeat = 40, False
    assert activate(api, renderer, button, event)
    key.repeat = True
    assert not activate(api, renderer, button, event)
    print("SDL3 dummy: restart click, outside click, Enter and key repeat checked")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    inputs = parser.add_mutually_exclusive_group()
    inputs.add_argument("--check", action="store_true")
    inputs.add_argument("--record", type=Path)
    inputs.add_argument("--replay", type=Path)
    args = parser.parse_args()
    replay = read_log(args.replay) if args.replay else None
    if args.record and args.record.exists():
        parser.error("recording already exists")
    if args.check:
        os.environ.update(SDL_VIDEO_DRIVER="dummy", SDL_AUDIO_DRIVER="dummy",
                          SDL_RENDER_DRIVER="software")
        recorded = Arcade(Duel(), record=True)
        for _ in range(240):
            recorded.update(("A", "A"))
        with TemporaryDirectory() as temp:
            path = Path(temp) / "duel.json"
            write_log(path, recorded.inputs)
            replay = read_log(path)
            assert replay == recorded.inputs
    api = sdl3()
    window, renderer = c.c_void_p(), c.c_void_p()
    stream = None
    try:
        require(api, api.Init(0x20 | 0x10))  # VIDEO | AUDIO
        flags = 8 if args.check else 32  # HIDDEN / RESIZABLE
        require(api, api.CreateWindowAndRenderer(b"Double Beat", 960, 540, flags,
                                                 c.byref(window), c.byref(renderer)))
        require(api, api.SetRenderLogicalPresentation(renderer, 480, 270, 2))
        spec = AudioSpec(0x8010 if sys.byteorder == "little" else 0x9010, 1, 48000)
        stream = api.OpenAudioDeviceStream(0xFFFFFFFF, c.byref(spec), None, None)
        require(api, stream)
        require(api, api.ResumeAudioStreamDevice(stream))
        host = Arcade(Duel(), record=bool(args.record))
        run(api, host, renderer, stream, replay, args.check)
        if args.check:
            assert host.draw() == recorded.draw()
            check_restart(api, renderer, stream, host)
            recorded.restart()
            for _ in range(60):
                recorded.update(("A", "Idle"))
            with TemporaryDirectory() as temp:
                path = Path(temp) / "rematch.json"
                write_log(path, recorded.inputs)
                second = replay_log(Duel(), read_log(path))
                assert second.draw() == recorded.draw() and second.state.right.hp == 22
        if args.record:
            write_log(args.record, host.inputs)
    finally:
        if stream:
            api.DestroyAudioStream(stream)
        if renderer:
            api.DestroyRenderer(renderer)
        if window:
            api.DestroyWindow(window)
        api.Quit()


if __name__ == "__main__":
    main()
