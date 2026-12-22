#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

#ifdef TARGET_PC
/* PC: the record is port_decls.h's ScenePicture, whose node (port.h's SceneNode) is longer on the PC, so its fields
 * lie further on; the fields this file reads have the same names and types there. */
typedef ScenePicture Unk80111650;
#else
typedef struct {
    u8 pad0[0xE0];
    s16 unkE0;
    s16 unkE2;
    s16 unkE4;
    s16 unkE6;
} Unk80111650;
#endif

#define _SHIFTL(v, s, w) ((u32)(((u32)(v) & ((1 << (w)) - 1)) << (s)))
#define gDPFillRectangle(pkt, ulx, uly, lrx, lry) { \
    Gfx *_g = (Gfx *)(pkt); \
    _g->w0 = (_SHIFTL(0xF6, 24, 8) | _SHIFTL(lrx, 14, 10) | _SHIFTL(lry, 2, 10)); \
    _g->w1 = (_SHIFTL(ulx, 14, 10) | _SHIFTL(uly, 2, 10)); }

/* func_80111650_ovl2 - name: drawCrosshair(gfx, picture)
 *
 * Draws a crosshair of filled one-pixel lines around the point (+0xE0, +0xE2) of a scene picture: the lines across
 * the screen to its sides, and a box around it whose size follows +0xE6. From +0xE6 = 0x1002 on, the point moves to
 * the centre of the screen (0xF0, 0x78) over eight frames.
 */
void func_80111650_ovl2(Gfx **arg0, Unk80111650 *arg1) {
    Gfx *g = *arg0;
    s32 n = arg1->unkE6 & 0xF;
    s32 x;
    s32 y;
    s32 w;
    s32 h;
    s32 d;
    s32 x0;
    s32 y0;
    s32 x1;
    s32 y1;

    if (arg1->unkE6 >= 0x1002) {
        if (n < 10) {
            x = arg1->unkE0 + (0xF0 - arg1->unkE0) * n / 8;
            y = arg1->unkE2 + (0x78 - arg1->unkE2) * n / 8;
        } else {
            x = 0xF0;
            y = 0x78;
        }
    } else {
        x = arg1->unkE0;
        y = arg1->unkE2;
    }
    if (arg1->unkE6 >= 0x1000) {
        if (n < 10) {
            h = (n << 6) / 10 + 0x20;
        } else {
            h = 0x60;
        }
    } else if (arg1->unkE6 < 8) {
        h = arg1->unkE6 * 4;
    } else {
        h = 0x20;
    }
    w = h * 0x1E0 / 320;
    if (y > 0 && y < 0xF0) {
        d = w / 2;
        if (x > d) {
            x0 = x - d;
            gDPFillRectangle(g++, 0, y, x0, y);
        }
        if (x < 0x1E0 - d) {
            x1 = x + d;
            gDPFillRectangle(g++, x1, y, 0x1E0, y);
        }
    }
    if (x > 0 && x < 0x1E0) {
        d = h / 2;
        if (y > d) {
            y0 = y - d;
            gDPFillRectangle(g++, x, 0, x, y0);
        }
        if (y < 0xF0 - d) {
            y1 = y + d;
            gDPFillRectangle(g++, x, y1, x, 0xF0);
        }
    }
    x0 = (x > w) ? x - w : 0;
    y0 = (y > h) ? y - h : 0;
    x1 = (x < 0x1E0 - w) ? x + w : 0x1E0;
    y1 = (y < 0xF0 - h) ? y + h : 0xF0;
    gDPFillRectangle(g++, x0, y0, x1, y0);
    gDPFillRectangle(g++, x0, y1, x1, y1);
    gDPFillRectangle(g++, x0, y0, x0, y1);
    gDPFillRectangle(g++, x1, y0, x1, y1);
    *arg0 = g;
}
