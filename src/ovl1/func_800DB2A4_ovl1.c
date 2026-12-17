#include "common.h"

#ifndef TARGET_PC /* on PC, a command is port.h's Gfx */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }
#define VXYF(x, y) (((s32)((y) * 4.0f) & 0xFFFF) | ((s32)((x) * 4.0f) << 16))
#define VST(s, t) (((u32)((t) << 21) >> 16) | ((s) << 21))
#define VST2(s, t) (((u32)((t) << 21) >> 16) | ((((s) << 5) & 0xFFFF) << 16))

f32 func_80034EF0(f32);
f32 func_80036460(f32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800E1448_ovl1 and D_800F3748 */
void func_800E1448_ovl1(Gfx **, void *, s32, s32, s32, s32, s32, s32, s32);
extern u8 D_F3748[];
#endif

/* func_800DB2A4_ovl1 - name: drawPictureTurned(gfx, texels, fmt, x, y, width, height, drawWidth, drawHeight,
 *                                              texWidth, angle)
 *
 * Draws a picture of width by height texels, scaled to drawWidth by drawHeight and centred on (x, y), turned by angle
 * (tenths of a degree; when it is turned, x distances are stretched by 1.5). It goes tile by tile, 64 by 48 texels (24
 * rows when fmt is not 0): each tile loaded by func_800E1448_ovl1 and drawn as one quad of four vertices whose screen
 * places and texture coordinates it sets with gSPModifyVertex (02180000: XYSCREEN, 02140000: ST).
 *
 * Terms:
 *   fmt   the texel size: 0 for 4 bits, 1 for 8 bits (func_800DC3C0_ovl1 passes it so), 2 for 16 bits
 *         (func_800DE1E0_ovl1 passes 2) (inferred from the callers).
 *
 * Worth knowing:
 *   - Unlike func_800DB9E8_ovl1 it draws every tile, on the screen or not.
 */
void func_800DB2A4_ovl1(Gfx **arg0, void *tex, s32 fmt, s32 x, s32 y, s32 width, s32 height, s32 drawWidth, s32 drawHeight, s32 texWidth, s32 angle) {
    f32 vx[4];
    f32 vy[4];
    Gfx *g = *arg0;
    f32 scaleY, scaleX;
    f32 c, s;
    f32 a;
    s32 tileHeight, tileWidth;
    f32 x0, x1, y0, y1;
    f32 xe, ye;
    s32 tileY, tileX, right, bottom, loadLeft, loadTop, loadRight, loadBottom;

    if (angle != 0) {
        a = angle * 0.0017453277777777778;
        s = func_80036460(a);
        c = func_80034EF0(a);
    }
    scaleY = (f64)drawHeight / height;
    scaleX = (f64)drawWidth / width;
    tileHeight = 48;
    tileWidth = 64;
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
            if (loadRight > width) loadRight = width;
            loadBottom = tileY + tileHeight;
            if (loadBottom > height) loadBottom = height;
            right = tileX + tileWidth - 1;
            if (right > width - 1) right = width - 1;
            bottom = tileY + tileHeight - 1;
            if (bottom > height - 1) bottom = height - 1;
            GW(g++, 0xE7000000, 0);
            func_800E1448_ovl1(&g, tex, fmt, texWidth, height, loadLeft, loadTop, loadRight, loadBottom);
            xe = (tileX + tileWidth) * scaleX;
            x0 = tileX * scaleX - drawWidth / 2;
            y0 = tileY * scaleY - drawHeight / 2;
            if (!(xe <= drawWidth)) xe = drawWidth;
            x1 = xe - drawWidth / 2;
            ye = (tileY + tileHeight) * scaleY;
            if (!(ye <= drawHeight)) ye = drawHeight;
            y1 = ye - drawHeight / 2;
            if (angle == 0) {
                GW(g++, 0x02180000, VXYF(x + x0, y + y0));
                GW(g++, 0x02180002, VXYF(x + x1, y + y0));
                GW(g++, 0x02180004, VXYF(x + x0, y + y1));
                GW(g++, 0x02180006, VXYF(x + x1, y + y1));
                GW(g++, 0x02140000, VST(tileX, tileY));
                GW(g++, 0x02140002, VST(right, tileY));
                GW(g++, 0x02140004, VST(tileX, bottom));
                GW(g++, 0x02140006, VST(right, bottom));
                GW(g++, 0x07000206, 0x604);
            } else {
                vx[0] = x + (x0 * c + y0 * s) * 1.5f;
                vx[1] = x + (x1 * c + y0 * s) * 1.5f;
                vx[2] = x + (x0 * c + y1 * s) * 1.5f;
                vx[3] = x + (x1 * c + y1 * s) * 1.5f;
                vy[0] = y + (y0 * c - x0 * s);
                vy[1] = y + (y0 * c - x1 * s);
                vy[2] = y + (y1 * c - x0 * s);
                vy[3] = y + (y1 * c - x1 * s);
                GW(g++, 0x02180000, VXYF(vx[0], vy[0]));
                GW(g++, 0x02180002, VXYF(vx[1], vy[1]));
                GW(g++, 0x02180004, VXYF(vx[2], vy[2]));
                GW(g++, 0x02180006, VXYF(vx[3], vy[3]));
                GW(g++, 0x02140000, VST2(tileX, tileY));
                GW(g++, 0x02140002, VST2(right, tileY));
                GW(g++, 0x02140004, VST2(tileX, bottom));
                GW(g++, 0x02140006, VST2(right, bottom));
                GW(g++, 0x07000206, 0x604);
            }
        }
    }
    *arg0 = g;
}
