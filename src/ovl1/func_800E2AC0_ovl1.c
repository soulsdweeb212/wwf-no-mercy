#include "common.h"

s32 bcopy(s32, s32, s32);

void func_800E2AC0_ovl1(s32 arg0, s32 arg1) {
    bcopy(arg1, arg0, 0xB8);
    bcopy(arg1 + 0xB8, arg0 + 0xB8, 0x20);
}
