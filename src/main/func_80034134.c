#include "common.h"

s32 func_80033AFC(s32, s32);
s32 func_80033B1C(s32);

void func_80034134(s32 arg0, s32 arg1) {
    func_80033B1C(arg1);
    func_80033AFC(arg1, arg0 + 0x14);
}
