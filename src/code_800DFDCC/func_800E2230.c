#include "common.h"

typedef struct { f32 x, y, z; s32 w; } V4;
s32 func_800147DC(f32, f32);
void func_80010FD4(void *, s32);
void func_80010FC4(void *, s32, s32, s32);

void func_800E21B8(u8 *a, V4 *v) {
    if ((s16)func_800147DC(v->x, v->z) == 0) {
        v->y = 0;
    } else {
        v->y = 90.0f;
    }
    a += 0x1C;
    func_80010FD4(a, v->w);
    func_80010FC4(a, *(s32 *)&v->x, *(s32 *)&v->y, *(s32 *)&v->z);
}

typedef struct { f32 x, y, z; u8 pad[0xB24 - 12]; } T;
extern T D_800A1200[];

void func_800E2230(V4 *o, s32 i) {
    o->x = -D_800A1200[i].x;
    o->y = D_800A1200[i].y;
    o->z = D_800A1200[i].z;
}

extern f64 D_8014E268;
extern f64 D_8014E270;

f32 func_800E284C(f32 x) {
    while (x > D_8014E268) {
        x = x - D_8014E268;
    }
    if (x < 0.0f) {
        do {
            x = x + D_8014E270;
        } while (x < 0.0f);
    }
    return x;
}
