#include "common.h"

struct E { u8 pad0[0x38]; s32 idx; u8 pad1[0x344 - 0x3C]; SLOT_OF(u8) buf; u8 pad2[0x358 - 0x348]; };
extern struct E D_80159990[];
s32 func_80110D7C(void *, s32);
s32 func_80111918(void *, s32);

s32 func_801118D8(u8 *a);

void func_80111F18(void);

void func_80111F90(u8 *a, s32 b, s32 c) {
    if (c == 0) {
        if (b != 0) {
#ifdef TARGET_PC
            /* PC: the field at +0x344 holds a 4-byte handle of the address. */
            u8 *buf = SLOT_PTR(u8, *(u32 *)(a + 0x344));
            buf[*(s32 *)(a + 0x38) * 2] += 1;
            buf[*(s32 *)(a + 0x38) * 2 + 1] += b;
#else
            (*(u8 **)(a + 0x344))[*(s32 *)(a + 0x38) * 2] += 1;
            (*(u8 **)(a + 0x344))[*(s32 *)(a + 0x38) * 2 + 1] += b;
#endif
        }
    }
}
