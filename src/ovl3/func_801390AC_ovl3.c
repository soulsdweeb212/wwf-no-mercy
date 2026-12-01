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

typedef struct {
    s32 unk0;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    u16 unkA;
} Menu;

extern S800BD4D0 D_800BD4D0;
extern Menu D_801595A8;

s32 func_801390AC_ovl3(void) {
    s32 i;

    for (i = 0; i < 0xF; i++) {
        if (D_800BD4D0.unkD8[i].unk2[0] == 0) {
            break;
        }
    }
    return i - ((D_801595A8.unkA == 2) | (i == 0xF));
}
