#include "common.h"

extern u8 D_800F6124[];

void func_800E2B0C_ovl1(u8 *p) {
    s32 i;
    for (i = 0; i < 8; i++) {
        p[i] = D_800F6124[i];
    }
    p[i] = 0xA;
}
