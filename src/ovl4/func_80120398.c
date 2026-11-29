#include "common.h"

extern u32 D_800A9950;

s32 func_80120398(u8 *a) {
    u32 t;
    if ((a[0xE9] & 3) || (*(u16 *)(a + 0x94) & 1)) return 1;
    t = D_800A9950 & 0x400;
    return t == 0;
}
