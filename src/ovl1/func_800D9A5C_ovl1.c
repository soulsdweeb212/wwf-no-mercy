#include "common.h"

extern u8 D_800BD910[];

s32 func_800D9A5C_ovl1(s32 arg0) {
    s32 i;
    u8 v;

    if ((u32)arg0 >= 0xAF) {
        return 0;
    }
    i = arg0 / 8;
    v = D_800BD910[i] & (1 << (arg0 - i * 8));
    return v ? 1 : 0;
}
