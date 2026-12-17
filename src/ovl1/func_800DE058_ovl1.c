#include "common.h"

#ifndef TARGET_PC /* on PC, a command is port.h's Gfx */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (a); _g->w1 = (b); }

void func_800DDEA4_ovl1(Gfx **, s32, s32, s32, s32);
extern u8 D_800F3994[]; /* pairs: end of the top bar, start of the bottom bar */

/* func_800DE058_ovl1 - name: drawBars(gfx, value)
 *
 * Draws black bars at the top and bottom of the screen, with the low byte of value as their alpha: the top bar down to
 * D_800F3994[(value / 256) * 2], the bottom one from D_800F3994[(value / 256) * 2 + 1] (fillRect,
 * func_800DDEA4_ovl1).
 *
 * Worth knowing:
 *   - Called by func_801075DC_ovl2 and overlay 3. What the table's rows stand for is not known.
 */
void func_800DE058_ovl1(Gfx **arg0, s32 arg1) {
    Gfx *g = *arg0;

    GW(g++, 0xE7000000, 0);
    GW(g++, 0xFCFFFFFF, 0xFFFDF6FB);
    GW(g++, 0xFA000000, arg1 & 0xFF);
    func_800DDEA4_ovl1(&g, 0, 0, 0x1DF, D_800F3994[arg1 / 256 * 2]);
    func_800DDEA4_ovl1(&g, 0, D_800F3994[arg1 / 256 * 2 + 1], 0x1DF, 0xEF);
    *arg0 = g;
}
