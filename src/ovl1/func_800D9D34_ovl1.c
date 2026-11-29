#include "common.h"

extern s32 D_800BD900;

void func_800D9D34_ovl1(u32 arg0) {
    s32 temp_v1;
    u32 var_v1;
    u8 *temp_a1;

    if (arg0 < 0xAFU) {
        var_v1 = arg0;
        if ((s32) arg0 < 0) {
            var_v1 = arg0 + 7;
        }
        temp_v1 = (s32) var_v1 >> 3;
        temp_a1 = temp_v1 + (((s8 *)&D_800BD900 + 0x10));
        *temp_a1 &= ~(1 << (arg0 - (temp_v1 * 8)));
    }
}