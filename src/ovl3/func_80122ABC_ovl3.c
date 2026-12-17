#include "common.h"

s32 func_800DD740_ovl1(s32);
s32 func_80122978_ovl3(s32 *, s32, s32, s32, s32, s32);

void func_80122ABC_ovl3(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    s32 sp18;

    sp18 = *arg0;
    func_80122978_ovl3(&sp18, arg1, arg2, func_800DD740_ovl1(arg3), arg4, arg5);
    *arg0 = sp18;
}
