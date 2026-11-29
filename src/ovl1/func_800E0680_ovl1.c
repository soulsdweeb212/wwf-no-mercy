#include "common.h"

u8 *func_800DF3BC_ovl1(u8 *, s32);

static inline u8 *hdr(u8 *a, u8 **b, u8 **c) {
    u8 *p = a + 0x10;
    *c = p;
    p += *(u16 *)(a + 0xA) * 2;
    *b = p;
    return a;
}

u8 *func_800E0680_ovl1(u8 *a, u8 **b, u8 **c) {
    u8 *v = func_800DF3BC_ovl1(a, 0);
    if (v == 0) {
        return 0;
    }
    return hdr(v, b, c);
}
