#include "common.h"

typedef struct {
    u32 w0;
    u32 w1;
} Gfx;

typedef struct {
    s32 min;
    s32 max;
} Range;

typedef struct {
    s16 x, y, z;
    u16 flag;
} Pos;

typedef struct {
    s16 x, y, z;
    u16 flag;
    s16 s, t;
    u8 r, g, b, a;
} Vtx;

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

typedef struct {
    u8 pad0[0x54];
    s16 unk54;
} Part;

extern Vtx *D_80158328;
extern s32 D_8014FCFC;
extern s32 D_8014FD00;

u32 func_80034AE0(Vtx *);
void func_800DAC40_ovl1(s32, Range *, Range *);
s32 func_8011D894_ovl3(Gfx **, Vtx *, s32, s32 *, s32 *, s32, s32, s32);
void func_8011C004_ovl3(Vtx *, Range *, Range *, s32, s32, s32, s32);

/* func_80122FBC_ovl3 - name: drawSelectionPulse(gfx, part, box)
 *
 * Draws the pulsing frame around a selected part (inferred): picture 0x4583 (func_8011D894_ovl3) stretched over the
 * box's first two corners, widened by 3 + 1.5 * count pixels across and 1 + 0.5 * count down. count is D_8014FCFC,
 * which goes up to 10 and down to 0 by one each call; D_8014FD00 says which way.
 *
 * Terms:
 *   part  one thing on a menu screen, a 0x88-byte entry that func_80106B14_ovl3 hands to a drawing function by its kind
 *         (+0x60's high byte): +0x54 its frame count, +0x56 its opacity, +0x57 its highlight, +0x68 the address of a
 *         record whose +0x4 is the part's box (its points: x, y, s, t, an s16 each).
 *
 * Worth knowing:
 *   - Overlay 4 has a variable of its own at 0x8014FD00 (inferred: the two overlays are never loaded together).
 */
void func_80122FBC_ovl3(Gfx **arg0, Part *arg1, Pos *arg2) {
    Pos v[2];
    Range x;
    Range y;
    Gfx *g;
    s32 w;
    s32 h;

    g = *arg0;
    if (D_8014FD00 != 0) {
        D_8014FCFC++;
        if (D_8014FCFC > 10) {
            D_8014FD00 = 0;
            D_8014FCFC = 10;
        }
    } else {
        D_8014FCFC--;
        if (D_8014FCFC <= 0) {
            D_8014FD00 = 1;
            D_8014FCFC = 0;
        }
    }
    v[0].x = arg2[0].x - (D_8014FCFC * 1.5 + 3.0);
    v[0].y = arg2[0].y - (D_8014FCFC * 0.5 + 1.0);
    v[1].x = arg2[1].x + (D_8014FCFC * 1.5 + 3.0);
    v[1].y = arg2[1].y + (D_8014FCFC * 0.5 + 1.0);
    v[0].z = 0;
    v[0].flag = 0;
    v[1].z = 0x80;
    v[1].flag = 0x20;
    x.min = v[0].x;
    y.min = v[0].y;
    x.max = v[1].x;
    y.max = v[1].y;
    func_800DAC40_ovl1(arg1->unk54, &x, &y);
    if (func_8011D894_ovl3(&g, D_80158328, 0x4583, &w, &h, 10, 0xFF, -1) != 0) {
        GW(g++, 0x01004008, func_80034AE0(D_80158328));
        func_8011C004_ovl3(D_80158328++, &x, &y, 0, 0, w, h);
        D_80158328 += 3;
        GW(g++, 0x07000206, 0x604);
    }
    GW(g++, 0xE7000000, 0);
    GW(g++, 0xE3001001, 0x8000);
    *arg0 = g;
}
