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
    u8 pad10[2];
    s16 unk12;
    u16 unk14;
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
    u8 pad7C[0xC];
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
    u8 pad0[0x104];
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
} Game;

#ifdef TARGET_PC
/* PC: the rows are port_decls.h's SaveEntry (D_800A84F8). */
typedef SaveEntry Res;
#else
typedef struct {
    u8 unk0;
    u8 unk1;
    s8 unk2;
    u8 unk3;
    s16 unk4;
    s8 unk6;
    s8 unk7;
} Res;
#endif

typedef struct {
    u8 pad0[8];
    Res unk8[0x46];
} Unk800A84F0;

typedef struct {
    u8 pad0[0x14];
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
} Bracket;

extern Game D_800A9478;
#ifdef TARGET_PC
/* PC: the rows at +8 of D_800A84F0 are port_decls.h's D_800A84F8, a variable of its own. */
#else
extern Unk800A84F0 D_800A84F0;
#endif
extern Bracket D_800A10E4;
#ifdef TARGET_PC
/* PC: D_80158F90 is a place inside the screens D_80158360 (port_decls.h). */
#define D_80158F90 (D_80158360[10])
#else
extern Menu D_80158F90;
#endif
extern s32 D_8015B9E0;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80130124_ovl3 */
s32 func_80130124_ovl3(s32);
#endif
void func_80130814_ovl3(void);
s32 func_80130E98_ovl3(s32);
s32 func_801310C8_ovl3(Part *);

/* func_801312CC_ovl3 - name: updateMatchSidesMenu(buttons)
 *
 * One frame of the menu D_80158F90: up (0x800) and down (0x400) step the pairing (stepPairing) or, on the entry
 * whose item is 0x44B, the chosen slot +0x116 through the two sides; other buttons go to func_801310C8_ovl3. Returns
 * its result, or -1.
 *
 * Terms:
 *   menu   one of overlay 3's 0x138-byte menu records (in D_80158360 and on, one for each screen): +0x4 the entry the
 *          cursor is on, +0x14 the address of its entries.
 *   entry  one of a menu record's 0x88-byte entries (the record's +0x14 points to them): +0x4A its flags (bit 0 hides
 *          it), +0x60 what it shows.
 */
