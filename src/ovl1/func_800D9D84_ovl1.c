#include "common.h"

extern u8 D_800BD900[];

/* func_800D9D84_ovl1 - name: clearAllProgress()
 *
 * Clears all 25 bytes of the progress bits (D_800BD900 + 0x10 to + 0x28), from the last byte back.
 */
void func_800D9D84_ovl1(void) {
    s32 i;
    u8 *p;

    i = 0x18;
    p = D_800BD900 + 0x28;
    do {
        *p = 0;
        i -= 1;
        p -= 1;
    } while (i >= 0);
}
