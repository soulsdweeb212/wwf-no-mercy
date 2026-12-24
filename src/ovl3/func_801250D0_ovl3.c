#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

typedef struct {
    s32 min;
    s32 max;
} Range;

typedef struct {
    u8 pad0[0x28];
    s32 unk28;
} Ring;

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

extern Ring D_800A10E4;

s32 func_8010A070_ovl3(s32, s32);
void func_8011CA60_ovl3(Gfx **, Range *, Range *, s32, s32, s32, s32);

/* func_801250D0_ovl3 - name: drawGridMarks(gfx, row, col, firstRow, firstCol)
 *
 * Draws the two marks of a pair in the round robin grid (inferred): the cells (row, col) and (col, row), each the
 * picture row func_8010A070_ovl3 gives, if it lies in the 9 by 9 cells shown from (firstRow, firstCol); the marks
 * grow as D_800A10E4 + 0x28 falls.
 */
void func_801250D0_ovl3(Gfx **arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    Range x;
    Range y;
    Gfx *g;
    s32 i;
    s32 col;
    s32 row;
    s32 t;
    s32 size;

    g = *arg0;
    GW(g++, 0xFA000000, D_800A10E4.unk28 & 0xFF);
    size = (0xFF - D_800A10E4.unk28) * 14 / 510;
    for (i = 0; i < 2; i++) {
        if (i != 0) {
            row = arg2 - arg4;
            col = arg1 - arg3;
            t = func_8010A070_ovl3(arg1, arg2) * 16;
        } else {
            row = arg1 - arg4;
            col = arg2 - arg3;
            t = func_8010A070_ovl3(arg2, arg1) * 16;
        }
        if (row < 0 || row >= 9 || col < 0 || col >= 9) {
            continue;
        }
        x.min = (col - 4) * 14 - size;
        x.max = (col - 3) * 14 + size;
        y.min = (row - 4) * 14 - size;
        y.max = (row - 3) * 14 + size;
        GW(g++, 0xE7000000, 0);
        func_8011CA60_ovl3(&g, &x, &y, 0, t, 0xF, t + 0xF);
    }
    *arg0 = g;
}
