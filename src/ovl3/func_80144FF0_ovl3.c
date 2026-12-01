#include "common.h"

typedef struct {
    u8 pad0[0x4A];
    u16 unk4A;
    u8 pad4C[0xA];
    u8 unk56;
    u8 pad57[0x31];
} Part;

extern Part *D_8015B1C4;

void func_80144FF0_ovl3(void) {
    Part **list = &D_8015B1C4;
    Part *p;
    s32 i;

    p = *list;
    p[16].unk56 = 0;
    for (i = 0, p = *list; i < 16; i++, p++) {
        p->unk4A |= 2;
    }
}
