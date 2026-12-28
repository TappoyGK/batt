// 別の公開宣言で、列の借用・返却と四つの出口を調べる。
#include "platform.h"
#include "viewer.platform.h"
#include <assert.h>
#include <string.h>

struct Wheel_fs_Fs { unsigned calls; };

Wheel_Texts_Exit Wheel_fs_Fs_readMany(Wheel_Arena *arena, Wheel_fs_Fs *self, Wheel_Texts paths) {
    unsigned step = self->calls++ % 4;
    if (step >= 2) return (Wheel_Texts_Exit){.failed = step == 3, .defined = false};
    Wheel_Text *items = Wheel_Arena_alloc(arena, paths.len, sizeof *items);
    for (size_t i = 0; i < paths.len; i++) items[i] = Wheel_Arena_copyText(arena, paths.items[i]);
    return (Wheel_Texts_Exit){step == 1, true, {paths.len, items}};
}

static Wheel_Texts_Exit run(Wheel_Arena *arena, Wheel_fs_Fs *disk) {
    unsigned char bytes[] = {'a', 0, 'b'};
    Wheel_Text paths[] = {{sizeof bytes, bytes}, {0, NULL}};
    Wheel_Texts_Exit result = Wheel_viewer_Entry_openFile(arena, disk, (Wheel_Texts){2, paths});
    memset(bytes, 0, sizeof bytes);
    return result;
}

static void check(Wheel_Texts_Exit r, unsigned step) {
    assert(r.failed == (step % 2 == 1));
    assert(r.defined == (step < 2));
    if (!r.defined) return;
    assert(r.value.len == 2);
    assert(r.value.items[0].bytes == 3 && !memcmp(r.value.items[0].data, "a\0b", 3));
    assert(r.value.items[1].bytes == 0);
}

int main(void) {
    Wheel_fs_Fs a = {0}, b = {0};
    Wheel_Arena *keep = Wheel_Arena_create();
    Wheel_Texts_Exit first = run(keep, &a);
    for (unsigned i = 0; i < 1000; i++) {
        Wheel_Arena *tmp = Wheel_Arena_create();
        check(run(tmp, &b), i % 4);
        Wheel_Arena_destroy(tmp);
    }
    assert(a.calls == 1 && b.calls == 1000);
    check(first, 0);
    Wheel_Arena_destroy(keep);
}
