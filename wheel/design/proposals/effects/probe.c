// 別の公開宣言で、列の借用・返却と四つの出口を調べる。
#include "platform.h"
#include "viewer.platform.h"
#include <assert.h>
#include <string.h>

struct Wheel_fs_Fs { unsigned calls; };

Wheel_Texts__Exit Wheel_fs_Fs_readMany(Wheel_Allocator *allocator, Wheel_fs_Fs *self, Wheel_Texts paths) {
    unsigned step = self->calls++ % 4;
    if (step >= 2) return (Wheel_Texts__Exit){.failed = step == 3, .defined = false};
    Wheel_Text *items = Wheel_Allocator__alloc(allocator, paths.len, sizeof *items);
    for (size_t i = 0; i < paths.len; i++) items[i] = Wheel_Allocator__copyText(allocator, paths.items[i]);
    return (Wheel_Texts__Exit){step == 1, true, {paths.len, items}};
}

static Wheel_Texts__Exit run(Wheel_Allocator *allocator, Wheel_fs_Fs *disk) {
    unsigned char bytes[] = {'a', 0, 'b'};
    Wheel_Text paths[] = {{sizeof bytes, bytes}, {0, NULL}};
    Wheel_Texts__Exit result = Wheel_viewer__Entry_openFile(allocator, disk, (Wheel_Texts){2, paths});
    memset(bytes, 0, sizeof bytes);
    return result;
}

static void check(Wheel_Texts__Exit r, unsigned step) {
    assert(r.failed == (step % 2 == 1));
    assert(r.defined == (step < 2));
    if (!r.defined) return;
    assert(r.value.len == 2);
    assert(r.value.items[0].bytes == 3 && !memcmp(r.value.items[0].data, "a\0b", 3));
    assert(r.value.items[1].bytes == 0);
}

int main(void) {
    Wheel_fs_Fs a = {0}, b = {0};
    Wheel_Allocator *keep = Wheel_Allocator__create();
    Wheel_Texts__Exit first = run(keep, &a);
    for (unsigned i = 0; i < 1000; i++) {
        Wheel_Allocator *tmp = Wheel_Allocator__create();
        check(run(tmp, &b), i % 4);
        Wheel_Allocator__destroy(tmp);
    }
    assert(a.calls == 1 && b.calls == 1000);
    check(first, 0);
    Wheel_Allocator__destroy(keep);
}
