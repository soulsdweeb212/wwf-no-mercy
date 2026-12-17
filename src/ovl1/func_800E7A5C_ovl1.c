#include "common.h"

s32 bzero(s32, s32);
s32 func_800E79C0_ovl1(s32, s32, s32);

/* func_800E7A5C_ovl1 - name: packValues36To(values, packed)
 *
 * Clears 0x14 bytes at packed and packs the 0x36 values into them (packValues36).
 */
void func_800E7A5C_ovl1(s32 arg0, s32 arg1) {
    bzero(arg1, 0x14);
    func_800E79C0_ovl1(arg0, arg1, 1);
}
