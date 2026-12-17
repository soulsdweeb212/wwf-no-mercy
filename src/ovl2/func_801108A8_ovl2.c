#include "common.h"

s32 func_800E0660_ovl1(s32, s32, s32);
s32 func_80110820_ovl2(s32);

/* func_801108A8_ovl2 - name: openingFindPicture(id, texels, palette)
 *
 * Gets the picture resource id (func_80110820_ovl2) and, when there is one, finds its palette and its texels
 * (func_800E0660_ovl1), which it writes to *palette and *texels. Returns the picture's header, or NULL.
 */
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
