#include "common.h"

typedef struct {
    s16 unk0;
    u8 unk2;
    u8 pad3[9];
} Slot;

typedef struct {
    u8 pad0[0x128];
    Slot unk128[0x32];
} Game;

extern Game D_800A9478;
extern s32 D_8015B80C;

s32 func_8010A89C_ovl3(s32 arg0, s32 arg1) {
    s32 i;

    if ((u32)arg1 < 4) {
        for (i = 0; i < 0x32; i++) {
            if (D_800A9478.unk128[i].unk0 == arg0 && (D_800A9478.unk128[i].unk2 == arg1 || (D_8015B80C & 0x80))) {
                return -1;
            }
        }
    }
    return 0;
}
