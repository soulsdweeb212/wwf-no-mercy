#include "common.h"

/* func_800E0660_ovl1 - name: pictureParts(picture, texels, palette)
 *
 * Sets *palette to the picture's palette, which follows its 16-byte header, and *texels to its texels, which follow
 * the palette. Returns picture.
 */
#ifdef TARGET_PC
/* PC: the header is port_decls.h's MenuPicture. The palette follows its 16 bytes (paletteCount entries of 2 bytes),
 * then the texels. */
MenuPicture *func_800E0660_ovl1(MenuPicture *picture, u8 **texels, u16 **palette) {
    u16 *paletteStart = (u16 *)(picture + 1);
    u8 *texelStart = (u8 *)(paletteStart + picture->paletteCount);

    *palette = paletteStart;
    *texels = texelStart;
    return picture;
}
#else
u8 *func_800E0660_ovl1(u8 *a, u8 **b, u8 **c) {
    u8 *p = a + 0x10;
    *c = p;
    p += *(u16 *)(a + 0xA) * 2;
    *b = p;
    return a;
}
#endif
