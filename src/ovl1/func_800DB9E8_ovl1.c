#include "common.h"

#ifndef TARGET_PC /* on PC, a command is port.h's Gfx */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

void func_800DB0D0_ovl1(Gfx **, s32, s32, s32, s32, s32, s32, s32, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800E1448_ovl1 and D_800F3748 */
void func_800E1448_ovl1(Gfx **, void *, s32, s32, s32, s32, s32, s32, s32);
extern u8 D_F3748[];
#endif

/* func_800DB9E8_ovl1 - name: drawPictureScaled(gfx, texels, fmt, x, y, width, height, drawWidth, drawHeight, texWidth)
 *
 * Draws a picture of width by height texels over the rectangle from (x, y), drawWidth by drawHeight: tile by tile, 64
 * by 48 texels (24 rows when fmt is not 0), each loaded by func_800E1448_ovl1 and drawn as one quad
 * (func_800DB0D0_ovl1). Tiles wholly off the 480 by 240 screen, and tiles of no size, are left out.
 *
 * Worth knowing:
 *   - fmt as in func_800DB2A4_ovl1. Many drawing functions of overlays 1 and 2 use it for scaled pictures and texts.
 *   - WCW/nWo Revenge has the same routine (buildTiledTextureDisplayList, as the older comment here named it).
 */
void func_800DB9E8_ovl1(Gfx **arg0, void *tex, s32 fmt, s32 x, s32 y, s32 width, s32 height, s32 drawWidth, s32 drawHeight, s32 texWidth) {
    Gfx *g = *arg0;
    f32 scaleY = (f64)drawHeight / height;
    f32 scaleX = (f64)drawWidth / width;
    s32 tileHeight = 48;
    s32 tileWidth = 64;
    f32 x0, x1, y0, y1;
    s32 tileY, tileX, right, bottom, loadLeft, loadTop, loadRight, loadBottom;

    if (fmt) {
        tileHeight = 24;
    }
#ifdef TARGET_PC
    /* PC: the list's address goes into the command whole. */
    port_dl_write_addr(g++, 0xDE000000, D_800F3748); /* DL: call the list D_800F3748 */
#else
    GW(g++, 0xDE000000, D_F3748);
#endif
    for (tileY = 0; tileY <= height; tileY += tileHeight) {
        for (tileX = 0; tileX <= width; tileX += tileWidth) {
            loadLeft = tileX - 1;
            if (loadLeft < 0) loadLeft = 0;
            loadTop = tileY - 1;
            if (loadTop < 0) loadTop = 0;
            loadRight = tileX + tileWidth;
            if (loadRight > width - 1) loadRight = width - 1;
            loadBottom = tileY + tileHeight;
            if (loadBottom > height - 1) loadBottom = height - 1;
            right = tileX + tileWidth - 1;
            if (right > width - 1) right = width - 1;
            bottom = tileY + tileHeight - 1;
            if (bottom > height - 1) bottom = height - 1;
            x1 = (f32)x + (tileX + tileWidth) * scaleX;
            x0 = (f32)x + tileX * scaleX;
            y0 = (f32)y + tileY * scaleY;
            if (!(x1 <= (f32)(x + drawWidth))) x1 = x + drawWidth;
            y1 = (f32)y + (tileY + tileHeight) * scaleY;
            if (!(y1 <= (f32)(y + drawHeight))) y1 = y + drawHeight;
            if ((x0 < 0.0f) & (x1 < 0.0f)) continue;
            if ((y0 < 0.0f) & (y1 < 0.0f)) continue;
            if ((x0 >= 480.0f) & (x1 >= 480.0f)) continue;
            if ((y0 >= 240.0f) & (y1 >= 240.0f)) continue;
            if ((x0 == x1) | (y0 == y1)) continue;
            GW(g++, 0xE7000000, 0);
            func_800E1448_ovl1(&g, tex, fmt, texWidth, height, loadLeft, loadTop, loadRight, loadBottom);
            func_800DB0D0_ovl1(&g, 0, x0, y0, x1, y1, tileX, tileY, right, bottom);
        }
    }
    *arg0 = g;
}
