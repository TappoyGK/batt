// 試験用の単一利用者の台帳。公開中の列と取引内の列を分ける。
#include "host.platform.h"
#include "platform.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

typedef struct { char log[18]; size_t n; } State;
struct Wheel_book_Book__Tx {
    Wheel_book_Book *db;
    State work;
};
struct Wheel_book_Book {
    State visible;
    Wheel_book_Book__Tx tx;
    bool active;
    const char *answers;
};

static Wheel_Text text(const char *s) {
    return (Wheel_Text){strlen(s), (const unsigned char *)s};
}

Wheel_book_Book__Tx *Wheel_book_Book__begin(Wheel_book_Book *db) {
    assert(!db->active);
    db->active = true;
    printf("begin ");
    db->tx = (Wheel_book_Book__Tx){db, db->visible};
    return &db->tx;
}

static void append(Wheel_book_Book__Tx *t, char key) {
    assert(t->db->active && t->work.n < sizeof(t->work.log) - 1);
    t->work.log[t->work.n++] = key;
    printf("%c ", key);
}

Wheel_Text__Exit Wheel_book_Book_mark(Wheel_Allocator *a, Wheel_book_Book__Tx *s, Wheel_Text key) {
    assert(key.bytes == 1 && key.data[0] >= 'A');
    size_t i = key.data[0] - 'A';
    assert(i < strlen(s->db->answers));
    append(s, key.data[0]);
    char answer = s->db->answers[i];
    bool failed = answer >= 'A' && answer <= 'Z';
    if (answer == 'n' || answer == 'N') return (Wheel_Text__Exit){.failed = failed};
    Wheel_Text response = answer == 'e' || answer == 'E' ? text("end")
                        : answer == 'b' || answer == 'B' ? text("bad") : key;
    return (Wheel_Text__Exit){failed, true, Wheel_Allocator__copyText(a, response)};
}

Wheel_Text__Exit Wheel_book_Book_seal(Wheel_Allocator *a, Wheel_book_Book__Tx *s) {
    append(s, '#');
    return (Wheel_Text__Exit){false, true, Wheel_Allocator__copyText(a, text("sealed"))};
}

Wheel_Outcome Wheel_book_Book__commit(Wheel_book_Book__Tx *s) {
    assert(s->db->active);
    s->db->visible = s->work;
    s->db->active = false;
    printf("commit ");
    return Wheel_Committed;
}

Wheel_Outcome Wheel_book_Book__rollback(Wheel_book_Book__Tx *s) {
    assert(s->db->active);
    s->db->active = false;
    printf("rollback ");
    return Wheel_RolledBack;
}

int main(void) {
    char replies[17];
    while (scanf("%16s", replies) == 1) {
        size_t n = strcmp(replies, "-") ? strlen(replies) : 0;
        Wheel_book_Book db = {.answers = replies};
        Wheel_Text keys[16];
        for (size_t i = 0; i < n; i++)
            keys[i] = (Wheel_Text){1, (const unsigned char *)"ABCDEFGHIJKLMNOP" + i};
        Wheel_Allocator *a = Wheel_Allocator__create();
        Wheel_Text__Exit result = Wheel_host__Entry_batch(a, &db, (Wheel_Texts){n, keys});
        assert(!db.active);
        printf("%s ", result.failed ? "fail" : "ret");
        if (result.defined) fwrite(result.value.data, 1, result.value.bytes, stdout);
        else printf("none");
        printf(" %s\n", db.visible.n ? db.visible.log : "-");
        Wheel_Allocator__destroy(a);
    }
}
