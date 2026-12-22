#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name these overlay 3 variables D_80158360_ovl3 and D_8015B9E0_ovl3 (they lie where overlay 2
 * has memory of its own); overlay 3 uses the same names, so both reach one variable each. */
#define D_80158360 D_80158360_ovl3
#define D_8015B9E0 D_8015B9E0_ovl3
/* PC: the menus' screens, their entries and the entries' definitions are port_decls.h's MenuScreen, MenuEntry and
 * MenuEntryDef, whose fields have the names of this file's views. */
typedef MenuEntryDef ItemDef;
typedef MenuEntry Part;
typedef MenuScreen Menu;
#else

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
#endif

typedef struct {
    s32 col;
    s32 row;
    s32 unk8;
    s32 pos;
} Cur;

extern Cur D_801582A0;
#ifdef TARGET_PC
/* PC: D_80159338 is no variable of its own: it is screen 13 of D_80158360. */
#define D_80159338 (D_80158360[13])
#else
extern Menu D_80159338;
#endif
extern s32 D_8015B9E0;
s32 func_8013B478_ovl3(s32, s32);
s32 func_8000AE78(s32);

s32 func_8013D5A0_ovl3(s32 arg0) {
    Menu *m = &D_80159338;
    Part *p = m->unk14;
    s32 id = p[p[4].unk62].unk60;
    s32 r = -1;
    s32 n = 7;
    s32 col = D_801582A0.col;
    s32 row = D_801582A0.row;
    s32 idx;
    s32 plain;
    s32 check;

    if (m->unkA & 1) {
        n = 18;
    }
    while (1) {
        if (arg0 & 0x800) {
            r = 0xD;
            D_801582A0.row--;
        } else if (arg0 & 0x400) {
            r = 0xD;
            D_801582A0.row++;
        } else if (arg0 & 0x100) {
            r = 0xD;
            D_801582A0.row += 7;
        } else if (arg0 & 0x200) {
            r = 0xD;
            D_801582A0.row -= 7;
        }
        if (D_801582A0.row < 0) {
            D_801582A0.row += n;
            D_801582A0.col--;
        } else if (D_801582A0.row >= n) {
            D_801582A0.row -= n;
            D_801582A0.col++;
        }
        if (D_801582A0.col >= 2) {
            D_801582A0.col = 0;
        }
        if (D_801582A0.col < 0) {
            D_801582A0.col = 1;
        }
        idx = D_801582A0.col * n + D_801582A0.row;
        plain = !(m->unkA & 1);
        check = id != 0x631;
        if (!((plain & check) && func_8013B478_ovl3(idx, 1)) && D_801582A0.pos != idx) {
            break;
        }
        if (!(arg0 & 0xC00)) {
            if (D_801582A0.row % 7 < 3) {
                arg0 |= 0x400;
            } else {
                arg0 |= 0x800;
            }
        }
    }
    D_80159338.unk4 = D_801582A0.col + 6;
    if (m->unkA & 1) {
        if (D_801582A0.col != 0) {
            p[8].unk60 = func_8000AE78(D_801582A0.row + 0xB01) + 0x3100;
        } else {
            p[8].unk60 = func_8000AE78(D_801582A0.row + 0xA01) + 0x3100;
        }
    } else {
        p[8].unk60 = D_801582A0.col * 7 + 0x7800 + D_801582A0.row;
        if (D_801582A0.col != 0) {
            p[8].unk74 = 0;
        } else {
            p[8].unk74 = func_8013B478_ovl3(D_801582A0.row, 0);
        }
        p[9].unk60 = D_801582A0.col * 7 + 0x7900 + D_801582A0.row;
    }
    if (col != D_801582A0.col || row != D_801582A0.row) {
        D_8015B9E0 = 0x404;
    }
    return r;
}
