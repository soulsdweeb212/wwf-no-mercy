#include "common.h"

s32 bcopy(s32, void *, s32);
extern s32 D_800BD900;
extern s32 D_800F6134;

void func_800E2C7C_ovl1(void) {
    bcopy(D_800F6134 + 0x6B67, ((s8 *)&D_800BD900 + 0x10), 0x19);
}
