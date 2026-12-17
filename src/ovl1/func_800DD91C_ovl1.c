#include "common.h"

u8 *func_80008184(s32, s32);
s32 func_800DD81C_ovl1(u8 *, s32);
extern u8 D_800F3684;

u8 *func_800DD91C_ovl1(s32 arg0, s32 arg1) {
    s32 id;
    u8 *data;

    id = (arg0 * 0x3C) + arg1;
    data = func_80008184(id | 0x10000, 0xC);
    if (data == NULL) {
        return &D_800F3684;
    }
    if (*data == 0xFF) {
        func_800DD81C_ovl1(data, id);
    }
    return data;
}
