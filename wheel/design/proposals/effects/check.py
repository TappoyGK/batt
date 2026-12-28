"""公開宣言の読取範囲、作用の上限、別々にコンパイルした C の接続を検査する。"""
import argparse
from pathlib import Path
from subprocess import run
from tempfile import TemporaryDirectory

from generate import EXAMPLES, FILES, HERE, emit, generate
from check_effects import reject
from check_names import reject as reject_module


def check_sources(files):
    for n, needed in (("fs.effect.wh", 1), ("viewer.platform.wh", 2), ("main.entry.wh", 3)):
        subset = {k: files[k] for k in (*FILES[:needed], n)}
        assert generate(subset, n) == generate(files, n)
    extra = files["source.wh"].replace("f!readFile(path)",
        'let _: fs.WriteResult ≔ f!writeFile(path, "oops")\n    f!readFile(path)')
    reject("effect exceeds limit", generate, {**files, "source.wh": extra}, "source.wh")
    wrong = files["source.wh"].replace("f!readFile(path)", "f!readFile(42)")
    reject_module("type mismatch at Fs!readFile argument 1: ℤ", generate,
                  {**files, "source.wh": wrong}, "source.wh")


def build(dst, sources, flags):
    run(["clang", "-std=c23", "-Wall", "-Wextra", "-Werror", *flags,
         "-I", dst, "-I", HERE, HERE / "wheel.c", dst / "source.c", dst / "main.entry.c",
         *sources, "-o", dst / "app"], cwd=dst, check=True)


def check_disk(dst, files, flags):
    emit(dst, files)
    build(dst, [HERE / "disk.c", HERE / "viewer.c"], flags)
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
Wheel_fs_ReadResult_Exit Wheel_fs_Fs_readFile(Wheel_Allocator *allocator, Wheel_fs_Fs *disk, Wheel_fs_Path p) {
    (void)allocator; (void)disk; (void)p;
    return (Wheel_fs_ReadResult_Exit){true, true, {.tag = Wheel_fs_ReadResult_Case_NotFound}};
}
""")
    build(dst, [mock, HERE / "viewer.c"], flags)
    open_file("absent", (1, b"", b"not found\n"))


def check_write(dst, files, flags):
    changed = {n: s.replace("fs.ReadResult", "fs.WriteResult").replace("readFile", "writeFile")
               .replace("openFile", "saveFile").replace("path: fs.Path", "path: fs.Path, data: Text")
               .replace("path)", "path, data)") for n, s in files.items() if n != "fs.effect.wh"}
    changed["fs.effect.wh"] = files["fs.effect.wh"]
    emit(dst, changed)
    build(dst, [HERE / "disk.c", HERE / "writer.c"], flags)
    run([dst / "app", dst], cwd=dst, check=True)
    assert (dst / "copy").read_bytes() == b"a\0b"


def check_exits(dst, files, flags):
    changed = {n: s.replace("fs.ReadResult", "Seq[Text] or none")
               .replace("fs.Path", "Seq[Text]").replace("readFile", "readMany") for n, s in files.items()}
    changed["fs.effect.wh"] = "effect Fs\nfn Fs!readMany(paths: Seq[Text]): Seq[Text] or none\n"
    emit(dst, changed)
    build(dst, [HERE / "probe.c"], flags)
    run([dst / "app"], cwd=dst, check=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--sanitize", action="store_true")
    args = parser.parse_args()
    flags = (["-O1", "-g", "-fsanitize=address,undefined", "-fno-sanitize-recover=all"]
             if args.sanitize else ["-O2"])
    files = {n: (EXAMPLES / "platform" / n).read_text() for n in FILES}
    check_sources(files)
    with TemporaryDirectory() as tmp:
        check_disk(Path(tmp) / "disk", files, flags)
        check_write(Path(tmp) / "write", files, flags)
        check_exits(Path(tmp) / "exits", files, flags)
    print("OK: public headers, permissions, read, write, replacement, four exits, result lifetime")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Run without -O so that assertions are checked.")
    main()
