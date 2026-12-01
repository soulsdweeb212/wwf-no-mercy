#include "common.h"

typedef struct {
    u8 pad0[0xC];
} Sub;

typedef struct {
    s16 unk0;
    s16 unk2;
    u8 pad4[0xA];
    u8 unkE;
    u8 unkF;
} ItemDef;

typedef struct {
    u8 pad0[0x40];
    f32 unk40;
    f32 unk44;
    s16 unk48;
    u16 unk4A;
    s8 unk4C;
    s8 unk4D;
    s8 unk4E;
    s8 unk4F;
    s16 unk50;
    u8 pad52[4];
    u8 unk56;
    u8 pad57[3];
    u16 unk5A;
    u16 unk5C;
    u16 unk5E;
    u16 unk60;
    u16 unk62;
    ItemDef *unk64;
    Sub *unk68;
    u8 pad6C[8];
    s16 unk74;
    s16 unk76;
    s16 unk78;
    s16 unk7A;
    u8 pad7C[0xC];
} Part;

typedef struct {
    s32 unk0;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    u16 unkA;
    s16 unkC;
    s16 unkE;
    s32 unk10;
    Part *unk14;
    u8 pad18[0x120];
} Menu;

typedef struct {
    u16 unk0;
    u8 unk2;
    u8 unk3;
    u8 pad4[8];
} Slot;

typedef struct {
    u8 pad0[0x38];
} Stable;

typedef struct {
    u8 pad0[0x100];
    s8 unk100;
    u8 pad101[3];
    s32 unk104;
    s16 unk108;
    s16 unk10A;
    s16 unk10C;
    s16 unk10E;
    s16 unk110;
    s16 unk112;
    s16 unk114;
    s16 unk116;
    s16 unk118;
    s16 unk11A;
    s16 unk11C;
    s16 unk11E;
    s16 unk120;
    u8 pad122[2];
    Stable *unk124;
    Slot unk128[50];
    u8 unk380[16];
    u8 unk390[16];
} Game;

typedef struct {
    u8 pad0[0x1C4];
    s32 unk1C4;
} Match;

extern Game D_800A9478;
extern Match D_800A8788;
extern Menu D_801596E0;
extern Sub D_8014BA98[];
extern Sub D_8014BDE0;
extern s32 D_8015820C;

void func_8012F47C_ovl3(s32);

s32 func_8012F518_ovl3(void) {
    Menu *m = &D_801596E0;
    Part *p = m->unk14;
    s32 i;
    s32 j;
    s32 n;

    if (D_800A8788.unk1C4 == 0) {
        for (n = 0; n < D_800A9478.unk112; n++) {
            p->unk4A &= 0xFFF0;
            if (n != D_8015820C) {
                p->unk4A |= 8;
            } else {
                p->unk4A &= ~8;
            }
            p->unk60 = n + 0x6700;
            p->unk40 = ((n & 1) * 2 - 1) * 64.0;
            p->unk44 = ((n >> 1) - 1) * 14;
            p->unk68 = &D_8014BDE0;
            p++;
        }
    } else {
        for (i = 0, n = 0; i < 16; i++) {
            for (j = 0; j < D_800A9478.unk114; j++) {
                if (D_800A9478.unk380[j] == i) {
                    p->unk60 = j + 0x6700;
                    p->unk4A &= 0xFFF0;
                    if (!(D_800A8788.unk1C4 & 0x40)) {
                        p->unk40 = ((n & 1) * 2 - 1) * 64.0;
                        p->unk44 = ((n >> 1) - 1) * 14;
                        p->unk68 = &D_8014BDE0;
                    } else {
                        p->unk40 = p->unk64->unk0;
                        p->unk44 = p->unk64->unk2;
                        if (D_800A8788.unk1C4 & 0x80) {
                            if (n == 0) {
                                p->unk44 -= 7.0f;
                            } else if (n < 11) {
                                p->unk44 -= 14.0f;
                            } else {
                                p->unk44 -= 21.0f;
                            }
                        }
                        p->unk68 = &D_8014BA98[p->unk64->unkE];
                    }
                    p++;
                    n++;
                }
            }
        }
    }
    for (; n < 16; n++, p++) {
        p->unk4A |= 1;
    }
    if (D_800A8788.unk1C4 & 0x80) {
        p->unk44 = p->unk64->unk2 - 14;
        i = 1;
    } else {
        p->unk44 = p->unk64->unk2;
        if (D_800A8788.unk1C4 == 1) {
            i = 0x83;
        } else if (D_800A8788.unk1C4 & 0x10) {
            i = 4;
        } else {
            i = 0x80;
        }
    }
    func_8012F47C_ovl3(i);
    if (D_800A8788.unk1C4 == 0) {
        for (i = 0; i < D_800A9478.unk114; i++) {
            D_800A9478.unk380[i] = 15;
        }
    }
    if (D_800A8788.unk1C4 == 0 && D_8015820C < D_800A9478.unk112) {
        D_801596E0.unk4 = D_8015820C;
        m->unkA = 0;
    } else {
        if (D_800A8788.unk1C4 & 0x90) {
            D_801596E0.unk4 = 17;
        } else if (D_800A8788.unk1C4 == 1) {
            D_801596E0.unk4 = 17;
        } else if (D_800A8788.unk1C4 & 0x40) {
            D_801596E0.unk4 = 1;
        } else {
            D_801596E0.unk4 = 16;
        }
        m->unkA = 0;
    }
    return 16;
}
