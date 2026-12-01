#include "common.h"

typedef struct {
    u8 pad0[0x40];
    f32 unk40;
    f32 unk44;
    s16 unk48;
    u16 unk4A;
    s8 unk4C;
    u8 pad4D[9];
    u8 unk56;
    u8 pad57[0x31];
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

void func_8012D2A0_ovl3(Part *, s32, s32, s32);
extern Menu D_801595A8;
extern s16 D_80150388[];

void func_80139C28_ovl3(s32 arg0) {
    Part *p = D_801595A8.unk14;
    s32 i;

    for (i = 0; i < 4; p++, i++) {
        p->unk40 = D_80150388[i * 2];
        p->unk44 = D_80150388[i * 2 + 1];
        if (arg0 != 0) {
            func_8012D2A0_ovl3(p, 0, 0x30, 0xC0);
        } else {
            func_8012D2A0_ovl3(p, 3, 0x50, 0xA0);
            p->unk4A &= 0xFFF0;
            p->unk56 = 0xFF;
        }
    }
}
