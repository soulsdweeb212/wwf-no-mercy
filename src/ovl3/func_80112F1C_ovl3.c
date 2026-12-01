#include "common.h"

u8 *func_80008184(s32, s32);
u8 *func_80112EB4_ovl3(u8 *, s32);
extern u8 D_801488B8[];
extern u8 D_80148B80[]; /* "--" */

u8 *func_80112F1C_ovl3(s32 arg0) {
    u8 *p;

    if (arg0 == 0) {
        return D_801488B8;
    }
    if (arg0 >= 100) {
        return D_80148B80;
    }
    p = func_80008184(arg0 | 0x10000, 0x10);
    if (p == NULL) {
        return D_801488B8;
    }
    if (*p == 0xFF) {
        func_80112EB4_ovl3(p, arg0);
    }
    return p;
}
