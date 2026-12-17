#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DF3BC_ovl1 */
s32 func_800DF3BC_ovl1(s32);
#endif

/* func_800DF4D0_ovl1 - name: menuCacheGetNumber(number, flags)
 *
 * The slot of number drawn as digits: func_800DF3BC_ovl1 of number | 0xC0000000.
 *
 * Worth knowing:
 *   - In C it takes one parameter and returns nothing; the caller's second argument (the flags) reaches
 *     func_800DF3BC_ovl1 unchanged in a1, and the slot stays in v0 for the caller.
 */
#ifdef TARGET_PC
/* PC: the N64 function takes one parameter and returns nothing, but its caller's a1 (the text's flags) reaches
 * func_800DF3BC_ovl1 unchanged, and that function's result stays in v0, where the callers read it: no instruction
 * writes a1, and none writes v0 after the jal. The PC takes the flags and returns the result. The key is the number
 * with the tag of a number drawn as digits, all its bits kept as the N64's "| 0xC0000000" keeps them. */
void *func_800DF4D0_ovl1(s32 number, s32 flags) {
    MenuKey key = (MenuKey)((u32)number | MENU_KEY_NUMBER_TAG);

    return func_800DF3BC_ovl1(key, flags);
}
#else
void func_800DF4D0_ovl1(s32 arg0) {
    func_800DF3BC_ovl1(arg0 | 0xC0000000);
}
#endif
