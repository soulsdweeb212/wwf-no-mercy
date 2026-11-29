#include "common.h"

s32 func_800E4BA4_ovl1();
s32 func_800E4BC8_ovl1();
s32 func_800E4BEC_ovl1();
s32 func_800E4E1C_ovl1(s32);
s32 func_800E547C_ovl1();
s32 func_800E54D8_ovl1(s32);
s32 func_800E5534_ovl1();
extern s32 D_80104BC8;

s32 func_800E5660_ovl1(s32 arg0) {
    s32 temp_v0;
    s32 temp_v0_2;

    func_800E5534_ovl1();
    func_800E4BA4_ovl1();
    temp_v0 = func_800E4E1C_ovl1(0);
    D_80104BC8 = temp_v0;
    if (temp_v0 == 0) {
        temp_v0_2 = func_800E54D8_ovl1(arg0);
        D_80104BC8 = temp_v0_2;
        if (temp_v0_2 == 0) {
            D_80104BC8 = func_800E547C_ovl1();
        }
    }
    func_800E4BC8_ovl1();
    func_800E4BEC_ovl1();
    return D_80104BC8;
}