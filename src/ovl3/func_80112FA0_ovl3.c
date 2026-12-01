#include "common.h"

u8 *func_800096D0(u8 *, s32, s32);

u8 *func_80112FA0_ovl3(u8 *p, s32 arg1) {
    s32 hi = arg1 / 256;

    if (hi != 0) {
        u8 *q = p++;
        *q = hi + '@';
    }
    if (arg1 & 0xFF) {
        p = func_800096D0(p, arg1 & 0xFF, 0);
    }
    return p;
}