s32 func_801312CC_ovl3(s32 arg0) {
    Menu *m = &D_80158F90;
    Part *part = &m->unk14[m->unk4];
    Part *p = m->unk14;
    s32 r = -1;
    s32 max;
    s32 n;
    s32 cur;

    if (D_800A9478.unk112 >= 10) {
        max = 6;
    } else if (D_800A9478.unk112 >= 9) {
        max = 5;
    } else if (D_800A9478.unk112 >= 5) {
        max = 2;
    } else {
        max = 1;
    }
    if (m->unk14[1].unk4A & 0xF) {
        if (D_800A10E4.unk30 >= 0) {
            n = D_800A10E4.unk30;
            if (arg0 & 0x800) {
                func_80130E98_ovl3(-1);
            } else if (arg0 & 0x400) {
                func_80130E98_ovl3(1);
            }
            if (n != D_800A10E4.unk30) {
#ifdef TARGET_PC
                /* PC: the rows are D_800A84F8 (see above). */
                D_800A9478.unk116 = D_800A84F8[D_800A10E4.unk30].unk6;
                D_800A9478.unk118 = D_800A84F8[D_800A10E4.unk30].unk7;
#else
                D_800A9478.unk116 = D_800A84F0.unk8[D_800A10E4.unk30].unk6;
                D_800A9478.unk118 = D_800A84F0.unk8[D_800A10E4.unk30].unk7;
#endif
                p->unk4C = func_80130124_ovl3(D_800A10E4.unk30);
                func_80130814_ovl3();
                D_8015B9E0 = 0x401;
            }
        }
    }
    if (part->unk64->unk12 == 0x44B) {
        if (arg0 & 0x800) {
            D_800A9478.unk116--;
            if (m->unk14[20].unk4A & 0xF) {
                if (D_800A9478.unk116 < 0) {
                    D_800A9478.unk116 = D_800A10E4.unk18 + D_800A10E4.unk1C - 1;
                }
            } else if (m->unk4 >= 9) {
                if (D_800A9478.unk116 < D_800A10E4.unk18) {
                    D_800A9478.unk116 = -1;
                }
            } else if (D_800A9478.unk116 < 0) {
                D_800A9478.unk116 = -1;
            }
        } else if (arg0 & 0x400) {
            D_800A9478.unk116++;
            if (m->unk14[20].unk4A & 0xF) {
                if (D_800A9478.unk116 >= D_800A10E4.unk18 + D_800A10E4.unk1C) {
                    D_800A9478.unk116 = 0;
                }
            } else if (m->unk4 >= 9) {
                if (D_800A9478.unk116 >= D_800A10E4.unk18 + D_800A10E4.unk1C) {
                    D_800A9478.unk116 = -1;
                }
            } else if (D_800A9478.unk116 >= D_800A10E4.unk18) {
                D_800A9478.unk116 = -1;
            }
        } else {
            r = func_801310C8_ovl3(part);
            if (r < 0 && D_800A10E4.unk1C != 0) {
                if (arg0 & 0x30) {
                    if (m->unk4 >= 9) {
                        D_800A9478.unk116 -= D_800A10E4.unk18;
                        if (D_800A9478.unk116 >= D_800A10E4.unk18) {
                            D_800A9478.unk116 = D_800A10E4.unk18 - 1;
                        }
                    } else {
                        D_800A9478.unk116 += D_800A10E4.unk18;
                        if (D_800A9478.unk116 >= D_800A10E4.unk18 + D_800A10E4.unk1C) {
                            D_800A9478.unk116 = D_800A10E4.unk18 + D_800A10E4.unk1C - 1;
                        }
                    }
                } else if (m->unk14[m->unk4].unk4A & 0xF) {
                    if (D_800A9478.unk116 < D_800A10E4.unk18 / 2) {
                        D_800A9478.unk116++;
                    } else if (D_800A9478.unk116 < D_800A10E4.unk18) {
                        D_800A9478.unk116--;
                    } else if (D_800A9478.unk116 < D_800A10E4.unk18 + D_800A10E4.unk1C / 2) {
                        D_800A9478.unk116++;
                    } else {
                        D_800A9478.unk116--;
                    }
                }
            }
        }
        if (D_800A9478.unk116 < 0) {
            cur = 0x14;
        } else if (D_800A9478.unk116 >= D_800A10E4.unk18) {
            cur = D_800A9478.unk116 - D_800A10E4.unk18 + 9;
        } else {
            cur = D_800A9478.unk116 + 1;
        }
        if (m->unk4 != cur) {
            r = 10;
            m->unk4 = cur;
            D_8015B9E0 = 0x401;
        }
        D_800A9478.unk118 = -1;
    } else if (part->unk64->unk12 == 0x44A) {
        if (m->unk14[20].unk60 == 0x642) {
            n = D_800A9478.unk116;
            if (arg0 & 0x800) {
                if (p->unk4C >= 4) {
                    D_800A9478.unk116 = D_800A10E4.unk18 + D_800A10E4.unk1C - 1;
                } else {
                    D_800A9478.unk116 = D_800A10E4.unk18 - 1;
                }
            } else if (arg0 & 0x400) {
                if (p->unk4C >= 4) {
                    D_800A9478.unk116 = D_800A10E4.unk18;
                } else {
                    D_800A9478.unk116 = 0;
                }
            }
            if (n != D_800A9478.unk116) {
                if (D_800A9478.unk116 >= D_800A10E4.unk18) {
                    m->unk4 = D_800A9478.unk116 - D_800A10E4.unk18 + 9;
                } else {
                    m->unk4 = D_800A9478.unk116 + 1;
                }
                D_8015B9E0 = 0x401;
                r = 10;
            }
        }
        if (r < 0) {
            if (arg0 & 0x20) {
                if (p->unk4C != 0) {
                    p->unk4C--;
                } else {
                    p->unk4C = max;
                }
                D_8015B9E0 = 0x40A;
            } else if (arg0 & 0x10) {
                p->unk4C++;
                if (p->unk4C > max) {
                    p->unk4C = 0;
                }
                D_8015B9E0 = 0x40A;
            }
        }
    }
    return r;
}
