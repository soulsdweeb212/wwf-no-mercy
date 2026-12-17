#include "common.h"

s32 func_800E8A14_ovl1(s32);

/* func_800E8BA0_ovl1 - name: showMessage2()
 *
 * showMessage(2), and its answer.
 *
 * Worth knowing:
 *   - Defined void on the N64; its caller func_800E8BBC_ovl1 reads func_800E8A14_ovl1's result, left in v0.
 */
#ifdef TARGET_PC
/* PC: the N64 function is defined void, but func_800E8A14_ovl1's result stays in v0 (nothing after the jal writes it),
 * and the caller, func_800E8BBC_ovl1, reads it. The PC returns it. */
s32 func_800E8BA0_ovl1(void) {
    s32 result = func_800E8A14_ovl1(2);

    return result;
}
#else
void func_800E8BA0_ovl1(void) {
    func_800E8A14_ovl1(2);
}
#endif
