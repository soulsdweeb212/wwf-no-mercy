#include "common.h"

s32 func_800E845C_ovl1(s32, s32);
extern u8 D_800F67F0[];

s32 func_800E86EC_ovl1(s32 arg0) {
    u8 *p;

    if (func_800E845C_ovl1(arg0, -1) == 0) {
        return 0;
    }
    p = D_800F67F0;
    while (*p != 0) {
        if (*p++ == arg0) {
            return 0;
        }
    }
    return 0x6000;
}
