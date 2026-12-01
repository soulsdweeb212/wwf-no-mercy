#include "common.h"

u8 *func_80008184(u8 *, s32);
void func_80112A0C_ovl3(u8 *, u8 *);
extern u8 D_801488B8[];

u8 *func_80112A4C_ovl3(u8 *s) {
    u8 *p;

    if (*s == 0) {
        return D_801488B8;
    }
    p = func_80008184(s, 6);
    if (p == NULL) {
        return D_801488B8;
    }
    if (*p == 0xFF) {
        func_80112A0C_ovl3(p, s);
    }
    return p;
}
