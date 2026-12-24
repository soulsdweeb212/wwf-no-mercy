#include "common.h"

typedef struct {
    u32 w0;
    u32 w1;
} Gfx;

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

typedef struct {
    s32 min;
    s32 max;
} Range;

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
    u8 pad0[0x56];
    u8 unk56;
    u8 unk57;
    u8 pad58[8];
    u16 unk60;
    u16 unk62;
    s32 unk64;
    Sub *unk68;
} Part;

extern u16 D_8014811C[];
extern Pos *D_8014BE90;
extern Pos *D_8014BE94;

void func_8000A3B8(Gfx **);
s32 func_800DF3BC_ovl1(s32 *, s32);
s32 func_800E06D8_ovl1(Gfx **, s32);
s32 func_8011CD58_ovl3(s32, Range *, s32);
void func_8011CA60_ovl3(Gfx **, Range *, Range *, s32, s32, s32, s32);
void func_8011CB64_ovl3(Gfx **, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void func_8011CE80_ovl3(Gfx **, s32, Range *, Range *, s32, s32);
void func_80122FBC_ovl3(Gfx **, Part *, Pos *);
s32 *func_80127120_ovl3(s32);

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
    s32 *id;
    s32 text;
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
        text = func_800DF3BC_ovl1(id, 0x30);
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
