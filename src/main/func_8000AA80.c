#include "common.h"

extern u8 *func_8000B530(void);
extern s32 func_8000A690(void);
extern void func_8001AC44(s32, void *);
extern s32 D_80047E90;
extern u8 D_80097FE0[];
extern u8 D_80097FE2[];
extern u8 func_800F4BAC[];

s8 func_8000AB9C(void) {
    u8 buf[0x40];
    func_8001AC44((s32)func_8000B530() + 0x31, buf);
    return *(s8 *)(buf + 0x3C);
}

s32 func_8000AB64(void) {
    return *(s32 *)(func_800F4BAC + 0x528 + func_8000B530()[0x4B] * 12);
}

s32 func_8000AAF4(void) {
    if (D_80047E90 == 0) {
        return *(s8 *)(D_80097FE0 + func_8000A690() * 0x114);
    }
    return *(s16 *)(func_800F4BAC + 0x524 + func_8000B530()[0x4B] * 12);
}

s32 func_8000AA80(void) {
    s32 v;
    if (D_80047E90 != 0) {
        v = *(u16 *)(func_8000B530() + 0x48);
        if (v < 0) {
            v = 0;
        } else if (v >= 0x1F8) {
            v = 0x1F3;
        }
        return v;
    }
    return *(u16 *)(D_80097FE2 + func_8000A690() * 0x114);
}
