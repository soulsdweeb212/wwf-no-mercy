#include "common.h"

typedef struct {
    u8 pad0[0x60];
    u16 unk60;
    s16 unk62;
    u8 pad64[0x10];
    s16 unk74;
    s16 unk76;
    s16 unk78;
    u8 pad7A[0xE];
} Part;

typedef struct {
    u8 pad0[0x14];
    Part *unk14;
} Menu;

s32 func_800E7180_ovl1(s32);
extern s8 D_80105A00[];
extern Menu D_8015AB98;

s32 func_80141F34_ovl3(void) {
    Menu *menu = &D_8015AB98;
    s32 ret = 0;
    s32 i;
    s32 j;
    Part *p;

    for (i = 0; i < 0x15; i++) {
        if (func_800E7180_ovl1(i) <= D_80105A00[i]) {
            D_80105A00[i] = 0;
            p = menu->unk14;
            for (j = 0; j < 8; j++, p++) {
                if (p->unk60 == 0xFFFF) {
                    break;
                }
                if ((p->unk60 & 0xFF) == i) {
                    p->unk62 = p->unk76 = p->unk78 = 0;
                    break;
                }
            }
            ret = 1;
        }
    }
    return ret;
}
