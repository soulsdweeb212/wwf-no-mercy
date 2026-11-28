#include "common.h"

/* identical to func_800137F0 in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
extern s16 D_8008D29C;
extern s16 D_8008D29E;

/* Set the global volume pair selected by mask arg0 (bit 0 = D_8008D29C, bit 1 =
 * D_8008D29E) to arg1. */
void func_800271E8(s32 arg0, s16 arg1) {
    if (arg0 & 1) {
        D_8008D29C = arg1;
    }
    if (arg0 & 2) {
        D_8008D29E = arg1;
    }
}
