#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares D_800F5540 */
extern u8 D_F5540[];
#endif

/* func_800E0DAC_ovl1 - name: gfxCallD_F5540(gfx)
 *
 * Writes a call of the display list D_F5540 (which loads the 16-colour palette at 0x800F5520).
 */
#ifdef TARGET_PC
/* PC: the cursor is a Gfx pointer (the N64 steps two u32 words, one command), and the list's address goes into the
 * command whole (port.h, DL_ADDR). */
void func_800E0DAC_ovl1(Gfx **arg0) {
    Gfx *p = *arg0;
    Gfx *start = p;

    p += 1;
    start->w0 = 0xDE000000; /* DL: call the list D_800F5540 */
    start->w1 = DL_ADDR(D_800F5540);
    *arg0 = p;
}
#else
void func_800E0DAC_ovl1(u32 **arg0) {
    u32 *p = *arg0;
    u32 *start = p;
    p += 2;
    start[0] = 0xDE000000;
    start[1] = (u32)D_F5540;
    *arg0 = p;
}
#endif
