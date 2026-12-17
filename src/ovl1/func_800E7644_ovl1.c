#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DF3BC_ovl1 */
u16 *func_800DF3BC_ovl1(s32, s32);
#endif

/* func_800E7644_ovl1 - name: resource70Part(part)
 *
 * The address of part `part` (0 to 4) of resource 0x70, from overlay 1's cache: the resource starts with five 16-bit
 * offsets from its start. NULL for another part or when the resource is missing.
 */
void *func_800E7644_ovl1(u32 arg0) {
    u16 *p;

    if (arg0 < 5) {
        p = func_800DF3BC_ovl1(0x70, 0);
        if (p != NULL) {
            return (u8 *)p + p[arg0];
        }
    }
    return NULL;
}
