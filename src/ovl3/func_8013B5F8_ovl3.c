#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name the menus' screens D_80158360_ovl3 (they lie where overlay 2 has memory of its own);
 * overlay 3 uses the same name, so both reach one variable. */
#define D_80158360 D_80158360_ovl3
#endif

#ifdef TARGET_PC
/* PC: the menus' screens, their entries, the entries' definitions and their looks (the rows of D_8014BA98) are
 * port_decls.h's MenuScreen, MenuEntry, MenuEntryDef and MenuEntryStyle, whose fields have the names of this file's
 * views. D_80159200 is no variable of its own: it is screen 12 of the screens D_80158360. */
#define D_80159200 (D_80158360[12])
typedef MenuEntryStyle Item;
typedef MenuEntryDef ItemDef;
typedef MenuEntry Part;
typedef MenuScreen Menu;
#else
typedef struct {
    u8 pad0[0xC];
} Item;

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
    Item *unk68;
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
    u16 unk0;
    u16 unk2;
    u16 unk4;
} Row;

typedef struct {
    u8 pad0[0x32];
    s16 unk32;
} Src;

typedef struct {
    u8 pad0[0x68];
#ifdef TARGET_PC
    /* PC: seven rows, as D_800A3E48 has (0x1D8 bytes); the ids that index them, D_801507E0's, are 0 to 6. */
    Src unk68[7];
#else
    Src unk68[0x19];
#endif
} S800A3E48;

typedef struct {
    u8 pad0[0x104];
    s32 unk104;
} Game;

typedef struct {
    s8 unk0;
    u8 pad1[0x21];
} Team;

typedef struct {
    u8 pad0[0xD8];
    Team unkD8[15];
} S800BD4D0;

typedef struct {
    u8 pad0[0x2C];
    u8 unk2C;
    u8 unk2D;
    u8 pad2E[8];
} Career;

