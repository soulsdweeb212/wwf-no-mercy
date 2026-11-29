#include "common.h"

u8 *func_80008184(s32, s32);
void func_800F1138_ovl1(u8 *, s32);
extern u8 D_80102B40[];

u8 *func_800F117C_ovl1(s32 arg0) {
    u8 *p = func_80008184(arg0, 0x1D);

    if (p == NULL) {
        return D_80102B40;
    }
    if (*p == 0xFF) {
        func_800F1138_ovl1(p, arg0);
    }
    return p;
}
