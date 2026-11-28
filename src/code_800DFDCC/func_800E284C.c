#include "common.h"

typedef struct { f32 x, y, z; s32 w; } V4;
s32 func_800147DC(f32, f32);
void func_80010FD4(void *, s32);
void func_80010FC4(void *, s32, s32, s32);

void func_800E21B8(u8 *a, V4 *v) {
    V4 *p = v;
    if ((s16)func_800147DC(p->x, p->z) == 0) {
        p->y = 0;
    } else {
        p->y = 90.0f;
    }
    a += 0x1C;
    func_80010FD4(a, p->w);
    func_80010FC4(a, *(s32 *)&p->x, *(s32 *)&p->y, *(s32 *)&p->z);
}

extern f64 D_8014E268;
extern f64 D_8014E270;

f32 func_800E284C(f32 x) {
    while (x > D_8014E268) {
        x = x - D_8014E268;
    }
    while (x < 0.0f) {
        x = x + D_8014E270;
    }
    return x;
}
