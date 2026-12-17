#include "common.h"

s32 func_80007F94(s32, s32);
s32 func_800DD740_ovl1(s32);

void func_800DD7E8_ovl1(s32 arg0, s32 arg1) {
    func_80007F94(arg0, func_800DD740_ovl1(arg1));
}
