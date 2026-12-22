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
    s32 year;
    s32 month;
    s32 day;
#ifdef TARGET_PC
    /* PC: +0xC, D_8015B824: 0x8015B818 to 0x8015B827 is one object of four s32 (func_801324E8_ovl3 keeps a pair at
     * +0x8), whose last is no variable of its own. */
    s32 unkC;
#endif
} Date;

extern Cur D_801582A0;
#ifdef TARGET_PC
/* PC: D_8015A804 is no variable of its own: it is the entries (+0x14) of screen 30 of D_80158360. */
#define D_8015A804 (D_80158360[30].unk14)
#else
extern Part *D_8015A804;
#endif
extern Date D_8015B818;
#ifdef TARGET_PC
/* PC: D_8015B824 is Date's unkC (above). */
#define D_8015B824 (D_8015B818.unkC)
#else
extern s32 D_8015B824;
#endif
#ifdef TARGET_PC
/* PC: D_8010555A is no variable of its own: it is the second of the text entry's two buffers of 0x22 bytes at
 * D_80105538 (func_8013DEE4_ovl3). */
extern u8 D_80105538[2][0x22];
#define D_8010555A D_80105538[1]
#else
extern u8 D_8010555A[];
#endif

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
