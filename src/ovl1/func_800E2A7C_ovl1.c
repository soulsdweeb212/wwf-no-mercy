#include "common.h"

void bcopy(void *, void *, s32);

/* func_800E2A7C_ovl1 - name: unpackWrestler(packed, wrestler)
 *
 * Copies a wrestler's 216-byte record (func_8000B560's) out of the save image: 0xB8 bytes, then 0x20 more.
 */
void func_800E2A7C_ovl1(u8 *arg0, u8 *arg1) {
    bcopy(arg0, arg1, 0xB8);
    bcopy(arg0 + 0xB8, arg1 + 0xB8, 0x20);
}
