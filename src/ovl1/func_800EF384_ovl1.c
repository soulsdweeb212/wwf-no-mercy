#include "common.h"

typedef struct {
    u8 unk0[8];
} Unk80097FB8;

extern Unk80097FB8 D_80097FB8[];
extern s16 D_8009ED10[];
extern s32 D_800A4038[];
extern s32 D_800A6028[];
extern s32 D_800A8958[];
extern u8 D_800A9358[];
extern u8 D_800A98E0[];
extern u16 D_800BD4D0[];

void func_800EF384_ovl1(s32 arg0, u32 arg1) {
    Unk80097FB8 *p = &D_80097FB8[arg0];

    if (arg1 == 0) {
        D_800A4038[arg0] = -1;
        D_800BD4D0[arg0] = 0xFFFF;
        D_800A8958[arg0] = 0;
    } else {
        D_800A4038[arg0] = arg1 & 0xFFF;
        D_800BD4D0[arg0] = arg1 & 0xFFF;
        D_800A8958[arg0] = (arg1 >> 12) & 0xF;
        D_800A9358[arg0] = (arg1 >> 12) & 0xF;
        p->unk0[0] = 0x64;
        p->unk0[5] = 0x32;
        p->unk0[4] = 0x32;
        p->unk0[3] = 0x32;
        p->unk0[2] = 0x32;
        p->unk0[1] = 0x32;
        p->unk0[7] = 0;
        p->unk0[6] = 0;
        D_8009ED10[arg0] = 3;
        D_800A98E0[arg0] = 3;
    }
    D_800A6028[arg0] = 0;
}
