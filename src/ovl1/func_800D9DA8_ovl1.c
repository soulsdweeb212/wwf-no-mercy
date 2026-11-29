#include "common.h"

extern u8 D_800BD900[];

/* Fills the 25 bytes at D_800BD900 + 0x10 with 0xFF. */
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
