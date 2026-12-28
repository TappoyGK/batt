#pragma once
// この動作例に渡す自然数だけを扱う。
typedef unsigned Wheel_Nat;
typedef enum { Left, Right } Move;
typedef enum { Saved, Full } Reply;
#include "game.tx.h"

typedef enum { Returned, StartFailed, Unconfirmed, Conflict, Violation } Status;
