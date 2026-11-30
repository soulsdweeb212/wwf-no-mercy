#include "common.h"

s32 bcopy(s32, s32, s32);
s32 func_80005EFC(s32, s32, s32, s32);
s32 func_8000B530(s32, s32);
s32 func_8000B5E8(s32);
s32 func_8012422C_ovl5(s32);
s32 func_801244B0_ovl5(s32);

void func_80124060_ovl5(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_v0;

    bcopy(func_8000B530(arg1, arg2), arg0 + 0x268, 0x4E);
    temp_v0 = func_8000B5E8(arg1);
    func_80005EFC(temp_v0, arg0 + 0x580, temp_v0 + 0xB8, arg0 + 0xC58);
    func_8012422C_ovl5(arg0);
    func_801244B0_ovl5(arg0);
}