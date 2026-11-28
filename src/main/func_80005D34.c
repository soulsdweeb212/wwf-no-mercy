#include "common.h"

/* identical to func_8000439C in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
extern s8 D_8006353C[];
extern s8 D_8006353C[];
extern s8 D_800484F8[];
extern s8 D_800484FC[];

/* Absolute value of a float. */
f32 func_80003CF0(f32 x);

/* Marks slot i as active. */
void func_80005D34(s16 i) {
    if (D_8006353C[i] == 0) {
        D_8006353C[i] = 1;
    }
}

/* Clears slot i and invalidates its value. */

/* Resets the four slots to arg0 with an invalid value. */
