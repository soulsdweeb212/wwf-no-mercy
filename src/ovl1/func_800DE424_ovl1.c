#include "common.h"

#ifdef TARGET_PC
/* PC: the display-list cursor is a Gfx ** (pc_rules.md 3.12), as func_800DDFA4_ovl1's definition takes it and the
 * callers pass it (func_8011E028_ovl2: &D_8014E638); the N64 keeps the command's address in an s32. */
void func_800DDFA4_ovl1(Gfx **, s32, s32, s32, s32);
void func_800DE424_ovl1(Gfx **gfx, s32 unused, s16 *colour) {
    s16 levels[4];
    Gfx *g;
    s32 alpha;
    s32 i;

    (void)unused;
    alpha = 0;
    g = *gfx;
    for (i = 0; i < 3; i++) {
        if (colour[i] >= 0x80) {
            levels[i] = (colour[i] & 0x7F) * 2;
            alpha = 0xFF;
        } else {
            levels[i] = 0;
        }
    }
    if (levels[0] != 0 || levels[1] != 0 || levels[2] != 0) {
        func_800DDFA4_ovl1(&g, levels[0], levels[1], levels[2], alpha);
    }
    *gfx = g;
}
#else
void func_800DDFA4_ovl1(s32 *, s32, s32, s32, s32);

/* func_800DE424_ovl1 - name: drawColourFlash(gfx, unused, colour)
 *
 * Covers the screen in one colour (fillScreen, func_800DDFA4_ovl1) when any of colour[0..2] has bit 7 set: each such
 * channel gives (its low 7 bits) * 2, the others 0, and the alpha is 0xFF; with no such channel it draws nothing.
 *
 * Terms:
 *   colour  three s16, red, green and blue (func_8011E028_ovl2 passes D_801056D4, the light's brightness).
 *
 * Worth knowing:
 *   - The second parameter is not read (its callers pass 0xFF).
 */
void func_800DE424_ovl1(s32 *arg0, s32 arg1, s16 *arg2) {
    s16 sp18[4];
    s32 sp20;
    s32 flag;
    s32 i;

    flag = 0;
    sp20 = *arg0;
    for (i = 0; i < 3; i++) {
        if (arg2[i] >= 0x80) {
            sp18[i] = (arg2[i] & 0x7F) * 2;
            flag = 0xFF;
        } else {
            sp18[i] = 0;
        }
    }
    if (sp18[0] != 0 || sp18[1] != 0 || sp18[2] != 0) {
        func_800DDFA4_ovl1(&sp20, sp18[0], sp18[1], sp18[2], flag);
    }
    *arg0 = sp20;
}
#endif
