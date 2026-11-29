#include "common.h"

u8 *func_80008184(s32, s32);
s32 func_800DD994_ovl1(u8 *, s32, s32);
extern u8 D_800F3684;
extern u8 D_800F399C;

u8 *func_800DDAE4_ovl1(s32 arg0, s32 arg1) {
    s32 var_a1;
    u8 *temp_v0;

    if (arg0 == 0) {
        return &D_800F399C;
    }
    var_a1 = 1;
    if (arg1 != 0) {
        var_a1 = 2;
    }
    temp_v0 = func_80008184(arg0, var_a1);
    if (temp_v0 == NULL) {
        return &D_800F3684;
    }
    if (*temp_v0 == 0xFF) {
        func_800DD994_ovl1(temp_v0, arg0 & 0xFFFF, arg1);
    }
    return temp_v0;
}