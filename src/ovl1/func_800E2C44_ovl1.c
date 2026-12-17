#include "common.h"

s32 bcopy(void *, s32, s32);
s32 func_80004EE8();
extern s32 D_800BD900;
extern s32 D_800F6134;

void func_800E2C44_ovl1(void) {
    bcopy(((s8 *)&D_800BD900 + 0x10), D_800F6134 + 0x6B67, 0x19);
    func_80004EE8();
}
