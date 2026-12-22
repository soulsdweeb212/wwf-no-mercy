#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DD740_ovl1 and func_80122978_ovl3 */
s32 func_800DD740_ovl1(s32);
s32 func_80122978_ovl3(s32 *, s32, s32, s32, s32, s32);
#endif

#ifdef TARGET_PC
/* PC: the cursor is a Gfx pointer, and the part and its box are pointers (each an s32 on the N64). The character's
 * text is an address, which the key holds whole (port_decls.h, MenuKey). */
void func_80122ABC_ovl3(Gfx **gfx, void *part, MenuPoint *box, s32 code, s32 flags, s32 frame) {
    Gfx *g = *gfx;
    void *chars = func_800DD740_ovl1(code);
    MenuKey text = menu_key_text(chars);

    func_80122978_ovl3(&g, part, box, text, flags, frame);
    *gfx = g;
}
#else
void func_80122ABC_ovl3(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    s32 sp18;

    sp18 = *arg0;
    func_80122978_ovl3(&sp18, arg1, arg2, func_800DD740_ovl1(arg3), arg4, arg5);
    *arg0 = sp18;
}
#endif
