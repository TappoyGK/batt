#pragma once
#include "wheel.h"

Wheel_Allocator *Wheel_Allocator__create(void);
void Wheel_Allocator__destroy(Wheel_Allocator *allocator);
