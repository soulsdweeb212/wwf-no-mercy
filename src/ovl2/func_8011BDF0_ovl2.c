#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares D_80131360 as the display list it is */
extern u8 D_80131360[];
#endif

/* func_8011BDF0_ovl2 - name: callList80131360(gfx)
 *
 * Writes a command that calls the display list D_80131360 and moves the cursor on.
 *
 * Worth knowing:
 *   - No code of overlay 2 calls it, and no table of its data holds its address (inferred: unused).
 */
#ifdef TARGET_PC
/* PC: a command is port.h's 16-byte Gfx, and the list goes into it by its address (DL_ADDR); the N64 version
 * writes the command as two u32 words. */
void func_8011BDF0_ovl2(Gfx **arg0) {
    Gfx *p = *arg0;
    Gfx *start = p;
    p += 1;
    start->w0 = 0xDE000000;
    start->w1 = DL_ADDR(D_80131360);
    *arg0 = p;
}
#else
void func_8011BDF0_ovl2(u32 **arg0) {
    u32 *p = *arg0;
    u32 *start = p;
    p += 2;
    start[0] = 0xDE000000;
    start[1] = (u32)D_80131360;
    *arg0 = p;
}
#endif
