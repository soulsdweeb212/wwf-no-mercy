#include "common.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    s16 unk2;
    u8 pad4[0x1E];
} SrcEntry;

extern s8 D_800A5710;
extern s8 D_800A9578;
extern u32 D_800A957C;
extern SrcEntry D_800BD5A8[];

s32 func_800EA5F0_ovl1(void) {
    s32 b = 0;
    s32 a = 0;
    s32 i;

    if (D_800A957C & 0x100000) {
        a = 4;
    } else if (D_800A9578 != 0) {
        if (D_800A9578 == 2) {
            for (i = 0; i < 15; i++) {
                if (D_800BD5A8[i].unk2 == 0) {
                    break;
                }
            }
            if (D_800A5710 == i - 1) {
                a = 3;
            } else if (D_800A5710 == i - 2) {
                a = 2;
            } else {
                a = D_800A5710 + 5;
            }
        }
    } else {
        a = 1;
    }
    if (b == 0) {
        switch (D_800A957C & 0xFFF) {
            case 1:
                b = 1;
                break;
            case 2:
                b = 2;
                break;
            case 0x200:
                b = 3;
                break;
            default:
                b = 4;
                break;
        }
    }
    return a | (b << 8);
}
