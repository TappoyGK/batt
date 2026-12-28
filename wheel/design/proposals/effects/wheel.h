#pragma once
#include <stdbool.h>
#include <stddef.h>

typedef struct Wheel_Output Wheel_Output;
typedef struct { size_t bytes; const unsigned char *data; } Wheel_Text;
typedef struct { size_t len; const Wheel_Text *items; } Wheel_Texts;
typedef struct { bool failed, defined; Wheel_Text value; } Wheel_Text_Exit;
typedef struct { bool failed, defined; Wheel_Texts value; } Wheel_Texts_Exit;

void *Wheel_allocate(Wheel_Output *out, size_t count, size_t size);
Wheel_Text Wheel_copyText(Wheel_Output *out, Wheel_Text text);
