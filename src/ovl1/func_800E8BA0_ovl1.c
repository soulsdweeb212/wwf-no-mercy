#include "common.h"

s32 func_800E8A14_ovl1(s32);

/* func_800E8BA0_ovl1 - name: showMessage2()
 *
 * showMessage(2), and its answer.
 *
 * Worth knowing:
 *   - Defined void on the N64; its caller func_800E8BBC_ovl1 reads func_800E8A14_ovl1's result, left in v0.
 */
void func_800E8BA0_ovl1(void) {
    func_800E8A14_ovl1(2);
}
