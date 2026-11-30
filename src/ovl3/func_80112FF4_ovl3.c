#include "common.h"

u8 *func_80008184(s32, s32);
s32 func_80112FA0_ovl3(u8 *, s32);
extern u8 D_801488B8;

u8 *func_80112FF4_ovl3(s32 arg0) {
    u8 *temp_v0;

    if ((arg0 == 0) || (temp_v0 = func_80008184(arg0 | 0x10000, 0x18), (temp_v0 == NULL))) {
        return &D_801488B8;
    }
    if (*temp_v0 == 0xFF) {
        func_80112FA0_ovl3(temp_v0, arg0);
    }
    return temp_v0;
}