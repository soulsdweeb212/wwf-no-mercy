#include "common.h"

/* identical to func_80003CF0 in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
extern s8 D_800484F4[];
extern s8 D_800484F8[];
extern s8 D_800484FC[];

/* Absolute value of x. */
f32 func_8012E0F0(f32 x) {
    if (x >= 0.0) {
        return x;
    }
    return -x;
}

/* Mark slot i active. */

/* Deactivate slot i and invalidate its cached value. */

/* Initialize the four slots with the given kind byte. */
