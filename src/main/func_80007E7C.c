#include "common.h"

extern u8 D_80067C60[];
s32 func_80007E40(u8 c, s32 unused);

u8 *func_80007E7C(u8 *dst, u8 *src, u8 n) {
    s32 i;
    s32 idx;
    u8 *t;
    u8 *t1;
    for (i = 0; i < n; i++) {
        t = D_80067C60;
        t1 = D_80067C60 + 1;
        idx = func_80007E40(*src, 0) * 2;
        dst[0] = t[idx];
        src++;
        dst[1] = t1[idx];
        dst += 2;
        if (*src == 0) break;
    }
    *dst = 0;
    return dst;
}
