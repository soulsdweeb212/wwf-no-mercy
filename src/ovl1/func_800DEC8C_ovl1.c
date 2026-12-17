#include "common.h"

s32 func_8011E404_ovl2();
extern s16 D_8010648C;

/* func_800DEC8C_ovl1 - name: sceneSort(depth)
 *
 * While D_8010648C is set, passes depth on to overlay 2's func_8011E404_ovl2, which puts its quads in front of or
 * behind the wrestlers by it (inferred).
 *
 * Worth knowing:
 *   - In C it takes no parameter: its caller func_800DA568_ovl1 puts func_800DA3F4_ovl1's result in a0 (in the jal's
 *     delay slot), and a0 reaches func_8011E404_ovl2 unchanged.
 */
void func_800DEC8C_ovl1(void) {
    if (D_8010648C != 0) {
        func_8011E404_ovl2();
    }
}
