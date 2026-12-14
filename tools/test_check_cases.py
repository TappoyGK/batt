from pathlib import Path
from subprocess import CompletedProcess
from tempfile import TemporaryDirectory
import unittest

from check_cases import load_cases, matches


class RunnerTests(unittest.TestCase):
    def test_missing_or_unpaired_cases_fail(self):
        with TemporaryDirectory() as directory:
            root = Path(directory)
            with self.assertRaises(ValueError):
                load_cases(root)
            (root / "entry").mkdir()
            (root / "entry" / "expect.json").write_text('{"x":"ok"}', encoding="utf-8")
            with self.assertRaises(ValueError):
                load_cases(root)

    def test_rejection_checks_status_code_location_and_output(self):
        path = Path("main.bt")
        message = "main.bt:4:12: out of range [lit.range]\n  |\n4 | 256\n  | ^^^\n"
        result = CompletedProcess([], 1, "", message)
        expected = "lit.range 4:12"
        self.assertTrue(matches(path, expected, result))
        for wrong in ["ok", "lit.range 4:13", "parse.body 4:12"]:
            self.assertFalse(matches(path, wrong, result))
        for wrong in [
            CompletedProcess([], 0, "", ""),
            CompletedProcess([], 2, "", message),
            CompletedProcess([], 1, "", message + message),
            CompletedProcess([], 1, "unexpected", message),
        ]:
            self.assertFalse(matches(path, expected, wrong))


if __name__ == "__main__":
    unittest.main()
