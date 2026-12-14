"""Exercise the compiler and the emitted C as external programs."""

import os
from pathlib import Path
import shutil
import subprocess
import tempfile
import unittest


ROOT = Path(__file__).resolve().parents[1]
BATT = Path(os.environ.get("BATT", ROOT / "target/debug/batt")).resolve()
ENTRY = ROOT / "cases/entry"


class BuildTests(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory(prefix="batt 鈴 ")
        self.addCleanup(tmp.cleanup)
        self.work = Path(tmp.name)
        self.main = self.work / "main.bt"
        shutil.copyfile(ENTRY / "minimal/main.bt", self.main)

    def invoke(self, *argv, status=0, cwd=None, env=None):
        result = subprocess.run(argv, cwd=cwd or self.work, env=env,
                                capture_output=True, timeout=30)
        self.assertEqual(result.returncode, status, (argv, result.stdout, result.stderr))
        return result

    def test_compile_and_replace(self):
        output = self.work / "my app"
        self.invoke(BATT, "build", self.main, "-o", output,
                    env=dict(os.environ, CC="does-not-exist"))
        self.invoke(output, "one argument", "鈴", "🐦", status=7)
        self.invoke(BATT, "build", ENTRY / "max/main.bt", "--cc", "cc", "-o", output)
        self.invoke(output, status=255)
        self.assertEqual(list(self.work.glob(".batt-*")), [])

    def test_relocated_c(self):
        self.invoke(BATT, "emit-c", "main.bt")
        self.invoke(BATT, "emit-c", "main.bt", "-o", "second")
        bundle = self.work / "main.c-src"
        for name in ["main.c", "cli.c", "runtime.c", "batt_cli.h", "cc-args.txt"]:
            self.assertEqual((bundle / name).read_bytes(), (self.work / "second" / name).read_bytes())
        moved = self.work / "relocated"
        bundle.rename(moved)
        args = (moved / "cc-args.txt").read_text(encoding="utf-8").splitlines()
        self.assertEqual(args[0], "-I.")
        for opt in ("-O0", "-O2"):
            self.invoke("cc", *args, "-Wall", "-Wextra", "-Werror", opt, cwd=moved)
            self.invoke(moved / "program", status=7)

    def test_failure_keeps_previous_output_and_source(self):
        output = self.work / "main"
        output.write_bytes(b"original")
        source = self.main.read_bytes()
        self.invoke(BATT, "build", self.main, "--cc", "./missing cc", status=1)
        self.invoke(BATT, "build", self.main, "--cc", "false", status=1)
        self.invoke(BATT, "build", self.main, "--cc", "true", status=1)
        self.invoke(BATT, "build", ENTRY / "overflow/main.bt", "-o", output, status=1)
        self.invoke(BATT, "build", self.main, "-o", self.main, status=1)
        self.invoke(BATT, "emit-c", self.main, "-o", self.work, status=1)
        self.assertEqual(source, self.main.read_bytes())
        self.assertEqual(output.read_bytes(), b"original")
        self.assertEqual(list(self.work.glob(".batt-*")), [])

    def test_check_and_emit_without_cc(self):
        env = dict(os.environ, PATH="")
        self.invoke(BATT, "check", self.main, env=env)
        self.invoke(BATT, "emit-c", self.main, env=env)
        self.invoke(BATT, "build", self.main, env=env, status=1)

    def test_invalid_source(self):
        self.main.write_bytes(b"platform std:cli\n\xff")
        result = self.invoke(BATT, "check", "main.bt", status=1)
        self.assertIn(b"main.bt:2:1: error[source.utf8]", result.stderr)
        shutil.copyfile(ENTRY / "minimal/main.bt", self.work / "main.bh")
        self.invoke(BATT, "check", "main.bh", status=1)
        self.invoke(BATT, "check", "main.bt", "--cc", "cc", status=2)

    @unittest.skipUnless(os.name == "posix", "POSIX argument bytes")
    def test_invalid_utf8_arguments(self):
        self.invoke(BATT, "build", self.main)
        for arg in [b"\x80", b"\xc0\x80", b"\xe0\x80\x80", b"\xed\xa0\x80",
                    b"\xf0\x80\x80\x80", b"\xf4\x90\x80\x80", b"\xc2", b"\xf0\x90"]:
            result = self.invoke(self.work / "main", arg, status=1)
            self.assertIn(b"UTF-8", result.stderr)

    @unittest.skipUnless(os.name == "posix", "POSIX executable format")
    def test_unknown_format_does_not_run_as_shell(self):
        compiler = self.work / "invalid-cc"
        compiler.write_text("echo shell-fallback\n", encoding="utf-8")
        compiler.chmod(0o700)
        result = self.invoke(BATT, "build", "main.bt", "--cc", "./invalid-cc", status=1)
        self.assertEqual(result.stdout, b"")


if __name__ == "__main__":
    unittest.main()
