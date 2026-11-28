#include "common.h"

/* identical to func_80020894 in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
extern f64 D_800562D0;
extern f64 D_800562D8;

/* Scales arg1 by the object's +0x44 rate and applies the D_800562D0/B8B8 bias. */
s32 func_80034174(void *arg0, s32 arg1) {
    return (s32) (f32) (((f64) ((f32) arg1 * (f32) *(s32 *)((u8 *)arg0 + 0x44)) / D_800562D0) + D_800562D8);
}
