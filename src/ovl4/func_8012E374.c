#include "common.h"

s32 func_8012E0DC(s32);
f32 func_8012E158(s32);
f32 func_80034EF0(f32);
f32 func_80036460(f32);
typedef struct { f32 x, y, z; } V3;

void func_8012E374(V3 *a, V3 *b, s32 ang, V3 *out) {
    V3 o;
    f32 s, c, bx, bz, t0, t1, t2;
    if (a == NULL) {
        o.x = 0.0f;
        o.z = 0.0f;
    } else {
        o.x = a->x;
        o.z = a->z;
    }
    s = func_80034EF0(func_8012E158(ang));
    c = func_80036460(func_8012E158(ang));
    bx = b->x;
    bz = b->z;
    t0 = bx * s;
    t1 = bz * c;
    t2 = bx * c;
    out->x = o.x + (t0 + t1);
    out->z = o.z + (bz * s - t2);
}
