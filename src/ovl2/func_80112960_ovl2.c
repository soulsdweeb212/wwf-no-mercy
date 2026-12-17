#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }
#define VXY(x, y) (((u32)((y) << 18) >> 16) | ((x) << 18))
#define VST(s, t) (((u32)((t) << 21) >> 16) | ((s) << 21))

void func_801127B0_ovl2(s32, s32, s32, s32 *, s32 *, s32, s32);

/* func_80112960_ovl2 - name: drawRotatedQuad(gfx, x, y, angle, width, height, texWidth, texHeight)
 *
 * Draws the loaded texture on a quad centred on (x, y), turned by angle (func_801127B0_ovl2 computes the four
 * corners), its texture coordinates running from 0 to texWidth and texHeight.
 */
void func_80112960_ovl2(Gfx **arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7) {
    Gfx *g = *arg0;
    s32 x[4];
    s32 y[4];

    func_801127B0_ovl2(arg1, arg2, arg3, x, y, arg4 / 2, arg5 / 2);
    GW(g++, 0x02180000, VXY(x[0], y[0]));
    GW(g++, 0x02180002, VXY(x[1], y[1]));
    GW(g++, 0x02180004, VXY(x[2], y[2]));
    GW(g++, 0x02180006, VXY(x[3], y[3]));
    GW(g++, 0x02140000, 0);
    GW(g++, 0x02140002, VST(arg6, 0));
    GW(g++, 0x02140004, VST(0, arg7));
    GW(g++, 0x02140006, VST(arg6, arg7));
    GW(g++, 0x07000206, 0x604);
    *arg0 = g;
}
