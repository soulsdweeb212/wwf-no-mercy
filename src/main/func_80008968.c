#include "common.h"

s32 func_80007F34(u8 *);
s32 func_80008720();
s32 func_80008824(s32);
s32 func_80008AEC(u8 *, s32, s32, s32, s32, s32);
u8 *func_8000A888(s32, s32);

s32 func_80008968(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    s32 temp_s0;
    s32 temp_s0_2;
    s32 var_s3;
    u8 *var_s2;
    s32 x;

    temp_s0 = func_80008720();
    var_s2 = func_8000A888(temp_s0, func_80008824(arg0));
    var_s3 = 0;
    x = arg2;
    if (*var_s2 != 0) {
        do {
            temp_s0_2 = func_80008AEC(var_s2, arg1, x, arg3, arg4, arg5);
            var_s2 = &var_s2[func_80007F34(var_s2)];
            if (arg5 & 2) {
                x -= temp_s0_2;
            } else {
                x += temp_s0_2;
            }
            var_s3 += temp_s0_2;
        } while (*var_s2 != 0);
    }
    return var_s3;
}
