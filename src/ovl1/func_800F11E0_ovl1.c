#include "common.h"

void func_800DC6F0_ovl1(s32 *, s32, s16, s16, s32, s32, s32);

/* func_800F11E0_ovl1 - name: drawTextOpaque(gfx, text, x, y, flags, align)
 *
 * func_800DC6F0_ovl1 with alpha 0xFF and the low 16 bits of flags and align.
 */
void func_800F11E0_ovl1(s32 *arg0, s32 arg1, s16 arg2, s16 arg3, s32 arg4, s32 arg5) {
    s32 g = *arg0;

    func_800DC6F0_ovl1(&g, arg1, arg2, arg3, 0xFF, arg4 & 0xFFFF, arg5 & 0xFFFF);
    *arg0 = g;
}
