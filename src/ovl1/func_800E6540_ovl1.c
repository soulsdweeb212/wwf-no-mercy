#include "common.h"

s32 func_800E6540_ovl1(s8 *arg0, s32 arg1) {
    s8 *src = arg0 + 0x2AF;
    s8 *dst = arg0 + 0x270;
    s32 n = 0;
    s32 i;
    s32 j;

    for (i = 0; i < 0x14;) {
        if (arg1 == 0 && i == 3) {
            n += dst[0] != 0;
        } else {
            n += src[0] != dst[0];
        }
        for (j = 0; j < 2; j++) {
            n += (src + j)[1] != (dst + j)[1];
        }
        i++;
        src += 3;
        dst += 3;
    }
    n += *(s16 *) (arg0 + 0x2F0) != *(s16 *) (arg0 + 0x2EE);
    return n != 0;
}
