#include "common.h"

struct P { s32 pad0[14]; s32 idx; u8 pad1[0x344 - 0x3C]; SLOT_OF(u8) buf; };
struct Q { u8 pad[0x358]; };
extern u8 D_801590E0[];
extern u8 D_80159990[];
s32 func_80110D7C(void *, s32);
s32 func_80111918(void *, s32);

s32 func_801118D8(u8 *a);

void func_80111EC0(u8 *a) {
    s32 i;
    *(s32 *)(a + 0x38) = 0;
#ifdef TARGET_PC
    /* PC: the field at +0x344 holds a 4-byte handle of the address. */
    u8 *buf = D_801590E0 + *(s16 *)(a + 0x9E) * 0x3C;
    *(u32 *)(a + 0x344) = PTR_SLOT(buf);
    for (i = 0; i < 0x1E; i++) {
        buf[i * 2] = 0;
        buf[i * 2 + 1] = 0;
    }
#else
    *(u8 **)(a + 0x344) = D_801590E0 + *(s16 *)(a + 0x9E) * 0x3C;
    for (i = 0; i < 0x1E; i++) {
        (*(u8 **)(a + 0x344))[i * 2] = 0;
        (*(u8 **)(a + 0x344))[i * 2 + 1] = 0;
    }
#endif
}


