#include "common.h"

extern u8 D_80103164[];

s32 func_800F0B10_ovl1(u8 arg0) {
    u8 *p = D_80103164;
    s32 i = 0;

    do {
        if (*p == arg0) {
            return i;
        }
        p++;
        i++;
    } while (*p != 0);
    return 0;
}
