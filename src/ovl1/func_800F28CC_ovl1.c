#include "common.h"

s32 func_800F00C0_ovl1(s32 *);
s32 func_800F0748_ovl1(s32 *);
s32 func_800F2028_ovl1(s32 *, s32);
extern s16 D_80106674;
extern u16 D_801066E0;

void func_800F28CC_ovl1(s32 *arg0) {
    s32 sp10;

    sp10 = *arg0;
    if (D_801066E0 != 0) {
        func_800F00C0_ovl1(&sp10);
    }
    func_800F2028_ovl1(&sp10, 0);
    if (D_80106674 >= 0) {
        func_800F0748_ovl1(&sp10);
    }
    *arg0 = sp10;
}
