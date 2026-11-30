#include "common.h"

s32 func_8000AE38(s32);
s32 func_8000AF08(s32);

s32 func_80137198_ovl3(void) {
    s32 var_s0;
    s32 var_s1;

    var_s1 = 0;
    var_s0 = 1;
    do {
        var_s1 += func_8000AF08(func_8000AE38(var_s0)) != 0;
        var_s0 += 1;
    } while (var_s0 < 0x41);
    return var_s1;
}