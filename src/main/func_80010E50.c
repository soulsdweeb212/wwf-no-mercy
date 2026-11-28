#include "common.h"

/* identical to buildEulerRotationMatrixDegrees in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
/*
 * Build a 4x4 rotation matrix `matrix` from Euler angles x/y/z given in
 * degrees (scaled by D_80047EC0 = pi/180), applying Z*Y*X in that order.
 */
f32 func_80034EF0(f32);
f32 func_80036460(f32);
extern f32 D_80047EC0;
void func_80010E50(f32 matrix[4][4], f32 x, f32 y, f32 z) {
 f32 sx, cx, sy, cy, sz, cz;
 x *= D_80047EC0; y *= D_80047EC0; z *= D_80047EC0;
 sx = func_80036460(x); cx = func_80034EF0(x); sy = func_80036460(y); cy = func_80034EF0(y); sz = func_80036460(z); cz = func_80034EF0(z);
 matrix[0][0] = cz * cy;
 matrix[0][1] = sz * cx + cz * sy * sx;
 matrix[0][2] = sz * sx - cz * sy * cx;
 matrix[0][3] = 0;
 matrix[1][0] = -sz * cy;
 matrix[1][1] = cz * cx - sz * sy * sx;
 matrix[1][2] = cz * sx + sz * sy * cx;
 matrix[1][3] = 0;
 matrix[2][0] = sy; matrix[2][1] = -cy * sx; matrix[2][2] = cy * cx; matrix[2][3] = 0;
 matrix[3][0] = 0; matrix[3][1] = 0; matrix[3][2] = 0; matrix[3][3] = 1;
}
