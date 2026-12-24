#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name these overlay 3 variables D_80158360_ovl3 and D_8015B9E0_ovl3 (they lie where overlay 2
 * has memory of its own); overlay 3 uses the same names, so both reach one variable each. */
#define D_80158360 D_80158360_ovl3
#define D_8015B9E0 D_8015B9E0_ovl3
/* PC: the menus' screens, their entries and the entries' definitions are port_decls.h's MenuScreen, MenuEntry and
 * MenuEntryDef, whose fields have the names of this file's views (but for the union at +0x74, below). */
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
    union {
        struct {
            s16 unk74;
            s16 unk76;
            s16 unk78;
            s16 unk7A;
            s16 unk7C;
        } s;
        u8 unk74[6];
    } u;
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
    u8 unk0[4];
    s8 unk4;
    u8 unk5[5];
} Row;

typedef struct {
    u16 unk0[3];
    u16 unk6;
    u16 unk8;
} Pad;

u8 *func_800E6DDC_ovl1(s32);
s32 func_800E6E2C_ovl1(s32);
void func_80141284_ovl3(Part *, s32, s32);
void func_80141EA4_ovl3(s32);
void func_801425B8_ovl3(Part *);
void func_801426D8_ovl3(Part *);
s32 func_80142BA0_ovl3(Part *, s32);
#ifdef TARGET_PC
/* PC: D_8015AB98 is no variable of its own: it is screen 33 of D_80158360. */
#define D_8015AB98 (D_80158360[33])
#else
extern Menu D_8015AB98;
#endif
extern Row D_8014F7AC[];
extern u8 D_80106268[];
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80106638, a PadRecord: this file's Pad.unk6 is its pressed */
extern Pad D_80106638;
#endif
extern s16 D_800457A4;
extern s32 D_801507C8;
extern s32 D_801507CC;
extern s32 D_8015B9E0;

/* func_80142CAC_ovl3 - name: runColourMenu()
 *
 * One frame of the menu D_8015AB98 (inferred: a part's colours): on entry 10, Up/Down (0x800, 0x400) pick a colour
 * place, Left/Right (0x200, 0x100) its shade and C-up/C-down (pressed 0x8, 0x4) its colour group, and the part is
 * repainted (func_801426D8_ovl3); on entry 9 the d-pad steps a value through the row's count.
 * Refreshes the figure after 7 frames without change. Returns -1, or D_800457A4.
 *
 * Terms:
 *   screen  one of the menus' 0x2B screens, each with a 0x138-byte menu record in D_80158360; D_800457A4 is the one
 *           shown.
 *   menu    one of overlay 3's 0x138-byte menu records (in D_80158360 and on, one for each screen): +0x4 the entry the
 *           cursor is on, +0x14 the address of its entries.
 *   entry   one of a menu record's 0x88-byte entries (the record's +0x14 points to them): +0x4A its flags (bit 0 hides
 *           it), +0x60 what it shows.
 *
 * Worth knowing:
 *   - Nothing calls it: no jal, j or address of it in the ROM (inferred: left over).
 *   - Entry 9's path reads i before setting it: it is whatever the caller left in s1.
 */
