#include "common.h"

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
    s32 col;
    s32 row;
    s32 unk8;
    s32 pos;
} Cur;

typedef struct {
    s32 year;
    s32 month;
    s32 day;
} Date;

extern Cur D_801582A0;
extern Part *D_8015A804;
extern Date D_8015B818;
extern s32 D_8015B824;
extern u8 D_8010555A[];

s32 func_8013DBD0_ovl3(s32, s32);
void func_8013E500_ovl3(u8 *);
void bzero(void *, s32);
void func_800DD994_ovl1(u8 *, s32, s32);
void func_8013E51C_ovl3(void);

/* takes the year, month or day under the cursor */
void func_8013E6C4_ovl3(void) {
    Part *p = &D_8015A804[8];
    s32 year;
    s32 month;
    s32 day;
    s32 n;

    switch (D_801582A0.pos) {
    case 0:
        year = (D_801582A0.row + p->unk62) * 5 + 0x79E;
        D_8015B818.year = D_801582A0.col + year;
        break;
    case 1:
        month = D_801582A0.row * 6 + 1;
        D_8015B818.month = D_801582A0.col + month;
        break;
    default:
        day = D_801582A0.row * 7 + 1;
        n = D_801582A0.col + day;
        if (p->unk74 < n) {
            return;
        }
        D_8015B818.day = n;
        break;
    }
    n = func_8013DBD0_ovl3(D_8015B818.year, D_8015B818.month);
    if (D_8015B818.day > n) {
        D_8015B818.day = n;
    }
    D_8015B824 = (u16)(((D_8015B818.year - 0x79E) << 9) + (D_8015B818.month << 5) + D_8015B818.day);
    func_8013E500_ovl3(D_8010555A);
    bzero(D_8010555A, 0x15);
    func_800DD994_ovl1(D_8010555A, D_8015B824, 1);
    if (D_801582A0.pos == 2) {
        D_801582A0.col = 0xF;
        D_801582A0.row = 5;
        return;
    }
    D_801582A0.pos++;
    func_8013E51C_ovl3();
}
