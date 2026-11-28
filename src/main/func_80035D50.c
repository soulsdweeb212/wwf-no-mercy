#include "common.h"

/* identical to buildScaledRotationTranslationMatrix in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
/* Build a 4x4 row-major matrix: rotate by X/Y/Z Euler angles (in degrees,
 * scaled to radians by D_80053770), scale uniformly, and translate by
 * (tx,ty,tz). The three rotation sines/cosines are computed once and reused. */
f32 func_80034EF0(f32);
f32 func_80036460(f32);
extern f32 D_80053770;

void func_80035D50(f32 m[4][4], f32 x, f32 y, f32 z, f32 scale, f32 tx, f32 ty, f32 tz) {
    f32 sx, cx, sy, cy, sz, cz;
    x *= D_80053770;
    y *= D_80053770;
    z *= D_80053770;
    sx = func_80036460(x);
    cx = func_80034EF0(x);
    sy = func_80036460(y);
    cy = func_80034EF0(y);
    sz = func_80036460(z);
    cz = func_80034EF0(z);
    m[0][0] = cy * cz * scale;
    m[0][1] = cy * sz * scale;
    m[0][2] = -sy * scale;
    m[0][3] = 0.0f;
    m[1][0] = (sx * sy * cz - cx * sz) * scale;
    m[1][1] = (sx * sy * sz + cx * cz) * scale;
    m[1][2] = sx * cy * scale;
    m[1][3] = 0.0f;
    m[2][0] = (cx * sy * cz + sx * sz) * scale;
    m[2][1] = (cx * sy * sz - sx * cz) * scale;
    m[2][2] = cx * cy * scale;
    m[2][3] = 0.0f;
    m[3][0] = tx;
    m[3][1] = ty;
    m[3][2] = tz;
    m[3][3] = 1.0f;
}
