#include "common.h"

struct E { u8 pad0[0x38]; s32 idx; u8 pad1[0x344 - 0x3C]; SLOT_OF(u8) buf; u8 pad2[0x358 - 0x348]; };
extern struct E D_80159990[];

void func_80111F18(void) {
    s32 i;
    struct E *p = D_80159990;
    for (i = 0; i < 4; i++) {
        s32 n = D_80159990[i].idx + 1;
        p[i].idx = n;
        if (n >= 0x1E) D_80159990[i].idx = 0;
        SLOT_PTR(u8, D_80159990[i].buf)[D_80159990[i].idx * 2] = 0;
        SLOT_PTR(u8, D_80159990[i].buf)[D_80159990[i].idx * 2 + 1] = 0;
    }
}
