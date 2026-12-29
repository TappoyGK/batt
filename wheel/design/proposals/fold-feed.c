// テスト専用。キーと応答を別に与え、同じキーへの二度の応答も区別する。
#include "host.platform.h"
#include "platform.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Wheel_port_Feed {
    const char *answers;
    size_t calls;
};

static Wheel_Text text(const char *s) {
    return (Wheel_Text){ strlen(s), (const unsigned char *)s };
}

static void show(Wheel_Text x) {
    fwrite(x.data, 1, x.bytes, stdout);
}

static Wheel_Text__Exit answer(Wheel_Allocator *allocator, Wheel_port_Feed *self,
                               Wheel_Text key, char op) {
    size_t i = self->calls++;
    assert(i < strlen(self->answers));
    printf("%c", op);
    show(key);
    putchar(' ');
    fflush(stdout);
    char c = self->answers[i];
    if (c == 'w') {  // 呼び出しの記録を出したところで応答を保留する。
        if (scanf(" %c", &c) != 1) abort();
    }
    bool failed = c >= 'A' && c <= 'Z';
    if (c == 'n' || c == 'N') return (Wheel_Text__Exit){ .failed = failed };
    char token[32];
    snprintf(token, sizeof token, "r%zu", i);
    const char *s = c == 'e' || c == 'E' ? "end" : c == 'b' || c == 'B' ? "bad" : token;
    return (Wheel_Text__Exit){ failed, true, Wheel_Allocator__copyText(allocator, text(s)) };
}

Wheel_Text__Exit Wheel_port_Feed_get(Wheel_Allocator *a, Wheel_port_Feed *s, Wheel_Text key) {
    return answer(a, s, key, 'g');
}

Wheel_Text__Exit Wheel_port_Feed_next(Wheel_Allocator *a, Wheel_port_Feed *s, Wheel_Text key) {
    return answer(a, s, key, 'n');
}

int main(void) {
    char mode, keys[65], replies[130];
    while (scanf(" %c %64s %129s", &mode, keys, replies) == 3) {
        size_t len = strcmp(keys, "-") == 0 ? 0 : strlen(keys);
        Wheel_Text items[64];
        for (size_t i = 0; i < len; ++i)
            items[i] = (Wheel_Text){ 1, (const unsigned char *)(keys + i) };
        Wheel_port_Feed feed = { strcmp(replies, "-") == 0 ? "" : replies, 0 };
        Wheel_Texts xs = { len, items };
        Wheel_Allocator *a = Wheel_Allocator__create();
        Wheel_Texts__Exit result = mode == 'a' ? Wheel_host__Entry_all(a, &feed, xs)
                                              : Wheel_host__Entry_until(a, &feed, xs);
        printf("%s ", result.failed ? "fail" : "ret");
        if (!result.defined) printf("none");
        else {
            putchar('[');
            for (size_t i = 0; i < result.value.len; ++i) {
                if (i) putchar(',');
                show(result.value.items[i]);
            }
            putchar(']');
        }
        putchar('\n');
        Wheel_Allocator__destroy(a);
    }
    return 0;
}
