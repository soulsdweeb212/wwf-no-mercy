#include "common.h"

u8 *func_80008184(s32, s32);
s32 func_800DD994_ovl1(u8 *, s32, s32);
extern u8 D_800F3684;
extern u8 D_800F399C;

u8 *func_800DDAE4_ovl1(s32 arg0, s32 arg1) {
    s32 type;
    u8 *data;

    if (arg0 == 0) {
        return &D_800F399C;
    }
    type = 1;
    if (arg1 != 0) {
        type = 2;
    }
    data = func_80008184(arg0, type);
    if (data == NULL) {
        return &D_800F3684;
    }
    if (*data == 0xFF) {
        func_800DD994_ovl1(data, arg0 & 0xFFFF, arg1);
    }
    return data;
}
