#include "common.h"

extern u8 D_F5540[];

/* Puts a call to the display list D_F5540 into the command buffer and moves the cursor on. */
void func_800E0DAC_ovl1(u32 **arg0) {
    u32 *p = *arg0;
    u32 *start = p;
    p += 2;
    start[0] = 0xDE000000;
    start[1] = (u32)D_F5540;
    *arg0 = p;
}
