#include "common.h"

s32 bzero(s32, s32);
s32 func_800E77D8_ovl1(s32, s32, s32);

/* func_800E78BC_ovl1 - name: packMoveValuesTo(values, packed)
 *
 * Clears 0xA8 bytes at packed and packs the 0xB0 values into them (packMoveValues).
 */
void func_800E78BC_ovl1(s32 arg0, s32 arg1) {
    bzero(arg1, 0xA8);
    func_800E77D8_ovl1(arg0, arg1, 1);
}
