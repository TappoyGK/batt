// 数えるためのビルドでだけ、二つの版の malloc、calloc、free の代わりに使う。
//   -Dmalloc=count_malloc -Dcalloc=count_calloc -Dfree=count_free
// 終了時に、確保の回数、確保したバイト数の合計、同時に生きていたバイト数の最大を標準エラーに出す。
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct { alignas(16) size_t size; } Head;
static size_t times, bytes, live, most;

static void report(void) { fprintf(stderr, "%zu %zu %zu\n", times, bytes, most); }

void *count_malloc(size_t size) {
    if (times++ == 0) atexit(report);
    Head *h = malloc(sizeof *h + size);
    if (h == nullptr) abort();
    h->size = size;
    bytes += size, live += size;
    most = live > most ? live : most;
    return h + 1;
}

void *count_calloc(size_t count, size_t size) { return memset(count_malloc(count * size), 0, count * size); }

void count_free(void *p) {
    if (p == nullptr) return;
    Head *h = (Head *)p - 1;
    live -= h->size;
    free(h);
}
