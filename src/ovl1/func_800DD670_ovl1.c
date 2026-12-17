#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DD740_ovl1 and func_800E0E04_ovl1 */
s32 func_800DD740_ovl1(s32);
s32 func_800E0E04_ovl1(s32 *, s32, s32);
#endif

/* Append an entry described by (func_800DD740_ovl1(arg1), arg2) to the display list in
 * *arg0, updating *arg0 and returning the helper's result. */
#ifdef TARGET_PC
/* PC: the display list's cursor is a Gfx pointer (an s32 on the N64). func_800DD740_ovl1 gives a character's text, an
 * address, which menu_key_text makes a MenuKey; the result is the text's TextSlot, an s32 on the N64. */
TextSlot *func_800DD670_ovl1(Gfx **arg0, s32 arg1, s32 arg2) {
    Gfx *cur;
    TextSlot *ret;
    MenuKey text;

    cur = *arg0;
    text = menu_key_text(func_800DD740_ovl1(arg1));
    ret = func_800E0E04_ovl1(&cur, text, arg2);
    *arg0 = cur;
    return ret;
}
#else
s32 func_800DD670_ovl1(s32 *arg0, s32 arg1, s32 arg2) {
    s32 cur;
    s32 ret;

    cur = *arg0;
    ret = func_800E0E04_ovl1(&cur, func_800DD740_ovl1(arg1), arg2);
    *arg0 = cur;
    return ret;
}
#endif
