#include "common.h"

extern s32 D_800F3B3C[];

void func_800DAC40_ovl1(s32 arg0, s32 *arg1, s32 *arg2) {
    s32 pad[1];

    arg1[0] -= D_800F3B3C[arg0 & 0xF];
    arg0 -= 3;
    arg1[1] += D_800F3B3C[arg0 & 0xF];
    arg0 -= 1;
    arg2[0] -= D_800F3B3C[arg0 & 0xF];
    arg0 -= 3;
    arg2[1] += D_800F3B3C[arg0 & 0xF];
}
