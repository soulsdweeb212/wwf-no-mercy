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
} ItemDef;

typedef struct {
    u8 pad0[0x40];
    f32 unk40;
    f32 unk44;
    s16 unk48;
    u16 unk4A;
    u8 pad4C[0xE];
    u16 unk5A;
    u8 pad5C[4];
    u16 unk60;
    u16 unk62;
    ItemDef *unk64;
    void *unk68;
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
    s32 unk10;
    Part *unk14;
} Menu;

typedef struct {
    u8 pad0[4];
    s16 unk4;
    u8 pad6[0xE];
} Row;

typedef struct {
    u8 pad0[8];
    s8 unk8[8];
} S80091CA0;

extern Menu D_80159CF8;
extern s8 D_80158168;
extern s8 D_80150CFC[];
extern Row D_80150AA0[];
extern S80091CA0 D_80091CA0;
extern u16 D_8010663E;
extern u16 D_80106640;
extern s32 D_8015B9E0;

s32 func_8013F450_ovl3(void) {
    Menu *m = &D_80159CF8;
    Part *p;
    s32 ret = -1;
    s32 k;
    s32 buttons;
    Row *row;

    if (D_80158168 != 0) {
        p = &m->unk14[m->unk4];
        k = p->unk60 & 0xFF;
        row = &D_80150AA0[k];
        k = p->unk60 - 0x8608;
        k = D_80150CFC[k];
        buttons = D_8010663E | D_80106640;
        if (buttons & 0x200) {
            if (--D_80091CA0.unk8[k] < 0) {
                D_80091CA0.unk8[k] = row->unk4 - 1;
            }
            D_8015B9E0 = 0x405;
            ret = 0x15;
        } else if (buttons & 0x100) {
            if (++D_80091CA0.unk8[k] >= row->unk4) {
                D_80091CA0.unk8[k] = 0;
            }
            D_8015B9E0 = 0x405;
            ret = 0x15;
        }
    } else {
        D_8015B9E0 = -1;
    }
    return ret;
}
