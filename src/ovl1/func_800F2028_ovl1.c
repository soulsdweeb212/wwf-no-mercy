#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

typedef struct {
    u8 unk0;
    u8 unk1;
    u16 unk2;
} Pos;

typedef struct {
    u16 unk0;
    u16 unk2;
    u8 unk4;
    u8 unk5;
    u16 unk6;
} Item;

typedef struct {
    u16 unk0;
    u8 pad2[2];
    u16 unk4;
    u8 pad6[9];
    u8 unkF;
} Sub;

typedef struct {
    u8 pad0[0x10];
    u8 unk10;
    u8 unk11;
    u8 pad12;
    u8 unk13;
    u8 pad14[0x18];
    u16 unk2C;
    u16 unk2E;
    u8 pad30[0xC];
    u8 unk3C;
    u8 unk3D;
    u8 pad3E[0x16];
#ifdef TARGET_PC
    /* PC: N64 +0x54, the current match's address; the PC keeps its row number in D_800F8FA4 */
    s32 matchRow;
#else
    Sub *unk54;
#endif
} S80097EC0;
#ifdef TARGET_PC
/* PC: this view of the run record keeps the offsets of port_decls.h's RunRecord. */
_Static_assert(offsetof(S80097EC0, matchRow) == offsetof(RunRecord, matchRow), "S80097EC0 follows RunRecord");
#endif

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

