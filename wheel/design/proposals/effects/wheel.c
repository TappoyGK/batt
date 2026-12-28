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

struct Wheel_Arena { Block *first; };

Wheel_Arena *Wheel_Arena_create(void) {
    Wheel_Arena *arena = calloc(1, sizeof *arena);
    if (!arena) abort();
    return arena;
}

void *Wheel_Arena_alloc(Wheel_Arena *arena, size_t count, size_t size) {
    if (!count || !size) return NULL;
    if (count > (SIZE_MAX - sizeof(Block)) / size) abort();
    Block *block = malloc(sizeof *block + count * size);
    if (!block) abort();
    block->next = arena->first;
    arena->first = block;
    return block->data;
}

Wheel_Text Wheel_Arena_copyText(Wheel_Arena *arena, Wheel_Text text) {
    unsigned char *data = Wheel_Arena_alloc(arena, text.bytes, 1);
    if (text.bytes) memcpy(data, text.data, text.bytes);
    return (Wheel_Text){text.bytes, data};
}

void Wheel_Arena_destroy(Wheel_Arena *arena) {
    while (arena->first) {
        Block *block = arena->first;
        arena->first = block->next;
        free(block);
    }
    free(arena);
}
