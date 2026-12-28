#pragma once
#include <stdbool.h>
#include <stddef.h>

// What every C file that is linked with a wheel program can use.

// Memory that is freed all at once. The one who made an allocator destroys it.
typedef struct Wheel_Allocator Wheel_Allocator;

// UTF-8, of that many bytes, without a zero at the end. A zero is a character like any other.
typedef struct { size_t bytes; const unsigned char *data; } Wheel_Text;
typedef struct { size_t len; const Wheel_Text *items; } Wheel_Texts;

// How a call ended. The value is there only if 'defined'.
typedef struct { bool failed, defined; Wheel_Text value; } Wheel_Text__Exit;
typedef struct { bool failed, defined; Wheel_Texts value; } Wheel_Texts__Exit;

// NULL for nothing. It stops the program when there is no memory.
void *Wheel_Allocator__alloc(Wheel_Allocator *allocator, size_t count, size_t size);
Wheel_Text Wheel_Allocator__copyText(Wheel_Allocator *allocator, Wheel_Text text);
