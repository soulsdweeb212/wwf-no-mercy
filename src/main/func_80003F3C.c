#include "common.h"

s32 func_80003E90(s16);
s16 func_80003EA4(s16);
extern s16 D_80062FE6;
extern s16 D_80062FE8;

/* func_80003F3C - name: flashNextSectorStart()
 *
 * Sets the next page to write (D_80062FE8) to the first page of the sector after the one D_80062FE6 is in, and
 * returns it: ((sector of D_80062FE6) + 1) & 7, times 0x80 (func_80003EA4).
 */
s16 func_80003F3C(void) {
    s16 ret;

    ret = func_80003EA4((s16) (func_80003E90(D_80062FE6) + 1));
    D_80062FE8 = ret;
    return ret;
}
