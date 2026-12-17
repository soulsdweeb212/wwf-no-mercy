#include "common.h"

s32 func_8011E028_ovl2();
extern s16 D_8010648C;

/* func_800DEC64_ovl1 - name: sceneUpdate(frame)
 *
 * While D_8010648C is set, passes frame on to overlay 2's func_8011E028_ovl2.
 *
 * Worth knowing:
 *   - In C it takes no parameter: its caller's a0 reaches func_8011E028_ovl2 unchanged.
 */
void func_800DEC64_ovl1(void) {
    if (D_8010648C != 0) {
        func_8011E028_ovl2();
    }
}
