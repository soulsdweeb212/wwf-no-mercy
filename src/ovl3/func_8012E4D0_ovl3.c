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
    u8 pad4D;
    s8 unk4E;
    s8 unk4F;
    s16 unk50;
    u8 pad52[4];
    u8 unk56;
    u8 pad57[9];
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
#endif

typedef struct {
    u16 unk0;
    u8 unk2;
    u8 unk3;
    u8 pad4[8];
} Slot;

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
    u8 pad11A[0xE];
    Slot unk128[50];
    u8 unk380[16];
    u8 unk390[16];
} Game;

extern Game D_800A9478;

#ifdef TARGET_PC
/* PC: D_80158D20 is a place inside the screens D_80158360 (port_decls.h). */
#define D_80158D20 (D_80158360[8])
#else
extern Menu D_80158D20;
#endif
#ifdef TARGET_PC
/* PC: D_80106640 is a field of port_decls.h's PadRecord D_80106638 (names inside other objects). */
#define D_80106640 D_80106638.unk8
#else
extern u16 D_80106640;
#endif
#ifdef TARGET_PC
/* PC: as below, the buttons of each controller are overlay 1's D_80106646 */
extern u16 D_80106646[];
#else
extern u16 D_80106644[];
#endif
extern s32 D_8015B9E0;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8010AD10_ovl3 */
s32 func_8010AD10_ovl3(s32);
#endif

/* func_8012E4D0_ovl3 - name: updateHandicapMenu()
 *
 * One frame of the menu D_80158D20: entries 0 to 3 hold a value (+0x4C, at least 1) and entry 4 the points left to
 * share out (inferred). For slot i, the controller that func_8010AD10_ovl3(i) names (none for 0, and none for 1
 * unless the cursor is on entry 0) moves a point out of entry i with left (0x200) or back into it with right (0x100);
 * the entry the cursor is on also takes the buttons in D_80106640. Start (0x1000) with no points left puts the cursor
 * on entry 5. Returns 8 when a value changed, else -1. Clears bit 2 of entry 5's flags when no points are left, and
 * sets it otherwise.
 *
 * Terms:
 *   menu   one of overlay 3's 0x138-byte menu records (in D_80158360 and on, one for each screen): +0x4 the entry the
 *          cursor is on, +0x14 the address of its entries.
 *   entry  one of a menu record's 0x88-byte entries (the record's +0x14 points to them): +0x4A its flags (bit 0 hides
 *          it), +0x60 what it shows.
 *
 * Worth knowing:
 *   - That the values are a handicap is a guess from the shape of the code (inferred).
 */
s32 func_8012E4D0_ovl3(void) {
    Menu *m = &D_80158D20;
    Part *p = m->unk14;
    s32 r = -1;
    s32 n;
    s32 c;
    s32 k;
    s32 i;
    u32 btn;

    n = p[4].unk4C;
    for (i = 0; i < 4; i++, p++) {
        k = func_8010AD10_ovl3(i);
        if (k == 0 || (k == 1 && m->unk4 != 0)) {
            btn = 0;
        } else {
#ifdef TARGET_PC
            /* PC: k is 1 or more here; the N64 reads the u16 at 0x80106644 + 2k, which is entry k - 1 of overlay 1's
             * D_80106646, the one variable there (pc_rules 3.8) */
            btn = D_80106646[k - 1];
#else
            btn = D_80106644[k];
#endif
        }
        if (i == m->unk4) {
            btn |= D_80106640;
        }
        c = p->unk4C;
        if ((btn & 0x200) && c >= 2) {
            c--;
            n++;
        } else if ((btn & 0x100) && n != 0) {
            c++;
            n--;
        } else if ((D_80106640 & 0x1000) && n == 0) {
            D_80158D20.unk4 = 5;
            D_8015B9E0 = 0x402;
        }
        if (c != p->unk4C) {
            r = 8;
            p->unk4C = c;
            D_8015B9E0 = 0x404;
        }
    }
    if (m->unk14[4].unk4C != n) {
        m->unk14[4].unk4C = n;
        if (n == 0) {
            m->unk14[5].unk4A &= 0xFFFB;
        } else {
            m->unk14[5].unk4A |= 4;
        }
    }
    return r;
}
