#include "common.h"

#ifdef TARGET_PC
/* PC: a command is port.h's 16-byte Gfx (adapted from the Revenge decompilation's function at 0x80096D8C). */
typedef Gfx GfxD8C;
#else
typedef struct { u32 w0, w1; } GfxD8C;
#endif
extern f64 D_80103260; /* 1.0: the height is scaled by D_80103260 / h * dh */
void func_800E1448_ovl1(GfxD8C **, void *, s32, s32, s32, s32, s32, s32, s32);

#define _SHIFTL(v, s, w) ((u32)(((u32)(v) & ((1 << (w)) - 1)) << (s)))
#define gImmp1(pkt, c, p0) { GfxD8C *_g = (GfxD8C *)(pkt); _g->w0 = _SHIFTL(c, 24, 8); _g->w1 = (u32)(p0); }
#define gSPTextureRectangle(pkt, xl, yl, xh, yh, tile, s, t, dsdx, dtdy) { \
    GfxD8C *_g = (GfxD8C *)(pkt); \
    _g->w0 = (_SHIFTL(0xE4, 24, 8) | _SHIFTL(xh, 12, 12) | _SHIFTL(yh, 0, 12)); \
    _g->w1 = (_SHIFTL(tile, 24, 3) | _SHIFTL(xl, 12, 12) | _SHIFTL(yl, 0, 12)); \
    gImmp1(pkt, 0xE1, (_SHIFTL(s, 16, 16) | _SHIFTL(t, 0, 16))); \
    gImmp1(pkt, 0xF1, (_SHIFTL(dsdx, 16, 16) | _SHIFTL(dtdy, 0, 16))); }

/* func_800DACD8_ovl1: draws the texels tex of a picture with texture rectangles, its top left corner at (x, y).
 * Suggested name: drawPictureTiles(gfxp, tex, fmt, x, y, texw, h, w, dh).
 * It draws w columns of texture rows texw texels wide, and h rows stretched to dh lines. It goes in tiles of 64
 * columns by 48 rows (24 when fmt is not 0: texels of 8 bits or more), each loaded by func_800E1448_ovl1 with one
 * more texel on every side, and clips them to the 480 by 240 screen. func_800DC3C0_ovl1 draws a picture at its own
 * size with it.
 *
 *     for (t = (y < 0 ? -y : 0), fy = 0; t < h; t += rows, fy += rows)
 *         for (s = (x < 0 ? -x : 0), sx = max(x, 0); s < w; s += 64, sx += 64)
 *             load texels s - 1 .. s + 64, t - 1 .. t + rows (kept inside the picture)
 *             rectangle from (sx, y + fy * scale) to (min(sx + 64, x + w - 1, 480),
 *                            min(y + (fy + rows) * scale, y + (h - 1) * scale, 240)),
 *             texture from (s, t), steps 1 across and h / dh down          scale = dh / h (D_80103260 is 1.0)
 *
 * The left edge is clipped by starting at texture column -x and screen column 0; the top edge is not handled the
 * same way: with y below 0 the texture starts at row -y but the first rectangle is still placed at y (fy starts at
 * 0), and negative coordinates go into the 12-bit fields as they are. Whether a caller passes a negative y was not
 * checked. 12 functions call it: 8 in overlay 1, 3 in overlay 2 and func_801158A8_ovl3. */
void func_800DACD8_ovl1(GfxD8C **gfxp, void *tex, s32 fmt, s32 x, s32 y, s32 texw, s32 h, s32 w, s32 dh)
{
    GfxD8C *gfx = *gfxp;
    s32 rows = 48;
    s32 cols = 64;
    s32 dtdy;
    f32 scale;
    s32 s, t, sx, xi;
    s32 uls, ult, lrs, lrt;
    f32 fy, fs, ft;
    f32 xl, xh, yl, yh;

    if (fmt != 0) {
        rows = 24;
    }
    scale = D_80103260 / h * dh;
    dtdy = (h << 10) / dh;
    do {
        t = 0;
    } while (0);
    if (y < 0) t = -y;
    for (fy = 0.0f; t < h; t += rows, fy += rows) {
        if (x < 0) {
            s = -x;
            sx = 0;
        } else {
            s = 0;
            sx = x;
        }
        for (; s < w; s += cols, sx += cols) {
            ft = t;
            uls = s - 1;
            if (uls < 0) uls = 0;
            lrs = s + cols;
            fs = s;
            if (lrs > w - 1) lrs = w - 1;
            ult = t - 1;
            if (ult < 0) ult = 0;
            lrt = t + rows;
            if (lrt > h - 1) lrt = h - 1;
            func_800E1448_ovl1(&gfx, tex, fmt, texw, h, uls, ult, lrs, lrt);
            xi = sx + cols;
            xl = sx;
            yl = y + fy * scale;
            if (xi > x + w - 1) xi = x + w - 1;
            xh = xi;
            if (!(xh <= 480.0f)) {
                xh = 480.0f;
            }
            yh = y + (fy + rows) * scale;
            if (!(yh <= y + (h - 1) * scale)) {
                yh = y + (h - 1) * scale;
            }
            if (!(yh <= 240.0f)) {
                yh = 240.0f;
            }
            gSPTextureRectangle(gfx++, (s32)xl << 2, (s32)yl << 2, (s32)xh << 2, (s32)yh << 2, 0,
                                (s32)(fs * 32.0f), (s32)(ft * 32.0f), 1 << 10, dtdy);
        }
    }
    *gfxp = gfx;
}
