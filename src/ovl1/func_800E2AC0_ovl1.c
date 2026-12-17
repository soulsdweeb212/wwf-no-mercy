#include "common.h"

s32 bcopy(s32, s32, s32);

/* func_800E2AC0_ovl1 - name: packWrestler(packed, wrestler)
 *
 * Copies a wrestler's 216-byte record into the save image (unpackWrestler, func_800E2A7C_ovl1, the other way).
 */
void func_800E2AC0_ovl1(s32 arg0, s32 arg1) {
    bcopy(arg1, arg0, 0xB8);
    bcopy(arg1 + 0xB8, arg0 + 0xB8, 0x20);
}
