#include "common.h"

u8 *func_80008184(s32, s32);
s32 func_80112FA0_ovl3(u8 *, s32);
extern u8 D_801488B8;

u8 *func_80112FF4_ovl3(s32 arg0) {
    u8 *p;

    if ((arg0 == 0) || (p = func_80008184(arg0 | 0x10000, 0x18), (p == NULL))) {
        return &D_801488B8;
    }
    if (*p == 0xFF) {
        func_80112FA0_ovl3(p, arg0);
    }
    return p;
}
