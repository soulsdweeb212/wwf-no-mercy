#include "common.h"

s32 bcopy(s32, s32 *, s32);
extern s32 D_800F6134;
extern s32 D_801582C8;

void func_800E4420_ovl1(void) {
    bcopy(D_800F6134 + 0x6BD0, &D_801582C8, 0x60);
}
