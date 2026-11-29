#include "common.h"

s32 func_800E5324_ovl1();
extern u8 D_800457B4;
extern s32 D_80104BC8;

s32 func_800E4E1C_ovl1(s32 arg0) {
    if (D_800457B4 != arg0) {
        D_80104BC8 = func_800E5324_ovl1();
        if (D_80104BC8 == 0) {
            D_800457B4 = arg0;
        }
        return D_80104BC8;
    }
    return 0;
}
