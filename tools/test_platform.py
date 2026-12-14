"""End-to-end tests of Batt source, generated C, runtime and platform boundaries."""

import os
from pathlib import Path
import subprocess
import sys
from tempfile import TemporaryDirectory
import unittest


ROOT = Path(__file__).resolve().parents[1]
BATT = Path(os.environ.get("BATT", ROOT / "target/debug/batt")).resolve()
TRANSLATOR = ROOT / "examples/translate/main.bt"
SIGNATURE = "fn main(io: mut Cli, args: ref [text]) -> u8 or CliError"


class PlatformTests(unittest.TestCase):
    def setUp(self):
        temp = TemporaryDirectory(prefix="batt example 鈴 ")
        self.addCleanup(temp.cleanup)
        self.work = Path(temp.name)
        self.app = self.work / "test program"

    def invoke(self, *args, status=0, env=None):
        result = subprocess.run(args, cwd=self.work, capture_output=True, timeout=45, env=env)
        self.assertEqual(result.returncode, status, (args, result.stdout, result.stderr))
        return result

    def build(self, body=None, decl="", opt="-O0"):
        if body is not None:
            source = self.work / "main.bt"
            source.write_text(f"platform std:cli\n{decl}\n{SIGNATURE} {{\n{body}\n}}\n",
                              encoding="utf-8")
        else:
            source = TRANSLATOR
        self.invoke(BATT, "build", source, "-o", self.app, "--force", opt)

    def test_translate(self):
        source = self.work / "鈴 in.expr"
        dest = self.work / "out file"
        for opt in ("-O0", "-O2"):
            self.build(opt=opt)
            self.invoke(self.app, status=2)
            for expr, code in [
                ("base = 6;\nextra = 2 * 3;\n(base + 1) * extra", 42),
                ("x=123; x2=x*2; x2-30-10", 206),
                ("0008+2*3", 14),
                ("(0 - 1) * 2", 254),
                ("18446744073709551615+1", 0),
            ]:
                source.write_text(expr)
                self.invoke(self.app, source, dest)
                self.invoke(dest, status=code)
            previous = dest.read_bytes()
            for expr, position in [
                ("x=1;\n3+)", "2:3"), ("a=1; a=2; a", "1:6"),
                ("a*b", "1:1"), ("12 3", "1:4"), ("(1", "1:3"),
                ("18446744073709551616", "1:1"), ("1+鈴", "1:3"),
            ]:
                source.write_text(expr, encoding="utf-8")
                result = self.invoke(self.app, source, dest, status=1)
                self.assertEqual(result.stderr,
                                 f"{source}:{position}: invalid expression\n".encode())
                self.assertEqual(previous, dest.read_bytes())
            source.write_text("42")
            for compiler, status in [(None, 1), ("#!/bin/sh\nexit 7\n", 4)]:
                if compiler:
                    (self.work / "cc").write_text(compiler)
                    (self.work / "cc").chmod(0o755)
                self.invoke(self.app, source, dest, status=status,
                            env=dict(os.environ, PATH=str(self.work)))
                (self.work / "cc").unlink(missing_ok=True)
                self.assertEqual(previous, dest.read_bytes())
            self.assertEqual(list(self.work.glob(".batt-*")), [])

    def test_arguments(self):
        self.build(r'''if len args != 3 { return 2 }
io.*#stdout(args[0]) or fail
io.*#stderr(args[1]) or fail
return if args[2] == "" { 42 } else { 0 }''')
        result = self.invoke(self.app, 'a " b', "鈴", "", status=42)
        self.assertEqual((result.stdout, result.stderr), (b'a " b', "鈴".encode()))

    def test_files(self):
        self.build(r'''fix dir = io.*#temp_dir(".") or fail
fix before = io.*#list_dir(dir) or fail
if len before != 0 { return 1 }
fix path = "${dir}/鈴 file"
fix data = "a\0b鈴"
io.*#write_file(path, data.bytes()) or fail
fix entries = io.*#list_dir(dir) or fail
if len entries != 1 { return 2 }
if entries[0].kind != DirKind.File || entries[0].name != "鈴 file" { return 3 }
fix read = io.*#read_text(path) or fail
if read != data { return 4 }
fix raw = io.*#read_file(path) or fail
if len raw == 0 { return 9 }
raw[0] = 255
io.*#write_file(path, raw) or fail
match io.*#read_text(path) {
    ok(_) => { return 5 }
    fail(e) => { if e != CliError.InvalidUtf8 { return 6 } }
}
match io.*#write_file(dir, data.bytes()) {
    ok() => { return 7 }
    fail(_) => {}
}
io.*#remove(path) or fail
io.*#remove(dir) or fail
match io.*#list_dir(dir) {
    ok(_) => { return 8 }
    fail(_) => {}
}
return 42''')
        self.invoke(self.app, status=42)
        self.assertEqual(list(self.work.glob(".batt-*")), [])

    def test_run(self):
        self.build(r'''if len args == 0 { return 1 }
fix status = io.*#run(args[0], args[1:]) or return 7
return match status {
    Exit.Code(c) => c
    Exit.Signal(s) => s
}''')
        self.invoke(self.app, sys.executable, "-c",
                    "import sys; assert sys.argv[1:]==['a $b', '鈴']; sys.exit(42)",
                    "a $b", "鈴", status=42)
        self.invoke(self.app, sys.executable, "-c", "import os; os.kill(os.getpid(),15)",
                    status=15)
        self.invoke(self.app, "does-not-exist-batt", status=7)
        plain = self.work / "plain"
        plain.write_text("exit 42\n")
        plain.chmod(0o755)
        self.invoke(self.app, plain, status=7)
        self.build(r'''match io.*#run("cc", ["a\0b"]) {
    ok(_) => { return 0 }
    fail(e) => { return if e == CliError.InvalidArgument { 42 } else { 1 } }
}''')
        self.invoke(self.app, status=42)

    def test_cli_error_variants(self):
        self.build(r'''match io.*#run("", []) {
    ok(_) => { return 1 }
    fail(e) => { if e != CliError.InvalidArgument { return 2 } }
}
match io.*#run("a\0b", []) {
    ok(_) => { return 3 }
    fail(e) => { if e != CliError.InvalidArgument { return 4 } }
}
match io.*#run("./no-such-program", []) {
    ok(_) => { return 5 }
    fail(e) => { if e != CliError.Spawn { return 6 } }
}
match io.*#list_dir("./no-such-dir") {
    ok(_) => { return 7 }
    fail(e) => { if e != CliError.Io { return 8 } }
}
match io.*#replace("source", "bad\0path") {
    ok() => { return 9 }
    fail(e) => { if e != CliError.InvalidPath { return 10 } }
}
return 42''')
        self.invoke(self.app, status=42)

    def test_panic(self):
        self.build('panic "鈴"')
        result = self.invoke(self.app, status=101)
        self.assertEqual(result.stderr, "panic main.bt:4:1: 鈴\n".encode())

    def test_stack_limit(self):
        self.build("return depth(0)", "fn depth(n: u8) -> u8 { return depth(n + 1) + 1 }")
        result = self.invoke(self.app, status=101)
        self.assertEqual(result.stderr, b"batt: stack overflow\n")

    def test_repeated_scratch(self):
        self.build('''var value: mut u8 = new 0
for i in 0..<128 {
    scratch {
        fix a: mut [u8] = new [7; 1024]
        if i < 42 { continue }
        commit { value = new (i as u8) }
        break
    }
}
return value.*''')
        self.invoke(self.app, status=42)


if __name__ == "__main__":
    unittest.main()
