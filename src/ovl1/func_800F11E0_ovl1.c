#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DC6F0_ovl1 */
void func_800DC6F0_ovl1(s32 *, s32, s16, s16, s32, s32, s32);
#endif

/* func_800F11E0_ovl1 - name: drawTextOpaque(gfx, text, x, y, flags, align)
 *
 * func_800DC6F0_ovl1 with alpha 0xFF and the low 16 bits of flags and align.
 */
#ifdef TARGET_PC
/* PC: arg0 is the display-list cursor, a Gfx * (an s32 on the N64), and arg1 the key of the text: its address, or a
 * number tagged 0xC0000000 (port_decls.h, MenuKey), as func_800DC6F0_ovl1 takes them. */
void func_800F11E0_ovl1(Gfx **arg0, MenuKey arg1, s16 arg2, s16 arg3, s32 arg4, s32 arg5) {
    Gfx *g = *arg0;

    func_800DC6F0_ovl1(&g, arg1, arg2, arg3, 0xFF, arg4 & 0xFFFF, arg5 & 0xFFFF);
    *arg0 = g;
}
#else
void func_800F11E0_ovl1(s32 *arg0, s32 arg1, s16 arg2, s16 arg3, s32 arg4, s32 arg5) {
    s32 g = *arg0;

    func_800DC6F0_ovl1(&g, arg1, arg2, arg3, 0xFF, arg4 & 0xFFFF, arg5 & 0xFFFF);
    *arg0 = g;
}
#endif
