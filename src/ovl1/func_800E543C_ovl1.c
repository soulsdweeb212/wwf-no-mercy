#include "common.h"

s32 func_800E4BA4_ovl1();
s32 func_800E4BC8_ovl1();
s32 func_800E4E6C_ovl1(s32);
extern s32 D_80104BC8;

s32 func_800E543C_ovl1(s32 arg0) {
    func_800E4BA4_ovl1();
    D_80104BC8 = func_800E4E6C_ovl1(arg0);
    func_800E4BC8_ovl1();
    return D_80104BC8;
}
