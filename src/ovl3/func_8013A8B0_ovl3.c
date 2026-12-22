#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name this overlay 3 variable D_8015B9E0_ovl3 (it lies where overlay 2 has memory of its
 * own); overlay 3 uses the same name, so both reach one variable. */
#define D_8015B9E0 D_8015B9E0_ovl3
#endif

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
    s32 unk68;
    u8 pad6C[8];
    s16 unk74;
    s16 unk76;
    u8 pad78[0x10];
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

extern Menu D_801595A8;
extern s8 D_800A5710;
extern u16 D_8010663E;
extern u16 D_80106640;
extern u8 D_8015819D;
extern s32 D_8015B9E0;

s32 func_8013A8B0_ovl3(void) {
    Menu *m = &D_801595A8;
    s32 snd;
    s32 r;
    s32 old;

    if (m->unk14->unk48 != 0) {
        return 0xF;
    }
    if (m->unkA == 0) {
        return -1;
    }
    r = -1;
    old = D_800A5710;
    snd = -1;
    if (m->unk4 == 6 || m->unkA == 2) {
        if ((D_8010663E | D_80106640) & 0x10) {
            D_800A5710++;
            if (D_800A5710 >= D_8015819D) {
                D_800A5710 = 0;
            }
            r = 0xF;
        } else if ((D_8010663E | D_80106640) & 0x20) {
            D_800A5710--;
            if (D_800A5710 < 0) {
                D_800A5710 = D_8015819D - 1;
            }
            r = 0xF;
        } else if (m->unk4 == 6 && (D_80106640 & 0x400)) {
            m->unk4 = 9;
            r = 0xF;
        }
    }
    if (m->unk4 >= 9 && m->unk4 < 12 && m->unkA == 1 && (D_80106640 & 0xC00)) {
        r = 0xF;
        if (D_80106640 & 0x800) {
            D_801595A8.unk4 = 6;
        }
    }
    if (snd >= 0) {
        D_8015B9E0 = snd;
    } else if (old != D_800A5710) {
        if (D_800A5710 < 0) {
            D_8015B9E0 = 0x401;
        } else {
            D_8015B9E0 = 0x406;
        }
    }
    return r;
}
