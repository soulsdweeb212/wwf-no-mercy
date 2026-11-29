#include "common.h"

typedef struct { f32 x, y, z; } V3;
s32 func_8012CB8C(void *, s32, s32, f32, s32, s32, s32, s32, s32, s32);
void func_80131BD0(void *, V3 *);

s32 func_8012C884(void *arg0, s32 arg1, V3 *arg2) {
    V3 v;
    s32 r;
    func_80131BD0(arg0, arg2);
    r = func_8012CB8C(arg0, 0, 0, 1.0f, 0, 0, 0, 0, arg1, 0);
    v.x = -arg2->x;
    v.y = -arg2->y;
    v.z = -arg2->z;
    func_80131BD0(arg0, &v);
    return r & 0xFFFF;
}


