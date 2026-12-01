#include "common.h"

s8 *func_80141A78_ovl3(s32, s8 *);
s8 *func_800E6DDC_ovl1(s32);

void func_80141D0C_ovl3(s32 arg0, s32 arg1) {
    func_80141A78_ovl3(arg0, func_800E6DDC_ovl1(0))[0] = arg1;
}
