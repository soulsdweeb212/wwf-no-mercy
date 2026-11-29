#include "common.h"

void func_800082A8(u16, u8, s32, s32 *);
u16 func_80008350(u8, s32, s32 *);
extern u8 D_800F6B6C[];

void func_800E77D8_ovl1(u16 *arg0, s32 arg1, s32 arg2) {
    s32 sp10;
    u16 *q;
    u8 *p;

    q = arg0;
    p = D_800F6B6C;
    sp10 = 0;
    do {
        if (arg2 != 0) {
            func_800082A8(*q, *p, arg1, &sp10);
        } else {
            *q = func_80008350(*p, arg1, &sp10);
        }
        if (arg2 != 0) {
            func_800082A8(*q >> 13, 3, arg1, &sp10);
        } else {
            *q |= (func_80008350(3, arg1, &sp10) & 7) << 13;
        }
        q++;
        p += 5;
    } while ((s32) q < (s32) (arg0 + 0xB0));
}
