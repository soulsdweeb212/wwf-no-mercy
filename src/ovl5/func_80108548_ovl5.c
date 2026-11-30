#include "common.h"

s32 func_800173C0(s16);
s32 func_800278E4(s32, u32);

void func_80108548_ovl5(s16 arg0, u32 arg1) {
    s32 temp_a0;
    u32 var_s0;

    var_s0 = arg1;
    temp_a0 = func_800173C0(arg0);
    if (var_s0 >= 0x101U) {
        var_s0 = 0x80;
    }
    func_800278E4(temp_a0, var_s0);
}