#include "common.h"

u8 *func_80008184(s32, s32);
s32 func_800DDCE8_ovl1(u8 *, s32, s32);
extern u8 D_800F3684;
extern u8 D_800F39B4;

u8 *func_800DDE18_ovl1(s32 arg0, s32 arg1) {
    u8 *temp_v0;

    if (arg0 == 0) {
        return &D_800F39B4;
    }
    temp_v0 = func_80008184(arg0 | 0x40000, 0xF);
    if (temp_v0 == NULL) {
        return &D_800F3684;
    }
    if (*temp_v0 == 0xFF) {
        func_800DDCE8_ovl1(temp_v0, arg0, arg1);
    }
    return temp_v0;
}