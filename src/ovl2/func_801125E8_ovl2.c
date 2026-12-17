#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

#define _SHIFTL(v, s, w) ((u32)(((u32)(v) & ((1 << (w)) - 1)) << (s)))
#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }
#define gImmp1(pkt, c, p0) { Gfx *_g = (Gfx *)(pkt); _g->w0 = _SHIFTL(c, 24, 8); _g->w1 = (u32)(p0); }
#define gSPTextureRectangle(pkt, xl, yl, xh, yh, tile, s, t, dsdx, dtdy) { \
    Gfx *_g = (Gfx *)(pkt); \
    _g->w0 = (_SHIFTL(0xE4, 24, 8) | _SHIFTL(xh, 12, 12) | _SHIFTL(yh, 0, 12)); \
    _g->w1 = (_SHIFTL(tile, 24, 3) | _SHIFTL(xl, 12, 12) | _SHIFTL(yl, 0, 12)); \
    gImmp1(pkt, 0xE1, (_SHIFTL(s, 16, 16) | _SHIFTL(t, 0, 16))); \
    gImmp1(pkt, 0xF1, (_SHIFTL(dsdx, 16, 16) | _SHIFTL(dtdy, 0, 16))); }

s32 func_80036110(void);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80110CE8_ovl2 */
s32 func_80110CE8_ovl2(Gfx **, s32, s32, s32, s32, s32);
#endif

/* func_801125E8_ovl2 - name: drawNoise(gfx)
 *
 * Covers the screen with picture 0xF3 (repeating, 64 texels a side) in rectangles of 0x50 by 0x3C, each with a random
 * offset into the texture (func_80036110), which makes television snow (inferred).
 */
void func_801125E8_ovl2(Gfx **arg0) {
    Gfx *g = *arg0;
    s32 x;
    s32 y;

    if (func_80110CE8_ovl2(&g, 0xF3, 0, 0, 6, 6) != 0) {
        GW(g++, 0xE3000C00, 0);
        GW(g++, 0xFCFFFFFF, 0xFFFCF279);
        for (y = 0; y < 0xF0; y += 0x3C) {
            for (x = 0; x < 0x1E0; x += 0x50) {
                gSPTextureRectangle(g++, x << 2, y << 2, (x + 0x50) << 2, (y + 0x3C) << 2, 0, (func_80036110() % 64) << 5, (func_80036110() % 64) << 5, 0x400, 0x400);
            }
        }
    }
    *arg0 = g;
}
