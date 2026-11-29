#include "common.h"

extern u8 D_80131360[];

/* Puts a call to the display list D_80131360 into the command buffer and moves the cursor on. */
void func_8011BDF0_ovl2(u32 **arg0) {
    u32 *p = *arg0;
    u32 *start = p;
    p += 2;
    start[0] = 0xDE000000;
    start[1] = (u32)D_80131360;
    *arg0 = p;
}
