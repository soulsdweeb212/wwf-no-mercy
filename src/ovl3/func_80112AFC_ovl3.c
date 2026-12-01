#include "common.h"

u8 *func_80008184(s32, s32);
void func_80112ABC_ovl3(u8 *, s32);
extern u8 D_801488B8[];

u8 *func_80112AFC_ovl3(s32 arg0) {
    u8 *p = func_80008184(arg0, 0x1A);

    if (p == NULL) {
        return D_801488B8;
    }
    if (*p == 0xFF) {
        func_80112ABC_ovl3(p, arg0);
    }
    return p;
}
