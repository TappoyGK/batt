"""Build and execute all Batt examples in the specification with their surrounding declarations."""

from pathlib import Path
import re
import subprocess
import tempfile
import unittest
from test_platform import BATT, ROOT, SIGNATURE


class DocumentationTests(unittest.TestCase):
    def test_specification_examples(self):
        blocks = re.findall(r"^```batt\n([\s\S]*?)\n```$",
                            (ROOT / "docs/spec.md").read_text(encoding="utf-8"), re.M)
        self.assertEqual(len(blocks), 17)
        with tempfile.TemporaryDirectory() as temp:
            directory = Path(temp)
            (directory / "math.bh").write_text(blocks[1])
            (directory / "math.bt").write_text(blocks[2])
            (directory / "option.bh").write_text(blocks[15])
            (directory / "input").write_text("鈴", encoding="utf-8")

            def program(text, code):
                source = directory / "main.bt"
                source.write_text(text, encoding="utf-8")
                app = directory / "app"
                build = subprocess.run([BATT, "build", source, "--force", "-o", app],
                                       cwd=directory, capture_output=True, timeout=30)
                self.assertEqual(build.returncode, 0, build.stderr)
                run = subprocess.run([app], cwd=directory, capture_output=True, timeout=10)
                self.assertEqual((run.returncode, run.stdout, run.stderr), (code, b"", b""))

            for i in (0, 3):
                program(blocks[i], 7)

            headers = "\n".join([
                "platform std:cli", "use option(Item = u8) as values", blocks[16],
                "enum Token { Number(u8), Name(text), End }", blocks[4], blocks[6],
                *blocks[7:13], SIGNATURE + " {",
            ])
            examples = "\n".join([
                blocks[5], "if a != 4 || b != 2 || c != 260 { return 1 }",
                "if shared_value() != 1 { return 2 }",
                "if token_value(Token.Number(19)) != 19 { return 3 }",
                "if first_or_zero([]) != 0 { return 4 }",
                "if skip_zero([0, 0, 7]) != 2 { return 5 }",
                'fix s = load(#io, "input") or fail',
                'if s != "source=鈴" { return 6 }',
                "var count = Counter { n: 41 }", "count#step()",
                "{", 'var buf = textbuf "ab"', blocks[13],
                'if old != "ab" || buf.text() != "abXab" { return 7 }', "}",
                blocks[14], "if saved.text() != key || key == buf.text() { return 8 }",
                "fix block = Block { child: blocks.Option.None }",
                "fix option_value = values.Option.Some(count.get())",
                "return match option_value {", "values.Option.None => 9",
                "values.Option.Some(n) => n", "}", "}",
            ])
            program(headers + "\n" + examples, 42)


if __name__ == "__main__":
    unittest.main()
