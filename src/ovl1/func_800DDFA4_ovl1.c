#include "common.h"

#ifndef TARGET_PC /* on PC, a command is port.h's Gfx */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (a); _g->w1 = (b); }

void func_800DDEA4_ovl1(Gfx **, s32, s32, s32, s32);

/* func_800DDFA4_ovl1 - name: fillScreen(gfx, r, g, b, a)
 *
 * Covers the whole screen with the colour (r, g, b, a): sets the colour combiner to the primitive colour
 * (0xFCFFFFFF, 0xFFFDF6FB), the primitive colour to it, and fills (fillRect, func_800DDEA4_ovl1).
 *
 * Worth knowing:
 *   - The fades (func_800DE14C_ovl1, func_800DE424_ovl1) and func_800DE4D4_ovl1 call it.
 */
void func_800DDFA4_ovl1(Gfx **arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    Gfx *g = *arg0;

    GW(g++, 0xE7000000, 0);
    GW(g++, 0xFCFFFFFF, 0xFFFDF6FB);
    GW(g++, 0xFA000000, (arg1 << 24) | ((arg2 & 0xFF) << 16) | ((arg3 & 0xFF) << 8) | (arg4 & 0xFF));
    func_800DDEA4_ovl1(&g, 0, 0, 0x1DF, 0xEF);
    *arg0 = g;
}
