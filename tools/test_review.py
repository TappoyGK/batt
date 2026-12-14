"""Exercise diagnostics, generated C and independence of compilation units."""

from pathlib import Path
import re
import shutil
import subprocess
import tempfile
import unittest

from test_platform import BATT, ROOT, SIGNATURE


class CompilerTests(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory(prefix="batt-review-")
        self.addCleanup(tmp.cleanup)
        self.work = Path(tmp.name)
        self.source = self.work / "main.bt"

    def program(self, decl, body):
        self.source.write_text(f"platform std:cli\n{decl}\n{SIGNATURE} {{\n{body}\n}}\n")

    def emit(self):
        with tempfile.TemporaryDirectory() as tmp:
            folder = Path(tmp) / "bundle"
            run = subprocess.run([BATT, "emit-c", self.source, "-o", folder],
                                 cwd=self.work, capture_output=True, timeout=30)
            self.assertEqual(run.returncode, 0, run.stderr)
            return (folder / "main.c").read_text()

    def test_type_errors_use_batt_names(self):
        for ty, value in [
            ("u8", "true"), ("mut i64", "false"), ("mut Counter", "true"),
            ("ref [ref Counter]", "false"), ("idx", "true"), ("TextBuf", "false")
        ]:
            with self.subTest(ty=ty):
                self.program("struct Counter { n: u8 }", f"fix a: {ty} = {value}\nreturn 0")
                err = subprocess.run([BATT, "check", self.source], cwd=self.work,
                                     capture_output=True, text=True, timeout=10)
                self.assertEqual(err.returncode, 1)
                self.assertIn(f"expected {ty} [type.expected]", err.stderr)

    def test_read_only_locations(self):
        self.program("""struct Big { a: u64, b: u64, c: u64, d: u64 }
struct Pair { first: Big, second: Big }
fn get(p: ref Pair) -> u64 { return p.*.first.a }
fn Big.geta() -> u64 { return self.a }
fn read(p: ref Pair) -> u64 { return p.*.second.geta() }
fn from_array(a: ref [Big]) -> u64 {
    if len a == 0 { return 0 }
    return a[0].geta()
}
fn Big#bump() -> void { self.a += self.b }""", "return 0")
        code = self.emit()
        self.assertNotRegex(code, r"t_(?:Big|Pair) v\d+ =")
        self.assertIn("const t_Big *p0", code)
        self.assertRegex(code, r"b_Big_2egeta\(ctx, &\(")
        self.assertIn("(*p0)", code)

    def test_integer_expression_and_forward_range(self):
        self.program("""fn mix(h: i64, i: i64) -> i64 {
    return h * 31 + (i ^ -5) - 3
}""", """var total: i64 = 0
for i in 0..<10 { total = mix(total, i) }
return total as u8 or 0""")
        code = self.emit()
        mix = re.search(r"b_mix\([^;\n]+\) \{(.*?)\n}", code, re.S).group(1)
        self.assertNotRegex(mix, r"int64_t v\d+ =")
        self.assertRegex(mix, r"return .* \* .* \+ .* \^ .* - .*;")
        self.assertRegex(code, r"for \(int64_t (v\d+) = [^;]+; \1 != [^;]+; \+\+\1\)")
        self.assertNotIn("for (;;)", code)

    def test_stable_symbols_and_layout(self):
        (self.work / "leaf.bh").write_text("struct Part { n: u32 }\n")
        (self.work / "lib.bh").write_text("""use leaf
struct Public { part: leaf.Part, tail: u8 }
fn read(x: Public) -> u8 stores nothing returns nothing
""")
        lib = self.work / "lib.bt"
        lib.write_text("impl fn read(x: Public) -> u8 { return x.tail }\n")
        self.program("use lib\nuse leaf", """fix p = leaf.Part { n: 7 }
return lib.read(lib.Public { part: p, tail: 42 })""")
        original = self.emit()
        self.assertEqual(original, self.emit())
        lib.write_text("""struct Earlier { unrelated: u64 }
fn before() -> u8 { return 42 }
impl fn read(x: Public) -> u8 { return before() }
""")
        changed = self.emit()
        self.assertNotEqual(original, changed)
        for pattern in [r"struct t_leaf_3a_3aPart \{.*?\n};",
                        r"struct t_lib_3a_3aPublic \{.*?\n};",
                        r"uint8_t b_lib_3a_3aread\([^;]*\);",
                        r"uint8_t batt_entry\([^;]*?\) \{.*?\n}"]:
            with self.subTest(pattern=pattern):
                self.assertEqual(re.search(pattern, original, re.S).group(),
                                 re.search(pattern, changed, re.S).group())
        self.assertIn("t_leaf_3a_3aPart f0;", changed)
        self.assertIn("uint32_t f0;", changed)

    def test_instantiation_by_resolved_type(self):
        for ext in ("bh", "bt"):
            shutil.copy(ROOT / f"cases/standard/user-param/box.{ext}", self.work)
        self.program("""use box(Item = Private) as first
use box(Item = Private) as second
use box(Item = u8) as third
struct Private { n: u8 }""", """fix a: second.Box = first.make(Private { n: 20 })
fix b = third.make(22)
return second.get(a).n + third.get(b)""")
        code = self.emit()
        layouts = re.findall(r"struct (t_box_\w+Box) \{\s+(\w+) f0;\s+};", code)
        self.assertCountEqual([t for _, t in layouts], ["t_Private", "uint8_t"])
        for name in ("make", "get"):
            functions = re.findall(r" (b_box_\w+" + name + r")\([^;\n]*\) \{", code)
            self.assertEqual(len(functions), 2)
            self.assertEqual(len(set(functions)), 2)
        exe = self.work / "instances"
        subprocess.run([BATT, "build", self.source, "-o", exe], cwd=self.work,
                       check=True, timeout=30)
        result = subprocess.run([exe], cwd=self.work, capture_output=True, timeout=10)
        self.assertEqual((result.returncode, result.stdout, result.stderr), (42, b"", b""))
