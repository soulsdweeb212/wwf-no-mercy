#include "common.h"

#ifndef TARGET_PC /* on PC, a command is port.h's Gfx */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

f32 func_80036460(f32);
void func_800DB0D0_ovl1(Gfx **, s32, s32, s32, s32, s32, s32, s32, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800E1448_ovl1 */
void func_800E1448_ovl1(Gfx **, void *, s32, s32, s32, s32, s32, s32, s32);
#endif


#ifndef TARGET_PC /* on PC, port_decls.h declares D_800F3748 */
extern u8 D_F3748[];
#endif

/* func_800DBE48_ovl1 - name: drawPictureWavy(gfx, texels, fmt, phase, x, y, width, height, drawWidth, drawHeight,
 *                                            texWidth, amp0, amp1, freq)
 *
 * As func_800DB9E8_ovl1, in strips 4 rows high and 240 texels wide, each strip's left and right ends moved sideways by
 * a sine wave: its size runs from amp0 at the top to amp1 at the bottom, its angle comes from (phase + the row's
 * height in the picture) * freq.
 *
 * Worth knowing:
 *   - No jal in the code reaches it (inferred: called through a table, or unused).
 */
void func_800DBE48_ovl1(Gfx **arg0, void *tex, s32 fmt, s32 phase, s32 x, s32 y, s32 width, s32 height, s32 drawWidth, s32 drawHeight, s32 texWidth, s32 amp0, s32 amp1, s32 freq) {
    Gfx *g = *arg0;
    s32 dx0, dx1;
    f32 scaleY = (f64)drawHeight / height;
    f32 scaleX = (f64)drawWidth / width;
    s32 tileHeight = 4;
    s32 tileWidth = 0xF0;
    f32 x0, x1, y0, y1;
    s32 tileY, tileX, right, bottom, loadLeft, loadTop, loadRight, loadBottom;

#ifdef TARGET_PC
    /* PC: the list's address goes into the command whole. */
    port_dl_write_addr(g++, 0xDE000000, D_800F3748); /* DL: call the list D_800F3748 */
#else
    GW(g++, 0xDE000000, D_F3748);
#endif
    for (tileY = 0; tileY < height; tileY += tileHeight) {
        loadTop = tileY - 1;
        if (loadTop < 0) loadTop = 0;
        loadBottom = tileY + tileHeight;
        if (loadBottom > height - 1) loadBottom = height - 1;
        bottom = tileY + tileHeight - 1;
        if (bottom > height - 1) bottom = height - 1;
        y1 = (f32)y + (tileY + tileHeight) * scaleY;
        y0 = (f32)y + tileY * scaleY;
        if (!(y1 <= (f32)(y + drawHeight))) y1 = y + drawHeight;
        dx0 = (amp0 + (amp1 - amp0) * (y0 - y) / drawHeight) * func_80036460(((s32)((phase + y0 - y) * freq) & 0x3FF) * 0x168 * 3.4088433159722225e-05);
        dx1 = (amp0 + (amp1 - amp0) * (y1 - y) / drawHeight) * func_80036460(((s32)((phase + y1 - y) * freq) & 0x3FF) * 0x168 * 3.4088433159722225e-05);
        for (tileX = 0; tileX < width; tileX += tileWidth) {
            loadLeft = tileX - 1;
            if (loadLeft < 0) loadLeft = 0;
            loadRight = tileX + tileWidth;
            if (loadRight > width - 1) loadRight = width - 1;
            right = tileX + tileWidth - 1;
            if (right > width - 1) right = width - 1;
            x1 = (f32)x + (tileX + tileWidth) * scaleX;
            x0 = (f32)x + tileX * scaleX;
            if (!(x1 <= (f32)(x + drawWidth))) x1 = x + drawWidth;
            if ((x0 < 0.0f) & (x1 < 0.0f)) continue;
            if ((y0 < 0.0f) & (y1 < 0.0f)) continue;
            if ((x0 >= 480.0f) & (x1 >= 480.0f)) continue;
            if ((y0 >= 240.0f) & (y1 >= 240.0f)) continue;
            GW(g++, 0xE7000000, 0);
            func_800E1448_ovl1(&g, tex, fmt, texWidth, height, loadLeft, loadTop, loadRight, loadBottom);
            func_800DB0D0_ovl1(&g, 0, x0 + dx0, y0, x1 + dx1, y1, tileX, tileY, right, bottom);
        }
    }
    *arg0 = g;
}
