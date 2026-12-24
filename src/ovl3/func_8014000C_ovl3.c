#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name the menus' screens D_80158360_ovl3 (they lie where overlay 2 has memory of its own);
 * overlay 3 uses the same name, so both reach one variable. */
#define D_80158360 D_80158360_ovl3
#endif

#ifdef TARGET_PC
/* PC: the menus' screens and their entries are port_decls.h's MenuScreen and MenuEntry, whose fields have the names of
 * this file's views. This file only stores into unkA, so MenuScreen's u16 gives the N64's bytes. */
typedef MenuEntry Part;
typedef MenuScreen Menu;
/* PC: D_8015A6B8 is no variable of its own: it is screen 29 of D_80158360. */
#define D_8015A6B8 (D_80158360[29])
#else
typedef struct {
    u8 pad0[0x4A];
    u16 unk4A;
    u8 pad4C[0x60 - 0x4C];
    u16 unk60;
    u16 unk62;
    u8 pad64[0x88 - 0x64];
} Part;

typedef struct {
    u8 pad0[4];
    s16 unk4;
    u8 pad6[0xA - 6];
    s16 unkA;
    u8 padC[0x14 - 0xC];
    Part *unk14;
    u8 pad18[0x138 - 0x18];
} Menu;

extern Menu D_8015A6B8;
#endif
extern s32 D_800A4038[4];
extern s32 D_800A8958[4];
extern s16 D_80105EA0[4];
extern s8 D_80105A30[4];
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801091F0_ovl3 (group 1's section: it returns an s8) */
s32 func_801091F0_ovl3(void);
#endif

/* func_8014000C_ovl3 - name: openPlayerSetup()
 *
 * Sets up the menu D_8015A6B8 (inferred: the controllers' setup): entry 0 shows text 0x61C in game modes 0, 2, 4, 5
 * and 6 (entry 1 shown), else 0x61B (entry 1 hidden); cursor to 0; copies the four players' wrestlers and costumes
 * (D_800A4038, D_800A8958) into D_80105EA0 and D_80105A30. Returns state 0x1D.
 *
 * Terms:
 *   game mode  func_801091F0_ovl3's answer, the s8 at +0x100 of the match settings D_800A9478.
 *   menu       one of overlay 3's 0x138-byte menu records (in D_80158360 and on, one for each screen): +0x4 the entry
 *              the cursor is on, +0x14 the address of its entries.
 *   entry      one of a menu record's 0x88-byte entries (the record's +0x14 points to them): +0x4A its flags (bit 0
 *              hides it), +0x60 what it shows.
 */
s32 func_8014000C_ovl3(void) {
    Menu *m = &D_8015A6B8;
    Part *p = m->unk14;
    s32 i;

    switch (func_801091F0_ovl3()) {
    case 0:
    case 2:
    case 4:
    case 5:
    case 6:
        p[0].unk60 = 0x61C;
        p[1].unk4A &= 0xFFF0;
        break;
    default:
        p[0].unk60 = 0x61B;
        p[1].unk4A |= 1;
        break;
    }
    D_8015A6B8.unk4 = 0;
    m->unkA = 0;
    for (i = 0; i < 4; i++) {
        D_80105EA0[i] = D_800A4038[i];
        D_80105A30[i] = D_800A8958[i];
    }
    return 0x1D;
}
