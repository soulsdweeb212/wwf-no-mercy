#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_801091F0_ovl3 */
s32 func_801091F0_ovl3(void);
#endif
s32 func_8012DF98_ovl3(void);
s32 func_8012E934_ovl3(void);

/* func_8012E270_ovl3 - name: nextScreenAfterMode()
 *
 * The screen after the game mode is chosen (inferred): 0x15 for modes 0, 2, 4, 5 and 6, openSlotListMenu
 * (func_8012DF98_ovl3) for mode 1, and func_8012E934_ovl3 for the others.
 *
 * Terms:
 *   game mode  func_801091F0_ovl3's answer, the s8 at +0x100 of the match settings D_800A9478.
 */
s32 func_8012E270_ovl3(void) {
    switch (func_801091F0_ovl3()) {
    case 0:
    case 2:
    case 4:
    case 5:
    case 6:
        return 0x15;
    case 1:
        return func_8012DF98_ovl3();
    case 3:
    default:
        return func_8012E934_ovl3();
    }
}
