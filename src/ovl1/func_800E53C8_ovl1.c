#include "common.h"

s32 func_800E4BA4_ovl1();
s32 func_800E4BC8_ovl1();
s32 func_800E52EC_ovl1(s32);
s32 osPfsInitPak(s32, s32 *, s32);
extern s32 D_800F6138;
extern s32 D_80104B60;
extern s32 D_80104BC8;

s32 func_800E53C8_ovl1(s32 arg0) {
    s32 temp_v0;
    s32 temp_v0_2;

    func_800E4BA4_ovl1();
    temp_v0 = osPfsInitPak(D_800F6138, &D_80104B60, arg0);
    D_80104BC8 = temp_v0;
    if (temp_v0 == 0xB) {
        temp_v0_2 = func_800E52EC_ovl1(arg0);
        if (temp_v0_2 != 0) {
            D_80104BC8 = temp_v0_2;
        }
    }
    func_800E4BC8_ovl1();
    return D_80104BC8;
}