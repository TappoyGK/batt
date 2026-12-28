#include "platform.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

// 試作では個々に確保し、同じ寿命の結果をまとめて返す。
typedef struct Block {
    struct Block *next;
    max_align_t alignment;
    unsigned char data[];
} Block;

struct Wheel_Output { Block *first; };

Wheel_Output *Wheel_open(void) {
    Wheel_Output *out = calloc(1, sizeof *out);
    if (!out) abort();
    return out;
}

void *Wheel_allocate(Wheel_Output *out, size_t count, size_t size) {
    if (!count || !size) return NULL;
    if (count > (SIZE_MAX - sizeof(Block)) / size) abort();
    Block *block = malloc(sizeof *block + count * size);
    if (!block) abort();
    block->next = out->first;
    out->first = block;
    return block->data;
}

Wheel_Text Wheel_copyText(Wheel_Output *out, Wheel_Text text) {
    unsigned char *data = Wheel_allocate(out, text.bytes, 1);
    if (text.bytes) memcpy(data, text.data, text.bytes);
    return (Wheel_Text){text.bytes, data};
}

void Wheel_drop(Wheel_Output *out) {
    while (out->first) {
        Block *block = out->first;
        out->first = block->next;
        free(block);
    }
    free(out);
}
