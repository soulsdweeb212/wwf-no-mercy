#include "common.h"

u8 *func_80008184(s32, s32);
s32 func_800DDB74_ovl1(u8 *, s32, s32);
extern u8 D_800F3684;
extern u8 D_800F39A8;

u8 *func_800DDC50_ovl1(s32 arg0, s32 arg1) {
    u8 *temp_v0;

    if (arg0 == 0xFF) {
        return &D_800F39A8;
    }
    temp_v0 = func_80008184(arg0 | 0x10000, 3);
    if (temp_v0 == NULL) {
        return &D_800F3684;
    }
    if (*temp_v0 == 0xFF) {
        func_800DDB74_ovl1(temp_v0, arg0, arg1);
    }
    return temp_v0;
}