#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

#ifdef TARGET_PC
/* PC: Range is port_decls.h's MenuRange, which the functions declared there take. */
typedef MenuRange Range;
#else
typedef struct {
    s32 min;
    s32 max;
} Range;
#endif

#ifdef TARGET_PC
/* PC: Pos is a point of a part's box, port_decls.h's MenuPoint, the type of D_8014BE64's lists (z and flag here are
 * its s and t). */
typedef MenuPoint Pos;
#else
typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u16 flag;
} Pos;
#endif

#ifdef TARGET_PC
/* PC: an entry's +0x68 is a row of D_8014BA98, MenuEntryStyle (its box's points at +0x4); the entries are
 * port_decls.h's MenuEntry (0xA0 bytes on the PC: its addresses from N64 +0x64 on take 8). */
typedef MenuEntryStyle Sub;
typedef MenuEntry Part;
#else
typedef struct {
    s32 unk0;
    Pos *unk4;
} Sub;

typedef struct {
    u8 pad0[0x56];
    u8 unk56;
    u8 unk57;
    u8 pad58[8];
    u16 unk60;
    u16 unk62;
    s32 unk64;
    Sub *unk68;
} Part;
#endif

extern u16 D_8014811C[];
#ifdef TARGET_PC
/* PC: D_8014BE90 and D_8014BE94 are entries 11 and 12 of the table D_8014BE64, which port_decls.h declares. */
#define D_8014BE90 D_8014BE64[11]
#define D_8014BE94 D_8014BE64[12]
#else
extern Pos *D_8014BE90;
extern Pos *D_8014BE94;
#endif

void func_8000A3B8(Gfx **);
#ifdef TARGET_PC
/* PC: port_decls.h declares func_800DF3BC_ovl1, func_800E06D8_ovl1, func_8011CD58_ovl3 and func_8011CE80_ovl3.
 * func_80127120_ovl3 returns the text's address, as its definition does. */
void func_8011CA60_ovl3(Gfx **, Range *, Range *, s32, s32, s32, s32);
void func_8011CB64_ovl3(Gfx **, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void func_80122FBC_ovl3(Gfx **, Part *, Pos *);
u8 *func_80127120_ovl3(s32 id);
#else
s32 func_800DF3BC_ovl1(s32 *, s32);
s32 func_800E06D8_ovl1(Gfx **, s32);
s32 func_8011CD58_ovl3(s32, Range *, s32);
void func_8011CA60_ovl3(Gfx **, Range *, Range *, s32, s32, s32, s32);
void func_8011CB64_ovl3(Gfx **, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void func_8011CE80_ovl3(Gfx **, s32, Range *, Range *, s32, s32);
void func_80122FBC_ovl3(Gfx **, Part *, Pos *);
s32 *func_80127120_ovl3(s32);
#endif

/* func_80128384_ovl3 - name: drawCareerHeader(gfx, part)
 *
 * Draws a career screen's head (inferred): a shadow bar, two backs of picture 0x4846, the picture D_8014811C of the
 * part's code & 0xF, the selection pulse, and the field text func_80127120_ovl3 of the part's code.
 *
 * Terms:
 *   part  one thing on a menu screen, a 0x88-byte entry that func_80106B14_ovl3 hands to a drawing function by its kind
 *         (+0x60's high byte): +0x54 its frame count, +0x56 its opacity, +0x57 its highlight, +0x68 the address of a
 *         record whose +0x4 is the part's box (its points: x, y, s, t, an s16 each).
 */
void func_80128384_ovl3(Gfx **arg0, Part *arg1) {
    Range x;
    Range y;
    Gfx *g;
    Pos *p;
    s32 n;
    s32 tex;
    s32 i;
#ifdef TARGET_PC
    /* PC: the text's address and its drawn entry are a u8 pointer and a TextSlot (an s32 pointer and an s32 on the
     * N64). */
    u8 *id;
    TextSlot *text;
#else
    s32 *id;
    s32 text;
#endif
    s32 w;

    g = *arg0;
    func_8011CB64_ovl3(&g, 0x78, -3, 0x10E, 0, 0, 0, 0, (u8)(arg1->unk56 / 3), 0);
    GW(g++, 0xFA000000, arg1->unk56);
    n = arg1->unk60 & 0xF;
    p = arg1->unk68->unk4;
    for (i = 0; i < 2; i++) {
        if (n == 3) {
            if (i == 0) {
                x.min = p[0].x;
                y.min = p[0].y;
                x.max = p[2].x;
                y.max = p[2].y;
            } else {
                x.min = p[4].x;
                y.min = p[4].y;
                x.max = p[5].x;
                y.max = p[5].y;
            }
        } else if (i == 0) {
            x.min = p[0].x;
            y.min = p[0].y;
            x.max = p[1].x;
            y.max = p[1].y;
        } else {
            x.min = p[3].x;
            y.min = p[3].y;
            x.max = p[5].x;
            y.max = p[5].y;
        }
        if (func_800E06D8_ovl1(&g, 0x4846) != 0) {
            func_8011CA60_ovl3(&g, &x, &y, 0, 0, 0x80, 0x10);
        }
    }
    tex = D_8014811C[n];
    if (arg1->unk57 == 0) {
        if (tex == 0x484C) {
            func_80122FBC_ovl3(&g, arg1, D_8014BE90);
        } else {
            func_80122FBC_ovl3(&g, arg1, D_8014BE94);
        }
    }
    GW(g++, 0xFA000000, arg1->unk56);
    if (tex == 0x484C) {
        x.min = p[6].x;
        y.min = p[6].y;
        x.max = p[8].x;
        y.max = p[8].y;
        if (func_800E06D8_ovl1(&g, tex) != 0) {
            func_8011CA60_ovl3(&g, &x, &y, 0, 0, 0x80, 0x10);
        }
    } else {
        x.min = p[6].x;
        y.min = p[6].y;
        x.max = p[7].x;
        y.max = p[7].y;
        if (func_800E06D8_ovl1(&g, tex) != 0) {
            func_8011CA60_ovl3(&g, &x, &y, 0, 0, 0x40, 0x10);
        }
    }
    GW(g++, 0xE7000000, 0);
    id = func_80127120_ovl3(arg1->unk60);
    if (id != NULL) {
#ifdef TARGET_PC
        /* PC: the text's address is a pointer, which the key holds whole (port_decls.h, MenuKey). */
        text = func_800DF3BC_ovl1(menu_key_text(id), 0x30);
#else
        text = func_800DF3BC_ovl1(id, 0x30);
#endif
        if (text != 0) {
            GW(g++, 0xFA000000, arg1->unk56 | 0x6FFF00);
            func_8000A3B8(&g);
            if (tex == 0x484C) {
                x.min = p[9].x;
                y.min = p[9].y;
                x.max = p[10].x;
                y.max = p[10].y;
                w = 0x28;
            } else {
                x.min = p[11].x;
                y.min = p[11].y;
                x.max = p[12].x;
                y.max = p[12].y;
                w = 0xE6;
            }
            func_8011CE80_ovl3(&g, text, &x, &y, 0, func_8011CD58_ovl3(text, &x, w));
        }
    }
    *arg0 = g;
}
