#include "common.h"

s32 func_800E75E0_ovl1(s32, s32);
extern u16 D_800F6850[];
extern u16 D_800F6EE4[];
extern u16 *D_8010665C;

void func_800E7B54_ovl1(u8 *arg0, u16 *arg1) {
    do {
        arg1[D_800F6850[*arg0++]] = D_800F6EE4[func_800E75E0_ovl1(*arg0, D_8010665C[*arg0] & 0xFFF)];
    } while (*arg0 != 0);
}
