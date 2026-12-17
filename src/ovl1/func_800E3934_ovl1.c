#include "common.h"

extern s32 D_800F6134;

/* func_800E3934_ovl1 - name: saveArea6D5C()
 *
 * Returns the address of the 0xC4 bytes at +0x6D5C of the save image (func_800E45A0_ovl1 clears them).
 */
s32 func_800E3934_ovl1(void) {
    return D_800F6134 + 0x6D5C;
}
