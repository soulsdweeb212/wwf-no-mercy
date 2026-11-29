#include "common.h"

u8 *func_80008184(s32, s32);
s32 func_800DD81C_ovl1(u8 *, s32);
extern u8 D_800F3684;

u8 *func_800DD91C_ovl1(s32 arg0, s32 arg1) {
    s32 temp_s1;
    u8 *temp_v0;

    temp_s1 = (arg0 * 0x3C) + arg1;
    temp_v0 = func_80008184(temp_s1 | 0x10000, 0xC);
    if (temp_v0 == NULL) {
        return &D_800F3684;
    }
    if (*temp_v0 == 0xFF) {
        func_800DD81C_ovl1(temp_v0, temp_s1);
    }
    return temp_v0;
}