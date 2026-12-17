#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DD5A4_ovl1 */
void func_800DD5A4_ovl1(s32, s32, s32, s32, s32);
#endif

/* func_800DD634_ovl1 - name: menuShowNumber(number, x, y, itemFlags, flags)
 *
 * func_800DD5A4_ovl1 of number drawn as digits: its low 28 bits tagged 0xC0000000. Bits 22 to 27 are not drawn but
 * make keys differ (func_800E91D0_ovl1 adds j << 22).
 */
#ifdef TARGET_PC
/* PC: the key is the number with the tag of a number drawn as digits, a MenuKey. The N64 keeps the number's low 28
 * bits, and its callers use bits 22 to 27 to tell keys apart (func_800E91D0_ovl1 adds j << 22), so the PC keeps them
 * too, where menu_key_number would keep 22. */
void func_800DD634_ovl1(s32 number, s32 arg1, s32 arg2, s32 arg3, s32 flags) {
    MenuKey key = (MenuKey)(((u32)number & 0x0FFFFFFF) | MENU_KEY_NUMBER_TAG);

    func_800DD5A4_ovl1(key, arg1, arg2, arg3, flags);
}
#else
void func_800DD634_ovl1(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    func_800DD5A4_ovl1((arg0 & 0x0FFFFFFF) | 0xC0000000, arg1, arg2, arg3, arg4);
}
#endif
