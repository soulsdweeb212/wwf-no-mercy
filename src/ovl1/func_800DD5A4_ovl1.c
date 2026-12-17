#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DD328_ovl1, func_800DD490_ovl1 and func_800DD520_ovl1 */
s32 func_800DD328_ovl1(s32, s32);
s32 func_800DD490_ovl1(s32);
s32 func_800DD520_ovl1(s32);
#endif

/* func_800DD5A4_ovl1 - name: menuShow(key, x, y, itemFlags, flags)
 *
 * Shows key at x, y on a page of its own this frame (func_800DD490_ovl1, or func_800DD520_ovl1 when flags has bit
 * 0x8000), fading in (func_800DD328_ovl1). A plain number (top four bits 0: a resource id or a character's code) gets
 * the tag 0x10000000. Returns -1 when it is shown, 0 when no page or slot is free.
 *
 * Worth knowing:
 *   - In C it calls func_800DD520_ovl1 and func_800DD490_ovl1 with the key alone; x, y and itemFlags reach them
 *     unchanged in a1 to a3.
 */
#ifdef TARGET_PC
/* PC: key is a MenuKey. The N64 tags a key whose top four bits are 0 with 0x10000000: on the PC that is a key below
 * MENU_KEY_ITEM_TAG, as a text's address is never (port_decls.h, MenuKey). The N64 calls func_800DD520_ovl1 and
 * func_800DD490_ovl1 with the key alone, and its a1 to a3 reach them unchanged (no instruction writes them): the PC
 * passes them. Their result is a page's address, an s32 on the N64. */
s32 func_800DD5A4_ovl1(MenuKey key, s32 arg1, s32 arg2, s32 arg3, s32 flags) {
    MenuPage *page;

    if (key < MENU_KEY_ITEM_TAG) {
        key |= MENU_KEY_ITEM_TAG;
    }
    if (flags & 0x8000) {
        page = func_800DD520_ovl1(key, arg1, arg2, arg3);
    } else {
        page = func_800DD490_ovl1(key, arg1, arg2, arg3);
    }
    if (page != NULL) {
        return func_800DD328_ovl1(page, flags);
    }
    return 0;
}
#else
s32 func_800DD5A4_ovl1(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 r;

    if (!(arg0 & 0xF0000000)) {
        arg0 |= 0x10000000;
    }
    if (arg4 & 0x8000) {
        r = func_800DD520_ovl1(arg0);
    } else {
        r = func_800DD490_ovl1(arg0);
    }
    if (r != 0) {
        return func_800DD328_ovl1(r, arg4);
    }
    return 0;
}
#endif
