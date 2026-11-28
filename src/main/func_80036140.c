#include "common.h"

/* identical to func_8001BB50 in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
void func_80038820(void *);
/* Builds a 4x4 X/Y/Z Euler rotation matrix in the caller's buffer. The angles
 * are converted from degrees to radians using D_80053790, and the identity is
 * written before the upper-left 3x3 rotation. */
f32 func_80034EF0(f32);
f32 func_80036460(f32);
void func_80038820(void *);
extern f32 D_80053790;

void func_80036140(f32 m[4][4], f32 x, f32 y, f32 z) {
    f32 sx, cx, sy, cy, sz, cz;
    x *= D_80053790;
    y *= D_80053790;
    z *= D_80053790;
    sx = func_80036460(x);
    cx = func_80034EF0(x);
    sy = func_80036460(y);
    cy = func_80034EF0(y);
    sz = func_80036460(z);
    cz = func_80034EF0(z);
    func_80038820(m);
    m[0][0] = cy * cz;
    m[0][1] = cy * sz;
    m[0][2] = -sy;
    m[1][0] = sx * sy * cz - cx * sz;
    m[1][1] = sx * sy * sz + cx * cz;
    m[1][2] = sx * cy;
    m[2][0] = cx * sy * cz + sx * sz;
    m[2][1] = cx * sy * sz - sx * cz;
    m[2][2] = cx * cy;
}
