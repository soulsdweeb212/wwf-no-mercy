#include "common.h"

typedef struct {
    u32 w0;
    u32 w1;
} Gfx;

typedef struct {
    s16 x, y, z;
    u16 flag;
    s16 s, t;
    u8 r, g, b, a;
} Vtx;

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

typedef struct {
    s32 min;
    s32 max;
} Range;

typedef struct {
    s16 x, y, z;
    u16 flag;
} Pos;

typedef struct {
    s32 unk0;
    Pos *unk4;
} Sub;

typedef struct {
    u8 pad0[0x54];
    s16 unk54;
    u8 unk56;
    u8 unk57;
    u8 pad58[8];
    u16 unk60;
    u16 unk62;
    u8 pad64[4];
    Sub *unk68;
} Obj;

typedef struct {
    u8 pad0[4];
    u16 unk4;
    u16 unk6;
} Tex;

extern Vtx *D_80158328;

s8 func_8000AB9C(s32, s32);
char *func_8000A830(s32, s32);
s32 func_8000AE78(u16);
s32 func_8003D7C0(char *);
u32 func_80034AE0(Vtx *);
void func_800DAC40_ovl1(s32, Range *, Range *);
Tex *func_800E0804_ovl1(Gfx **, u16, s32);
Tex *func_800E06D8_ovl1(Gfx **, s32);
void func_8011BD60_ovl3(Gfx *, s32, s32);
void func_8011C004_ovl3(Vtx *, Range *, Range *, s32, s32, s32, s32);
s32 func_8011D894_ovl3(Gfx **, Vtx *, u16, s32 *, s32 *, s8, u8, s32);

/* func_8011DCC4_ovl3 - name: drawWrestlerCard(gfx, part, row, page)
 *
 * Draws a wrestler's card (inferred): the wrestler is the part's +0x62 with costume +0x60 & 3. With +0x57 set: the
 * wrestler's picture row (func_800E0804_ovl1 of func_8000AB9C + 0x45B3, or 0x45B2 for a wrestler without a name) in
 * the first pair of points, and picture 0x4599 in the second; otherwise the same picture in the third pair, a tinted
 * badge (func_8011D894_ovl3 with 0x459D, colour 4 for wrestlers whose row is below 0x41, else 3) and picture 0x459C
 * in the fourth.
 *
 * Terms:
 *   part  one thing on a menu screen, a 0x88-byte entry that func_80106B14_ovl3 hands to a drawing function by its kind
 *         (+0x60's high byte): +0x54 its frame count, +0x56 its opacity, +0x57 its highlight, +0x68 the address of a
 *         record whose +0x4 is the part's box (its points: x, y, s, t, an s16 each).
 */
void func_8011DCC4_ovl3(Gfx **arg0, Obj *arg1, s32 arg2, s32 arg3) {
    Range x;
    Range y;
    Gfx *g;
    s32 w;
    s32 h;
    Pos *pos;
    s32 id;
    s32 slot;
    u16 pic;
    s32 kind;
    Tex *tex;

    g = *arg0;
    pos = arg1->unk68->unk4;
    GW(g++, 0xFC5196A3, 0x112CFE7F);
    id = arg1->unk62;
    slot = arg1->unk60 & 3;
    pic = func_8000AB9C(id, slot) + 0x45B3;
    arg2 += (arg3 - 0x1A) * 9;
    if (arg1->unk57 != 0) {
        x.min = pos[0].x;
        y.min = pos[0].y;
        x.max = pos[1].x;
        y.max = pos[1].y;
        func_800DAC40_ovl1(arg1->unk54, &x, &y);
        if (func_8003D7C0(func_8000A830(id, slot)) == 0) {
            tex = func_800E0804_ovl1(&g, 0x45B2, arg2);
        } else {
            tex = func_800E0804_ovl1(&g, pic, arg2);
        }
        if (tex != NULL) {
            GW(g++, 0x01004010, func_80034AE0(D_80158328));
            GW(g++, 0xFA000000, arg1->unk56 | 0x40404000);
            func_8011C004_ovl3(D_80158328++, &x, &y, 0, 0, tex->unk4, tex->unk6);
            D_80158328 += 3;
            GW(g++, 0x07080A0E, 0x80E0C);
        }
        x.min = pos[2].x;
        y.min = pos[2].y;
        x.max = pos[3].x;
        y.max = pos[3].y;
        func_800DAC40_ovl1(arg1->unk54, &x, &y);
        tex = func_800E06D8_ovl1(&g, 0x4599);
        if (tex != NULL) {
            GW(g++, 0xFA000000, arg1->unk56);
            GW(g++, 0x01004018, func_80034AE0(D_80158328));
            func_8011C004_ovl3(D_80158328++, &x, &y, 0, 0, tex->unk4, tex->unk6);
            D_80158328 += 3;
            GW(g++, 0x07101216, 0x101614);
        }
    } else {
        func_8011BD60_ovl3(g++, 0, arg1->unk56);
        x.min = pos[4].x;
        y.min = pos[4].y;
        x.max = pos[5].x;
        y.max = pos[5].y;
        func_800DAC40_ovl1(arg1->unk54, &x, &y);
        if (func_8003D7C0(func_8000A830(id, slot)) == 0) {
            tex = func_800E0804_ovl1(&g, 0x45B2, arg2);
        } else {
            tex = func_800E0804_ovl1(&g, pic, arg2);
        }
        if (tex != NULL) {
            GW(g++, 0x01004010, func_80034AE0(D_80158328));
            func_8011C004_ovl3(D_80158328++, &x, &y, 0, 0, tex->unk4, tex->unk6);
            D_80158328 += 3;
            GW(g++, 0x07080A0E, 0x80E0C);
        }
        x.min = pos[6].x;
        y.min = pos[6].y;
        x.max = pos[7].x;
        y.max = pos[7].y;
        func_800DAC40_ovl1(arg1->unk54, &x, &y);
        if (func_8000AE78(arg1->unk62) < 0x41) {
            kind = 4;
        } else {
            kind = 3;
        }
        if (func_8011D894_ovl3(&g, D_80158328, 0x459D, &w, &h, 0, 0xA0, kind) != 0) {
            GW(g++, 0x01004018, func_80034AE0(D_80158328));
            func_8011C004_ovl3(D_80158328++, &x, &y, 0, 0, w, h);
            D_80158328 += 3;
            GW(g++, 0x07101216, 0x101614);
            GW(g++, 0xE3001001, 0x8000);
        }
        GW(g++, 0xFA000000, arg1->unk56);
        x.min = pos[6].x;
        y.min = pos[6].y;
        x.max = pos[7].x;
        y.max = pos[7].y;
        func_800DAC40_ovl1(arg1->unk54, &x, &y);
        tex = func_800E06D8_ovl1(&g, 0x459C);
        if (tex != NULL) {
            GW(g++, 0x01004018, func_80034AE0(D_80158328));
            func_8011C004_ovl3(D_80158328++, &x, &y, 0, 0, tex->unk4, tex->unk6);
            D_80158328 += 3;
            GW(g++, 0x07101216, 0x101614);
        }
    }
    *arg0 = g;
}
