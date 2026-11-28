#include "common.h"

/* identical to func_8001BCD8 in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
void func_80038820(void *);
/* Builds a 4x4 rotation matrix for X/Y/Z Euler angles. The angles are scaled by
 * D_80053790 (degrees -> radians), the identity is written first, then the
 * upper-left 3x3 rotation, and the result is converted to the caller's buffer. */
f32 func_80034EF0(f32);
f32 func_80036460(f32);
extern f32 D_80053790;
void func_80038880(void *, void *);
void func_80038820(void *);

void func_800362C8(void *out, f32 angleX, f32 angleY, f32 angleZ) {
    f32 sx, cx, sy, cy, sz, cz;
    f32 m[4][4];
    void *mp = m;
    f32 rx = angleX * D_80053790;
    f32 ry = angleY * D_80053790;
    f32 rz = angleZ * D_80053790;

    sx = func_80036460(rx); cx = func_80034EF0(rx);
    sy = func_80036460(ry); cy = func_80034EF0(ry);
    sz = func_80036460(rz); cz = func_80034EF0(rz);
    func_80038820(mp);
    m[0][0] = cy * cz;                m[0][1] = cy * sz;                m[0][2] = -sy;
    m[1][0] = sx * sy * cz - cx * sz; m[1][1] = sx * sy * sz + cx * cz; m[1][2] = sx * cy;
    m[2][0] = cx * sy * cz + sx * sz; m[2][1] = cx * sy * sz - sx * cz; m[2][2] = cx * cy;
    func_80038880(mp, out);
}
