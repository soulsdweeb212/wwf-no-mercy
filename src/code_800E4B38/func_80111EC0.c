#include "common.h"

struct P { s32 pad0[14]; s32 idx; u8 pad1[0x344 - 0x3C]; u8 *buf; };
struct Q { u8 pad[0x358]; };
extern u8 D_801590E0[];
extern u8 D_80159990[];
s32 func_80110D7C(void *, s32);
s32 func_80111918(void *, s32);

s32 func_801118D8(u8 *a) {
    if (func_80110D7C(a, 1) != 0) return 0;
    return func_80111918(*(void **)(a + 0x2C), 1) != 0;
}

void func_80111EC0(u8 *a) {
    s32 i;
    *(s32 *)(a + 0x38) = 0;
    *(u8 **)(a + 0x344) = D_801590E0 + *(s16 *)(a + 0x9E) * 0x3C;
    for (i = 0; i < 0x1E; i++) {
        (*(u8 **)(a + 0x344))[i * 2] = 0;
        (*(u8 **)(a + 0x344))[i * 2 + 1] = 0;
    }
}

void func_80111F18(void) {
    s32 i;
    u8 *p = D_80159990;
    for (i = 0; i < 4; i++) {
        s32 n = *(s32 *)(p + 0x38) + 1;
        *(s32 *)(p + 0x38) = n;
        if (n >= 0x1E) *(s32 *)(p + 0x38) = 0;
        (*(u8 **)(p + 0x344))[*(s32 *)(p + 0x38) * 2] = 0;
        (*(u8 **)(p + 0x344))[*(s32 *)(p + 0x38) * 2 + 1] = 0;
        p += 0x358;
    }
}

void func_80111F90(u8 *a, s32 b, s32 c) {
    if (c == 0 && b != 0) {
        (*(u8 **)(a + 0x344))[*(s32 *)(a + 0x38) * 2] += 1;
        (*(u8 **)(a + 0x344))[*(s32 *)(a + 0x38) * 2 + 1] += b;
    }
}
