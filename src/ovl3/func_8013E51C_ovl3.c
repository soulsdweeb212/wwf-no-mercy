#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name the menus' screens D_80158360_ovl3 (they lie where overlay 2 has memory of its own);
 * overlay 3 uses the same name, so both reach one variable. */
#define D_80158360 D_80158360_ovl3
#endif

#ifdef TARGET_PC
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
#endif

typedef struct {
    s32 col;
    s32 row;
    s32 unk8;
    s32 pos;
} Cur;

typedef struct {
    s32 cols;
    s32 rows;
} Size;

typedef struct {
    s32 year;
    s32 month;
    s32 day;
} Date;

extern Cur D_801582A0;
extern Size D_801581F0;
#ifdef TARGET_PC
/* PC: D_8015A804 is no variable of its own: it is the entries (+0x14) of screen 30 of D_80158360. */
#define D_8015A804 (D_80158360[30].unk14)
#else
extern Part *D_8015A804;
#endif
extern Date D_8015B818;

s32 func_8013DBD0_ovl3(s32, s32);
void func_8013DDF0_ovl3(Part *);

/* puts the cursor on the current year, month or day */
void func_8013E51C_ovl3(void) {
    Part *p = &D_8015A804[8];
    s32 col;
    s32 row;
    s32 n;
    s32 day;

    switch (D_801582A0.pos) {
    case 0:
        p->unk60 = 0x7C40;
        n = D_8015B818.year;
        n -= 0x79E;
        p->unk62 = 0;
        col = n % 5;
        row = n / 5;
        break;
    case 1:
        p->unk60 = 0x7C44;
        n = D_8015B818.month;
        n--;
        p->unk62 = 0;
        col = n % 6;
        row = n / 6;
        break;
    default:
        p->unk60 = 0x7C45;
        day = D_8015B818.day - 1;
        col = day % 7;
        row = day / 7;
        p->unk74 = func_8013DBD0_ovl3(D_8015B818.year, D_8015B818.month);
        break;
    }
    func_8013DDF0_ovl3(p);
    if (D_801582A0.col != 0xF) {
        D_801582A0.col = col;
        D_801582A0.row = row;
        if (row >= 6) {
            p->unk62 = row;
            if (p->unk62 > D_801581F0.rows - 6) {
                p->unk62 = D_801581F0.rows - 6;
            }
            D_801582A0.row -= p->unk62;
        }
    }
}
