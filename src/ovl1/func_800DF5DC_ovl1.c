#include "common.h"

s32 func_800DF28C_ovl1();
s32 func_800DF570_ovl1(s32);

/* func_800DF5DC_ovl1 - name: menuCacheFreeKey(key)
 *
 * Frees the cache entry of key, if there is one.
 *
 * Worth knowing:
 *   - In C it takes no parameter: its caller's a0 reaches func_800DF28C_ovl1 unchanged.
 *   - No code calls it (no jal to it in the asm of any overlay).
 */
void func_800DF5DC_ovl1(void) {
    s32 ret;

    ret = func_800DF28C_ovl1();
    if (ret != 0) {
        func_800DF570_ovl1(ret);
    }
}
