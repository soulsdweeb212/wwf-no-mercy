#include "common.h"

#define F(p, t, o) (*(t *)((u8 *)(p) + (o)))
void func_80029470();
extern s32 D_8008D2A0;
f32 func_80036460(f32);

s32 func_800297AC(void *a, void *b, s32 c, s32 d, s32 e, s32 f);

f32 func_80028E74(void *a) {
    s32 t = F(a, u16, 0xAA) - F(a, u8, 0xB6);
    f32 r;
    if (t <= 0) {
        r = 0.0f;
    } else {
        r = func_80036460((f32)t * F(a, f32, 0xDC)) * F(a, f32, 0x20);
        F(a, f32, 0x68) = r;
    }
    return r;
}

