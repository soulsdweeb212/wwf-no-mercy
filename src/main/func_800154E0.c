#include "common.h"

s32 func_8000CAA8(s32);
s32 func_8000D3F8(s32, s32);

void func_800154E0(s32 arg0, s32 arg1) {
    s32 var_s0;
    s32 var_s1;
    u32 var_s2;

    var_s2 = 0;
    var_s1 = arg0;
    var_s0 = arg1;
    do {
        func_8000CAA8(var_s0);
        func_8000D3F8(var_s1, var_s0);
        var_s1 += 0xDC;
        var_s2 += 1;
        var_s0 += 0x34;
    } while (var_s2 < 0x14U);
}
