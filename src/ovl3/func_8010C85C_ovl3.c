#include "common.h"

typedef struct { s8 unk0; s8 unk1; s8 unk2[4]; s16 unk6; } Slot;
extern Slot D_8015B7D0[7];
extern s16 D_80158338;
extern s16 D_800457A4;
void func_8010C8D4_ovl3(Slot *, s32);

void func_8010C85C_ovl3(void) {
    Slot *p = D_8015B7D0;
    s32 i;

    D_80158338 = 0;
    for (i = 0; i < 7; i++, p++) {
        if (p->unk1 != D_800457A4 || p->unk0 > 10) {
            func_8010C8D4_ovl3(p, i);
        }
    }
}
