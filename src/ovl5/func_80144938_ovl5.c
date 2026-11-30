#include "common.h"

/* Writes one 4-bit texel of a 256 wide image. */
void func_80144938_ovl5(u8 *image, s32 x, s32 y, s32 texel) {
    u8 c = image[(y * 256 + x) / 2];

    if (x & 1) {
        c = (c & 0xF0) | (texel & 0xF);
    } else {
        c = (texel << 4) | (c & 0xF);
    }
    image[(y * 256 + x) / 2] = c;
}
