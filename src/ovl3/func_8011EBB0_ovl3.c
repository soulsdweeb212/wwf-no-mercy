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
    Range y;
    Range x;
} Box;

extern u16 D_80147F76;
extern u8 D_14A930[];
s32 func_800E06D8_ovl1(Gfx **, s32);
void func_8011E748_ovl3(s32, s32, Box *);
void func_8011E804_ovl3(s32, Box *);
void func_8011E83C_ovl3(Gfx **, Box *, s32);

/* func_8011EBB0_ovl3 - name: drawFrameAt(gfx, row, count, frame, dx, dy)
 *
 * Draws a frame (picture D_80147F76, the nine pieces of list D_14A930) round the box of row `row` of D_8014E224
 * (rows 0x810E and 0x810F: one that grows over 20 counts, func_8011E748_ovl3), moved by dx and dy.
 *
 * Worth knowing:
 *   - func_8011E748_ovl3 and func_8011E804_ovl3 keep only the row's low byte (andi 0xFF).
 */
void func_8011EBB0_ovl3(Gfx **arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    Box b;
    Gfx *g;

    g = *arg0;
    if (func_800E06D8_ovl1(&g, D_80147F76) != 0) {
        if (arg1 == 0x810E || arg1 == 0x810F) {
            func_8011E748_ovl3(arg1, arg2, &b);
        } else {
            func_8011E804_ovl3(arg1, &b);
        }
        b.y.min += arg5;
        b.y.max += arg5;
        b.x.min += arg4;
        b.x.max += arg4;
        func_8011E83C_ovl3(&g, &b, arg3);
        GW(g++, 0xDE000000, D_14A930);
        *arg0 = g;
    }
}
