#include "disk.h"
#include "platform.h"
#include "viewer.platform.h"
#include <stdio.h>
#include <string.h>

int main(int argc, char **argv) {
    if (argc != 3) return 64;
    Wheel_fs_Fs *disk = Disk_create(argv[1]);
    Wheel_Allocator *allocator = Wheel_Allocator__create();
    Wheel_fs_Path path = {Wheel_fs_Path__Case_File,
        .as_File = {strlen(argv[2]), (const unsigned char *)argv[2]}};
    Wheel_fs_ReadResult__Exit result = Wheel_viewer__Entry_openFile(allocator, disk, path);
    Disk_destroy(disk);

    // この入口の戻り型に or none はない。failed と値は独立に扱う。
    if (!result.defined) {
        Wheel_Allocator__destroy(allocator);
        return 70;
    }
    int status = result.failed ? 1 : 0;
    switch (result.value.tag) {
        case Wheel_fs_ReadResult__Case_Data: {
            Wheel_Text text = result.value.as_Data;
            if (text.bytes) fwrite(text.data, 1, text.bytes, stdout);
            break;
        }
        case Wheel_fs_ReadResult__Case_NotFound:
            fputs("not found\n", stderr);
            break;
        case Wheel_fs_ReadResult__Case_ReadError: {
            Wheel_Text text = result.value.as_ReadError;
            if (text.bytes) fwrite(text.data, 1, text.bytes, stderr);
            break;
        }
    }
    Wheel_Allocator__destroy(allocator);
    return status;
}
