#include "common.h"

s32 bcopy(s32, s32, s32);
s32 func_80005EC0(s32, s32, s32, s32);
s32 func_8000B530(s32, s32);
s32 func_8000B5E8(s32);
s32 func_8012460C_ovl5(s32);
s32 func_801247B4_ovl5(s32);

void func_801240D4_ovl5(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_v0;

    bcopy(arg0 + 0x268, func_8000B530(arg1, arg2), 0x4E);
    func_8012460C_ovl5(arg0);
    func_801247B4_ovl5(arg0);
    temp_v0 = func_8000B5E8(arg1);
    func_80005EC0(arg0 + 0x580, temp_v0, arg0 + 0xC58, temp_v0 + 0xB8);
}