#include "common.h"

typedef struct {
    u8 pad0[0x70];
    s32 unk70[1];
} Unk800A5FB8;

extern s16 D_800BD4D0[];
extern s32 D_800A4038[];
extern s32 D_800A8958[];
extern s8 D_800A9358[];
extern Unk800A5FB8 D_800A5FB8;

void func_801347B0_ovl3(s32 arg0, s32 arg1, s32 arg2) {
    D_800A4038[arg0] = arg1;
    D_800BD4D0[arg0] = arg1;
    D_800A8958[arg0] = arg2 & 3;
    D_800A9358[arg0] = arg2 & 3;
    D_800A5FB8.unk70[arg0] = 1;
}