s32 func_80142CAC_ovl3(void) {
    Menu *m = &D_8015AB98;
    Part *p = &D_8015AB98.unk14[D_8015AB98.unk4];
    Row *row;
    u8 *colours;
    s32 i;
    s32 n;
    s32 c;
    s32 max;
    s32 old;

    func_800E6DDC_ovl1(0);
    if (D_8015AB98.unk4 == 10) {
        if (p->unk48 != 0) {
            func_801425B8_ovl3(p);
            return D_800457A4;
        }
#ifdef TARGET_PC
        /* PC: MenuEntry names this file's u.unk74 (the bytes from +0x74) text74. */
        colours = p->text74;
#else
        colours = p->u.unk74;
#endif
        c = colours[p->unk4C];
        for (i = 0, n = 0; i < 6; i++) {
            n += (p->unk62 >> i) & 1;
        }
        if (n != 0 && (D_80106638.unk8 & 0x800)) {
            if (--p->unk4C < 0) {
                p->unk4C = n - 1;
            }
            D_8015B9E0 = 0x401;
        } else if (n != 0 && (D_80106638.unk8 & 0x400)) {
            if (++p->unk4C >= n) {
                p->unk4C = 0;
            }
            D_8015B9E0 = 0x401;
        } else {
            if (p->unk62 & 0x40) {
                max = 3;
            } else if (p->unk62 & 0x80) {
                max = 7;
            } else {
                max = 11;
            }
            if (D_80106638.unk8 & 0x200) {
                if (c & 0xF) {
                    c--;
                } else {
                    c = max;
                }
            } else if (D_80106638.unk8 & 0x100) {
                if ((c & 0xF) < max) {
                    c++;
                } else {
                    c &= ~0xF;
                }
            } else if (!(p->unk62 & 0xC0)) {
#ifdef TARGET_PC
                /* PC: D_80106638 is a PadRecord; this file's Pad.unk6 (+0x06) is its pressed. */
                if (D_80106638.pressed & 8) {
                    c -= 0x10;
                    if (c < 0) {
                        c += 0x30;
                    }
                } else if (D_80106638.pressed & 4) {
                    c += 0x10;
                    if (c >= 0x30) {
                        c -= 0x30;
                    }
                }
#else
                if (D_80106638.unk6 & 8) {
                    c -= 0x10;
                    if (c < 0) {
                        c += 0x30;
                    }
                } else if (D_80106638.unk6 & 4) {
                    c += 0x10;
                    if (c >= 0x30) {
                        c -= 0x30;
                    }
                }
#endif
            }
            if (colours[p->unk4C] != c) {
                colours[p->unk4C] = c;
                func_801426D8_ovl3(p);
                D_8015B9E0 = 0x404;
            }
        }
    } else if (D_8015AB98.unk4 == 9) {
        row = &D_8014F7AC[p->unk60 & 0xFF];
        if (row->unk4 >= 2 && (D_80106638.unk8 & 0x330)) {
#ifdef TARGET_PC
            /* PC: MenuEntry names this file's u.s.unk74 to u.s.unk7C unk74 to unk7C. */
            old = p->unk78;
#else
            old = p->u.s.unk78;
#endif
            /* i is not set on this path, as in the ROM */
#ifdef TARGET_PC
            /* PC: this path reads i before anything sets it: on the N64 the register s1 as the caller left it. Nothing
             * calls this function (no jal, j or address of it in the ROM, inferred), so no caller says what s1 holds:
             * the PC stops here if the path is ever reached. */
            port_fatal("func_80142CAC_ovl3: path 9 reads the caller's register s1, which the PC does not have");
#endif
            do {
#ifdef TARGET_PC
                /* PC: unk78, as above. */
                if (D_80106638.unk8 & 0x220) {
                    if (--p->unk78 < 0) {
                        p->unk78 = row->unk4 - 1;
                    }
                } else {
                    if (++p->unk78 >= row->unk4) {
                        p->unk78 = 0;
                    }
                }
#else
                if (D_80106638.unk8 & 0x220) {
                    if (--p->u.s.unk78 < 0) {
                        p->u.s.unk78 = row->unk4 - 1;
                    }
                } else {
                    if (++p->u.s.unk78 >= row->unk4) {
                        p->u.s.unk78 = 0;
                    }
                }
#endif
            } while ((i & 0xFF) == 0);
#ifdef TARGET_PC
            /* PC: unk76 and unk78, as above. */
            if (old != p->unk78) {
                p->unk76 = i & 0xFF;
                D_8015B9E0 = 0x40A;
                func_80141284_ovl3(p, 8, ((u32)i >> 16) & 0xFF);
                m->unk14[p->unk62].unk78 = p->unk78;
            }
#else
            if (old != p->u.s.unk78) {
                p->u.s.unk76 = i & 0xFF;
                D_8015B9E0 = 0x40A;
                func_80141284_ovl3(p, 8, ((u32)i >> 16) & 0xFF);
                m->unk14[p->unk62].u.s.unk78 = p->u.s.unk78;
            }
#endif
        } else if (func_80142BA0_ovl3(p, 8) != 0) {
            D_801507C8 = 0;
            D_8015B9E0 = 0x404;
        }
        if (D_801507C8 < 0 && func_800E6E2C_ovl1(0) == 0) {
            func_801425B8_ovl3(&m->unk14[10]);
            D_801507C8 = 0;
        }
#ifdef TARGET_PC
        /* PC: unk74 and unk78, as above. */
        if (D_801507CC != p->unk4C + p->unk74 + (p->unk78 << 8)) {
            if (++D_801507C8 >= 7) {
                D_801507CC = p->unk4C + p->unk74 + (p->unk78 << 8);
                func_80141EA4_ovl3(D_80106268[p->unk4C + p->unk74]);
                D_801507C8 = -1;
            }
        }
#else
        if (D_801507CC != p->unk4C + p->u.s.unk74 + (p->u.s.unk78 << 8)) {
            if (++D_801507C8 >= 7) {
                D_801507CC = p->unk4C + p->u.s.unk74 + (p->u.s.unk78 << 8);
                func_80141EA4_ovl3(D_80106268[p->unk4C + p->u.s.unk74]);
                D_801507C8 = -1;
            }
        }
#endif
    }
    return -1;
}
