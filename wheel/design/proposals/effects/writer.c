// 別の入口で書き込みを許可した場合だけを試す。作業場所は検査専用の一時ディレクトリ。
#include "disk.h"
#include "platform.h"
#include "viewer.platform.h"
#include <assert.h>
#include <string.h>

int main(int argc, char **argv) {
    if (argc != 2) return 64;
    Wheel_fs_Fs *disk = Disk_create(argv[1]);
    Wheel_Allocator *allocator = Wheel_Allocator__create();
    Wheel_fs_Path file = {Wheel_fs_Path__Case_File, .as_File = {4, (const unsigned char *)"copy"}};
    Wheel_Text text = {3, (const unsigned char *)"a\0b"};
    Wheel_fs_WriteResult__Exit saved = Wheel_viewer__Entry_saveFile(allocator, disk, file, text);
    assert(saved.defined && !saved.failed && saved.value.tag == Wheel_fs_WriteResult__Case_Saved);
    file.as_File = (Wheel_Text){6, (const unsigned char *)"copy\0x"};
    Wheel_fs_WriteResult__Exit err = Wheel_viewer__Entry_saveFile(allocator, disk, file, (Wheel_Text){0});
    Disk_destroy(disk);
    assert(err.defined && err.failed && err.value.tag == Wheel_fs_WriteResult__Case_WriteError);
    assert(err.value.as_WriteError.bytes == 12 && !memcmp(err.value.as_WriteError.data, "write failed", 12));
    Wheel_Allocator__destroy(allocator);
}
