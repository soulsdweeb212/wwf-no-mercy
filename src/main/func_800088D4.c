#include "common.h"

s32 func_80007F34(u8 *);
s32 func_80008594(u8 *, s32);
s32 func_80008720();
s32 func_80008824(s32);
u8 *func_8000A888(s32, s32);

s32 func_800088D4(s32 arg0, s32 arg1) {
    s32 temp_s0;
    s32 temp_s0_2;
    s32 var_s2;
    u8 *var_s1;

    temp_s0 = func_80008720();
    var_s1 = func_8000A888(temp_s0, func_80008824(arg0));
    var_s2 = 0;
    if (*var_s1 != 0) {
        do {
            temp_s0_2 = func_80008594(var_s1, arg1);
            var_s1 = &var_s1[func_80007F34(var_s1)];
            var_s2 += temp_s0_2;
        } while (*var_s1 != 0);
    }
    return var_s2;
}
