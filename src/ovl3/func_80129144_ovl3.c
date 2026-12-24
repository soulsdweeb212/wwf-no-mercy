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
    s16 x;
    s16 y;
    s16 z;
    u16 flag;
} Pos;

typedef struct {
    u8 pad0[0x10];
    s16 unk10;
} Tex;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u16 flag;
    s16 s;
    s16 t;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} Vtx;

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

extern Vtx *D_80158328;

u32 func_80034AE0(void *);
Tex *func_800DF3BC_ovl1(s32, s32);
void func_8011C244_ovl3(Vtx *, s32, s32, s32, s32, s32, s32, s32, s32);
s32 func_8011CD58_ovl3(Tex *, Range *, s32);
void func_8011CE80_ovl3(Gfx **, Tex *, Range *, Range *, s32, s32);

/* func_80129144_ovl3 - name: drawMoveCell(gfx, box, last, text, width, offsetY, flags)
 *
 * Draws one cell of a list of moves (inferred) from the box's first point to point last, offsetY lower: with bit 0
 * of flags clear a coloured back (func_8011C244_ovl3); with it set the text, fitted to width (bit 1) or at least
 * width wide.
 *
 * Terms:
 *   text    0 for none, a text's address, or a number tagged 0x40000000, which the function tags 0xC0000000 (a
 *           number drawn as digits) by setting bit 0x80000000 of any text that is not negative.
 */
void func_80129144_ovl3(Gfx **arg0, Pos *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    Range x;
    Range y;
    Gfx *g;
    Tex *tex;

    g = *arg0;
    x.min = arg1[0].x;
    y.min = arg5 - 6;
    x.max = arg1[arg2].x;
    y.max = arg1[arg2].y + arg5;
    if (!(arg6 & 1)) {
        GW(g++, 0x01004008, func_80034AE0(D_80158328));
        func_8011C244_ovl3(D_80158328++, x.min, y.min, x.max, y.max, 0x40, 0x80, 0xBF, 0x80);
        D_80158328 += 3;
        GW(g++, 0x07000206, 0x604);
    } else {
        if (arg3 == 0) {
            return;
        }
        if (!(arg3 & 0x80000000)) {
            arg3 |= 0x80000000;
        }
        tex = func_800DF3BC_ovl1(arg3, arg6 & 0x9734);
        if (tex != NULL) {
            if (arg6 & 0x8000) {
                x.min += 2;
                y.min += 1;
                x.max -= 2;
                y.max -= 1;
            }
            if (arg6 & 2) {
                arg4 = func_8011CD58_ovl3(tex, &x, arg4);
            } else if (tex->unk10 >= arg4) {
                arg4 = tex->unk10;
            }
            func_8011CE80_ovl3(&g, tex, &x, &y, 0, arg4);
        }
    }
    *arg0 = g;
}