typedef struct {
    s8 unk0;
    s8 unk1;
} S8015B928;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_801091F0_ovl3 (group 1's section: it returns an s8) */
s32 func_801091F0_ovl3(void);
#endif
void func_800E3664_ovl1(void);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800D9AB0_ovl1 (it returns 0, 1 or 2 in an s32) */
u8 func_800D9AB0_ovl1(s32, s16, s16);
#endif
extern u16 D_801507E0[];
#ifndef TARGET_PC /* on PC, port_decls.h declares D_8014BA98, and D_80159200 is a macro (above) */
extern Item D_8014BA98[];
extern Menu D_80159200;
#endif
extern Game D_800A9478;
extern S800A3E48 D_800A3E48;
#ifdef TARGET_PC
/* PC: D_800BD4D0 is 0xD0 bytes; the rows at its +0xD8 are the variable D_800BD5A8 (as the developer boot's table). */
extern Team D_800BD5A8[15];
#else
extern S800BD4D0 D_800BD4D0;
#endif
extern Career D_80158170[];
extern S8015B928 *D_8015B928;
#ifdef TARGET_PC
/* PC: D_80158158 is byte 4 of D_80158154 (port_decls.h, s8 [6]; pc_rules 3.8). */
#define D_80158158 (D_80158154[4])
#else
extern s8 D_80158158;
#endif

/* func_8013B5F8_ovl3 - name: fillModeMenu(state)
 *
 * Fills the eight entries of the menu record D_80159200 from the table D_801507E0 (3 u16s a row: key, layout row of
 * D_8014BA98, unlock item): row 0 always, the others by D_800A9478 +0x104 bit 1 (rows with key 0x8511 only then).
 * An entry is greyed (+0x4A bit 3) when its item is locked (func_800D9AB0_ovl1(8, item, 0), D_800A3E48 +0x32 flags,
 * or in game mode 2 a team member of D_800BD4D0). Unused entries are hidden. Puts the cursor on the entry of the
 * last choice (D_80158158, else D_8015B928 +1) unless it is greyed. Returns 0xC when an entry was filled, else state.
 *
 * Terms:
 *   game mode  func_801091F0_ovl3's answer, the s8 at +0x100 of the match settings D_800A9478.
 *   menu       one of overlay 3's 0x138-byte menu records (in D_80158360 and on, one for each screen): +0x4 the entry
 *              the cursor is on, +0x14 the address of its entries.
 *   entry      one of a menu record's 0x88-byte entries (the record's +0x14 points to them): +0x4A its flags (bit 0
 *              hides it), +0x60 what it shows.
 *
 * Worth knowing:
 *   - Does nothing in game mode 7 (func_801091F0_ovl3).
 *   - Overlay 4 uses the address 0x80159200 for a variable of its own (inferred: the two overlays are never loaded
 *     together).
 */
s32 func_8013B5F8_ovl3(s32 arg0) {
    Part *p;
    Team *t;
    s32 i;
    s32 n;
    s32 j;
    s32 ok;
    s32 id;
    s32 sel;
    s32 k;

    if (func_801091F0_ovl3() != 7) {
        func_800E3664_ovl1();
        p = D_80159200.unk14;
        n = 0;
        for (i = 0; i < 8; i++) {
            ok = 0;
            if (i == 0) {
                ok = 1;
            } else if (D_800A9478.unk104 & 2) {
                if (D_801507E0[i * 3] == 0x8511) {
                    ok = 1;
                }
            } else if (D_801507E0[i * 3] != 0x8511) {
                ok = 1;
            }
            if (ok) {
                p->unk4A &= 0xFFF0;
                p->unk60 = D_801507E0[i * 3];
                p->unk68 = &D_8014BA98[D_801507E0[i * 3 + 1]];
                if (D_801507E0[i * 3] == 0x850F) {
                    p->unk4A &= 0xFFF7;
                } else {
                    id = D_801507E0[i * 3 + 2];
                    if (func_800D9AB0_ovl1(8, id, 0) != 0) {
                        if (D_800A3E48.unk68[id].unk32 != 0) {
                            if (func_801091F0_ovl3() == 3 && (D_800A3E48.unk68[id].unk32 & 1)) {
                                p->unk4A &= 0xFFF7;
                            } else {
                                p->unk4A |= 8;
                            }
                        } else if (func_801091F0_ovl3() == 2) {
#ifdef TARGET_PC
                            /* PC: D_800BD5A8 (see above) */
                            for (j = 0, t = D_800BD5A8; j < D_80158170[0].unk2D; j++, t++) {
#else
                            for (j = 0, t = D_800BD4D0.unkD8; j < D_80158170[0].unk2D; j++, t++) {
#endif
                                if (t->unk0 == id) {
                                    p->unk4A |= 8;
                                    break;
                                }
                            }
                            if (j == D_80158170[0].unk2D) {
                                p->unk4A &= 0xFFF7;
                            }
                        } else {
                            p->unk4A &= 0xFFF7;
                        }
                    } else {
                        p->unk4A |= 8;
                    }
                }
                p++;
                n++;
            }
        }
        for (j = n; j < 8; j++, p++) {
            p->unk4A |= 1;
            p->unk60 = 0xFFFF;
        }
        if (func_801091F0_ovl3() == 2) {
            sel = D_80158158;
        } else {
            ok = 0;
            if (D_80158158 >= 0) {
                sel = D_80158158;
                ok = 1;
            }
            if (!ok) {
                if (D_8015B928->unk1 >= 0) {
                    sel = D_8015B928->unk1;
                    ok = 1;
                }
                if (!ok) {
                    sel = -1;
                }
            }
        }
        j = 0;
        if (sel >= 0) {
            p = D_80159200.unk14;
            k = sel + 1;
            for (; j < 8; j++, p++) {
                if (p->unk60 == D_801507E0[k * 3]) {
                    break;
                }
            }
        }
        p = D_80159200.unk14;
        if (p[j].unk4A & 8) {
            D_80159200.unk4 = 0;
        } else {
            D_80159200.unk4 = j;
        }
        if (n != 0) {
            return 0xC;
        }
    }
    return arg0;
}
