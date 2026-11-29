#include "common.h"

s32 func_800173C0(s32);
s32 func_80017444(s32);
s32 func_800DA6D8_ovl1(s32, s32);
extern s32 D_800F297C;
extern s32 D_800F2980;

s32 func_800DA710_ovl1(s32 arg0) {
    s32 var_v0;

    if (arg0 != 0) {
        if (D_800F297C < 0) {
            D_800F297C = func_800173C0(0x400);
        }
        if (arg0 > 0) {
            D_800F2980 = arg0;
        }
        func_800DA6D8_ovl1(D_800F297C, D_800F2980);
        return 1;
    }
    var_v0 = 0;
    if (D_800F297C >= 0) {
        func_80017444(D_800F297C);
        var_v0 = -1;
        D_800F297C = -1;
    }
    return var_v0;
}