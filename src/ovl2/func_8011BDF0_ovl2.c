#include "common.h"

extern u8 D_80131360[];

/* func_8011BDF0_ovl2 - name: callList80131360(gfx)
 *
 * Writes a command that calls the display list D_80131360 and moves the cursor on.
 *
 * Worth knowing:
 *   - No code of overlay 2 calls it, and no table of its data holds its address (inferred: unused).
 */
void func_8011BDF0_ovl2(u32 **arg0) {
    u32 *p = *arg0;
    u32 *start = p;
    p += 2;
    start[0] = 0xDE000000;
    start[1] = (u32)D_80131360;
    *arg0 = p;
}
