#include "common.h"

typedef struct { s32 x, y, z; } V3;
f32 func_8012E434(f32 *, void *);
void func_8012E578(void *, f32 *);
void func_8012EB34(void *, V3 *, f32 *);

s32 func_800EB970(u8 *arg0, u8 *arg1, f32 arg2, s32 *arg3, s32 arg4) {
    struct { f32 a[3]; V3 b; s32 c; } v;
    f32 d[10];
    f32 r;
    s32 t;

    if ((*(u16 *)(arg1 + 0x80) & 8) || (t = (arg4 == 1) | ((*(u16 *)(arg1 + 0x8A) >> 13) & 1))) {
        func_8012E578(arg1, v.a);
    } else {
        v.a[0] = 33.0f;
        *(s32 *)&v.a[1] = 0;
        v.a[2] = 33.0f;
        v.c = *(s32 *)(arg1 + 0x10C);
        v.b = *(V3 *)(arg1 + 0x120);
    }
    r = func_8012E434(v.a, arg0 + 0x120);
    func_8012EB34(arg0 + 0x120, &v.b, d);
    if (arg3 != NULL) {
        *arg3 = (s32)d[7];
    }
    return d[4] < r + arg2;
}
