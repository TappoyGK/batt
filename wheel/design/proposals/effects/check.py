"""公開宣言の読取範囲、作用の上限、別々にコンパイルした C の接続を検査する。"""
import argparse
from pathlib import Path
from shutil import copyfile
from subprocess import run
from tempfile import TemporaryDirectory

HERE = Path(__file__).resolve().parent


def check_sources(files):
    from generate import FILES, generate
    from check_effects import reject
    from check_names import reject as reject_module

    for n, needed in (("fs.effect.wh", 1), ("viewer.platform.wh", 2), ("main.entry.wh", 3)):
        subset = {k: files[k] for k in (*FILES[:needed], n)}
        assert generate(subset, n) == generate(files, n)
    extra = files["source.wh"].replace("f!readFile(path)",
        'let _: fs.WriteResult ≔ f!writeFile(path, "oops")\n    f!readFile(path)')
    reject("effect exceeds limit", generate, {**files, "source.wh": extra}, "source.wh")
    wrong = files["source.wh"].replace("f!readFile(path)", "f!readFile(42)")
    reject_module("type mismatch at Fs!readFile argument 1: ℤ", generate,
                  {**files, "source.wh": wrong}, "source.wh")
    wrong_receiver = second_files(files)
    entry = "main.entry.wh"
    wrong_receiver[entry] = wrong_receiver[entry].replace("load!(b;", "load!(a;")
    reject("effect exceeds limit", generate, wrong_receiver, entry)
    for header, body in (("source.spec.wh", "source.wh"), ("viewer.platform.wh", entry)):
        strict = files | {header: files[header].replace("\n    may fail", "")}
        assert generate(strict, header) == generate(files, header)
        # この試作は追加の出口検査を実装しない。そのまま転送できない組を検出する。
        try:
            generate(strict, body)
        except NotImplementedError as error:
            assert str(error) == "failure check required"
        else:
            raise AssertionError("unchecked failure")


def check_names_in_c(dst):
    """利用者の名前が、付属の型や関数と重ならない。"""
    from generate import generate
    for module, name in (("Text", "Exit"), ("Texts", "Exit"), ("Allocator", "alloc"), ("Allocator", "create")):
        file = f"{module}.effect.wh"
        source = f"type {name} ≔ A | B(Text)\neffect Fs\nfn Fs!get(p: Text): {name}\nfn Fs!put(p: Seq[Text]): Text\n"
        path = dst / f"{module}{name}.c"
        path.write_text('#include "platform.h"\n' + generate({file: source}, file).replace("#pragma once\n", ""))
        run(["clang", "-std=c23", "-Wall", "-Wextra", "-Werror", "-fsyntax-only", "-I", HERE, path], check=True)


def compile_objects(dst, sources, flags):
    run(["clang", "-std=c23", "-Wall", "-Wextra", "-Werror", *flags,
         "-I", dst / "include", "-I", HERE, "-c", *sources], cwd=dst, check=True)


def link(dst, objects, flags):
    run(["clang", *flags, *objects, "-o", "app"], cwd=dst, check=True)


def build(dst, files, sources, flags, compiled):
    headers = dst / "include"
    if compiled is None:
        from generate import APPLICATION, emit, emit_headers
        emit_headers(headers, files)
    else:
        # 実装の検査時は指定された生成物だけを使う。欠けたファイルを試作で補わない。
        headers.mkdir(parents=True)
        for name in ("fs.effect.h", "viewer.platform.h"):
            copyfile(compiled / "include" / name, headers / name)
    assert {p.name for p in headers.iterdir()} == {"fs.effect.h", "viewer.platform.h"}
    compile_objects(dst, sources, flags)

    if compiled is None:
        internal = dst / "internal"
        emit(internal, files, APPLICATION)
        compile_objects(dst, [HERE / "wheel.c", internal / "source.c", internal / "main.entry.c"], flags)
        objects = ["wheel.o", "source.o", "main.entry.o"]
    else:
        objects = sorted(compiled.glob("*.o"))
        if not objects:
            raise SystemExit(f"no application objects in {compiled}")
    link(dst, [*(p.with_suffix(".o").name for p in sources), *objects], flags)
    return objects


