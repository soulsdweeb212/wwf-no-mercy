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
void func_8011E83C_ovl3(Gfx **, Box *, s32);

/* func_8011ECC0_ovl3 - name: drawFrameInRanges(gfx, frame, x, y)
 *
 * As func_8011EBB0_ovl3, with the box given as ranges.
 */
void func_8011ECC0_ovl3(Gfx **arg0, s32 arg1, Range *arg2, Range *arg3) {
    Box b;
    Gfx *g;

    g = *arg0;
    if (func_800E06D8_ovl1(&g, D_80147F76) != 0) {
        b.y.min = arg3->min;
        b.y.max = arg3->max;
        b.x.min = arg2->min;
        b.x.max = arg2->max;
        func_8011E83C_ovl3(&g, &b, arg1);
        GW(g++, 0xDE000000, D_14A930);
        *arg0 = g;
    }
}
