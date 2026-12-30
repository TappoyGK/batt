"""設計側の整数式コンパイラ（design/examples/compiler）を検査して C にし、動かした答えを設計側のモデルと比べる。

    python3 -B wheel/wheel1/check_example.py <wheel1 の実行ファイル>

wheel1 の検査に 30 秒ほどかかるので、日常検査には入れない。
比べるのは、到達する宣言、その命令列、診断の種類と位置。
"""
from pathlib import Path
import re
import subprocess
import sys
from tempfile import TemporaryDirectory

DESIGN = Path(__file__).resolve().parent.parent / "design"
sys.path.insert(0, str(DESIGN))
from examples.compiler.model import ROOT, Compiler  # noqa: E402

SOURCES = [p.read_text(encoding="utf-8") for p in sorted(ROOT.glob("*.txt"))] + [
    "Int main = a\nInt a = n + 2", "Int main = 20 - 3 - 2 * (x + 1)", "Int main = x\nBool x = true", "Int main =\t日", "", "Int main = main",
    "Int main = b\nInt a = b\nInt b = 3\nInt c = a", "Int main = 1\nInt main = 2", "Int main = (1 + ", "Bool main = true"]
SITE = r"Site \{ row ≔ (\d+), column ≔ (\d+) \}"
SIGNS = {"Add": "+", "Sub": "-", "Mul": "*"}


def quoted(text):
    return '"' + text.replace("\\", "\\\\").replace('"', '\\"').replace("\t", "\\t") + '"'


def package(folder):
    """それぞれのソースを埋め込んだ公開関数を加えた写し"""
    for name in ("syntax", "compiler"):
        for end in (".wh", ".spec.wh"):
            (folder / (name + end)).write_text((ROOT / (name + end)).read_text(encoding="utf-8"), encoding="utf-8")
    public, own = "use compiler\n", "use compiler\n"
    for i, source in enumerate(SOURCES):
        rows = ", ".join(quoted(x) for x in source.split("\n"))
        public += f"\nfn t{i}(): compiler.Build\n    failed ⇔ false\n"
        own += f"\nimpl fn t{i}(): compiler.Build ≔ compiler.compile([{rows}])\n"
    (folder / "samples.spec.wh").write_text(public, encoding="utf-8")
    (folder / "samples.wh").write_text(own, encoding="utf-8")


def spots(text):
    return {(int(a), int(b)) for a, b in re.findall(SITE, text)}


def instruction(text):
    word, rest = re.match(r"(\w+)(?:\((.*)\))?$", text).groups()
    if word == "Push":
        return "push", rest.strip('"')
    if word == "Read":
        return "input", rest.strip('"')
    if word == "Call":
        return "call", *spots(rest)
    return (SIGNS[rest],) if word == "Apply" else ("ret",)


def told(out):
    """wheel が表示した値から、到達する宣言、命令列、診断の位置"""
    problems = re.search(r"problems ≔ \{(.*?)\}, names ≔", out)[1]
    if out.startswith("ret Rejected("):
        return None, problems
    live = spots(re.search(r"live ≔ \{(.*?)\}, code ≔", out)[1])
    code = {}
    for row, column, body in re.findall(SITE + r" ↦ \[(.*?)\](?=, Site|\})", out[out.index("code ≔"):]):
        code[int(row), int(column)] = tuple(instruction(x) for x in re.findall(r"\w+(?:\((?:[^()\"]|\"[^\"]*\")*\))?", body))
    return (live, code), problems


KINDS = {"Duplicate": "duplicate", "Undefined": "undefined", "WrongType": "wrong type", "MissingEntry": "missing entry", "EntryType": "entry type"}


def compared(source, out):
    model, _ = Compiler().compile(source, full=True)
    found, problems = told(out)
    if found is None:
        kinds = [x.rule for x, _ in model.diagnostics]
        assert kinds, "モデルは受理する"
        for word, rule in KINDS.items():
            assert (word in re.findall(r"(\w+)", problems)) == (rule in kinds), (word, problems, kinds)
    else:
        assert not model.diagnostics, model.diagnostics
        assert found == (set(model.live), {k: tuple(v) for k, v in model.code.items()}), (found, model.live, model.code)


def main():
    wheel = Path(sys.argv[1]).resolve()
    with TemporaryDirectory() as root:
        folder = Path(root) / "p"
        folder.mkdir()
        package(folder)
        done = subprocess.run([wheel, "emit", folder], capture_output=True, text=True)
        assert done.returncode == 0, done.stderr[-500:]
        (Path(root) / "x.c").write_text(done.stdout, encoding="utf-8")
        subprocess.run(["clang", "-std=c23", "-O1", "-w", Path(root) / "x.c", "-o", Path(root) / "x"], check=True)
        bad = 0
        for i, source in enumerate(SOURCES):
            ran = subprocess.run([Path(root) / "x", f"samples.t{i}"], capture_output=True, text=True)
            try:
                assert ran.returncode == 0, ran.stderr
                compared(source, ran.stdout.strip())
            except (AssertionError, TypeError, KeyError) as err:
                bad += 1
                print(repr(source), "が違う:", str(err)[:600])
    print(f"wheel1 example: 設計側のコンパイラで {len(SOURCES)} 件のソース、違い {bad}")
    return bad > 0


if __name__ == "__main__":
    raise SystemExit(main())
