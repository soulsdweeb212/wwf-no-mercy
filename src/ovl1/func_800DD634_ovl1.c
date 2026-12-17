#include "common.h"

void func_800DD5A4_ovl1(s32, s32, s32, s32, s32);

/* func_800DD634_ovl1 - name: menuShowNumber(number, x, y, itemFlags, flags)
 *
 * func_800DD5A4_ovl1 of number drawn as digits: its low 28 bits tagged 0xC0000000. Bits 22 to 27 are not drawn but
 * make keys differ (func_800E91D0_ovl1 adds j << 22).
 */
void func_800DD634_ovl1(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    func_800DD5A4_ovl1((arg0 & 0x0FFFFFFF) | 0xC0000000, arg1, arg2, arg3, arg4);
}
