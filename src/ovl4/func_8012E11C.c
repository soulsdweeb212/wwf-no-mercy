#include "common.h"

/* identical to func_800D3590 in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
f32 func_80003A3C(f32, f32);
f32 nw2Sqrtf(f32);
extern f64 D_800E6B98;
extern f64 D_800E6BA0;

typedef union { f32 f; s32 i; } NwFI;

/* Wrap angle arg0 to [-0x800, 0x800]. */
s32 func_8012E11C(s32 arg0) {
    s32 t;

    arg0 &= 0xFFF;
    t = arg0 & 0x800;
    if (t) {
        arg0 |= 0xFFFFF000;
    }
    return arg0;
}

/* XZ-plane distance and heading between arg0 and arg1; optionally write
 * {dx,dist,dz,angle} to arg2 and return the distance. */

/* As func_800D3890, returning only the heading angle. */
