#include "common.h"

#define F(p, t, o) (*(t *)((u8 *)(p) + (o)))
extern u8 D_8009FDEC[];
extern u8 D_800A5FB8[];
extern u8 D_8016AE14[];

void func_800EC940(s32 arg0) {
    s16 *var_a0;
    s16 *var_a1;
    s16 *var_a2;
    s32 var_a3;
    u8 *temp_v1;

    var_a3 = 0;
    temp_v1 = D_8009FDEC + 0xC;
    arg0 *= 8;
    var_a2 = (s16 *)(arg0 + (temp_v1 + 0x40));
    var_a1 = (s16 *)(arg0 + (temp_v1 + 0x20));
    var_a0 = (s16 *)(arg0 + temp_v1);
    do {
        *var_a0 = 0;
        *var_a1 = 0;
        *var_a2 = 0;
        var_a2++;
        var_a1++;
        var_a3++;
        var_a0++;
    } while (var_a3 < 4);
}

void func_800EC880(void *arg0, s32 arg1) {
    F(arg0, s16, 0x308) = arg1;
    F(arg0, s8, 0x304) = F(arg0, u16, 0x9E);
    if ((u32)(arg1 - 0x6B) < 5U) {
        arg1 += *(s32 *)(D_8016AE14 + F(arg0, s32, 0x3C) * 0xB4) * 5;
    }
    F(arg0, void *, 0x310) = D_800A5FB8 + 0x88 + arg1 * 36;
}
