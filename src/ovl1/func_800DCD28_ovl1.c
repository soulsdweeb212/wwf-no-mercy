#include "common.h"

#ifndef TARGET_PC /* on PC, a command is port.h's Gfx */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

void func_800DB9E8_ovl1(Gfx **, void *, s32, s32, s32, s32, s32, s32, s32, s32);

/* func_800DCD28_ovl1 - name: drawImageClipped(gfx, image, x, y, pitch, height, width, fade, flags, place)
 *
 * Draws an image (4 bits a texel) centred on x, y, stretched across by 480 / 320 when flags has 0x8000 and doubled
 * with place 0x10, at most 0x195 wide; fade (0 to 255) uncovers it from the left, or with place 0x200 from the
 * bottom up. Through func_800DB9E8_ovl1.
 */
void func_800DCD28_ovl1(Gfx **arg0, void *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9) {
    Gfx *g = *arg0;
    s32 w;
    s32 h;
    s32 tw;
    s32 th;
    s32 dw;
    s32 dh;

    if (arg8 & 0x8000) {
        w = arg6 * 480 / 320;
    } else {
        w = arg6;
    }
    if (arg9 & 0x10) {
        w *= 2;
        h = arg5 * 2;
    } else {
        h = arg5;
    }
    if (w >= 0x196) {
        h = h * 0x195 / w;
        w = 0x195;
    }
    if (arg9 & 0x200) {
        tw = arg4;
        th = arg5 * arg7 / 255;
        dw = w;
        dh = h * th / arg5;
        arg3 += h - dh;
    } else {
        tw = arg4 * arg7 / 255;
        th = arg5;
        dw = w * tw / arg4;
        dh = h;
    }
    if ((tw == 0) | (th == 0)) {
        return;
    }
    if ((dw == 0) | (dh == 0)) {
        return;
    }
    func_800DB9E8_ovl1(&g, arg1, 0, arg2 - w / 2, arg3 - h / 2, tw, th, dw, dh, arg4);
    *arg0 = g;
}
