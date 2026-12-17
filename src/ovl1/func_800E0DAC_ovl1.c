#include "common.h"

extern u8 D_F5540[];

/* func_800E0DAC_ovl1 - name: gfxCallD_F5540(gfx)
 *
 * Writes a call of the display list D_F5540 (which loads the 16-colour palette at 0x800F5520).
 */
void func_800E0DAC_ovl1(u32 **arg0) {
    u32 *p = *arg0;
    u32 *start = p;
    p += 2;
    start[0] = 0xDE000000;
    start[1] = (u32)D_F5540;
    *arg0 = p;
}
