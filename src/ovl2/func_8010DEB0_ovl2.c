#include "common.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    u16 unk2;
} Step;

extern s32 D_801056D0;
extern Step D_80125CF8[];
extern s16 D_80133C46;
extern s32 D_80133C74;
extern s32 D_80133C78;
extern s16 D_80133C8A;

s32 func_8010DEB0_ovl2(s32 arg0) {
    Step *p = &D_80125CF8[arg0];

    D_80133C74 = 0;
    D_80133C78 = 0x20;
    if (D_80133C46 != 0) {
        D_80133C74 = 0xFF;
    } else {
        while (p->unk0 != 0) {
            if ((p->unk0 & 0xF0) == 0x10) {
                switch (p->unk2) {
                case 1:
                    D_80133C74 = 0xFF;
                    break;
                case 2:
                    D_80133C74 = -0xFF;
                    break;
                }
            }
            if (p->unk1 != 0) {
                break;
            }
            p++;
        }
    }
    if (D_80133C8A == 4) {
        D_801056D0 = D_80133C74;
    }
    return D_80133C74;
}
