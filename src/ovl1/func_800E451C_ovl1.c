#include "common.h"

extern u8 D_80090B90[];
extern u8 D_800A8BD5[];
extern u8 *D_800F6134;

/* func_800E451C_ovl1 - name: loadBlock6B83()
 *
 * Unpacks the byte at +0x6B83 of the save image into D_800A9350 and the word at +0x6B84 into D_80090B94 (a number of
 * up to 99999990, inferred: the total of points); saveBlock6B83 (func_800E4540_ovl1) is the other way.
 *
 * Worth knowing:
 *   - The code names D_800A9350 as D_800A8BD5 + 0x77B and D_80090B94 as D_80090B90 + 4.
 */
void func_800E451C_ovl1(void) {
    u8 *p = D_800F6134;
    u8 a = p[0x6B83];
    s32 b = *(s32 *)(p + 0x6B84);

    D_800A8BD5[0x77B] = a;
    *(s32 *)(D_80090B90 + 4) = b;
}
