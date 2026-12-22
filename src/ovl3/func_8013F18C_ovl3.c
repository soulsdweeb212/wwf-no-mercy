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
    s16 unk52;
    s16 unk54;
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
    s16 unk78;
    s16 unk7A;
    s16 unk7C;
    u8 pad7E[0xA];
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
    s32 col;
    s32 row;
    s32 unk8;
    s32 pos;
} Cur;

extern Cur D_801582A0;
extern struct {
    s32 cols;
    s32 rows;
} D_801581F0;
extern Menu D_8015A7F0;
extern u16 D_8010663E;
extern u16 D_80106640;
extern s32 D_8015B9E0;
void func_8013F0F0_ovl3(s32);
void func_8013E51C_ovl3(void);
s32 func_8013EE04_ovl3(s32);
s32 func_8013F064_ovl3(void);

s32 func_8013F18C_ovl3(s32 arg0) {
    Menu *m = &D_8015A7F0;
    Part *p = m->unk14;
    Part *q = &p[8];

    m->unk4 = D_801582A0.row;
    if (D_80106640 & 0x800) {
        if (D_801582A0.row == 4) {
            D_801582A0.col = 0;
        } else {
            D_801582A0.col = 5;
        }
        D_801582A0.row = D_801581F0.rows - 1;
        D_8015B9E0 = 0x401;
    } else if (D_80106640 & 0x400) {
        if (D_801582A0.row == 4) {
            D_801582A0.col = 0;
        } else {
            D_801582A0.col = 5;
        }
        D_801582A0.row = 0;
        D_8015B9E0 = 0x401;
    } else if (D_80106640 & 0x200) {
        func_8013F0F0_ovl3(-1);
        D_8015B9E0 = 0x406;
    } else if (D_80106640 & 0x100) {
        func_8013F0F0_ovl3(1);
        D_8015B9E0 = 0x406;
    } else if (D_8010663E & 0x8000) {
        switch (D_801582A0.row) {
        case 0:
            if (m->unkA != 0) {
                D_801582A0.pos = 0;
                func_8013E51C_ovl3();
            } else {
                q->unk60 = 0x7C02;
            }
            D_8015B9E0 = 0x40A;
            break;
        case 1:
            if (m->unkA != 0) {
                D_801582A0.pos = 1;
                func_8013E51C_ovl3();
            } else {
                q->unk60 = 0x7C02;
            }
            D_8015B9E0 = 0x40A;
            break;
        case 2:
            if (m->unkA != 0) {
                D_801582A0.pos = 2;
                func_8013E51C_ovl3();
            } else {
                q->unk60 = 0x7C02;
            }
            D_8015B9E0 = 0x40A;
            break;
        case 3:
            q->unk60 = 0x7C02;
            D_8015B9E0 = 0x40A;
            break;
        case 4:
        default:
            arg0 = func_8013EE04_ovl3(arg0);
            break;
        case 5:
            arg0 = func_8013F064_ovl3();
            break;
        }
    } else if (D_8010663E & 0x4000) {
        if (D_801582A0.row == 5) {
            arg0 = func_8013F064_ovl3();
        } else if (!(p[5].unk4A & 0xF)) {
            D_801582A0.row = 5;
            D_8015B9E0 = 0x406;
        } else if (!(p[4].unk4A & 0xF)) {
            D_801582A0.row = 4;
            D_8015B9E0 = 0x406;
        }
    } else if (D_8010663E & 0x1000) {
        switch (D_801582A0.row) {
        case 4:
            arg0 = func_8013EE04_ovl3(arg0);
            break;
        case 5:
            arg0 = func_8013F064_ovl3();
            break;
        default:
            if (!(m->unk14[4].unk4A & 0xF)) {
                D_801582A0.row = 4;
                D_8015B9E0 = 0x406;
            } else if (!(m->unk14[5].unk4A & 0xF)) {
                D_801582A0.row = 5;
                D_8015B9E0 = 0x406;
            }
            break;
        }
    }
    if (D_801582A0.col >= D_801581F0.cols && D_801582A0.col < 15) {
        D_801582A0.col = D_801581F0.cols;
    }
    return arg0;
}
