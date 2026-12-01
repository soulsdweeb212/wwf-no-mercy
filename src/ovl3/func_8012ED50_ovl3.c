#include "common.h"

typedef struct {
    u16 unk0;
    u8 unk2;
    u8 pad3[9];
} Slot;

typedef struct {
    u8 pad0[0x104];
    s32 unk104;
    u8 pad108[0xC];
    s16 unk114;
    u8 pad116[0x12];
    Slot unk128[50];
} Game;

typedef struct {
    u16 unk0[2];
    u8 unk4[2];
    u8 pad6[0x12];
} Team;

typedef struct {
    u8 pad0[0x50];
    Team unk50[8];
} Match;

extern Game D_800A9478;
extern Match D_800A8788;

void func_8012ED50_ovl3(void) {
    s32 i;

    for (i = 0; i < D_800A9478.unk114; i++) {
        if (D_800A9478.unk104 & 2) {
            D_800A8788.unk50[i].unk0[0] = D_800A9478.unk128[i * 2].unk0;
            D_800A8788.unk50[i].unk4[0] = D_800A9478.unk128[i * 2].unk2;
            D_800A8788.unk50[i].unk0[1] = D_800A9478.unk128[i * 2 + 1].unk0;
            D_800A8788.unk50[i].unk4[1] = D_800A9478.unk128[i * 2 + 1].unk2;
        } else {
            D_800A8788.unk50[i].unk0[0] = D_800A9478.unk128[i].unk0;
            D_800A8788.unk50[i].unk4[0] = D_800A9478.unk128[i].unk2;
            D_800A8788.unk50[i].unk4[1] = 0;
            D_800A8788.unk50[i].unk0[1] = 0;
        }
    }
}
