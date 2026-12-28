// The functions of wheel.h and platform.h. Link it once with a program made by 'app'.
#include "platform.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct block {
    struct block *next;
    alignas(16) unsigned char data[];
} block;

struct Wheel_Allocator { block *first; };

[[noreturn]] static void without_memory(void) {
    fprintf(stderr, "out of memory\n");
    abort();
}

Wheel_Allocator *Wheel_Allocator__create(void) {
    Wheel_Allocator *allocator = calloc(1, sizeof *allocator);
    if (allocator == nullptr) without_memory();
    return allocator;
}

void *Wheel_Allocator__alloc(Wheel_Allocator *allocator, size_t count, size_t size) {
    if (count == 0 || size == 0) return nullptr;
    if (count > (SIZE_MAX - sizeof(block)) / size) without_memory();
    block *b = malloc(sizeof *b + count * size);
    if (b == nullptr) without_memory();
    b->next = allocator->first;
    allocator->first = b;
    return b->data;
}

Wheel_Text Wheel_Allocator__copyText(Wheel_Allocator *allocator, Wheel_Text text) {
    unsigned char *data = Wheel_Allocator__alloc(allocator, text.bytes, 1);
    if (text.bytes > 0) memcpy(data, text.data, text.bytes);
    return (Wheel_Text){ text.bytes, data };
}

void Wheel_Allocator__destroy(Wheel_Allocator *allocator) {
    for (block *b = allocator->first, *next; b != nullptr; b = next) {
        next = b->next;
        free(b);
    }
    free(allocator);
}
