#include "common.h"

s32 func_800E2C0C_ovl1(void);
s32 func_800E8A14_ovl1(s32);
extern s32 D_800A872C;
extern s32 D_800A93C4;
extern s32 D_80104BFC;
extern s32 D_80104C04;

s32 func_800E8B14_ovl1(void) {
    s32 ret = 0;
    s32 v;

    D_80104C04 = 1;
    if (func_800E8A14_ovl1(2) != 0) {
        v = func_800E2C0C_ovl1();
        D_800A93C4 = v;
        if (v != 0) {
            D_800A872C = 0x47;
            D_800A93C4 = (D_80104BFC == 0) ? (v | 0x100) : (v | 0x200);
            ret = 1;
        } else {
            ret = -1;
        }
    }
    return ret;
}
