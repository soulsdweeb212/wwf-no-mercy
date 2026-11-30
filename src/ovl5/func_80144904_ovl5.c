#include "common.h"

/* Pixel (arg1, arg2) of a 256-wide 4-bit image. */
u8 func_80144904_ovl5(u8 *arg0, s32 arg1, s32 arg2) {
    u8 c = arg0[(arg2 * 256 + arg1) / 2];

    if (!(arg1 & 1)) {
        return c >> 4;
    }
    return c & 0xF;
}
