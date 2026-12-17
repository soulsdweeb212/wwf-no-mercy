#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }
#define VXY(x, y) (((u32)((y) << 18) >> 16) | ((x) << 18))

f32 func_80034EF0(f32);
f32 func_80036460(f32);
s32 func_800DF040_ovl1(s32, s32);

/* func_800F13C4_ovl1 - name: drawLine(gfx, x1, x2, y1, y2)
 *
 * Draws a line from (x1, y1) to (x2, y2) as a thin quad: the angle of the line (func_800DF040_ovl1, 4096 to a turn),
 * then four corners 2 pixels to each side, set by gSPModifyVertex (02180000: XYSCREEN) and drawn as one quad
 * (07000206 0x604).
 */
void func_800F13C4_ovl1(Gfx **arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    Gfx *g = *arg0;
    s32 x[4];
    s32 y[4];
    s32 a;
    s32 d;
    f32 a0;
    f32 a1;

    a = func_800DF040_ovl1(arg2 - arg1, arg4 - arg3) * 360 / 4096;
    a0 = (a - 90) * 0.01745327777777778;
    d = 2.0f * func_80036460(a0);
    x[0] = arg1 + d;
    x[2] = arg2 + d;
    a1 = (a + 90) * 0.01745327777777778;
    d = 2.0f * func_80036460(a1);
    x[1] = arg1 + d;
    x[3] = arg2 + d;
    d = 2.0f * func_80034EF0(a0);
    y[0] = arg3 + d;
    y[2] = arg4 + d;
    d = 2.0f * func_80034EF0(a1);
    y[1] = arg3 + d;
    y[3] = arg4 + d;
    GW(g++, 0xE7000000, 0);
    GW(g++, 0x02180000, VXY(x[0], y[0]));
    GW(g++, 0x02180002, VXY(x[1], y[1]));
    GW(g++, 0x02180004, VXY(x[2], y[2]));
    GW(g++, 0x02180006, VXY(x[3], y[3]));
    GW(g++, 0x07000206, 0x604);
    *arg0 = g;
}
