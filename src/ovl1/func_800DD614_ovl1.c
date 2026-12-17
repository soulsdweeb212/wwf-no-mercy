#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DD5A4_ovl1 */
void func_800DD5A4_ovl1(s32, s32, s32, s32, s32);
#endif

/* func_800DD614_ovl1 - name: menuShowKey(key, x, y, itemFlags, flags)
 *
 * func_800DD5A4_ovl1 with its arguments as they are.
 */
#ifdef TARGET_PC
/* PC: key is a MenuKey (a text's address takes 8 bytes), passed on as it is. */
void func_800DD614_ovl1(MenuKey key, s32 arg1, s32 arg2, s32 arg3, s32 flags) {
    func_800DD5A4_ovl1(key, arg1, arg2, arg3, flags);
}
#else
void func_800DD614_ovl1(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    func_800DD5A4_ovl1(arg0, arg1, arg2, arg3, arg4);
}
#endif
