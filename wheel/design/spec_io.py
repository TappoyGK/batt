"""仕様06のコマンドラインと、C 境界の寿命・出口を実物で照合する。"""
from pathlib import Path
import subprocess
import tempfile


WHEEL1 = Path(__file__).resolve().parents[1] / "wheel1"


def invoke(*args):
    r = subprocess.run(args, timeout=30, text=True, capture_output=True)
    if r.returncode:
        raise AssertionError((args, r.returncode, r.stderr[:600]))
    return r.stdout


def rationals(compiler):
    with tempfile.TemporaryDirectory() as root:
        directory = Path(root)
        (directory / "m.spec.wh").write_text("fn f(q: ℚ): ℚ")
        (directory / "m.wh").write_text("impl fn f(q: ℚ): ℚ ≔ q")
        c = directory / "reader.c"
        c.write_text(invoke(compiler, "emit", root))
        exe = directory / "reader"
        invoke("clang", "-std=c23", "-O0", "-o", exe, c)
        for source, target in (
            (" 6 ÷ 16 ", "0.375"), ("6÷3", "2.0"), ("-0.00", "0.0"),
            ("00.02500", "0.025"), ("2 ÷ 6", "1 ÷ 3"), ("6 ÷ -18", "-1 ÷ 3"),
            ("12345678901234567890123456789 ÷ 2", "6172839450617283945061728394.5"),
        ):
            for value in (source, target):
                assert invoke(exe, "m.f", value).strip() == "ret " + target, value
        for invalid in ("2", "2.", ".5", "+1.0", "−1.0", "1 ÷ 0", "1\t÷\t2"):
            r = subprocess.run([exe, "m.f", invalid], timeout=5, text=True, capture_output=True)
            assert r.returncode > 0 and not r.stdout.startswith(("ret ", "fail ")), invalid
    print("CLI: 7 rational conversions, 7 round trips and 7 invalid inputs OK")


# プラットフォームと操作はこの検査用に C で書く。Wheel の入口の実装は下の .entry.wh。
PLATFORM = r"""
#include "host.platform.h"
#include "io.effect.h"
#include "platform.h"
#include <assert.h>
#include <string.h>

struct Wheel_io_Io { bool failed, defined; int calls; };

Wheel_Texts__Exit Wheel_io_Io_echo(Wheel_Allocator *a, Wheel_io_Io *self, Wheel_Texts v0) {
    ++self->calls;
    assert(v0.len == 2 && v0.items[0].bytes == 0 && v0.items[1].bytes == 4);
    assert(!memcmp(v0.items[1].data, "\0日", 4));
    if (!self->defined) return (Wheel_Texts__Exit){self->failed, false, {2, NULL}};
    Wheel_Text *items = Wheel_Allocator__alloc(a, 2, sizeof *items);
    items[0] = (Wheel_Text){0, NULL};
    items[1] = Wheel_Allocator__copyText(a, v0.items[1]);
    return (Wheel_Texts__Exit){self->failed, true, {2, items}};
}

int main(void) {
    for (int i = 0; i < 4; ++i) {
        Wheel_io_Io io = {i & 1, i & 2, 0};
        Wheel_Allocator *out = Wheel_Allocator__create();
        unsigned char bytes[] = {0, 0xe6, 0x97, 0xa5};
        Wheel_Text words[] = {{0, NULL}, {sizeof bytes, bytes}};
        Wheel_Texts__Exit r = Wheel_host__Entry_echo(out, &io, (Wheel_Texts){2, words});
        memset(bytes, 0, sizeof bytes);
        words[1] = (Wheel_Text){0, NULL};
        assert(io.calls == 1 && r.failed == io.failed && r.defined == io.defined);
        if (r.defined) {
            assert(r.value.len == 2 && r.value.items[0].bytes == 0);
            assert(r.value.items[1].bytes == 4 && !memcmp(r.value.items[1].data, "\0日", 4));
        }
        Wheel_Allocator__destroy(out);
    }
}
"""


def boundary(compiler):
    with tempfile.TemporaryDirectory() as root:
        directory = Path(root)
        src = directory / "src"
        src.mkdir()
        (src / "io.effect.wh").write_text("effect Io\nfn Io!echo(xs: Seq[Text]): Seq[Text] or none\n    may fail")
        entry = "fn echo(a: io.Io; xs: Seq[Seq[Char]]): Seq[Text] or none !{a!echo}"
        (src / "host.platform.wh").write_text("use io\nentry " + entry + "\n    may fail")
        # ヘッダーを作る工程にアプリ本体を与えない。
        for name in ("io.effect", "host.platform"):
            (directory / (name + ".h")).write_text(invoke(compiler, "header", name + ".wh", src))
        (src / "main.entry.wh").write_text("on host\nimpl " + entry + " ≔ a!echo(xs)")
        app = directory / "app.c"
        app.write_text(invoke(compiler, "app", src))
        platform = directory / "platform.c"
        platform.write_text(PLATFORM)
        exe = directory / "app"
        invoke("clang", "-std=c23", "-O0", "-I", directory, "-I", WHEEL1 / "include",
               app, platform, WHEEL1 / "allocator.c", "-o", exe)
        invoke(exe)
    print("C: header without application, Seq[Seq[Char]], embedded U+0000, four exits and independent result OK")
