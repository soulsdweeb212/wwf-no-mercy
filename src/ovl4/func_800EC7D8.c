#include "common.h"

#define F(p, t, o) (*(t *)((u8 *)(p) + (o)))
extern u8 D_80090B90[];
extern u8 D_8009FF78[];

s32 func_800EC7D8(void *arg0, void *arg1, s32 arg2) {
    s32 a3;
    s32 r;
    s16 *row;
    u8 *q;
    u8 *b;
    u8 *t;
    if (arg2 == 0) {
        a3 = F(arg0, s16, 0x30C);
        arg2 = F(arg0, s16, 0x308);
    } else {
        t = D_8009FF78 + 0x18;
        row = (s16 *)(t + F(arg0, s16, 0x9E) * 0x448);
        a3 = row[arg2];
    }
    b = D_80090B90 + 0x10;
    q = b + F(SLOT_PTR(void, F(arg1, SLOT_OF(void), 0x2E4)), s8, 1) * 0x2D0;
    r = ((q[a3 / 4] >> (6 - (a3 & 3) * 2)) & 3) + 1;
    return arg2 + r;
}
