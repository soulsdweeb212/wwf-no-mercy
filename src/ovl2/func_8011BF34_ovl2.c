#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8011BE78_ovl2 and D_80152700 */
s32 func_8011BE78_ovl2(s32);
extern s32 D_80152700;
#endif

/* func_8011BF34_ovl2 - name: getModelPicture(id)
 *
 * Gives resource 0xF7, which func_8011B190_ovl2 keeps loaded, or any other picture from the small cache.
 */
#ifdef TARGET_PC
/* PC: the picture's address is a pointer, which the N64 version returns in an s32 (port_decls.h declares this
 * function with this type). */
u8 *func_8011BF34_ovl2(s32 arg0) {
    if (arg0 == 0xF7) {
        return D_80152700;
    }
    return func_8011BE78_ovl2(arg0);
}
#else
s32 func_8011BF34_ovl2(s32 arg0) {
    if (arg0 == 0xF7) {
        return D_80152700;
    }
    return func_8011BE78_ovl2(arg0);
}
#endif
