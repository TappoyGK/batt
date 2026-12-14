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
        self.invoke(BATT, "build", ENTRY / "max/main.bt", "--cc", "cc", "--force", "-o", output)
        self.invoke(output, status=255)
        self.assertEqual(list(self.work.glob(".batt-*")), [])

    def test_output_protection(self):
        self.invoke(BATT, "build", self.main, status=2)
        self.invoke(BATT, "emit-c", self.main, status=2)
        link = self.work / "alias"
        os.link(self.main, link)
        self.invoke(BATT, "build", self.main, "-o", link, "--force", status=2)
        link.unlink()
        link.symlink_to(self.main)
        self.invoke(BATT, "build", self.main, "-o", link, "--force", status=2)
        link.unlink()
        link.write_bytes(b"old")
        self.invoke(BATT, "build", self.main, "-o", link, status=2)
        self.assertEqual(link.read_bytes(), b"old")
        self.invoke(BATT, "build", self.main, "-o", link, "--force", "-O2")
        self.invoke(link, status=7)

    def test_relocated_c(self):
        self.invoke(BATT, "emit-c", "main.bt", "-o", "main.c-src")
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
        self.invoke(BATT, "build", self.main, "--cc", "./missing cc", "-o", output, "--force", status=2)
        self.invoke(BATT, "build", self.main, "--cc", "false", "-o", output, "--force", status=4)
        self.invoke(BATT, "build", self.main, "--cc", "true", "-o", output, "--force", status=2)
        self.invoke(BATT, "build", ENTRY / "overflow/main.bt", "-o", output, status=1)
        self.invoke(BATT, "build", self.main, "-o", self.main, "--force", status=2)
        self.invoke(BATT, "emit-c", self.main, "-o", self.work, status=2)
        self.assertEqual(source, self.main.read_bytes())
        self.assertEqual(output.read_bytes(), b"original")
        self.assertEqual(list(self.work.glob(".batt-*")), [])

    def test_check_and_emit_without_cc(self):
        env = dict(os.environ, PATH="")
        self.invoke(BATT, "check", self.main, env=env)
        self.invoke(BATT, "emit-c", self.main, "-o", "out", env=env)
        self.invoke(BATT, "build", self.main, "-o", "main", env=env, status=2)

    def test_depth_includes_both_operands(self):
        def nested(n):
            return "(" * n + "1" + ")" * n

        def check(expr, offset=None):
            self.main.write_text(
                "platform std:cli\nfn main(c:mut Cli,a:ref[text])->u8 or CliError {\n"
                f"return {expr}\n}}\n", encoding="utf-8")
            result = self.invoke(BATT, "check", "main.bt", status=0 if offset is None else 1)
            if offset is not None:
                self.assertTrue(result.stderr.startswith(f"main.bt:3:{8 + offset}: ".encode()),
                                result.stderr)
                self.assertIn(b"[src.nesting-limit]", result.stderr)

        check(nested(254))
        check(nested(253) + " + 0")
        check(nested(254) + " + 0", len(nested(254)) + 1)
        check("0 + " + nested(253))
        check("0 + " + nested(254), 4 + 254)
        check("0 + " + nested(253) + " + 0", 4 + len(nested(253)) + 1)
        check(" + ".join(["1"] * 255))
        check(" + ".join(["1"] * 256), 4 * 254 + 2)

    def test_integer_codegen(self):
        for case in ("unary-width", "compare-u64", "wrap64"):
            source = ROOT / "cases/values" / case / "main.bt"
            bundle = self.work / case
            self.invoke(BATT, "emit-c", source, "-o", bundle)
            code = (bundle / "main.c").read_text(encoding="utf-8")
            self.assertNotIn("batt_i", code)
            self.assertNotIn("batt_i", (bundle / "batt_cli.h").read_text(encoding="utf-8"))
            if case == "compare-u64":
                self.assertIn("UINT64_C(18446744073709551615)", code)
                self.assertIn("INT64_MIN", code)
            args = (bundle / "cc-args.txt").read_text(encoding="utf-8").splitlines()
            self.assertIn("-std=c23", args)
            for opt in ("-O0", "-O2"):
                self.invoke("cc", *args, "-Wall", "-Wextra", "-Werror", opt, cwd=bundle)
                self.invoke(bundle / "program", status=42)

    def test_oom_exits_without_running_atexit(self):
        self.invoke(BATT, "emit-c", self.main, "-o", "src")
        bundle = self.work / "src"
        (bundle / "oom.c").write_text(
            '#include <batt_cli.h>\n#include <stdlib.h>\n'
            'static void cleanup(void) { _Exit(7); }\n'
            'int batt_cli_start(BattCtx *ctx, int argc, char **argv) {\n'
            '    (void)argc; (void)argv;\n'
            '    if (atexit(cleanup) != 0) return 2;\n'
            '    batt_alloc(ctx, SIZE_MAX, 2);\n'
            '    return 3;\n}\n', encoding="utf-8")
        self.invoke("cc", "-std=c23", "-I.", "runtime.c", "oom.c", "-o", "oom", cwd=bundle)
        result = self.invoke(bundle / "oom", status=101)
        self.assertEqual(result.stderr, b"batt: allocation failed\n")

    def test_exact_module_component_names(self):
        self.main.write_text("platform std:cli\nuse lib/math\n"
                             "fn main(c:mut Cli,a:ref[text])->u8 or CliError {return 7}\n",
                             encoding="utf-8")
        folder = self.work / "Lib"
        folder.mkdir()
        (folder / "math.bh").write_text("fn f()->u8 stores nothing returns nothing\n",
                                         encoding="utf-8")
        (folder / "Math.bt").write_text("impl fn f()->u8 {return 7}\n", encoding="utf-8")
        bad_dir = self.invoke(BATT, "check", self.main, status=1)
        self.assertIn(b"[module.files]", bad_dir.stderr)
        folder.rename(self.work / "tmp")
        (self.work / "tmp").rename(self.work / "lib")
        bad_file = self.invoke(BATT, "check", self.main, status=1)
        self.assertTrue(bad_file.stderr.startswith(b"lib/math.bh:1:4: "))
        self.assertIn(b"[module.impl-fn]", bad_file.stderr)

    def test_long_contract_chain(self):
        self.main.write_text("platform std:cli\nuse m0\n"
                             "fn main(c:mut Cli,a:ref[text])->u8 or CliError {return 7}\n",
                             encoding="utf-8")
        for i in range(150):
            next_use = f"use m{i+1}\n" if i < 149 else ""
            (self.work / f"m{i}.bh").write_text(next_use, encoding="utf-8")
        self.invoke(BATT, "check", self.main)
        (self.work / "m149.bh").write_text("use m0\n", encoding="utf-8")
        cycle = self.invoke(BATT, "check", self.main, status=1)
        self.assertTrue(cycle.stderr.startswith(b"m0.bh:1:5: "))
        self.assertIn(b"[module.use-cycle]", cycle.stderr)

    def test_invalid_source(self):
        self.main.write_bytes(b"platform std:cli\n\xff")
        result = self.invoke(BATT, "check", "main.bt", status=1)
        self.assertIn(b"main.bt:2:1: invalid UTF-8 source [src.encoding]", result.stderr)
        shutil.copyfile(ENTRY / "minimal/main.bt", self.work / "main.bh")
        self.invoke(BATT, "check", "main.bh", status=2)
        self.invoke(BATT, "check", "main.bt", "--cc", "cc", status=2)

    @unittest.skipUnless(os.name == "posix", "POSIX argument bytes")
    def test_invalid_utf8_arguments(self):
        self.invoke(BATT, "build", self.main, "-o", "main")
        for arg in [b"\x80", b"\xc0\x80", b"\xe0\x80\x80", b"\xed\xa0\x80",
                    b"\xf0\x80\x80\x80", b"\xf4\x90\x80\x80", b"\xc2", b"\xf0\x90"]:
            result = self.invoke(self.work / "main", arg, status=1)
            self.assertIn(b"UTF-8", result.stderr)

    @unittest.skipUnless(os.name == "posix", "POSIX executable format")
    def test_unknown_format_does_not_run_as_shell(self):
        compiler = self.work / "invalid-cc"
        compiler.write_text("echo shell-fallback\n", encoding="utf-8")
        compiler.chmod(0o700)
        result = self.invoke(BATT, "build", "main.bt", "--cc", "./invalid-cc", "-o", "main", status=2)
        self.assertEqual(result.stdout, b"")


if __name__ == "__main__":
    unittest.main()
