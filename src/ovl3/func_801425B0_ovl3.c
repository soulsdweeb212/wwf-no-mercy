#include "common.h"

/* func_801425B0_ovl3 - name: partPalette()
 *
 * Returns 0: no palette (a stub; its one caller, func_801425B8_ovl3, then writes black).
 */
#ifdef TARGET_PC
/* PC: the one caller, func_801425B8_ovl3, reads the result as the address of a palette (u16 *), so the N64's 0 in an
 * s32 is a null pointer here: no palette. */
u16 *func_801425B0_ovl3(void) {
    return NULL;
}
#else
s32 func_801425B0_ovl3(void) {
    return 0;
}
#endif
