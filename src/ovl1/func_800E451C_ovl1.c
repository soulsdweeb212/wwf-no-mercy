#include "common.h"

extern u8 D_80090B90[];
extern u8 D_800A8BD5[];
extern u8 *D_800F6134;

void func_800E451C_ovl1(void) {
    u8 *p = D_800F6134;
    u8 a = p[0x6B83];
    s32 b = *(s32 *)(p + 0x6B84);

    D_800A8BD5[0x77B] = a;
    *(s32 *)(D_80090B90 + 4) = b;
}
