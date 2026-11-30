#include "common.h"

s32 func_8000AD94(s32, s32);
extern u8 D_80091CB5[];
extern u8 D_80097EB8[];
extern s16 D_800A9984[];

s32 func_8010CF04_ovl2(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (arg3 == 0) {
        if (arg0 == 2) {
            arg3 = 7;
        } else if (func_8000AD94(arg0, 0x29) != 0) {
            arg3 = 8;
        }
    }
    D_800A9984[arg2] = arg0;
    D_80097EB8[arg2] = arg1 & 3;
    D_80091CB5[arg2] = arg3;
    return ((arg3 + 1) & 0x1F) << 8;
}
