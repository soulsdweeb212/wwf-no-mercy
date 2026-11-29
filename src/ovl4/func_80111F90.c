#include "common.h"

struct E { u8 pad0[0x38]; s32 idx; u8 pad1[0x344 - 0x3C]; u8 *buf; u8 pad2[0x358 - 0x348]; };
extern struct E D_80159990[];
s32 func_80110D7C(void *, s32);
s32 func_80111918(void *, s32);

s32 func_801118D8(u8 *a);

void func_80111F18(void);

void func_80111F90(u8 *a, s32 b, s32 c) {
    if (c == 0) {
        if (b != 0) {
            (*(u8 **)(a + 0x344))[*(s32 *)(a + 0x38) * 2] += 1;
            (*(u8 **)(a + 0x344))[*(s32 *)(a + 0x38) * 2 + 1] += b;
        }
    }
}
