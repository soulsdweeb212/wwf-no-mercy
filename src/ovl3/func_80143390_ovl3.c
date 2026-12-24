#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name the menus' screens D_80158360_ovl3 (they lie where overlay 2 has memory of its own);
 * overlay 3 uses the same name, so both reach one variable. */
#define D_80158360 D_80158360_ovl3
#endif

#ifdef TARGET_PC
/* PC: the menus' screens, their entries and the entries' definitions are port_decls.h's MenuScreen, MenuEntry and
 * MenuEntryDef, whose fields have the names of this file's views. This file only stores into unk5C. */
typedef MenuEntryDef ItemDef;
typedef MenuEntry Part;
typedef MenuScreen Menu;
#else
typedef struct {
    s16 unk0;
    s16 unk2;
    u16 unk4;
    u8 unk6[4];
    u8 padA[4];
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

void func_800E875C_ovl1(void);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800E76D0_ovl1 */
void func_800E76D0_ovl1(u16, u16);
#endif
s16 func_800E7F70_ovl1(s32);
void func_80141284_ovl3(Part *, s32, s32);
s32 func_80140590_ovl3(void);
#ifdef TARGET_PC
/* PC: D_8015ACD0 is no variable of its own: it is screen 34 of D_80158360. */
#define D_8015ACD0 (D_80158360[34])
#else
extern Menu D_8015ACD0;
#endif
extern u16 *D_801064A8;
extern u16 *D_8015B924;
extern u16 *D_80158334;
extern u8 *D_80105B64;

/* func_80143390_ovl3 - name: openMoveEditor()
 *
 * Sets up the menu D_8015ACD0 (inferred: a wrestler's moves): copies the 0xB0 move values D_8015B924 to D_801064A8,
 * loads the move set (func_800E76D0_ovl1 with D_80158334[0] and [6]) and shows either the move list at the move
 * D_8015ACD0 +0x0A names (entry 7) or the six groups.
 *
 * Terms:
 *   menu   one of overlay 3's 0x138-byte menu records (in D_80158360 and on, one for each screen): +0x4 the entry the
 *          cursor is on, +0x14 the address of its entries.
 *   entry  one of a menu record's 0x88-byte entries (the record's +0x14 points to them): +0x4A its flags (bit 0 hides
 *          it), +0x60 what it shows.
 */
void func_80143390_ovl3(void) {
    Menu *m = &D_8015ACD0;
    Part *p = D_8015ACD0.unk14;
    u16 *dst = D_801064A8;
    u16 *src = D_8015B924;
    s32 i;

    p[6].unk4A |= 1;
    p[8].unk4A |= 1;
    p[7].unk4A |= 1;
    for (i = 0; i < 0xB0; i++) {
        *dst++ = *src++;
    }
    func_800E875C_ovl1();
    func_800E76D0_ovl1(D_80158334[0], D_80158334[6]);
    if (m->unkA != 0) {
        for (i = 0; i < 6; i++) {
            p[i].unk4A |= 1;
            p[i].unk40 = p[i].unk64->unk0;
            p[i].unk44 = p[i].unk64->unk2;
        }
        p[9].unk4A |= 1;
        p[10].unk4A |= 1;
        p += 7;
        p->unk60 = 0x5A00;
        p->unk62 = 0x20;
        p->unk76 = func_800E7F70_ovl1(0x20);
        for (i = 0; i < p->unk76; i++) {
            if (D_80105B64[i] == (m->unkA & 0x3FFF)) {
                break;
            }
        }
        func_80141284_ovl3(p, 6, (i < p->unk76) ? i : 0);
        p->unk4A &= 0xFFDC;
        p->unk40 = p->unk64->unk0;
        p->unk44 = p->unk64->unk2;
        p->unk5C = p->unk64->unk4;
        D_8015ACD0.unk4 = 7;
    } else {
        for (i = 0; i < 6; i++) {
            p[i].unk4A &= 0xFFFC;
            p[i].unk40 = p[i].unk64->unk0;
            p[i].unk44 = p[i].unk64->unk2;
        }
        D_8015ACD0.unk4 = 0;
        p[9].unk4A &= 0xFFF0;
        if (func_80140590_ovl3() != 0) {
            p[9].unk60 = 0x63F;
            p[9].unk40 = (p[9].unk64->unk0 + p[10].unk64->unk0) / 2;
            p[10].unk4A |= 1;
        } else {
            p[9].unk60 = 0x642;
            p[9].unk40 = p[9].unk64->unk0;
            p[10].unk4A &= 0xFFF0;
        }
    }
}
