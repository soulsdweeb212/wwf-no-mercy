#include "common.h"

struct E { u8 pad0[0x38]; s32 idx; u8 pad1[0x344 - 0x3C]; u8 *buf; u8 pad2[0x358 - 0x348]; };
extern struct E D_80159990[];
s32 func_80110D7C(void *, s32);
s32 func_80111918(void *, s32);

s32 func_801118D8(u8 *a) {
    s32 r = 0;
    if (func_80110D7C(a, 1) == 0) {
        r = func_80111918(*(void **)(a + 0x2C), 1) != 0;
    }
    return r;
}

void func_80111F18(void) {
    s32 i;
    for (i = 0; i < 4; i++) {
        D_80159990[i].idx = D_80159990[i].idx + 1;
        if (D_80159990[i].idx >= 0x1E) D_80159990[i].idx = 0;
        D_80159990[i].buf[D_80159990[i].idx * 2] = 0;
        D_80159990[i].buf[D_80159990[i].idx * 2 + 1] = 0;
    }
}

void func_80111F90(u8 *a, s32 b, s32 c) {
    if (c == 0) {
        if (b != 0) {
            (*(u8 **)(a + 0x344))[*(s32 *)(a + 0x38) * 2] += 1;
            (*(u8 **)(a + 0x344))[*(s32 *)(a + 0x38) * 2 + 1] += b;
        }
    }
}
