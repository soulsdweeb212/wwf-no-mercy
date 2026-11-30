#include "common.h"

s32 bcopy(s32, s32, s32);
s32 func_8000AE78(s32);
s32 func_8000B530(s32, s32);
s32 func_8000B5E8(s32);
extern s32 D_800F612C;
extern s32 D_80106148;
extern s32 D_80106618;

void func_8013C98C_ovl3(s32 arg0, s32 arg1) {
    s32 var_s0;
    s32 var_s0_2;
    s32 var_s0_3;
    s32 var_s1;
    s32 var_s1_2;
    s32 var_s2;
    s32 var_v0;
    s32 var_v0_2;

    var_s0 = 0;
    var_s1 = 0;
    do {
        if (arg0 < 0) {
            var_s2 = D_80106618 + var_s1;
        } else {
            var_s2 = func_8000B530(arg0, var_s0);
        }
        if (arg1 < 0) {
            var_v0 = D_80106618 + var_s1;
        } else {
            var_v0 = func_8000B530(arg1, var_s0);
        }
        bcopy(var_s2, var_v0, 0x4E);
        var_s0 += 1;
        var_s1 += 0x4E;
    } while (var_s0 < 4);
    if (arg0 >= 0) {
        var_s0_2 = func_8000B5E8(arg0);
    } else {
        var_s0_2 = D_80106148;
    }
    if (arg1 >= 0) {
        var_v0_2 = func_8000B5E8(arg1);
    } else {
        var_v0_2 = D_80106148;
    }
    bcopy(var_s0_2, var_v0_2, 0xD8);
    var_s1_2 = D_800F612C;
    if (arg0 >= 0) {
        var_s1_2 += func_8000AE78(arg0) * 0xA;
    }
    var_s0_3 = D_800F612C;
    if (arg1 >= 0) {
        var_s0_3 += func_8000AE78(arg1) * 0xA;
    }
    bcopy(var_s1_2, var_s0_3, 0xA);
}