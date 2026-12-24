#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx, a 16-byte command */
typedef struct {
    u32 w0, w1;
} Gfx;
#endif

#define _SHIFTL(v, s, w) ((u32)(((u32)(v) & ((0x01 << (w)) - 1)) << (s)))
#define gDPWords(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (a); _g->w1 = (b); }
#define gSPTextureRectangle(pkt, xl, yl, xh, yh, tile, s, t, dsdx, dtdy) { \
    gDPWords(pkt, _SHIFTL(0xE4, 24, 8) | _SHIFTL(xh, 12, 12) | _SHIFTL(yh, 0, 12), _SHIFTL(tile, 24, 3) | _SHIFTL(xl, 12, 12) | _SHIFTL(yl, 0, 12)); \
    gDPWords(pkt, 0xE1000000, _SHIFTL(s, 16, 16) | _SHIFTL(t, 0, 16)); \
    gDPWords(pkt, 0xF1000000, _SHIFTL(dsdx, 16, 16) | _SHIFTL(dtdy, 0, 16)); \
}

void func_801166BC_ovl3(Gfx **);

/* func_80116774_ovl3 - name: drawArrows(gfx, x, y)
 *
 * Draws func_801166BC_ovl3's texture 0x40 pixels left of x and, mirrored (s from 0x200, step -1), 0x30 pixels right of
 * it (inferred: the two arrows beside a choice).
 */
void func_80116774_ovl3(Gfx **arg0, s32 x, s32 y) {
    Gfx *g = *arg0;
    s32 x0;
    s32 y0;
    s32 y1;

    gDPWords(g++, 0xE3000C00, 0);
    func_801166BC_ovl3(&g);
    x0 = x - 0x40;
    y0 = y - 0x10;
    y1 = y + 0x10;
    gSPTextureRectangle(g++, x0 << 2, y0 << 2, (x0 + 0x10) << 2, y1 << 2, 0, 0, 0, 0x400, 0x400);
    x0 = x + 0x30;
    gSPTextureRectangle(g++, x0 << 2, y0 << 2, (x0 + 0x10) << 2, y1 << 2, 0, 0x200, 0, -0x400, 0x400);
    *arg0 = g;
}
