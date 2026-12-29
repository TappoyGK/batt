#pragma once
#include "wheel.h"
#include <stdint.h>

// What a header made from public declarations uses for ℕ, ℤ, ℚ, Bool and Char.

// An integer without bounds. If 'large' is NULL, it is 'small', and it always is if the number fits. The digits
// of the others are in base 1000000000, the lowest first.
typedef struct { bool negative; size_t len; const uint32_t *digits; } Wheel_Digits;
typedef struct { int64_t small; const Wheel_Digits *large; } Wheel_Int;

// A rational number. From C it can have a common divisor or a negative denominator, but no denominator of zero.
// To C it has no common divisor, and the denominator is positive.
typedef struct { Wheel_Int numerator; Wheel_Int denominator; } Wheel_Rational;

typedef struct { bool failed, defined; Wheel_Int value; } Wheel_Int__Exit;
typedef struct { bool failed, defined; Wheel_Rational value; } Wheel_Rational__Exit;
typedef struct { bool failed, defined; bool value; } Wheel_Bool__Exit;

// A character is a Unicode scalar value: up to 0x10FFFF, but not from 0xD800 to 0xDFFF.
typedef struct { bool failed, defined; uint32_t value; } Wheel_Char__Exit;

// An integer whose declared bounds fit is the narrowest of these types, unsigned if it is never negative.
typedef struct { bool failed, defined; int8_t value; } Wheel_Int8__Exit;
typedef struct { bool failed, defined; int16_t value; } Wheel_Int16__Exit;
typedef struct { bool failed, defined; int32_t value; } Wheel_Int32__Exit;
typedef struct { bool failed, defined; int64_t value; } Wheel_Int64__Exit;
typedef struct { bool failed, defined; uint8_t value; } Wheel_UInt8__Exit;
typedef struct { bool failed, defined; uint16_t value; } Wheel_UInt16__Exit;
typedef struct { bool failed, defined; uint32_t value; } Wheel_UInt32__Exit;
