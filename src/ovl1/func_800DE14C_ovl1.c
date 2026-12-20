#include "common.h"

void func_800DDFA4_ovl1(s32 *, s32, s32, s32, s32);

/* func_800DE14C_ovl1 - name: drawFade(gfx, fade)
 *
 * Covers the whole screen for a fade (fillScreen, func_800DDFA4_ovl1): with fade from -0xFF to -1 in black whose
 * alpha is -fade; with fade 0 to 0xFF in white whose alpha is fade; below -0xFF in an opaque grey of level
 * -fade - 0x100.
 *
 * Terms:
 *   alpha  how much of the colour covers the picture: 0 nothing, 0xFF all of it.
 *
 * Worth knowing:
 *   - The callers clamp fade to -0x100 .. 0xFF first, so the grey case gives black (inferred from
 *     func_801075DC_ovl2).
 */
void func_800DE14C_ovl1(s32 *arg0, s32 arg1) {
    s32 g = *arg0;

    if (arg1 < -0xFF) {
        s32 c = -arg1 - 0x100;

        func_800DDFA4_ovl1(&g, c, c, c, 0xFF);
    } else if (arg1 < 0) {
        func_800DDFA4_ovl1(&g, 0, 0, 0, -arg1);
    } else {
        func_800DDFA4_ovl1(&g, 0xFF, 0xFF, 0xFF, arg1);
    }
    *arg0 = g;
}
