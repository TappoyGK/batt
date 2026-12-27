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

from model import Arcade, Duel


COLORS = {"Paper": (230, 239, 255), "Muted": (43, 53, 78), "Blue": (75, 217, 255),
          "Red": (255, 100, 126), "Gold": (255, 204, 94), "Slate": (26, 33, 53),
          "Indigo": (23, 99, 142), "Rose": (158, 44, 78)}
# 48 kHz、1/60 秒。800 サンプル内で減衰する基準波形をゲームへ渡す。
PULSE = tuple(round(1100 * math.sin(2 * math.pi * (9 * i / 800 - 3 * (i / 800) ** 2))
                    * (1 - i / 800) ** 2) for i in range(800))


class AudioSpec(c.Structure):
    _fields_ = [("format", c.c_int), ("channels", c.c_int), ("freq", c.c_int)]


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
    bind("SetRenderDrawColor", b, p, *([c.c_ubyte] * 4))
    bind("RenderClear", b, p)
    bind("RenderFillRect", b, p, p)
    bind("RenderDebugText", b, p, f, f, s)
    bind("RenderPresent", b, p)
    bind("OpenAudioDeviceStream", p, c.c_uint32, c.POINTER(AudioSpec), p, p)
    bind("ResumeAudioStreamDevice", b, p)
    bind("GetAudioStreamQueued", i, p)
    bind("PutAudioStreamData", b, p, p, i)
    bind("DestroyAudioStream", None, p)
    bind("DestroyRenderer", None, p)
    bind("DestroyWindow", None, p)
    return api


def require(api, ok):
    if not ok:
        raise RuntimeError(api.GetError().decode(errors="replace"))


def paint(api, renderer, commands):
    require(api, api.SetRenderDrawColor(renderer, 13, 17, 31, 255))
    require(api, api.RenderClear(renderer))
    for name, x, y, *args, color in commands:
        require(api, api.SetRenderDrawColor(renderer, *COLORS[color], 255))
        if name == "Box":
            require(api, api.RenderFillRect(renderer, (c.c_float * 4)(x, y, *args)))
        elif name == "Label":
            require(api, api.RenderDebugText(renderer, x, y, args[0].encode("ascii")))
        else:
            raise ValueError(name)
    require(api, api.RenderPresent(renderer))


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
        if not isinstance(pair, list) or len(pair) != 2 or any(
                key not in ("Idle", "A", "B", "C") for key in pair):
            raise ValueError("invalid input pair")
        result.append(tuple(pair))
    return result


def run(api, host, renderer, stream, replay, check):
    event = (c.c_uint64 * 16)()  # SDL_Event の先頭に種類がある
    epoch = time.monotonic_ns()
    frame = 0
    audible = 0
    while True:
        while api.PollEvent(event):
            if c.c_uint32.from_buffer(event).value == 0x100:  # SDL_EVENT_QUIT
                return host
        keys = api.GetKeyboardState(None)
        if keys[41]:  # Escape
            return host

        def pad(codes):
            return next((k for k, sc in zip("ABC", codes) if keys[sc]), "Idle")

        # 入力を一度ずつ記録する。描画の遅れで論理時刻を飛ばさない。
        now = (time.monotonic_ns() - epoch) * 60 // 1_000_000_000
        target = frame + 1 if check else now
        while frame < target and (replay is None or frame < len(replay)):
            host.update(replay[frame] if replay is not None else (pad((4, 22, 7)), pad((13, 14, 15))))
            frame += 1

        queued = api.GetAudioStreamQueued(stream)
        require(api, queued >= 0)
        if check or queued < 2 * len(PULSE) * 2:
            samples = host.mix(PULSE)
            audible += any(samples)
            sound(api, stream, samples)
        paint(api, renderer, host.draw())
        if check and frame == len(replay):
            assert audible == 63 and not host.pending
            print(f"SDL3 dummy: {frame} updates, draws and audio blocks, {audible} audible")
            return host
        if not check:
            time.sleep(0.005)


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
