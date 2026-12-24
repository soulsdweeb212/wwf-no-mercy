#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

#ifdef TARGET_PC
/* PC: the box's points are MenuPoints; an entry's +0x68 is a row of D_8014BA98, MenuEntryStyle (its box's points at
 * +0x4); the entries are port_decls.h's MenuEntry (0xA0 bytes on the PC: its addresses from N64 +0x64 on take 8). */
typedef MenuPoint Pos;
typedef MenuEntryStyle Sub;
typedef MenuEntry Part;
#else
typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u16 flag;
} Pos;

typedef struct {
    s32 unk0;
    Pos *unk4;
} Sub;

typedef struct {
    u8 pad0[0x48];
    s16 unk48;
    u8 pad4A[2];
    s8 unk4C;
    u8 pad4D[7];
    s16 unk54;
    u8 unk56;
    u8 unk57;
    u8 pad58[8];
    u16 unk60;
    u16 unk62;
    s32 unk64;
    Sub *unk68;
    u8 pad6C[8];
    s16 unk74;
} Part;
#endif

typedef struct {
    u16 unk0;
    u16 unk2;
} Ent;

typedef struct {
    Ent *unk0;
    u16 unk4;
    u16 unk6;
} Page;

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

extern u16 D_80104D08[];
extern Page D_8014E194[];

void func_8000A3B8(Gfx **);
#ifdef TARGET_PC
/* PC: port_decls.h declares func_8000A888, func_8000AE38 and func_800DD740_ovl1. func_8012A4E4_ovl3 takes the two
 * texts as keys (port_decls.h, MenuKey), as its definition does. */
void func_800DAC40_ovl1(s32, s32 *, s32 *);
void func_8011BD60_ovl3(Gfx *, s32, s32);
void func_80122D88_ovl3(Gfx **, s32, s32 *, s32 *);
void func_8012A4E4_ovl3(Gfx **gfx, Part *part, s32 offsetY, MenuKey label, MenuKey value, s32 width, s32 flags);
#else
s32 func_8000A888(s32, s32);
s32 func_8000AE38(s32);
void func_800DAC40_ovl1(s32, s32 *, s32 *);
s32 func_800DD740_ovl1(s32);
void func_8011BD60_ovl3(Gfx *, s32, s32);
void func_80122D88_ovl3(Gfx **, s32, s32 *, s32 *);
void func_8012A4E4_ovl3(Gfx **, Part *, s32, s32, s32, s32, s32);
#endif
s32 func_80137160_ovl3(s32);

/* func_8012A648_ovl3 - name: drawRecordPage(gfx, part)
 *
 * Draws a page of a records screen (inferred) of D_8014E194: for each row its back and its label character, and as
 * value either the number D_80104D08[i] (pages 0 and 1; its bit 0x8000 sets the 22 bits' top six) or the name of
 * that wrestler (func_8000A888), characters 0xF316 or 0xF315 when there is none.
 */
void func_8012A648_ovl3(Gfx **arg0, Part *arg1) {
    s32 x[4];
    s32 y[4];
    Gfx *g;
    Pos *p;
    Page *page;
    s32 t;
    s32 i;
    s32 dy;
    s32 n;
#ifdef TARGET_PC
    /* PC: the text is a key (port_decls.h, MenuKey): a number drawn as digits or the address of a text, which the N64
     * keeps in the same s32. */
    MenuKey text;
    u32 number;
#else
    s32 text;
#endif
    s32 w;
    s32 ok;

    g = *arg0;
    p = arg1->unk68->unk4;
    t = arg1->unk48;
    if (t <= 0) {
        t += 0x7F;
    }
    i = (arg1->unk60 & 1) ? 4 : 5;
    if (arg1->unk62 >= 2) {
        page = &D_8014E194[2];
    } else {
        page = &D_8014E194[arg1->unk62];
    }
    for (; i >= 0; i--) {
        if (page->unk0[i].unk0 != 0 && i != arg1->unk74) {
            n = t * 13;
            dy = page->unk0[i].unk2 * n / 127;
            GW(g++, 0xE7000000, 0);
            GW(g++, 0xE3001001, 0x8000);
            x[0] = p[2].x;
            x[1] = p[3].x;
            y[0] = p[2].y + dy;
            y[1] = p[3].y + dy;
            if (i == arg1->unk4C) {
                func_800DAC40_ovl1(arg1->unk54, x, y);
            } else {
                func_8011BD60_ovl3(g++, 0x80, arg1->unk56);
            }
            func_80122D88_ovl3(&g, page->unk4, x, y);
            if (i != arg1->unk4C) {
                func_8011BD60_ovl3(g++, 0, arg1->unk56);
            }
            func_8000A3B8(&g);
            w = 0x30;
#ifdef TARGET_PC
            /* PC: the number gets its tag through menu_key_number, each text's address through menu_key_text
             * (port_decls.h). */
            if (arg1->unk62 < 2) {
                number = D_80104D08[i];
                if (number & 0x8000) {
                    number |= 0x3F0000;
                }
                text = menu_key_number(number);
                w = 0x130;
            } else if (D_80104D08[i] != 0) {
                if (func_80137160_ovl3(func_8000AE38(D_80104D08[i])) != 0) {
                    text = menu_key_text(func_8000A888(func_8000AE38(D_80104D08[i]), 0));
                } else {
                    text = menu_key_text(func_800DD740_ovl1(0xF316));
                }
            } else {
                text = menu_key_text(func_800DD740_ovl1(0xF315));
            }
            ok = i == arg1->unk4C;
            func_8012A4E4_ovl3(&g, arg1, dy, menu_key_text(func_800DD740_ovl1(page->unk0[i].unk0)), text, w,
                               page->unk6 | ok);
#else
            if (arg1->unk62 < 2) {
                text = D_80104D08[i];
                if (text & 0x8000) {
                    text |= 0x3F0000;
                }
                text |= 0xC0000000;
                w = 0x130;
            } else if (D_80104D08[i] != 0) {
                if (func_80137160_ovl3(func_8000AE38(D_80104D08[i])) != 0) {
                    text = func_8000A888(func_8000AE38(D_80104D08[i]), 0);
                } else {
                    text = func_800DD740_ovl1(0xF316);
                }
            } else {
                text = func_800DD740_ovl1(0xF315);
            }
            ok = i == arg1->unk4C;
            func_8012A4E4_ovl3(&g, arg1, dy, func_800DD740_ovl1(page->unk0[i].unk0), text, w, page->unk6 | ok);
#endif
        }
    }
    GW(g++, 0xDF000000, 0);
    *arg0 = g;
}
