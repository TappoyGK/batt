#pragma once

// What a header made from a transaction (.tx.wh) uses for how it ended. The provider returns Wheel_Unknown if it
// cannot tell; the program then stops, and neither ends the transaction again nor runs it again.
typedef enum { Wheel_Committed, Wheel_RolledBack, Wheel_Unknown } Wheel_Outcome;
