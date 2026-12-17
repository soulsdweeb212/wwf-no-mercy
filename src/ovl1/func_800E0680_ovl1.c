#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DF3BC_ovl1 */
u8 *func_800DF3BC_ovl1(u8 *, s32);
#endif

#ifndef TARGET_PC /* on PC, func_800E0660_ovl1 does what hdr does */
static inline u8 *hdr(u8 *a, u8 **b, u8 **c) {
    u8 *p = a + 0x10;
    *c = p;
    p += *(u16 *)(a + 0xA) * 2;
    *b = p;
    return a;
}
#endif

#ifdef TARGET_PC
/* PC: key is a MenuKey and the picture's header a MenuPicture (port_decls.h). The N64's hdr is a copy of
 * func_800E0660_ovl1, which the PC calls instead. */
MenuPicture *func_800E0680_ovl1(MenuKey key, u8 **texels, u16 **palette) {
    MenuPicture *picture = func_800DF3BC_ovl1(key, 0);

    if (picture == NULL) {
        return NULL;
    }
    return func_800E0660_ovl1(picture, texels, palette);
}
#else
/* Finds the picture a (func_800DF3BC_ovl1) and returns its header, or 0 when it is not there; sets *c to its palette
 * and *b to its texels. A TEX picture: a 16-byte header ("TEX" and a zero byte; +0x04 the width and +0x06 the height,
 * u16s; +0x08 the bits per texel, 4 or 8; +0x0A the palette's entries, a u16), then the palette, 2 bytes per entry,
 * then the texels row by row. */
u8 *func_800E0680_ovl1(u8 *a, u8 **b, u8 **c) {
    u8 *v = func_800DF3BC_ovl1(a, 0);
    if (v == 0) {
        return 0;
    }
    return hdr(v, b, c);
}
#endif
