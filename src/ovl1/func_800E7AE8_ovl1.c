#include "common.h"

s32 func_80008350(u8, s32, s32 *);
extern u8 D_800F6390[];

/* func_800E7AE8_ovl1 - name: packedValue36(packed, index)
 *
 * Value index of packValues36's bit stream. 0 for an index of 0x36 or more.
 */
s32 func_800E7AE8_ovl1(s32 arg0, s32 arg1) {
    s32 sp10 = 0;
    s32 i;

    for (i = 0; i < 0x36; i++) {
        if (i == arg1) {
            return func_80008350(D_800F6390[i], arg0, &sp10);
        }
        sp10 += D_800F6390[i];
    }
    return 0;
}
