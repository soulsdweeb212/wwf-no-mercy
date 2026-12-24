#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx, a 16-byte command */
typedef struct {
    u32 w0, w1;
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

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800E0AF0_ovl1 */
s32 func_800E0AF0_ovl1(Gfx **, s32, s32, s32);
#endif

/* func_80115B34_ovl3 - name: drawSmallPicture(gfx, index, x, y)
 *
 * Draws the 32 x 16 tile index of picture 0x67 (16 rows each, func_800E0AF0_ovl1) centred on (x, y).
 */
void func_80115B34_ovl3(Gfx **arg0, s32 arg1, s32 arg2, s32 arg3) {
    Gfx *dl = *arg0;
    s32 x0 = arg2 - 16;
    s32 x1 = arg2 + 15;
    s32 y0 = arg3 - 8;
    s32 y1 = arg3 + 7;

    if (func_800E0AF0_ovl1(&dl, arg1 * 16, 0x20, 0x67) != 0) {
        gSPTextureRectangle(dl++, x0 << 2, y0 << 2, x1 << 2, y1 << 2, 0, 0, 0, 0x400, 0x400);
    }
    *arg0 = dl;
}
