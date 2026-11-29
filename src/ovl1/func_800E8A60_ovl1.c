#include "common.h"

s32 func_800E5660_ovl1(s32);
void func_800E883C_ovl1(s32);
s32 func_800E88AC_ovl1(s32, s32);
extern s32 D_800A872C;
extern s32 D_800A93C4;
extern s32 D_80104BFC;

s32 func_800E8A60_ovl1(void) {
    s32 ret = 0;
    s32 r;
    s32 v;

    func_800E883C_ovl1(0);
    r = func_800E88AC_ovl1(0xF5C2, 7);
    if (r != -1) {
        if (r == 1) {
            v = func_800E5660_ovl1(0);
            D_800A93C4 = v;
            if (v != 0) {
                D_800A872C = 0x47;
                if (D_80104BFC != 0) {
                    D_800A93C4 = v | 0x200;
                } else {
                    D_800A93C4 = v | 0x100;
                }
            } else {
                ret = -1;
            }
        }
    } else {
        ret = 1;
    }
    return ret;
}
