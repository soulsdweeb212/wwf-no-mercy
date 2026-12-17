#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800E0660_ovl1 and func_80110820_ovl2 */
s32 func_800E0660_ovl1(s32, s32, s32);
s32 func_80110820_ovl2(s32);
#endif

/* func_801108A8_ovl2 - name: openingFindPicture(id, texels, palette)
 *
 * Gets the picture resource id (func_80110820_ovl2) and, when there is one, finds its palette and its texels
 * (func_800E0660_ovl1), which it writes to *palette and *texels. Returns the picture's header, or NULL.
 */
#ifdef TARGET_PC
/* PC: the picture, its texels and its palette are addresses, which the N64 version keeps in s32s (port_decls.h
 * declares this function with these types). */
MenuPicture *func_801108A8_ovl2(s32 arg0, u8 **texels, u16 **palette) {
    MenuPicture *found;
    MenuPicture *picture = func_80110820_ovl2(arg0);

    if (picture != NULL) {
        found = func_800E0660_ovl1(picture, texels, palette);
    } else {
        found = NULL;
    }
    return found;
}
#else
s32 func_801108A8_ovl2(s32 arg0, s32 arg1, s32 arg2) {
    s32 ret;
    s32 r = func_80110820_ovl2(arg0);

    if (r != 0) {
        ret = func_800E0660_ovl1(r, arg1, arg2);
    } else {
        ret = 0;
    }
    return ret;
}
#endif
