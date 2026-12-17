#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DF28C_ovl1 and func_800DF570_ovl1 */
s32 func_800DF28C_ovl1();
s32 func_800DF570_ovl1(s32);
#endif

/* func_800DF5DC_ovl1 - name: menuCacheFreeKey(key)
 *
 * Frees the cache entry of key, if there is one.
 *
 * Worth knowing:
 *   - In C it takes no parameter: its caller's a0 reaches func_800DF28C_ovl1 unchanged.
 *   - No code calls it (no jal to it in the asm of any overlay).
 */
#ifdef TARGET_PC
/* PC: the N64 function takes no parameter: its caller's a0, a key, reaches func_800DF28C_ovl1 unchanged (no
 * instruction before the jal writes a0). The PC takes the key. The entry is a pointer, an s32 on the N64. */
void func_800DF5DC_ovl1(MenuKey key) {
    MenuCacheEntry *entry = func_800DF28C_ovl1(key);

    if (entry != NULL) {
        func_800DF570_ovl1(entry);
    }
}
#else
void func_800DF5DC_ovl1(void) {
    s32 ret;

    ret = func_800DF28C_ovl1();
    if (ret != 0) {
        func_800DF570_ovl1(ret);
    }
}
#endif
