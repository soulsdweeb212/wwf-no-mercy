#include "common.h"

typedef struct {
    s16 x, y;
    s16 s, t;
} Pos;

typedef struct {
    s32 unk0;
    u16 unk4;
    u16 unk6;
} Tex;

typedef struct {
    u32 w0, w1;
} Gfx;

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

typedef struct {
    s16 v[8];
} Vtx;

extern Vtx *D_80158328;
s32 func_80034AE0(void *);
void func_8011BF8C_ovl3(Vtx *, s32, s32, s32, s32, s32, s32, s32, s32);

/* func_8011C5D4_ovl3 - name: drawBox(gfx, box, picture, x, y, pair, grow)
 *
 * Draws a box as one quadrangle of four vertices from the vertex buffer: its corners are the second pair of `box`'s
 * points (the first when pair is 1), moved by x's and y's min (top left) and max (bottom right), and spread by 6 and
 * 2 pixels when grow is 1. With a picture its texture coordinates span the picture (0, 0 to width, height); without,
 * they are the points' own s and t (>> 5). Returns 1 when it was given a picture.
 *
 * Worth knowing:
 *   - It writes the G_VTX command (4 vertices into slots 0 to 3); the caller writes the quadrangle and loads the
 *     texture.
 *   - grow other than 0 or 1 leaves the spread unset: the code then reads whatever it held (its callers pass 0 or 1).
 */
s32 func_8011C5D4_ovl3(Gfx **arg0, Pos *arg1, Tex *arg2, s32 *arg3, s32 *arg4, s8 arg5, s32 arg6) {
    Pos pos[2];
    Gfx *g;
    s32 i;
    s32 d;
    s32 first;

    g = *arg0;
    GW(g++, 0x01004008, func_80034AE0(D_80158328));
    first = (arg5 != 1) * 2;
    switch (arg6) {
    case 0:
        d = 0;
        break;
    case 1:
        d = 2;
        break;
    }
    for (i = 0; i < 2; i++) {
        if (i == 0) {
            pos[i].x = arg1[first + i].x - d * 3.0;
            pos[i].y = arg1[first + i].y - (f64)d;
        } else {
            pos[i].x = arg1[first + i].x + d * 3.0;
            pos[i].y = arg1[first + i].y + (f64)d;
        }
        pos[i].s = arg1[first + i].s;
        pos[i].t = arg1[first + i].t;
    }
    if (arg2 != NULL) {
        func_8011BF8C_ovl3(D_80158328++, pos[0].x + arg3[0], pos[0].y + arg4[0], pos[1].x + arg3[1], pos[1].y + arg4[1], 0, 0, arg2->unk4, arg2->unk6);
        D_80158328 += 3;
    } else {
        func_8011BF8C_ovl3(D_80158328++, pos[0].x + arg3[0], pos[0].y + arg4[0], pos[1].x + arg3[1], pos[1].y + arg4[1], pos[0].s >> 5, pos[0].t >> 5, pos[1].s >> 5, pos[1].t >> 5);
        D_80158328 += 3;
    }
    *arg0 = g;
    return arg2 != NULL;
}
