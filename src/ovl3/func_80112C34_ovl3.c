#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DD740_ovl1 */
u8 *func_800DD740_ovl1(s32);
#endif
extern u8 D_801488B8[];

/* func_80112C34_ovl3 - name: charTextFrom(n)
 *
 * The text of the character code n + 0xF0BF (func_800DD740_ovl1) for n of 0xF0 and up, else the empty text D_801488B8.
 */
u8 *func_80112C34_ovl3(s32 arg0) {
    if (arg0 >= 0xF0) {
        return func_800DD740_ovl1(arg0 + 0xF0BF);
    }
    return D_801488B8;
}
