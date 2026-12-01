#include "common.h"

typedef struct {
    u8 pad0[0x4A];
    u16 unk4A;
    s8 unk4C;
    u8 pad4D[0x13];
    u16 unk60;
    u16 unk62;
    u8 pad64[0x24];
} Part;

typedef struct {
    s32 unk0;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    u16 unkA;
    s16 unkC;
    s32 unk10;
    Part *unk14;
} Menu;

typedef struct {
    u8 pad0[0x1290];
    s8 unk1290;
} S800A4480;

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

s32 func_801391B0_ovl3(s32);
void func_8012EC60_ovl3(s32);
extern Menu D_801595A8;
extern S800A4480 D_800A4480;
extern S800BD4D0 D_800BD4D0;
typedef struct {
    u8 pad0[0x2D];
    u8 unk2D;
    u8 pad2E[8];
} Career;

extern Career D_80158170[];

void func_80139608_ovl3(void) {
    Part *p = &D_801595A8.unk14[6];
    s32 n = func_801391B0_ovl3(-2);

    if (D_800BD4D0.unkD8[n].unk1E != 0) {
        func_8012EC60_ovl3(0xB);
        p->unk4C = -1;
        p->unk4A |= 8;
        D_801595A8.unk4 = 9;
        D_800A4480.unk1290 = D_80158170[0].unk2D - 1;
    } else if (D_800BD4D0.unkD8[n].unk0 >= 0) {
        func_8012EC60_ovl3(0xE);
        D_801595A8.unk4 = 9;
    } else {
        func_8012EC60_ovl3(0xC);
    }
}
