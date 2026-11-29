#include "common.h"

#define F(p, t, o) (*(t *)((u8 *)(p) + (o)))
extern u8 D_8009FDEC[];
extern u8 D_800A5FB8[];
extern u8 D_8016AE14[];

void func_800EC940(s32 arg0);

void func_800EC880(void *arg0, s32 arg1) {
    F(arg0, s16, 0x308) = arg1;
    F(arg0, s8, 0x304) = F(arg0, u16, 0x9E);
    if ((u32)(arg1 - 0x6B) < 5U) {
        arg1 += *(s32 *)(D_8016AE14 + F(arg0, s32, 0x3C) * 0xB4) * 5;
    }
    F(arg0, void *, 0x310) = D_800A5FB8 + 0x88 + arg1 * 36;
}
