#include "common.h"

s32 func_800E7558_ovl1(s32, s32);
s32 func_800E75E0_ovl1(s32, s32);
extern u16 D_800F6EE4[];
extern u16 *D_800F8804;
extern u16 *D_801064A8;

s32 func_800E845C_ovl1(s32 arg0, s32 arg1) {
    s32 r;

    if (arg0 < 0) {
        r = D_800F6EE4[D_800F8804[arg1]];
    } else if (arg1 >= 0) {
        r = D_800F6EE4[func_800E75E0_ovl1(arg0, arg1)];
    } else {
        r = func_800E7558_ovl1(arg0, D_801064A8[arg0] & 0xFFF);
    }
    return r;
}
