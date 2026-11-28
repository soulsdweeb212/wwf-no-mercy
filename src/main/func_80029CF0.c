#include "common.h"

#define F(p, o, t) (*(t *)((u8 *)(p) + (o)))

u8 *func_80029D20(u8 *arg0, u8 *arg1);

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

