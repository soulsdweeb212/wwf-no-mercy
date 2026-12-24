#include "common.h"

extern u8 D_8010555A[];
extern s32 D_801582A8;
extern s32 D_801582AC;
s32 func_8013DDB8_ovl3(s32);

/* func_8013ECF0_ovl3 - name: canMoveCursorOn()
 *
 * Returns -1 when the text entry's cursor (D_801582AC) can move right: it is before the last place
 * (func_8013DDB8_ovl3 less one) and the character under it is not the end (0). Else 0.
 */
s32 func_8013ECF0_ovl3(void) {
    if (D_801582AC >= func_8013DDB8_ovl3(D_801582A8) - 1) {
        return 0;
    }
    return -(D_8010555A[D_801582AC] != 0);
}
