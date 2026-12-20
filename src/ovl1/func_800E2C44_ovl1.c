#include "common.h"

s32 bcopy(void *, s32, s32);
s32 func_80004EE8();
extern s32 D_800BD900;
extern s32 D_800F6134;

/* func_800E2C44_ovl1 - name: saveBlock6B67()
 *
 * Copies the 0x19 bytes of the progress bits (D_800BD900 + 0x10, which func_800D9A5C_ovl1 names D_800BD910) to
 * +0x6B67 of the save image and saves it (func_80004EE8).
 */
void func_800E2C44_ovl1(void) {
    bcopy(((s8 *)&D_800BD900 + 0x10), D_800F6134 + 0x6B67, 0x19);
    func_80004EE8();
}
