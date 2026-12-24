#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 4 uses 0x8014FDB0 for a variable of its own; overlay 3's is D_8014FDB0_ovl3. Overlay 1's files name the
 * menus' screens D_80158360_ovl3 (they lie where overlay 2 has memory of its own); overlay 3 uses the same name. */
#define D_8014FDB0 D_8014FDB0_ovl3
#define D_80158360 D_80158360_ovl3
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
/* PC: D_80158BE8 is a place inside the screens D_80158360 (port_decls.h). */
#define D_80158BE8 (D_80158360[7])
#else
extern Menu D_80158BE8;
#endif
extern u16 D_8014FDB0[];
extern s8 D_8014FE28[];
extern s8 D_8014FE08[];
extern s8 D_8014FE24[];
extern s8 D_8014FE2C[];
extern s8 D_8014FE10[];
extern s8 D_8014FE14[];
extern s8 D_8014FE1C[];
extern s8 D_8014FE40[];
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80158154 (s8 [6]) */
extern s8 D_80158154;
#endif

#ifndef TARGET_PC /* on PC, port_decls.h declares func_801091F0_ovl3 */
s32 func_801091F0_ovl3(void);
#endif

/* func_8012D720_ovl3 - name: fillMatchKindMenu()
 *
 * Fills the menu D_80158BE8 with the kinds of match of the game mode: picks a list of numbers (D_8014FE08 and the
 * lists after it) by the mode, and for each number n gives the next entry the pair n of D_8014FDB0 (+0x60 and +0x5A).
 * Clears the low 10 bits of the rule flags first, hides the entries after the list (up to 17), and puts the cursor
 * on D_80158154 (0 when that is negative).
 *
 * Terms:
 *   game mode   func_801091F0_ovl3's answer, the s8 at +0x100 of the match settings D_800A9478.
 *   rule flags  the s32 at D_800A9478 + 0x104; bit 1 (2) is read as two slots a side, a team match (inferred).
 *   menu        one of overlay 3's 0x138-byte menu records (in D_80158360 and on, one for each screen): +0x4 the entry
 *               the cursor is on, +0x14 the address of its entries.
 *   entry       one of a menu record's 0x88-byte entries (the record's +0x14 points to them): +0x4A its flags (bit 0
 *               hides it), +0x60 what it shows.
 *
 * Worth knowing:
 *   - In game mode 2 the first six entries get +0x40 = -85.0; in the others +0x40 = 0.
 *   - Overlay 4 has a variable of its own at 0x8014FDB0 (inferred: the two overlays are never loaded together).
 */
void func_8012D720_ovl3(void) {
    Menu *m = &D_80158BE8;
    Part *p = m->unk14;
    s8 *tab;
    s32 i;

    D_800A9478.unk104 &= ~0x3FF;
    switch (func_801091F0_ovl3()) {
    case 15:
        tab = D_8014FE28;
        break;
    case 0:
        tab = D_8014FE08;
        break;
    case 1:
        tab = D_8014FE24;
        break;
    case 2:
        tab = D_8014FE2C;
        break;
    case 4:
        tab = D_8014FE10;
        break;
    case 5:
    case 6:
        tab = D_8014FE14;
        break;
    case 3:
        tab = D_8014FE1C;
        break;
    default:
        tab = D_8014FE40;
        break;
    }
    for (i = 0; tab[i] >= 0; i++, p++) {
        p->unk60 = D_8014FDB0[tab[i] * 2];
        p->unk5A = D_8014FDB0[tab[i] * 2 + 1];
        if (func_801091F0_ovl3() == 2) {
            if (i < 6) {
                p->unk40 = -85.0f;
            }
        } else {
            p->unk40 = 0;
        }
        p->unk4A &= 0xFFF0;
    }
    if (m->unk4 >= i) {
        m->unk4 = 0;
    }
    for (; i < 17; i++, p++) {
        p->unk4A |= 1;
    }
#ifdef TARGET_PC
    /* PC: D_80158154 is an array of six bytes (port_decls.h); this is its first. */
    if (D_80158154[0] >= 0) {
        D_80158BE8.unk4 = D_80158154[0];
#else
    if (D_80158154 >= 0) {
        D_80158BE8.unk4 = D_80158154;
#endif
    } else {
        D_80158BE8.unk4 = 0;
    }
}
