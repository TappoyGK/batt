#pragma once
#include <stdbool.h>
#include <stddef.h>

typedef struct Wheel_Allocator Wheel_Allocator;
typedef struct { size_t bytes; const unsigned char *data; } Wheel_Text;
typedef struct { size_t len; const Wheel_Text *items; } Wheel_Texts;
typedef struct { bool failed, defined; Wheel_Text value; } Wheel_Text_Exit;
typedef struct { bool failed, defined; Wheel_Texts value; } Wheel_Texts_Exit;

void *Wheel_Allocator_alloc(Wheel_Allocator *allocator, size_t count, size_t size);
Wheel_Text Wheel_Allocator_copyText(Wheel_Allocator *allocator, Wheel_Text text);
