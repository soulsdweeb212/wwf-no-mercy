#include "common.h"

u16 *func_800E3934_ovl1(void);
u32 func_800ECDCC_ovl1(u16);

s32 func_800ECE78_ovl1(void) {
    u16 v = *func_800E3934_ovl1();
    s32 r;

    if (v == 0) {
        return -1;
    }
    r = (func_800ECDCC_ovl1(v) >> 4) & 0xF;
    if (r >= 7) {
        return -1;
    }
    return r;
}
