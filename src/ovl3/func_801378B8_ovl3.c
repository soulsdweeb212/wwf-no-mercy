#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name these overlay 3 variables D_80158360_ovl3 and D_8015B9E0_ovl3 (they lie where overlay 2
 * has memory of its own); overlay 3 uses the same names, so both reach one variable each. */
#define D_80158360 D_80158360_ovl3
#define D_8015B9E0 D_8015B9E0_ovl3
#endif

#ifdef TARGET_PC
/* PC: the menus' screens and entries are port_decls.h's MenuScreen and MenuEntry, an entry's definition MenuEntryDef. */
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

#ifndef TARGET_PC /* on PC, port_decls.h defines Stable, the rows of D_800A9990 */
typedef struct {
    u8 pad0[0x38];
} Stable;
#endif

typedef struct {
    u8 pad0[0x10C];
    s16 unk10C;
    s16 unk10E;
    s16 unk110;
    u8 pad112[0x12];
#ifdef TARGET_PC
    /* PC: port_decls.h's MatchRules.chosenRow: which row, as a number (MATCH_ROW_MAIN, MATCH_ROW_OVL3). */
    s32 unk124;
#else
    Stable *unk124;
#endif
} S800A9478;

void func_8012D2A0_ovl3(Part *, s32, s32, s32);
void func_80137468_ovl3(s32);
s32 func_8013765C_ovl3(s32, Menu *);
s32 func_801371EC_ovl3(s32);
extern S800A9478 D_800A9478;
extern Stable D_800A9990[];
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80158360 */
extern Menu D_80158360[];
#endif
extern s16 D_8015B8A0[];
extern s32 D_8015B80C;
extern s32 D_8015B9E0;

void func_801378B8_ovl3(s32 arg0) {
    Menu *m = &D_80158360[arg0];
    Part *p = m->unk14;
    s16 *q;
    s32 i;
    s32 n;
    s32 cur;

    p += 9;
    if (p->unk60 & 0x80) {
        D_800A9478.unk10E = D_8015B8A0[p->unk7A];
#ifdef TARGET_PC
        /* PC: the chosen row is kept as a number: row n of D_800A9990 is MATCH_ROW_MAIN + n (port_decls.h). */
        D_800A9478.unk124 = MATCH_ROW_MAIN + D_800A9478.unk10E;
#else
        D_800A9478.unk124 = &D_800A9990[D_800A9478.unk10E];
#endif
        if (D_8015B80C != 1) {
            p->unk4A |= 8;
        }
        p->unk60 = D_800A9478.unk10E + 0x32C0;
        func_8012D2A0_ovl3(p, 0, 0x10, 0xE0);
        D_80158360[arg0].unk4 = p->unk78;
        func_80137468_ovl3(arg0);
        p = m->unk14;
        for (i = 0; i < 13; i++, p++) {
            if (i != 9) {
                p->unk4A &= 0xFFFD;
            }
        }
        m->unk4 = func_8013765C_ovl3(m->unk4, m);
        D_8015B9E0 = 0x40A;
    } else {
        if (D_8015B80C != 1) {
            p->unk4A &= 0xFFF7;
        }
        p->unk60 |= 0x80;
        func_8012D2A0_ovl3(p, 3, 0x10, 0xE0);
        for (i = 0, cur = 0, n = 0, q = D_8015B8A0; i < 12; i++) {
            if (i == (p->unk60 & 0x1F)) {
                cur = n;
            }
            if (func_801371EC_ovl3(i) != 0) {
                *q++ = i;
                n++;
            }
        }
        p->unk74 = n - n / 2;
        p->unk76 = n / 2;
        p->unk78 = m->unk4;
        p->unk7C = p->unk7A = cur;
        D_80158360[arg0].unk4 = 9;
        p = m->unk14;
        for (i = 0; i < 13; i++, p++) {
            if (i != 9) {
                p->unk4A |= 2;
            }
        }
        D_8015B9E0 = 0x413;
    }
}
