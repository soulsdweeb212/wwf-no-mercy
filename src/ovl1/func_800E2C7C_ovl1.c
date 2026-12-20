#include "common.h"

s32 bcopy(s32, void *, s32);
extern s32 D_800BD900;
extern s32 D_800F6134;

/* func_800E2C7C_ovl1 - name: loadBlock6B67()
 *
 * Copies the 0x19 bytes at +0x6B67 of the save image back to the progress bits (D_800BD900 + 0x10, which
 * func_800D9A5C_ovl1 names D_800BD910): saveBlock6B67, the other way.
 */
void func_800E2C7C_ovl1(void) {
    bcopy(D_800F6134 + 0x6B67, ((s8 *)&D_800BD900 + 0x10), 0x19);
}
