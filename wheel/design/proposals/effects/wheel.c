#include "platform.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

// 一つの Block が一回の malloc に対応する。解放時に next をたどる。
typedef struct Block {
    struct Block *next;
    max_align_t alignment;
    unsigned char data[];
} Block;

struct Wheel_Allocator { Block *first; };

Wheel_Allocator *Wheel_Allocator__create(void) {
    Wheel_Allocator *allocator = calloc(1, sizeof *allocator);
    if (!allocator) abort();
    return allocator;
}

void *Wheel_Allocator__alloc(Wheel_Allocator *allocator, size_t count, size_t size) {
    if (!count || !size) return NULL;
    if (count > (SIZE_MAX - sizeof(Block)) / size) abort();
    Block *block = malloc(sizeof *block + count * size);
    if (!block) abort();
    block->next = allocator->first;
    allocator->first = block;
    return block->data;
}

Wheel_Text Wheel_Allocator__copyText(Wheel_Allocator *allocator, Wheel_Text text) {
    unsigned char *data = Wheel_Allocator__alloc(allocator, text.bytes, 1);
    if (text.bytes) memcpy(data, text.data, text.bytes);
    return (Wheel_Text){text.bytes, data};
}

void Wheel_Allocator__destroy(Wheel_Allocator *allocator) {
    while (allocator->first) {
        Block *block = allocator->first;
        allocator->first = block->next;
        free(block);
    }
    free(allocator);
}