u8 *func_80007FF8(u8 *);
s32 func_8000805C(u8 *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000A830 and func_800DD740_ovl1 */
u8 *func_8000A830(u16, u8);
u8 *func_800DD740_ovl1(s32);
#endif
void func_800DDEA4_ovl1(Gfx **, s32, s32, s32, s32);
#ifdef TARGET_PC
/* PC: port_decls.h declares func_800EFCC4_ovl1. The three below take the text as their PC definitions do: a key that
 * holds its address whole, or a number (port_decls.h, MenuKey; func_800F0EA0_ovl1 tests it with TEXT_IS_NUMBER, for
 * which a MenuKey's tagged number counts as a number too). */
void func_800F0EA0_ovl1(Gfx **gfx, MenuKey text, s32 x, s32 y, s32 scale, s32 flags);
u8 *func_800F117C_ovl1(s32);
void func_800F11E0_ovl1(Gfx **, MenuKey, s16, s16, s32, s32);
void func_800F1240_ovl1(Gfx **, MenuKey, s32, s32, s32, s32, s32);
#else
void func_800EFCC4_ovl1(Gfx **, u8 *, s32, s32, s32, s32);
void func_800F0EA0_ovl1(Gfx **, u8 *, s32, s32, s32, s32);
u8 *func_800F117C_ovl1(s32);
void func_800F11E0_ovl1(Gfx **, u8 *, s32, s32, s32, s32);
void func_800F1240_ovl1(Gfx **, u8 *, s32, s32, s32, s32, s32);
#endif
void func_800F1760_ovl1(Gfx **, s32, s32, s32);
void func_800F1B90_ovl1(Gfx **, s32, s32, s32);
extern S80097EC0 D_80097EC0;
extern Pos *D_80102BDC[];
extern Item D_80104C50[13];
extern s16 D_80106434;
extern s16 D_801064D8;
extern s16 D_8010660C;
extern s16 D_801066D8;

/* func_800F2028_ovl1 - name: drawRunScreen(gfx)
 *
 * Draws the 13 parts of the run's screen (D_80104C50): moves each to the place the layout D_80102BDC[D_8010660C] gives
 * it and fades it in or out, then draws it by its number: the row's name, the match number, the wrestlers' names, the
 * score box, the grid, texts of the match's record (+0x54) with a darkened box, the tries left, and others.
 */
void func_800F2028_ovl1(Gfx **arg0) {
    Gfx *g = *arg0;
    Item *p;
    Pos *e;
    u8 *str;
    s32 i;
    s32 x;
    s32 y;
    s32 alpha;
    s32 flags;
    s32 n;
    s32 h;

    if (D_8010660C > 0) {
        for (e = D_80102BDC[D_8010660C]; e->unk0 < 0xD; e++) {
            p = &D_80104C50[e->unk0];
            p->unk2 = e->unk2;
            p->unk5 = e->unk1;
            if (p->unk6 < 0x200) {
                if (p->unk6 == 0) {
                    p->unk0 = p->unk2 & 0x1FF;
                    p->unk4 = p->unk5;
                }
                p->unk6 += 0x20;
                if (p->unk6 >= 0x100 && p->unk0 == (p->unk2 & 0x1FF) && p->unk4 == p->unk5) {
                    p->unk6 = 0x200;
                }
            }
            if (p->unk6 >= 0x200) {
                p->unk6 = 0x200;
                p->unk0 = p->unk2 & 0x1FF;
                p->unk4 = p->unk5;
            }
            p->unk6 |= 0x800;
        }
    }
    for (i = 0, p = D_80104C50; i < 0xD; i++, p++) {
        if (!(p->unk6 & 0x800)) {
            s32 v;

            if (p->unk6 > 0x200) {
                p->unk6 = 0;
            }
            v = (u8)p->unk6 - 0x20;
            if (v < 0) {
                v = 0;
            }
            p->unk6 = v;
        }
        p->unk6 &= 0x7FF;
        if (p->unk6 == 0) {
            continue;
        }
        alpha = p->unk6 & 0xFF;
        if (p->unk6 & 0x100) {
            x = p->unk0 + ((p->unk2 & 0x1FF) - p->unk0) * alpha / 256;
            y = p->unk4 + (p->unk5 - p->unk4) * alpha / 256;
            alpha = 0xFF;
        } else {
            x = p->unk0;
            y = p->unk4;
            if (p->unk6 >= 0x100) {
                alpha = 0xFF;
            }
        }
        flags = (p->unk2 << 2) & 0x800;
        if (p->unk2 & 0x400) {
            flags |= 0x100;
        }
        if (p->unk2 & 0x8000) {
            flags |= 1;
        }
        GW(g++, 0xFA000000, alpha);
        GW(g++, 0xFB000000, 0xFFFFFF00);
        switch (i) {
        case 0:
#ifdef TARGET_PC
            /* PC: the text's address goes into the key whole (port_decls.h, MenuKey). */
            func_800F1240_ovl1(&g, menu_key_text(func_800DD740_ovl1(D_80097EC0.unk11 + 0xF6A8)), x, y, 0xF0, 0x8030,
                               flags);
#else
            func_800F1240_ovl1(&g, func_800DD740_ovl1(D_80097EC0.unk11 + 0xF6A8), x, y, 0xF0, 0x8030, flags);
#endif
            break;
        case 1:
#ifdef TARGET_PC
            /* PC: as above. */
            func_800F11E0_ovl1(&g, menu_key_text(func_800F117C_ovl1(D_80097EC0.unk10)), x, y, 0x8030, flags);
#else
            func_800F11E0_ovl1(&g, func_800F117C_ovl1(D_80097EC0.unk10), x, y, 0x8030, flags);
#endif
            break;
        case 2:
            if (D_80097EC0.unk11 == 1) {
#ifdef TARGET_PC
                /* PC: as above. */
                func_800F1240_ovl1(&g, menu_key_text(func_8000A830(D_80097EC0.unk2E, D_80097EC0.unk3D)), x, y + 0x18,
                                   0xF0, 0x8030, flags);
#else
                func_800F1240_ovl1(&g, func_8000A830(D_80097EC0.unk2E, D_80097EC0.unk3D), x, y + 0x18, 0xF0, 0x8030, flags);
#endif
            }
#ifdef TARGET_PC
            /* PC: as above. */
            func_800F1240_ovl1(&g, menu_key_text(func_8000A830(D_80097EC0.unk2C, D_80097EC0.unk3C)), x, y, 0xF0,
                               0x8030, flags);
#else
            func_800F1240_ovl1(&g, func_8000A830(D_80097EC0.unk2C, D_80097EC0.unk3C), x, y, 0xF0, 0x8030, flags);
#endif
            break;
        case 3:
            func_800F1760_ovl1(&g, x, y, flags);
            break;
        case 4:
#ifdef TARGET_PC
            /* PC: as above. */
            func_800F0EA0_ovl1(&g, menu_key_text(func_800F117C_ovl1(D_80097EC0.unk10)), x, y, 0x150, flags);
#else
            func_800F0EA0_ovl1(&g, func_800F117C_ovl1(D_80097EC0.unk10), x, y, 0x150, flags);
#endif
            break;
        case 5:
#ifdef TARGET_PC
            /* PC: as above; +0x54 of the run record holds the current match's row number in D_800F8FA4, not its
             * address (port_decls.h, RunRecord). */
            func_800F0EA0_ovl1(&g, menu_key_text(func_800DD740_ovl1(D_800F8FA4[D_80097EC0.matchRow].unk0)), x, y, 0x100,
                               flags);
#else
            func_800F0EA0_ovl1(&g, func_800DD740_ovl1(D_80097EC0.unk54->unk0), x, y, 0x100, flags);
#endif
            break;
        case 6:
#ifdef TARGET_PC
            /* PC: the current match's row, as above. */
            str = func_800DD740_ovl1(D_800F8FA4[D_80097EC0.matchRow].unk4);
#else
            str = func_800DD740_ovl1(D_80097EC0.unk54->unk4);
#endif
            if (str == NULL) {
                break;
            }
            n = func_8000805C(str);
            h = y + n * 16;
#ifdef TARGET_PC
            /* PC: the current match's row, as above. */
            if (D_800F8FA4[D_80097EC0.matchRow].unkF & 0xF) {
#else
            if (D_80097EC0.unk54->unkF & 0xF) {
#endif
                h += 0x18;
            }
            GW(g++, 0xFCFFFFFF, 0xFFFDF6FB);
            GW(g++, 0xFA000000, (u32)alpha >> 1);
            func_800DDEA4_ovl1(&g, 0, y - 2, 0x1DF, h + 2);
            GW(g++, 0xE7000000, 0);
            GW(g++, 0xFA000000, alpha);
            for (i = 0; i < n; i++, y += 0x10) {
                if (i != 0) {
                    str = func_80007FF8(str);
                }
#ifdef TARGET_PC
                /* PC: as above. */
                func_800F11E0_ovl1(&g, menu_key_text(str), x, y, 0x31, 0x800);
#else
                func_800F11E0_ovl1(&g, str, x, y, 0x31, 0x800);
#endif
            }
#ifdef TARGET_PC
            /* PC: the current match's row, as above; texts and a number go through menu_key_text and
             * menu_key_number, as above. */
            if (D_800F8FA4[D_80097EC0.matchRow].unkF & 0xF) {
                y += 8;
                i = (D_800F8FA4[D_80097EC0.matchRow].unkF & 0xF) - D_80097EC0.unk13;
                func_800F11E0_ovl1(&g, menu_key_text(func_800DD740_ovl1(0xF6A7)), x + 0x40, y, 0x30, 0x100);
                func_800F11E0_ovl1(&g, menu_key_number(i), x + 0x48, y, (i == 0) ? 0x130 : 0x30, 0);
#else
            if (D_80097EC0.unk54->unkF & 0xF) {
                y += 8;
                i = (D_80097EC0.unk54->unkF & 0xF) - D_80097EC0.unk13;
                func_800F11E0_ovl1(&g, func_800DD740_ovl1(0xF6A7), x + 0x40, y, 0x30, 0x100);
                func_800F11E0_ovl1(&g, (u8 *)(i | 0xC0000000), x + 0x48, y, (i == 0) ? 0x130 : 0x30, 0);
#endif
            }
            break;
        case 9:
#ifdef TARGET_PC
            /* PC: as above. */
            func_800F11E0_ovl1(&g, menu_key_text(func_800DD740_ovl1(0xF6A1)), x, y, 0x8000, 0x800);
#else
            func_800F11E0_ovl1(&g, func_800DD740_ovl1(0xF6A1), x, y, 0x8000, 0x800);
#endif
            break;
        case 10:
#ifdef TARGET_PC
            /* PC: as above; a number goes through menu_key_number. */
            func_800F11E0_ovl1(&g, menu_key_text(func_800DD740_ovl1(0xF6A2)), x, y, 0x8030, 0x100);
            func_800F11E0_ovl1(&g, menu_key_text(func_800DD740_ovl1(0xF6A3)), x + 8, y + 0xA, 0x30, 0);
            func_800F11E0_ovl1(&g, menu_key_number((D_800F8FA4[D_80097EC0.matchRow].unkF & 0xF) - D_80097EC0.unk13),
                               x + 0x30, y + 0xA, 0x30, 0);
#else
            func_800F11E0_ovl1(&g, func_800DD740_ovl1(0xF6A2), x, y, 0x8030, 0x100);
            func_800F11E0_ovl1(&g, func_800DD740_ovl1(0xF6A3), x + 8, y + 0xA, 0x30, 0);
            func_800F11E0_ovl1(&g, (u8 *)(((D_80097EC0.unk54->unkF & 0xF) - D_80097EC0.unk13) | 0xC0000000), x + 0x30, y + 0xA, 0x30, 0);
#endif
            func_800EFCC4_ovl1(&g, func_800DD740_ovl1(0xF6A4), x, y + 0x20, D_801066D8, 0);
            break;
        case 11:
#ifdef TARGET_PC
            /* PC: as above. */
            func_800F0EA0_ovl1(&g, menu_key_text(func_800DD740_ovl1(0xF6A5)), x, y, 0x200, 0xC00);
#else
            func_800F0EA0_ovl1(&g, func_800DD740_ovl1(0xF6A5), x, y, 0x200, 0xC00);
#endif
            break;
        case 7:
            func_800F1B90_ovl1(&g, x - D_80106434, y - D_801064D8, alpha);
            break;
        case 12:
            GW(g++, 0xFCFFFFFF, 0xFFFDF6FB);
            GW(g++, 0xFA000000, (u32)alpha >> 1);
            func_800DDEA4_ovl1(&g, 0, 0, 0x1DF, 0xEF);
            GW(g++, 0xE7000000, 0);
            GW(g++, 0xFA000000, alpha);
#ifdef TARGET_PC
            /* PC: as above. */
            func_800F11E0_ovl1(&g, menu_key_text(func_800DD740_ovl1(0xF69C)), x, y, 0x8030, 0xC00);
            func_800F11E0_ovl1(&g, menu_key_text(func_800DD740_ovl1(0xF69D)), x, y + 0x18, 0x8030, 0xC00);
#else
            func_800F11E0_ovl1(&g, func_800DD740_ovl1(0xF69C), x, y, 0x8030, 0xC00);
            func_800F11E0_ovl1(&g, func_800DD740_ovl1(0xF69D), x, y + 0x18, 0x8030, 0xC00);
#endif
            func_800EFCC4_ovl1(&g, func_800DD740_ovl1(0xF6A4), x, y + 0x2C, D_801066D8, 0);
            break;
        }
    }
    D_8010660C = -1;
    *arg0 = g;
}
