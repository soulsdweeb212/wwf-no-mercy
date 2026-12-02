#include "common.h"

extern u8 D_8009FDEC[];

void func_800EC940(s32 arg0) {
    s16 *dst0;
    s16 *dst1;
    s16 *dst2;
    s32 i;
    u8 *base;
    u8 *p2;
    u8 *p1;

    i = 0;
    base = D_8009FDEC + 0xC;
    arg0 *= 8;
    p2 = base + 0x40;
    dst2 = (s16 *)(arg0 + p2);
    p1 = base + 0x20;
    dst1 = (s16 *)(arg0 + p1);
    dst0 = (s16 *)(arg0 + base);
    do {
        *dst0 = 0;
        *dst1 = 0;
        *dst2 = 0;
        dst2++;
        dst1++;
        i++;
        dst0++;
    } while (i < 4);
}
