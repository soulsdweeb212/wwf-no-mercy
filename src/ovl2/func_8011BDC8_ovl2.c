#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares D_80131398 as the display list it is */
extern u8 D_80131398[];
#endif

/* Puts a call to the display list D_80131398 into the command buffer and moves the cursor on. */
#ifdef TARGET_PC
/* PC: a command is port.h's 16-byte Gfx, and the list goes into it by its address (DL_ADDR); the N64 version
 * writes the command as two u32 words. */
void func_8011BDC8_ovl2(Gfx **arg0) {
    Gfx *p = *arg0;
    Gfx *start = p;
    p += 1;
    start->w0 = 0xDE000000;
    start->w1 = DL_ADDR(D_80131398);
    *arg0 = p;
}
#else
void func_8011BDC8_ovl2(u32 **arg0) {
    u32 *p = *arg0;
    u32 *start = p;
    p += 2;
    start[0] = 0xDE000000;
    start[1] = (u32)D_80131398;
    *arg0 = p;
}
#endif
