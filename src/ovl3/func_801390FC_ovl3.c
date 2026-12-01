#include "common.h"

typedef struct {
    s8 unk0;
    s16 unk2[4];
    u8 unkA[0x14];
    u8 unk1E;
    u8 unk1F;
    u16 unk20;
} Team;

typedef struct {
    u8 pad0[0xD8];
    Team unkD8[15];
} S800BD4D0;

extern S800BD4D0 D_800BD4D0;

s32 func_801390FC_ovl3(s32 arg0) {
    s32 i;

    for (i = 0; i <= arg0; i++) {
        if (D_800BD4D0.unkD8[i].unk1E == 0) {
            return i;
        }
    }
    return arg0;
}
