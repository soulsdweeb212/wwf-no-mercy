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

/* func_800E0680_ovl1 - name: findPicture(key, texels, palette)
 *
 * Finds the picture key in overlay 1's cache (func_800DF3BC_ovl1) and returns its header, with *texels and *palette
 * set as func_800E0660_ovl1 sets them; NULL when it is not loaded yet.
 *
 * Worth knowing:
 *   - Its C has a copy of func_800E0660_ovl1 (hdr) instead of a call, as the asm has.
 */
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
u8 *func_800E0680_ovl1(u8 *a, u8 **b, u8 **c) {
    u8 *v = func_800DF3BC_ovl1(a, 0);
    if (v == 0) {
        return 0;
    }
    return hdr(v, b, c);
}
#endif
