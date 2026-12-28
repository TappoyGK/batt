#pragma once
#include "wheel.h"

Wheel_Allocator *Wheel_Allocator_create(void);
void Wheel_Allocator_destroy(Wheel_Allocator *allocator);
