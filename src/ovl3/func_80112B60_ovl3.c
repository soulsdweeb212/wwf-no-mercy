#include "common.h"

u8 *func_800096D0(u8 *, s32, s32);

u8 *func_80112B60_ovl3(u8 *p, u32 arg1) {
    p = func_800096D0(p, arg1 & 0x3F, 0);
    if ((arg1 >> 10) & 0x1F) {
        *p++ = '(';
        p = func_800096D0(p, (arg1 >> 12) & 0x3F, 0);
        *p++ = ')';
    }
    *p = 0;
    return p;
}
