#include "common.h"

#define F(p, o, t) (*(t *)((u8 *)(p) + (o)))

u8 *func_80029D20(u8 *arg0, u8 *arg1) {
    u8 v = *arg1++;
    F(arg0, 0xB8, u8) = v;
    if (v != 0) {
        F(arg0, 0x50, f32) = F(arg0, 0x2C, f32);
    }
    return arg1;
}

u8 *func_80029CF0(u8 *arg0, u8 *arg1) {
    s32 v = *arg1++;
    if (v & 0x80) {
        v = *arg1++ | ((v & 0x7F) << 8);
    }
    F(arg0, 0xAE, s16) = v;
    return arg1;
}

extern s32 D_8008D284;
extern u8 *D_8008D28C;
void func_80029C70(s32 arg0, s32 arg1, s32 arg2) {
    s32 i = 0;
    u8 *p = D_8008D28C;
    s32 n = D_8008D284;
    if (n > 0) {
        do {
            if (*(s32 *)(p + 0x44) == arg0) {
                *(s32 *)p = (*(s32 *)p & arg1) | arg2;
            }
            i++;
            p += 0x13C;
        } while (i < n);
    }
}

u8 *func_8002A084(u8 *arg0, u8 *arg1) {
    s32 v = *arg1++;
    if (v >= 0x80) {
        v &= 0x7F;
        v <<= 8;
        v |= *arg1++;
    }
    F(arg0, 0xAC, s16) = v;
    return arg1;
}
