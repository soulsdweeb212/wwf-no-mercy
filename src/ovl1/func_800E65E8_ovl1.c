#include "common.h"

void func_800E65E8_ovl1(u8 *arg0, s32 arg1) {
    u8 *src = arg0 + 0x2AF;
    u8 *dst = arg0 + 0x270;
    s32 i;
    s32 j;

    for (i = 0; i < 0x15;) {
        if (arg1 == 0 && i == 3) {
            dst[0] = 0;
        } else {
            dst[0] = src[0];
        }
        for (j = 0; j < 2; j++) {
            (dst + j)[1] = (src + j)[1];
        }
        i++;
        src += 3;
        dst += 3;
    }
}
