#include "common.h"

s32 func_8010A89C_ovl3(s32, s32);

s32 func_8010A908_ovl3(s32 arg0) {
    s32 var_s0;

    var_s0 = 0;
loop_1:
    if (func_8010A89C_ovl3(arg0, var_s0) != 0) {
        var_s0 += 1;
        if (var_s0 >= 4) {
            return -1;
        }
        goto loop_1;
    }
    return var_s0;
}