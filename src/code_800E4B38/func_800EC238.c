#include "common.h"

#define F(p, t, o) (*(t *)((u8 *)(p) + (o)))
extern u8 D_8009FDEC[];
extern u8 D_800A5FB8[];
extern u8 D_8016AE14[];
extern u8 D_80090B90[];
extern u8 D_8009FF78[];
extern s32 func_800EB6D4(void *, s32);
extern s32 func_8012E040(s32);

void func_800EC940(s32 arg0) {
    s16 *var_a0;
    s16 *var_a1;
    s16 *var_a2;
    s32 temp_a0;
    s32 var_a3;
    u8 *temp_v1;

    var_a3 = 0;
    temp_v1 = D_8009FDEC + 0xC;
    temp_a0 = arg0 * 8;
    var_a2 = (s16 *)(temp_a0 + (temp_v1 + 0x40));
    var_a1 = (s16 *)(temp_a0 + (temp_v1 + 0x20));
    var_a0 = (s16 *)(temp_a0 + temp_v1);
    do {
        *var_a0 = 0;
        *var_a1 = 0;
        *var_a2 = 0;
        var_a2 += 1;
        var_a1 += 1;
        var_a3 += 1;
        var_a0 += 1;
    } while (var_a3 < 4);
}

void func_800EC880(void *arg0, s32 arg1) {
    s32 v;
    F(arg0, s16, 0x308) = arg1;
    F(arg0, s8, 0x304) = F(arg0, u16, 0x9E);
    v = arg1 * 8;
    if ((u32)(arg1 - 0x6B) < 5U) {
        arg1 += *(s32 *)(D_8016AE14 + F(arg0, s32, 0x3C) * 0xB4) * 5;
        v = arg1 * 8;
    }
    F(arg0, void *, 0x310) = D_800A5FB8 + 0x88 + (v + arg1) * 4;
}

s32 func_800EC7D8(void *arg0, void *arg1, s32 arg2) {
    s32 a3;
    if (arg2 == 0) {
        a3 = F(arg0, s16, 0x30C);
        arg2 = F(arg0, s16, 0x308);
    } else {
        a3 = *(s16 *)(D_8009FF78 + 0x18 + F(arg0, s16, 0x9E) * 0x448 + arg2 * 2);
    }
    return arg2 + (((D_80090B90 + 0x10 + F(F(arg1, void *, 0x2E4), s8, 1) * 0x2D0)[a3 / 4] >> (6 - (a3 & 3) * 2)) & 3) + 1;
}

void func_800EC238(void *arg0, void *arg1) {
    u16 t;
    if (F(arg0, u16, 0x82) & F(arg1, u16, 0x82) & 0x3C5) {
        t = F(arg1, u16, 0x80);
        if (!(t & 1)) {
            if (t & 8) {
                if (!(t & 0x10)) {
                    if (func_8012E040(0x12C)) {
                        func_800EB6D4(arg1, 0x31);
                        F(arg1, s32, 0x18) = 4;
                    }
                }
            }
        }
    }
}
