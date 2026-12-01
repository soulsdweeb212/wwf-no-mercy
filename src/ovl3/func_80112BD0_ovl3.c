#include "common.h"

u8 *func_80008184(s32, s32);
u8 *func_80112B60_ovl3(u8 *, u32);
extern u8 D_8014A3E0[]; /* "0" */

u8 *func_80112BD0_ovl3(s32 arg0) {
    u8 *p = func_80008184(arg0, 7);

    if (p == NULL) {
        return D_8014A3E0;
    }
    if (*p == 0xFF) {
        func_80112B60_ovl3(p, arg0);
    }
    return p;
}
