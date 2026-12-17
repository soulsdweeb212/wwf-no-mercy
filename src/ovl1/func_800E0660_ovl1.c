#include "common.h"

/* func_800E0660_ovl1 - name: pictureParts(picture, texels, palette)
 *
 * Sets *palette to the picture's palette, which follows its 16-byte header, and *texels to its texels, which follow
 * the palette. Returns picture.
 */
u8 *func_800E0660_ovl1(u8 *a, u8 **b, u8 **c) {
    u8 *p = a + 0x10;
    *c = p;
    p += *(u16 *)(a + 0xA) * 2;
    *b = p;
    return a;
}
