#include "common.h"

/* identical to func_80017FF4 in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
extern void *D_80053414;
extern f64 D_80056050;
extern f64 D_80056058;

/* Scale arg0 by D_80053414's +0x40 field and convert it to a fixed-point value. */
s32 func_8002E724(s32 arg0) {
    return (s32) (f32) (((f64) ((f32) arg0 * (f32) *(s32 *)((s8 *)D_80053414 + 0x40)) / D_80056050) + D_80056058);
}
