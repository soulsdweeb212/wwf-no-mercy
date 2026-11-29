#include "common.h"

extern u8 D_80097EC0[];

/* Bit arg0 of the bit array at D_80097EC0 + 0xC6. */
s32 func_800ECCA0_ovl1(s32 arg0) {
    return D_80097EC0[0xC6 + (arg0 >> 3)] & (1 << (arg0 & 7));
}
