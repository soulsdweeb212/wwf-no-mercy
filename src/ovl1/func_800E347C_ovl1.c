#include "common.h"

s32 func_8000B4B8(s32, s32);
s32 func_8000B560(s32);
s32 func_800E28C8_ovl1(s32, s32);
s32 func_800E2A7C_ovl1(s32, s32);
extern s32 D_800F6134;

void func_800E347C_ovl1(void) {
    s32 temp_a1;
    s32 var_s0;
    s32 var_s1;
    s32 var_s2;
    s32 var_s3;
    s32 var_s4;

    var_s4 = D_800F6134;
    var_s2 = 1;
    var_s3 = 0x23F0;
    do {
        var_s0 = 0;
        var_s1 = var_s4;
loop_2:
        func_800E28C8_ovl1(var_s1, func_8000B4B8(var_s2, var_s0));
        var_s0 += 1;
        var_s1 += 0x44;
        if (var_s0 < 4) {
            goto loop_2;
        }
        temp_a1 = func_8000B560(var_s2);
        if (var_s2 >= 0x41) {
            func_800E2A7C_ovl1(D_800F6134 + var_s3, temp_a1);
        }
        var_s3 += 0xDC;
        var_s2 += 1;
        var_s4 += 0x114;
    } while (var_s2 < 0x54);
}