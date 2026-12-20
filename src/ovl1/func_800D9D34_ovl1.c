#include "common.h"

extern s32 D_800BD900;

/* func_800D9D34_ovl1 - name: clearProgressBit(n)
 *
 * Clears bit n (0 to 0xAE) of the progress bits: setProgressBit (func_800D9A10_ovl1) the other way. Larger numbers
 * do nothing.
 */
void func_800D9D34_ovl1(u32 arg0) {
    s32 byte;
    u32 n;
    u8 *ptr;

    if (arg0 < 0xAFU) {
        n = arg0;
        if ((s32) arg0 < 0) {
            n = arg0 + 7;
        }
        byte = (s32) n >> 3;
        ptr = byte + (((s8 *)&D_800BD900 + 0x10));
        *ptr &= ~(1 << (arg0 - (byte * 8)));
    }
}
