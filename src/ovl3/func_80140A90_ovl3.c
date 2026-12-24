#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
} ItemDef;

typedef struct {
    u8 pad0[0x40];
    f32 unk40;
    f32 unk44;
    s16 unk48;
    u16 unk4A;
    u8 pad4C[0x14];
    u16 unk60;
    u16 unk62;
    ItemDef *unk64;
    u8 pad68[0x20];
} Part; /* 0x88 */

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
    u8 unk0[0x4E];
} Info;

typedef struct {
    s16 unk0;
    u8 unk2;
    u8 pad3[9];
} Slot;

typedef struct {
    u8 pad0[0x128];
    Slot unk128[50];
} Game;

extern Game D_800A9478;
extern Menu D_8015A928;
extern Info *D_80106618;
extern Info *D_80106510;
extern void *D_80106148;
extern void *D_80158334;
extern void *D_8015B924;
extern u8 *D_8015B898;
extern s32 D_8015B80C;
extern s32 D_801581FC;
extern s32 D_801581D8;

void *func_800007D4(s32);
void func_801405C8_ovl3(s32, s32, s32, s32);
void func_801420F0_ovl3(void);
void func_8010791C_ovl3(Part *, s32);

/* func_80140A90_ovl3 - name: openWrestlerEditor(slot)
 *
 * Starts editing the wrestler of match slot slot: takes five heap blocks (D_80106618 the four costumes, D_80106148 his
 * record, D_80158334 the move values, D_8015B924 their packed form, D_8015B898 the looks), loads him
 * (func_801405C8_ovl3 twice) and sets up the menu D_8015A928's entries. Returns the next menu state.
 *
 * Terms:
 *   match slots  the 50 rows of 0xC bytes at D_800A9478 + 0x128: +0x0 a wrestler, +0x2 his costume in the low two bits,
 *                +0x3 a team or side byte (inferred).
 *   menu         one of overlay 3's 0x138-byte menu records (in D_80158360 and on, one for each screen): +0x4 the entry
 *                the cursor is on, +0x14 the address of its entries.
 *   entry        one of a menu record's 0x88-byte entries (the record's +0x14 points to them): +0x4A its flags (bit 0
 *                hides it), +0x60 what it shows.
 */
s32 func_80140A90_ovl3(s32 arg0) {
    Menu *m = &D_8015A928;
    Part *p = m->unk14;
    s32 i;

    D_80106618 = func_800007D4(0x138);
    D_80106148 = func_800007D4(0xD8);
    D_80158334 = func_800007D4(0x6C);
    D_8015B924 = func_800007D4(0x160);
    D_8015B898 = func_800007D4(0x3F);
    D_80106510 = &D_80106618[D_800A9478.unk128[arg0].unk2];
    func_801405C8_ovl3(D_800A9478.unk128[arg0].unk0, -1, -1, 0x84);
    func_801405C8_ovl3(D_800A9478.unk128[arg0].unk0, -1, -1, 0x1F);
    func_801420F0_ovl3();
    m->unkA = arg0;
    for (i = 0; i < 9; i++) {
        p[i].unk4A &= 0xFFF0;
        func_8010791C_ovl3(&p[i], 0);
        p[i].unk44 = p[i].unk64->unk2;
    }
    for (; i < 14; i++) {
        p[i].unk4A |= 1;
    }
    p[7].unk62 = 0;
    if (D_8015B80C == 4) {
        m->unk14[5].unk4A |= 1;
        m->unk14[6].unk4A |= 1;
        p[7].unk60 = 0x63F;
        p[7].unk40 = (p[7].unk64->unk0 + p[8].unk64->unk0) / 2;
        p[8].unk4A |= 1;
        D_8015A928.unk4 = 7;
    } else {
        p[7].unk60 = 0x642;
        p[7].unk40 = p[7].unk64->unk0;
        p[8].unk4A &= 0xFFF0;
        D_8015A928.unk4 = 0;
    }
    D_801581FC = 0;
    D_801581D8 = 0;
    return 0x1F;
}
