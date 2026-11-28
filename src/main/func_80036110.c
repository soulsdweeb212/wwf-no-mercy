#include "common.h"

/* identical to func_8001C580 in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
extern u32 D_80053780;

/* Advance the pseudo-random sequence and return the new value. */
u32 func_80036110(void) {
    s32 t = D_80053780 * 4;
    return D_80053780 = (u32)((t + 2) * (t + 3)) >> 2;
}
