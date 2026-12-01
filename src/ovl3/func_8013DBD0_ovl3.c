#include "common.h"

extern u8 D_80150357[];

s32 func_8013DBD0_ovl3(s32 arg0, s32 arg1) {
    if (arg1 < 1 || arg1 > 12) {
        return 31;
    }
    if (arg1 == 2) {
        if (arg0 % 4 != 0 || (arg0 % 400 != 0 && arg0 % 100 == 0)) {
            return 28;
        }
        return 29;
    }
    return D_80150357[arg1];
}
