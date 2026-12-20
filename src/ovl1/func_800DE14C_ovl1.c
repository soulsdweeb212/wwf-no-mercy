#include "common.h"

#ifdef TARGET_PC
/* PC: the display-list cursor is a Gfx ** (pc_rules.md 3.12), as func_800DDFA4_ovl1's definition takes it and every
 * caller passes it; the N64 keeps the command's address in an s32. */
void func_800DDFA4_ovl1(Gfx **, s32, s32, s32, s32);
void func_800DE14C_ovl1(Gfx **gfx, s32 fade) {
    Gfx *g = *gfx;

    if (fade < -0xFF) {
        s32 grey = -fade - 0x100;

        func_800DDFA4_ovl1(&g, grey, grey, grey, 0xFF);
    } else if (fade < 0) {
        func_800DDFA4_ovl1(&g, 0, 0, 0, -fade);
    } else {
        func_800DDFA4_ovl1(&g, 0xFF, 0xFF, 0xFF, fade);
    }
    *gfx = g;
}
#else
void func_800DDFA4_ovl1(s32 *, s32, s32, s32, s32);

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
#endif
