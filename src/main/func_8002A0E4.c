#include "common.h"

u8 *func_8002A1E0(u8 *obj, u8 *p);

void func_8002A174(u8 *obj, u8 *p);

extern f64 D_80055F38;

u8 *func_8002A0E4(u8 *obj, u8 *p) {
    s32 v = *p++;
    f32 f;
    if (v & 0x80) {
        v |= ~0xFF;
    }
    f = (f32)((f64)(f32)v / D_80055F38);
    *(f32 *)(obj + 0x30) = (*(f32 *)(obj + 0x30) - *(f32 *)(obj + 0x90)) + f;
    *(f32 *)(obj + 0x90) = f;
    return p;
}

s8 func_800293DC(u8);

