// 同じ型の二実体を一度の入口呼び出しで渡す。公開宣言で許可したのは二番目だけ。
#include "platform.h"
#include "viewer.platform.h"
#include <assert.h>

struct Wheel_fs_Fs { unsigned reads; };

Wheel_fs_ReadResult_Exit Wheel_fs_Fs_readFile(
    Wheel_Allocator *allocator, Wheel_fs_Fs *self, Wheel_fs_Path path
) {
    (void)allocator;
    (void)path;
    self->reads++;
    return (Wheel_fs_ReadResult_Exit){false, true, {.tag = Wheel_fs_ReadResult_Case_NotFound}};
}

int main(void) {
    Wheel_fs_Fs a = {0}, b = {0};
    Wheel_Allocator *allocator = Wheel_Allocator_create();
    Wheel_fs_Path path = {.tag = Wheel_fs_Path_Case_File,
                          .as_File = {1, (const unsigned char *)"x"}};
    Wheel_fs_ReadResult_Exit r = Wheel_viewer_Entry_openFile(allocator, &a, &b, path);
    assert(a.reads == 0 && b.reads == 1);
    assert(r.defined && !r.failed && r.value.tag == Wheel_fs_ReadResult_Case_NotFound);
    Wheel_Allocator_destroy(allocator);
}
