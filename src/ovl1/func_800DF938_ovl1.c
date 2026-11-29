#include "common.h"

u8 *func_800DF938_ovl1(u8 *a, s32 i) {
    u32 n = (a[3] << 24) | (a[2] << 16) | (a[1] << 8) | a[0];
    if (i < 0 || (u32)i >= n) {
        return a;
    }
    return a + ((s32 *)(a + 4))[i];
}
