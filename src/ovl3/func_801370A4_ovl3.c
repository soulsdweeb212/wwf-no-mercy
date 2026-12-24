#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800D9AB0_ovl1 */
u8 func_800D9AB0_ovl1(s16, s16, s16);
#endif

/* func_801370A4_ovl3 - name: anyItemOfKind8Open()
 *
 * 1 when any of items 0 to 6 of kind 8 is open (func_800D9AB0_ovl1 non-zero), else 0.
 */
s32 func_801370A4_ovl3(void) {
    s32 i;

    for (i = 0; i < 7; i++) {
        if (func_800D9AB0_ovl1(8, i, 0) != 0) {
            return 1;
        }
    }
    return 0;
}
