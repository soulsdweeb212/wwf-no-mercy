#include "common.h"

/* identical to func_800D7A2C in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
/* Map a reaction bitmask to a 0..3 category, or -1. */
s32 func_80132EEC(s32 arg0) {
    if (arg0 & 0x800) {
        return 0;
    }
    if (arg0 & 0x100) {
        return 1;
    }
    if (arg0 & 0x400) {
        return 2;
    }
    return (arg0 & 0x200) ? 3 : -1;
}

/* Map the 0xF00 field of arg0 to a 0..8 category. */

s16 func_800D7690(void *, s32, s32);
s32 func_800D4198(s32);

/* Tick arg0's +0x18 countdown, adjusting it by two sub-checks; return 1 when it
 * expires and a reset is not requested. */

/* Map the 0xF00 field of arg0 to a 0..3 category, or -1. */
