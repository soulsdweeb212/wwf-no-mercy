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


extern s32 D_8008D284;
extern u8 *D_8008D28C;

