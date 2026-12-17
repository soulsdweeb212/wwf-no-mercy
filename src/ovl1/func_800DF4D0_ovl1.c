#include "common.h"

s32 func_800DF3BC_ovl1(s32);

/* func_800DF4D0_ovl1 - name: menuCacheGetNumber(number, flags)
 *
 * The slot of number drawn as digits: func_800DF3BC_ovl1 of number | 0xC0000000.
 *
 * Worth knowing:
 *   - In C it takes one parameter and returns nothing; the caller's second argument (the flags) reaches
 *     func_800DF3BC_ovl1 unchanged in a1, and the slot stays in v0 for the caller.
 */
void func_800DF4D0_ovl1(s32 arg0) {
    func_800DF3BC_ovl1(arg0 | 0xC0000000);
}
