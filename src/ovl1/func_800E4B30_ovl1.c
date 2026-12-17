#include "common.h"

u32 func_800E4AF0_ovl1(s32, s32);

/* func_800E4B30_ovl1 - name: storeChecksum(sum, data, size)
 *
 * Stores the checksum of size bytes of data (func_800E4AF0_ovl1) into sum, its highest byte first.
 */
void func_800E4B30_ovl1(u8 *arg0, s32 arg1, s32 arg2) {
    u32 v = func_800E4AF0_ovl1(arg1, arg2);

    arg0[0] = v >> 24;
    arg0[1] = v >> 16;
    arg0[2] = v >> 8;
    arg0[3] = v;
}
