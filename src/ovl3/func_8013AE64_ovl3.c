#include "common.h"

typedef struct {
    s16 unk0;
    u8 unk2;
    u8 pad3[9];
} Slot;

typedef struct {
    u8 pad0[0x104];
    s32 unk104;
    u8 pad108[0xA];
    s16 unk112;
    u8 pad114[0x14];
    Slot unk128[50];
} S800A9478;

s32 func_8000AD94(s32, s32);
extern S800A9478 D_800A9478;

s32 func_8013AE64_ovl3(s32 arg0) {
    s32 i;
    s32 n;

    if (arg0 < 0) {
        n = D_800A9478.unk112;
        if (D_800A9478.unk104 & 2) {
            n *= 2;
        }
        for (i = 0; i < n; i++) {
            if (func_8013AE64_ovl3(D_800A9478.unk128[i].unk0) == 0) {
                return 0;
            }
        }
    } else if (func_8000AD94(arg0, 2) != 0) {
        return 0;
    }
    return -1;
}
