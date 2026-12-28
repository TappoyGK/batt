#pragma once
#include "wheel.h"
#include <stdint.h>

// What a header made from public declarations uses for ℕ, ℤ and Bool.

// An integer without bounds. If 'large' is NULL, it is 'small', and it always is if the number fits. The digits
// of the others are in base 1000000000, the lowest first.
typedef struct { bool negative; size_t len; const uint32_t *digits; } Wheel_Digits;
typedef struct { int64_t small; const Wheel_Digits *large; } Wheel_Int;

typedef struct { bool failed, defined; Wheel_Int value; } Wheel_Int__Exit;
typedef struct { bool failed, defined; bool value; } Wheel_Bool__Exit;