def check_disk(dst, objects, flags):
    def open_file(name, expected):
        r = run([dst / "app", dst, name], capture_output=True)
        assert (r.returncode, r.stdout, r.stderr) == expected, r

    open_file("absent", (0, b"", b"not found\n"))
    path = dst / "試料"
    for data in (b"", "A\0輪🌐".encode(), b"x" * 1048577):
        path.write_bytes(data)
        open_file(path.name, (0, data, b""))
    for data in (b"\xf0\x9f", b"\xc0\x80", b"\xed\xa0\x80", b"\xf4\x90\x80\x80"):
        path.write_bytes(data)
        open_file(path.name, (1, b"", b"read failed"))
    # 同じヘッダーで提供者だけを差し替え、同じ値を異なる出口で返す。
    mock = dst / "mock.c"
    mock.write_text("""#include "disk.h"
struct Wheel_fs_Fs { int state; };
static Wheel_fs_Fs instance;
Wheel_fs_Fs *Disk_create(const char *dir) { (void)dir; return &instance; }
void Disk_destroy(Wheel_fs_Fs *disk) { (void)disk; }
Wheel_fs_ReadResult__Exit Wheel_fs_Fs_readFile(Wheel_Allocator *allocator, Wheel_fs_Fs *disk, Wheel_fs_Path p) {
    (void)allocator; (void)disk; (void)p;
    return (Wheel_fs_ReadResult__Exit){true, true, {.tag = Wheel_fs_ReadResult__Case_NotFound}};
}
""")
    compile_objects(dst, [mock], flags)
    link(dst, ["mock.o", "viewer.o", *objects], flags)
    open_file("absent", (1, b"", b"not found\n"))


def write_files(files):
    changed = {n: s.replace("fs.ReadResult", "fs.WriteResult").replace("readFile", "writeFile")
               .replace("openFile", "saveFile").replace("path: fs.Path", "path: fs.Path, data: Text")
               .replace("path)", "path, data)") for n, s in files.items() if n != "fs.effect.wh"}
    changed["fs.effect.wh"] = files["fs.effect.wh"]
    return changed


def exit_files(files):
    changed = {n: s.replace("fs.ReadResult", "Seq[Text] or none")
               .replace("fs.Path", "Seq[Text]").replace("readFile", "readMany") for n, s in files.items()}
    changed["fs.effect.wh"] = "effect Fs\nfn Fs!readMany(paths: Seq[Text]): Seq[Text] or none\n    may fail\n"
    return changed


def second_files(files):
    sig = "fn openFile(a: fs.Fs, b: fs.Fs; path: fs.Path): fs.ReadResult !{b!readFile}"
    return files | {
        "viewer.platform.wh": f"use fs\n\nentry {sig}\n    may fail\n",
        "main.entry.wh": f"on viewer\nuse source\n\nimpl {sig} {{\n    source.load!(b; path)\n}}\n",
    }


CASES = {
    "read": (dict, ["disk.c", "viewer.c"]),
    "second": (second_files, ["second.c"]),
    "write": (write_files, ["disk.c", "writer.c"]),
    "exits": (exit_files, ["probe.c"]),
}


def prepare(directory, cases):
    # 各フォルダをそのまま wheel1 の入力にできる。ローカルの変更を上書きしない。
    for name, files in cases.items():
        dst = directory / name
        dst.mkdir(parents=True, exist_ok=True)
        if any(dst.iterdir()):
            if {p.name for p in dst.iterdir()} != set(files) or any(
                    (dst / n).read_text() != s for n, s in files.items()):
                raise SystemExit(f"unexpected contents in {dst}, choose a fresh directory")
        else:
            for filename, body in files.items():
                (dst / filename).write_text(body)
        print(dst)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    mode = parser.add_mutually_exclusive_group()
    mode.add_argument("--prepare", type=Path, help="各例の Wheel 入力だけを書き出す")
    mode.add_argument("--compiled", type=Path, help="指定されたヘッダーとオブジェクトを使い、試作で補わない")
    parser.add_argument("--case", choices=CASES, help="一例だけを扱う")
    parser.add_argument("--sanitize", action="store_true")
    args = parser.parse_args()
    flags = (["-O1", "-g", "-fsanitize=address,undefined", "-fno-sanitize-recover=all"]
             if args.sanitize else ["-O2"])
    selected = [args.case] if args.case else list(CASES)
    if args.compiled:
        # wheel1 の成果物は Python の試作や Wheel のソースを読まずに照合する。
        cases = dict.fromkeys(selected)
    else:
        from generate import EXAMPLES, FILES
        files = {n: (EXAMPLES / "platform" / n).read_text() for n in FILES}
        cases = {n: CASES[n][0](files) for n in selected}
        if args.prepare:
            prepare(args.prepare, cases)
            return
        check_sources(files)
    with TemporaryDirectory() as tmp:
        if not args.compiled:
            check_names_in_c(Path(tmp))
        for name, inputs in cases.items():
            dst = Path(tmp) / name
            compiled = args.compiled.resolve() / name if args.compiled else None
            objects = build(dst, inputs, [HERE / f for f in CASES[name][1]], flags, compiled)
            if name == "read":
                check_disk(dst, objects, flags)
            elif name == "write":
                run([dst / "app", dst], cwd=dst, check=True)
                assert (dst / "copy").read_bytes() == b"a\0b"
            else:
                run([dst / "app"], cwd=dst, check=True)
            print(f"OK: {name} ({compiled or 'Python prototype'})")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Run without -O so that assertions are checked.")
    main()
