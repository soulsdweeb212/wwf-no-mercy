#include "common.h"

extern u8 D_800BD900[];

/* func_800D9DA8_ovl1 - name: setAllProgress()
 *
 * Sets all 25 bytes of the progress bits (D_800BD900 + 0x10 to + 0x28) to 0xFF, from the last byte back (inferred:
 * everything opened).
 */
void func_800D9DA8_ovl1(void) {
    s32 v = 0xFF;
    s32 i = 0x18;
    u8 *p = D_800BD900 + 0x28;

    do {
        *p = v;
        i -= 1;
        p -= 1;
    } while (i >= 0);
}
