#include "common.h"

/* identical to func_800208DC in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
extern f64 D_800562E0;
extern f64 D_800562E8;

/* Scales arg1 by the object's +0x44 rate, applies the D_800562E0/B8C8 bias and
 * truncates the result to a 16-byte multiple. */
s32 func_800341BC(void *arg0, s32 arg1) {
    return (s32) (f32) (((f64) ((f32) arg1 * (f32) *(s32 *)((u8 *)arg0 + 0x44)) / D_800562E0) + D_800562E8) & ~0xF;
}
