#include "common.h"

#ifndef TARGET_PC /* on PC, a command is port.h's Gfx */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

#define _SHIFTL(v, s, w) ((u32)(((u32)(v) & ((1 << (w)) - 1)) << (s)))
#define gImmp1(pkt, c, p0) { Gfx *_g = (Gfx *)(pkt); _g->w0 = _SHIFTL(c, 24, 8); _g->w1 = (u32)(p0); }
#define gSPTextureRectangle(pkt, xl, yl, xh, yh, tile, s, t, dsdx, dtdy) { \
    Gfx *_g = (Gfx *)(pkt); \
    _g->w0 = (_SHIFTL(0xE4, 24, 8) | _SHIFTL(xh, 12, 12) | _SHIFTL(yh, 0, 12)); \
    _g->w1 = (_SHIFTL(tile, 24, 3) | _SHIFTL(xl, 12, 12) | _SHIFTL(yl, 0, 12)); \
    gImmp1(pkt, 0xE1, (_SHIFTL(s, 16, 16) | _SHIFTL(t, 0, 16))); \
    gImmp1(pkt, 0xF1, (_SHIFTL(dsdx, 16, 16) | _SHIFTL(dtdy, 0, 16))); }

/* func_800DDEA4_ovl1 - name: fillRect(gfx, left, top, right, bottom)
 *
 * Covers the rectangle from (left, top) to (right, bottom), clamped to the 480 by 240 screen, with texture rectangles
 * four lines high, between two pipe syncs (0xE7). The colour is whatever the commands before set (inferred: a
 * primitive colour, as func_800DDFA4_ovl1 sets).
 */
void func_800DDEA4_ovl1(Gfx **arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    Gfx *g = *arg0;
    s32 y;
    s32 y2;

    if (arg1 < 0) {
        arg1 = 0;
    }
    if (arg3 >= 0x1E0) {
        arg3 = 0x1DF;
    }
    if (arg2 < 0) {
        arg2 = 0;
    }
    if (arg4 >= 0xF0) {
        arg4 = 0xEF;
    }
    gImmp1(g++, 0xE7, 0);
    for (y = arg2; y < arg4; y += 4) {
        y2 = y + 4;
        if (arg4 < y2) {
            y2 = arg4;
        }
        gSPTextureRectangle(g++, arg1 << 2, y << 2, arg3 << 2, y2 << 2, 0, 0, 0, 0x400, 0x400);
    }
    gImmp1(g++, 0xE7, 0);
    *arg0 = g;
}
