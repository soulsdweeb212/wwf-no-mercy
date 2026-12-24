#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name these overlay 3 variables D_80158360_ovl3 and D_8015B9E0_ovl3 (they lie where overlay 2
 * has memory of its own); overlay 3 uses the same names, so both reach one variable each. */
#define D_80158360 D_80158360_ovl3
#define D_8015B9E0 D_8015B9E0_ovl3
/* PC: the menus' screens, their entries and the entries' definitions are port_decls.h's MenuScreen, MenuEntry and
 * MenuEntryDef, whose fields have the names of this file's views. This file only tests bits of unk7C, which its
 * s16 keeps. */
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
    u16 unk7C;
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

s32 func_80142BA0_ovl3(Part *, s32);
s32 func_80140590_ovl3(void);
void func_8010791C_ovl3(Part *, s32);
void func_800E859C_ovl1(s32, s32);
void func_800E815C_ovl1(s32, s32);
void func_800E875C_ovl1(void);
s32 func_800E8754_ovl1(s32, s32);
#ifdef TARGET_PC
/* PC: D_8015ACD0 is no variable of its own: it is screen 34 of D_80158360. */
#define D_8015ACD0 (D_80158360[34])
#else
extern Menu D_8015ACD0;
#endif
extern u16 *D_801064A8;
extern u8 *D_80105B64;
typedef struct {
    u16 unk0[3];
    u16 unk6;
    u16 unk8;
} Pad;

#ifndef TARGET_PC /* on PC, port_decls.h declares D_80106638, a PadRecord: this file's Pad.unk6 is its pressed */
extern Pad D_80106638;
#endif
extern s16 D_800457A4;
extern s32 D_8015B9E0;

/* func_80143EA0_ovl3 - name: runMoveEditor()
 *
 * One frame of the move editor D_8015ACD0: acts on the entry under the cursor (6 the list, 7 a move, 8 back), sets a
 * move's button (func_800E8754_ovl1 with 0x8000, 0x2000 or 0x4000) and returns the number of rows to scroll or the
 * next menu state, -1 to stay.
 *
 * Terms:
 *   menu   one of overlay 3's 0x138-byte menu records (in D_80158360 and on, one for each screen): +0x4 the entry the
 *          cursor is on, +0x14 the address of its entries.
 *   entry  one of a menu record's 0x88-byte entries (the record's +0x14 points to them): +0x4A its flags (bit 0 hides
 *          it), +0x60 what it shows.
 *
 * Worth knowing:
 *   - It rewrites the pressed buttons of D_80106638 (bits 0x4000 or 0x8000) so that the menu code after it goes back.
 */
s32 func_80143EA0_ovl3(void) {
    s32 rows = 0;
    s32 ret = -1;
    Menu *m = &D_8015ACD0;
    Part *p = &D_8015ACD0.unk14[D_8015ACD0.unk4];
    s32 bits;
    s32 k;

    switch (D_8015ACD0.unk4) {
        case 6:
            rows = 8;
            if (p->unk48 == 0 && (p->unk76 == 1 || (D_8015ACD0.unkA & 0x8000))) {
#ifdef TARGET_PC
                /* PC: D_80106638 is a PadRecord; this file's Pad.unk6 (+0x06) is its pressed. */
                if (p->unk62 == 1 || (D_8015ACD0.unkA & 0x8000)) {
                    D_80106638.pressed = (D_80106638.pressed & 0x6FFF) | 0x4000;
                } else {
                    D_80106638.pressed = (D_80106638.pressed & 0x6FFF) | 0x8000;
                }
#else
                if (p->unk62 == 1 || (D_8015ACD0.unkA & 0x8000)) {
                    D_80106638.unk6 = (D_80106638.unk6 & 0x6FFF) | 0x4000;
                } else {
                    D_80106638.unk6 = (D_80106638.unk6 & 0x6FFF) | 0x8000;
                }
#endif
                return ret;
            }
            break;
        case 7:
            if (p->unk48 == 0) {
                if (!(D_8015ACD0.unkA & 0x8000)) {
                    k = D_80105B64[p->unk74 + p->unk4C];
                    func_800E859C_ovl1(k, D_801064A8[k] & 0xFFF);
                    rows = 6;
                    if (D_8015ACD0.unk14[8].unk78 >= 0) {
                        func_800E815C_ovl1(D_8015ACD0.unk14[8].unk78, D_8015ACD0.unk14[8].unk7A);
                        func_800E875C_ovl1();
                        D_8015ACD0.unk14[8].unk78 = -1;
                        rows = 0;
                    } else {
                        if (D_8015ACD0.unkA == 0 && func_80140590_ovl3() == 0) {
#ifdef TARGET_PC
                            /* PC: PadRecord's pressed, as above. */
                            if ((D_80106638.pressed & 1) && (p->unk7C & 0x80)) {
                                bits = 0x8000;
                            } else if ((D_80106638.pressed & 0x20) && (p->unk7C & 0x20)) {
                                bits = 0x2000;
                            } else if ((D_80106638.pressed & 0x10) && (p->unk7C & 0x40)) {
                                bits = 0x4000;
                            } else {
                                bits = 0;
                            }
#else
                            if ((D_80106638.unk6 & 1) && (p->unk7C & 0x80)) {
                                bits = 0x8000;
                            } else if ((D_80106638.unk6 & 0x20) && (p->unk7C & 0x20)) {
                                bits = 0x2000;
                            } else if ((D_80106638.unk6 & 0x10) && (p->unk7C & 0x40)) {
                                bits = 0x4000;
                            } else {
                                bits = 0;
                            }
#endif
                            if (bits != 0) {
                                if (func_800E8754_ovl1(k, bits) != 0) {
                                    D_8015B9E0 = 0x405;
                                }
                                rows = 0;
                            }
                        }
                    }
                } else {
#ifdef TARGET_PC
                    /* PC: PadRecord's pressed, as above. */
                    D_80106638.pressed = (D_80106638.pressed & 0x6FFF) | 0x4000;
#else
                    D_80106638.unk6 = (D_80106638.unk6 & 0x6FFF) | 0x4000;
#endif
                }
            }
            break;
        case 8:
            if (D_8015ACD0.unkA & 0x8000) {
#ifdef TARGET_PC
                /* PC: PadRecord's pressed, as above. */
                D_80106638.pressed = (D_80106638.pressed & 0x6FFF) | 0x4000;
#else
                D_80106638.unk6 = (D_80106638.unk6 & 0x6FFF) | 0x4000;
#endif
            } else {
                rows = 9;
            }
            break;
        default:
            if (p->unk48 != 0) {
                return D_800457A4;
            }
            if (m->unkA & 0x8000) {
                m->unkA &= 0x7FFF;
            }
            func_8010791C_ovl3(p, 0);
            break;
    }
    if (rows != 0 && func_80142BA0_ovl3(p, rows) != 0) {
        D_8015B9E0 = 0x404;
    }
    return ret;
}
