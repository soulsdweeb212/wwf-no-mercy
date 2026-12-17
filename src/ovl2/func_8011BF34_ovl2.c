#include "common.h"

s32 func_8011BE78_ovl2(s32);
extern s32 D_80152700;

/* func_8011BF34_ovl2 - name: getModelPicture(id)
 *
 * Gives resource 0xF7, which func_8011B190_ovl2 keeps loaded, or any other picture from the small cache.
 */
s32 func_8011BF34_ovl2(s32 arg0) {
    if (arg0 == 0xF7) {
        return D_80152700;
    }
    return func_8011BE78_ovl2(arg0);
}
